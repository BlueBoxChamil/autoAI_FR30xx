#ifndef _SIMPLE_LOCAL_PLAY_H
#define _SIMPLE_LOCAL_PLAY_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "audio_common.h"

typedef struct {
    uint8_t *data;
    uint32_t length;
    uint32_t sample_rate;
    uint8_t channel;
    uint8_t out_chnl_num;
} simple_localplay_init_param_t;

typedef union {
    simple_localplay_init_param_t init;
} simple_localplay_param_t;

typedef enum {
    /*===============  Internal Usage or Common Event ==============*/
    SIMPLE_LOCAL_PLAY_EVT_TYPE_CREATE,
    SIMPLE_LOCAL_PLAY_EVT_TYPE_DESTROY,
    SIMPLE_LOCAL_PLAY_EVT_TYPE_REQ_ENCODED_FRAME,
    SIMPLE_LOCAL_PLAY_EVT_YTPE_MAX,
} simple_localplay_evt_type_t;
typedef struct {
    struct co_list_hdr hdr;
    
    simple_localplay_evt_type_t type;
    simple_localplay_param_t param;
} simple_localplay_evt_t;

/*
 * @fn          simple_localplay_init
 *
 * @brief       Create a FreeRTOS task of audio scene to process event.
 *
 * @param[in]   stack_size : the maximum stack size allocated for the task. @ref simple_localplay_TASK_STACK_SIZE
 * @param[in]   priority: FreeRTOS task priority.@ref simple_localplay_TASK_PRIORITY
 */
void simple_localplay_init(uint32_t stack_size, uint8_t priority);

/*
 * @fn          simple_localplay_play
 *
 * @brief       play an audio, retry to start a new play
 *
 * @param[in]   data : pointer to audio waiting to be played
 * @param[in]   length : length of the audio in bytes
 * @param[in]   sample_rate :  the sample_rate of the input audio pcm
 * @param[in]   channel : the channels of the input audio pcm
 * @param[in]   out_chnl_num: channels to be played
 */
void simple_localplay_play(uint8_t *data, uint32_t length, uint32_t sample_rate, uint8_t channel, uint8_t out_chnl_num);

/*
 * @fn          simple_localplay_stop
 *
 * @brief       stop play an audio.
 */
void simple_localplay_stop(void);

#endif  // _simple_localplay_H
