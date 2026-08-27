#include "fr30xx.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "co_list.h"
#include "codec.h"
#include "dsp.h"

#include "simple_localplay.h"

#define RAW_DATA_BUFFER_SIZE                96
static struct co_list evt_list;
static TaskHandle_t simple_localplay_handle;

typedef struct {
    uint8_t inited; 
    
    uint8_t channels;  	
    uint16_t sample_rate; 
    uint8_t out_ch_num;  

    uint32_t audio_data_offset; 
    uint8_t *audio_data;       
    uint32_t audio_data_total_len;

    struct codec_decoder_handle *decoder;
    // bool input_over_index;

    uint8_t *raw_data;
    uint32_t wr_ptr;
    uint32_t rd_ptr;

    int16_t *dec_pcm;
    int16_t *pcm_out;
    uint32_t pcm_total_samples;

    uint32_t request_data_thd;
    uint32_t mixed_buffer_almost_full_thd;

    PSD_DAC_HandleTypeDef *PSD_DAC_Handle;

} simple_localplay_env_t;

static simple_localplay_env_t *simple_localplay_env = NULL;

#define PSD_DAC_FIFO_HALF_DEPTH          32

#define SIMPLE_LOCAL_PLAY_PCM_MIXED_BUFFER_DUR      120      // ms
#define SIMPLE_LOCAL_PLAY_REQUEST_DATA_THD          60      // ms
#define SIMPLE_LOCAL_PLAY_PCM_MIXED_BUFFER_FULL_THD 40 //27      // ms          time of 1152 samples (one frame) at 44.1kHz, to prevent overflow
#define SIMPLE_LOCAL_PLAY_PCM_RSV_AT_BEGINNING      40      // ms
#define SIMPLE_LOCAL_PLAY_MIXED_STORE_UPPER         (simple_localplay_env->rd_ptr == 0 ? simple_localplay_env->pcm_total_samples - 1 : simple_localplay_env->rd_ptr - 1)

#if SIMPLE_LOCAL_PLAY_PCM_RSV_AT_BEGINNING >= SIMPLE_LOCAL_PLAY_REQUEST_DATA_THD
#error("SIMPLE_LOCAL_PLAY_PCM_RSV_AT_BEGINNING should be smaller than SIMPLE_LOCAL_PLAY_REQUEST_DATA_THD\r\n")
#endif

static void simple_localplay_send_event(simple_localplay_evt_t *evt);
static void req_dec(void);
static audio_ret_t pcm_buffer_status(uint32_t wr_ptr);

static int16_t *copy_pcm(int16_t *dst, int16_t *src, uint32_t samples, uint8_t channels)
{
    simple_localplay_env_t *env = simple_localplay_env;

    if (env->channels == AUDIO_CHANNELS_MONO) {
        if (env->out_ch_num  == AUDIO_CHANNELS_MONO) {
            for (uint32_t i=0; i<samples; i++) {
                *dst++ = *src++;
            }
        }
        else {
            for (uint32_t i=0; i<samples; i++) {
                *dst++ = *src;
                *dst++ = *src++;
            }
        }
    }
    else {
        if (env->out_ch_num == AUDIO_CHANNELS_MONO) {
            for (uint32_t i=0; i<samples; i++) {
                *dst++ = *src;
                src += 2 ;
            }
        }
        else {
            uint32_t *_dst, *_src;
            _dst = (void *)dst;
            _src = (void *)src;
            for (uint32_t i=0; i<samples; i++) {
                *_dst++ = *_src++;
            }
            dst = (void *)_dst;
        }
    }
    return dst;
}

void psd_dac_irq(void)
{
    psd_dac_IRQHandler(simple_localplay_env->PSD_DAC_Handle);
}

static void psd_dac_tx_callback(PSD_DAC_HandleTypeDef *PSD_DAC_Handle)
{
    if(simple_localplay_env)
    {
        int16_t *mixed_pcm_ptr;
        uint32_t available_samples;
        uint32_t tail_samples;

        simple_localplay_env_t *env = simple_localplay_env;

        available_samples = (env->wr_ptr >= env->rd_ptr) ? (env->wr_ptr - env->rd_ptr) : (env->pcm_total_samples + env->wr_ptr - env->rd_ptr);
        if (available_samples >= PSD_DAC_FIFO_HALF_DEPTH) {
            available_samples = PSD_DAC_FIFO_HALF_DEPTH;

            mixed_pcm_ptr = &env->dec_pcm[env->rd_ptr * env->channels];
            tail_samples = env->pcm_total_samples - env->rd_ptr;

            int16_t *temp_pcm_out = env->pcm_out;
            if (available_samples >= tail_samples) {
                temp_pcm_out = copy_pcm(temp_pcm_out, mixed_pcm_ptr, tail_samples, env->out_ch_num);
                available_samples -= tail_samples;
                env->rd_ptr = 0;
                mixed_pcm_ptr = &env->dec_pcm[0];
                
                if (available_samples) {
                    copy_pcm(temp_pcm_out, mixed_pcm_ptr, available_samples, env->out_ch_num);
                    env->rd_ptr += available_samples;
                }
            }else{
                copy_pcm(temp_pcm_out, mixed_pcm_ptr, available_samples, env->out_ch_num);
                env->rd_ptr += available_samples;
            }

            if(pcm_buffer_status(env->wr_ptr) == AUDIO_RET_NEED_MORE)
						{
                req_dec();
						}
        }else{
            memset(env->pcm_out, 0, PSD_DAC_FIFO_HALF_DEPTH * env->out_ch_num * sizeof(int16_t));
            simple_localplay_stop();
        }
        
        if (env->out_ch_num == AUDIO_CHANNELS_MONO) {
            psd_dac_write_dac_fifo_left(env->pcm_out, PSD_DAC_FIFO_HALF_DEPTH);
        }
        else {
            psd_dac_write_dac_fifo_Combine(env->pcm_out, PSD_DAC_FIFO_HALF_DEPTH);
        }
    }
}

static uint32_t request_raw_audio_data_cb(uint8_t *data, uint32_t length)
{
    simple_localplay_env_t *env = simple_localplay_env;

    if (env->audio_data_offset >= env->audio_data_total_len) {
        return 0;
    }

    if((env->audio_data_offset + length) <= env->audio_data_total_len){
        memcpy(data, &(env->audio_data[env->audio_data_offset]), length);
        env->audio_data_offset += length;
    }
    else{
        length = env->audio_data_total_len - env->audio_data_offset;
        memcpy(data, &(env->audio_data[env->audio_data_offset]), length);
        env->audio_data_offset += length;
    }
    
    return length;
}

static void env_init(uint8_t *audio_data, uint32_t length, uint32_t sample_rate, uint8_t channels, uint8_t out_ch_num)
{
    simple_localplay_env_t *env = pvPortMalloc(sizeof(simple_localplay_env_t));

    memset(env, 0, sizeof(simple_localplay_env_t));

    env->sample_rate = sample_rate;
    env->channels = channels;
    env->audio_data_offset = 0;
    env->audio_data = audio_data;
    env->audio_data_total_len = length;

    env->out_ch_num = out_ch_num;

    env->pcm_total_samples = sample_rate * SIMPLE_LOCAL_PLAY_PCM_MIXED_BUFFER_DUR / 1000;
    env->dec_pcm = (void *)pvPortMalloc(env->pcm_total_samples * channels * sizeof(int16_t));
    env->pcm_out = (void *)pvPortMalloc(sizeof(int16_t) * out_ch_num * PSD_DAC_FIFO_HALF_DEPTH);
    env->raw_data = (void *)pvPortMalloc(RAW_DATA_BUFFER_SIZE);
    env->wr_ptr = 0;


    #if SIMPLE_LOCAL_PLAY_PCM_RSV_AT_BEGINNING != 0
    env->rd_ptr = sample_rate * (SIMPLE_LOCAL_PLAY_PCM_MIXED_BUFFER_DUR - SIMPLE_LOCAL_PLAY_PCM_RSV_AT_BEGINNING) / 1000;
    memset((void *)&env->dec_pcm[env->rd_ptr * channels], 0, sizeof(int16_t) * channels * (env->pcm_total_samples - env->rd_ptr));
    #else
    env->rd_ptr = 0;
    #endif

    env->request_data_thd = sample_rate * SIMPLE_LOCAL_PLAY_REQUEST_DATA_THD / 1000;
    env->mixed_buffer_almost_full_thd = sample_rate * SIMPLE_LOCAL_PLAY_PCM_MIXED_BUFFER_FULL_THD / 1000;

    env->decoder = codec_decoder_init(CODEC_DECODER_TYPE_MP3, NULL);
    // env->decoder = codec_decoder_init(CODEC_DECODER_TYPE_SBC, NULL);
    env->inited = true;
    simple_localplay_env = env;
    return;
}

static void hw_init(uint32_t sample_rate, uint8_t channels)
{
    simple_localplay_env_t *env = simple_localplay_env;

    env->PSD_DAC_Handle = pvPortMalloc(sizeof(PSD_DAC_HandleTypeDef));

    __SYSTEM_PSD_DAC_CLK_ENABLE();

    if (sample_rate == 48000) {
        env->PSD_DAC_Handle->Init.SampleRate = PSD_DAC_SAMPLE_RATE_48000;
    }
    else if (sample_rate == 44100) {
        env->PSD_DAC_Handle->Init.SampleRate = PSD_DAC_SAMPLE_RATE_44100;
    }
		else if (sample_rate == 24000) {
        env->PSD_DAC_Handle->Init.SampleRate = PSD_DAC_SAMPLE_RATE_24000;
    }
    else if (sample_rate == 16000) {
        env->PSD_DAC_Handle->Init.SampleRate = PSD_DAC_SAMPLE_RATE_16000;
    }
    else if (sample_rate == 8000) {
        env->PSD_DAC_Handle->Init.SampleRate = PSD_DAC_SAMPLE_RATE_8000;
    }
    else {
//        printf("sample rate not support\r\n");
        while(1);
    }

    env->PSD_DAC_Handle->Init.ClockSource = PSD_DAC_CLOCK_SOURCE_24M_MODE;

    env->PSD_DAC_Handle->Init.DataSrc = PSD_DAC_DATA_SOURCE_DACFIFO;
    env->PSD_DAC_Handle->Init.Right_mix = PSD_DAC_FUNC_DISABLE;
    env->PSD_DAC_Handle->Init.Left_mix = PSD_DAC_FUNC_DISABLE;

    if(channels == 1)
    {
        env->PSD_DAC_Handle->Init.MonoEn = PSD_DAC_FUNC_ENABLE;
    }else if(channels == 2)
    {
        env->PSD_DAC_Handle->Init.MonoEn = PSD_DAC_FUNC_DISABLE;
    }else{
//        printf("channels not support\r\n");
        while(1);
    }

    env->PSD_DAC_Handle->Init.Oversampling_Level = PSD_DAC_OVERSAMPLING_HIGH;
    env->PSD_DAC_Handle->Init.DAC_DataFormat = PSD_DAC_FIFO_FORMAT_16BIT;
    env->PSD_DAC_Handle->Init.DAC_FIFOCombine = PSD_DAC_FUNC_ENABLE;
    env->PSD_DAC_Handle->Init.DAC_FIFOThreshold = PSD_DAC_FIFO_HALF_DEPTH;

    psd_dac_init(env->PSD_DAC_Handle);

    psd_dac_set_volume(PSD_DAC_CH_LR, 0x200);
    psd_dac_int_enable(PSD_DAC_INT_DACFF_L_EMPTY | PSD_DAC_INT_DACFF_L_AEMPTY);

    env->PSD_DAC_Handle->DAC_FIFO_LeftEmpty_Callback = psd_dac_tx_callback;
    env->PSD_DAC_Handle->DAC_FIFO_LeftAlmostEmpty_Callback = psd_dac_tx_callback;
    NVIC_EnableIRQ(PSD_DAC_IRQn);
}

static void init(uint8_t *data, uint32_t length, uint32_t sample_rate, uint8_t channels, uint8_t out_chnl_num)
{
    env_init(data, length, sample_rate, channels, out_chnl_num);
    hw_init(sample_rate, out_chnl_num);
}

static void destroy(void)
{
    if(simple_localplay_env == NULL){
        return;
    }

    __SYSTEM_PSD_DAC_CLK_DISABLE();
    NVIC_DisableIRQ(PSD_DAC_IRQn);

    codec_decoder_destroy(simple_localplay_env->decoder);

    vPortFree(simple_localplay_env->raw_data);
    vPortFree(simple_localplay_env->dec_pcm);
    vPortFree(simple_localplay_env->pcm_out);
    vPortFree(simple_localplay_env->PSD_DAC_Handle);
    vPortFree(simple_localplay_env);

    simple_localplay_env = NULL;
}

static audio_ret_t pcm_buffer_status(uint32_t wr_ptr)
{
    simple_localplay_env_t *env = simple_localplay_env;

    uint32_t available_space;
    taskENTER_CRITICAL();

    uint32_t wr_limit = SIMPLE_LOCAL_PLAY_MIXED_STORE_UPPER;

    if (wr_ptr >= wr_limit) {
        available_space = wr_limit + env->pcm_total_samples - wr_ptr;
    }
    else {
        available_space = wr_limit - wr_ptr;
    }
    taskEXIT_CRITICAL();

    if (available_space >= env->request_data_thd) {
        return AUDIO_RET_NEED_MORE;
    }
    else if (available_space < env->mixed_buffer_almost_full_thd) {
        return AUDIO_RET_OUTPUT_ALMOTE_FULL;
    }
    else {
        return AUDIO_RET_OK;
    }
}

static audio_ret_t decoder_decode(uint8_t *data, uint32_t *length)
{
    simple_localplay_env_t *env = simple_localplay_env;

    static uint32_t sample_rate = 0;
    static uint32_t channels = 0;

    uint32_t decoder_in_length;
    uint8_t *decoder_out_ptr;
    uint32_t decoder_out_length;
    uint32_t input_length, consumed_length;

    input_length = *length;
    while (input_length) {
        decoder_in_length = input_length;
        decoder_out_ptr = NULL;
        decoder_out_length = 0;
        if (input_length == AUDIO_SPECIAL_LENGTH_FOR_INPUT_OVER) {
            uint8_t exec_done;
            codec_decoder_input_over(env->decoder, &decoder_out_ptr, &decoder_out_length, &exec_done);
            if (exec_done) {
                decoder_in_length = input_length;
                // env->input_over_index = true;
            }
            else {
                decoder_in_length = 0;
            }
        }
        else {
            codec_decoder_decode(env->decoder, data, &decoder_in_length, &decoder_out_ptr, &decoder_out_length);
        }

        if(decoder_out_length)
        {
            // printf("\r\nL:%d,", decoder_out_length);
            taskENTER_CRITICAL();

            uint32_t tail_space = ( env->pcm_total_samples - env->wr_ptr ) * env->channels * sizeof(int16_t);
            // printf("sav:%d,%d,%d,%d,%d,\r\n", env->wr_ptr * env->channels * sizeof(int16_t), env->rd_ptr * env->channels * sizeof(int16_t), env->pcm_total_samples * env->channels * sizeof(int16_t), tail_space, decoder_out_length);
            // if (((decoder_out_length - tail_space) > (env->rd_ptr * env->channels * sizeof(int16_t))) && (decoder_out_length >= tail_space))
            // {
            //     printf("data may overflow\r\n");
            // }
            if(decoder_out_length >= tail_space)
            {
                memcpy((void *)&env->dec_pcm[env->wr_ptr * env->channels], decoder_out_ptr, tail_space);
                decoder_out_length -= tail_space;
                decoder_out_ptr += tail_space;
                memcpy((void *)&env->dec_pcm[0], decoder_out_ptr, decoder_out_length);
                env->wr_ptr = decoder_out_length / (sizeof(int16_t) * env->channels);
            }else{
                memcpy((void *)&env->dec_pcm[env->wr_ptr * env->channels], decoder_out_ptr, decoder_out_length);
                env->wr_ptr +=  decoder_out_length / (sizeof(int16_t) * env->channels);
            }
            taskEXIT_CRITICAL();
        }

        input_length -= decoder_in_length;
        data += decoder_in_length;
        consumed_length += decoder_in_length;
    }

    *length = consumed_length;
    return pcm_buffer_status(env->wr_ptr);

}

static void event_handler(void)
{
    simple_localplay_env_t *env = simple_localplay_env;
    if(env->inited)
    {
        uint32_t length = 0;
        if (pcm_buffer_status(env->wr_ptr) != AUDIO_RET_OUTPUT_ALMOTE_FULL) {
            int ret;
            do {
                ret = 0;
                length = request_raw_audio_data_cb(env->raw_data, RAW_DATA_BUFFER_SIZE);
                if (length) {
                    ret = decoder_decode(env->raw_data, &length);
                }
                else {
                    length = AUDIO_SPECIAL_LENGTH_FOR_INPUT_OVER;
                    decoder_decode(NULL, &length);
                    break;
                }
            } while(ret == AUDIO_RET_NEED_MORE);
        }
    }
}

void simple_localplay_task(void *arg)
{
    simple_localplay_evt_t *evt;
    while (1) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
        GLOBAL_INT_DISABLE();
        evt = (void *)co_list_pop_front(&evt_list);
        GLOBAL_INT_RESTORE();

        if (evt) {
            switch (evt->type) {
                case SIMPLE_LOCAL_PLAY_EVT_TYPE_CREATE:
                    init(evt->param.init.data, evt->param.init.length, evt->param.init.sample_rate, evt->param.init.channel, evt->param.init.out_chnl_num);
                    break;
                case SIMPLE_LOCAL_PLAY_EVT_TYPE_DESTROY:
                    destroy();
                    break;
                default:
                    event_handler();
                    break;
            }
            vPortFree(evt);
        }
    }

}

void simple_localplay_init(uint32_t stack_size, uint8_t priority)
{
    co_list_init(&evt_list);

    xTaskCreate(simple_localplay_task, "LOCALPLAY_TASK", stack_size, NULL, priority, &simple_localplay_handle);
}

void simple_localplay_play(uint8_t *data, uint32_t length, uint32_t sample_rate, uint8_t channel, uint8_t out_chnl_num)
{
    simple_localplay_evt_t *evt = NULL;

    if (simple_localplay_env);
        simple_localplay_stop();
 
		evt = pvPortMalloc(sizeof(simple_localplay_evt_t));
    evt->type = SIMPLE_LOCAL_PLAY_EVT_TYPE_CREATE;
    evt->param.init.data = data;
    evt->param.init.length = length;
    evt->param.init.sample_rate = sample_rate;
    evt->param.init.channel = channel;
    evt->param.init.out_chnl_num = out_chnl_num;
    simple_localplay_send_event(evt);
}

void simple_localplay_stop(void)
{
    if (simple_localplay_env);
    {
        simple_localplay_evt_t *evt = pvPortMalloc(sizeof(simple_localplay_evt_t));
        evt->type = SIMPLE_LOCAL_PLAY_EVT_TYPE_DESTROY;
        simple_localplay_send_event(evt);
    }
}

void req_dec(void)
{
    simple_localplay_evt_t *evt = pvPortMalloc(sizeof(simple_localplay_evt_t));
    evt->type = SIMPLE_LOCAL_PLAY_EVT_TYPE_REQ_ENCODED_FRAME;

    simple_localplay_send_event(evt);
}

static void simple_localplay_send_event(simple_localplay_evt_t *evt)
{
    if (evt == NULL) {
        return;
    }
    
    GLOBAL_INT_DISABLE();
    co_list_push_back(&evt_list, &evt->hdr);
    GLOBAL_INT_RESTORE();
    
    if(xPortIsInsideInterrupt()) {
        BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
        vTaskNotifyGiveFromISR(simple_localplay_handle, &pxHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
    }
    else {
        xTaskNotifyGive(simple_localplay_handle);
    }
}

