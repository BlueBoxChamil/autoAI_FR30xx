#include "fr30xx.h"
#include "lfs_port.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

lfs_t lfs;
QueueHandle_t lfs_semaphore;

static int lfs_custom_flash_read(const struct lfs_config *c, lfs_block_t block,
            lfs_off_t off, void *buffer, lfs_size_t size)
{
    flash_read(QSPI0, LFS_FLASH_START_ADRRESS+(block * c->block_size)+off,size,(uint8_t *)buffer);

    return 0;
}

static int lfs_custom_flash_write(const struct lfs_config *c, lfs_block_t block,
            lfs_off_t off, const void *buffer, lfs_size_t size)
{  
    uint8_t *temp_ptr =  NULL;

    if(((uint32_t )buffer & 0xff000000) == FLASH_DAC_BASE) {
        temp_ptr = pvPortMalloc(size);
        memcpy(temp_ptr,buffer,size);
        flash_write(QSPI0, LFS_FLASH_START_ADRRESS+(block * c->block_size)+off,size, temp_ptr);
        vPortFree(temp_ptr);
    }
    else
        flash_write(QSPI0, LFS_FLASH_START_ADRRESS+(block * c->block_size)+off,size, buffer);    

    return 0;
}


static int lfs_custom_flash_erase(const struct lfs_config *c, lfs_block_t block)
{

    flash_erase(QSPI0, LFS_FLASH_START_ADRRESS+(block * c->block_size), HAL_FLASH_BLOCK_SIZE);
    
    return 0;
}

static int lfs_custom_flash_sync(const struct lfs_config *c)
{
    return 0;
}

int32_t lfs_free_size(void)
{
  int16_t  block;
	
	block=LFS_FLASH_SIZE/HAL_FLASH_BLOCK_SIZE-lfs_fs_size(&lfs);
    
	if(block >= 0)
	{
        return block*HAL_FLASH_BLOCK_SIZE;
	}
	else
	{
	   return -1;
	}
}

int lfs_port_lock(const struct lfs_config *c)
{

    uint32_t time_out_counter = 0;

    while(xSemaphoreTake( lfs_semaphore, 0 ) != pdPASS)
    {
        vTaskDelay(1);
        time_out_counter ++;
        if(time_out_counter >= 1000)
            return -1;
    }

    return 0;
}

int lfs_port_unlock(const struct lfs_config *c)
{

    if( xSemaphoreGive( lfs_semaphore ) != pdPASS )
    {
        return -1;
    }
    else
    {
        return 0;
    }
}


// configuration of the filesystem is provided by this struct
static const struct lfs_config cfg = {
    // block device operations
    .read  = lfs_custom_flash_read,
    .prog  = lfs_custom_flash_write,
    .erase = lfs_custom_flash_erase,
    .sync  = lfs_custom_flash_sync,

    //thread safe
    .lock = lfs_port_lock,
    .unlock = lfs_port_unlock,

    // block device configuration
    .read_size = LFS_RAM_SIZE,
    .prog_size = LFS_RAM_SIZE,
    .block_size     = HAL_FLASH_BLOCK_SIZE,
    .block_count    = (LFS_FLASH_SIZE/HAL_FLASH_BLOCK_SIZE),
    .block_cycles = 100,
    .cache_size = LFS_RAM_SIZE,
    .lookahead_size = LFS_RAM_SIZE,
};


static int lfs_port_traverse_cb(void *data, lfs_block_t block)
{
    return 0;
}

void lfs_larger_test(void)
{
    lfs_file_t file;

    uint32_t SIZE,CHUNKSIZE;
    uint8_t  buffer[256];

    SIZE      =32;
    CHUNKSIZE =31;
	
    // write
    lfs_file_open(&lfs, &file, "cvbcado", LFS_O_RDWR | LFS_O_CREAT);
    printf("lfs_larger_test write %d --\n",lfs_file_size(&lfs, &file));
    for (lfs_size_t i = 0; i < 100; i++) 
    {
       // lfs_size_t chunk = 256;//lfs_min(CHUNKSIZE, SIZE-i);
        for (lfs_size_t b = 0; b < 256; b++) 
		    {
            buffer[b] = i;//rand() & 0xff;
        }
        printf("w %d\n",i);
        lfs_file_write(&lfs, &file, buffer, 256);
    }
    lfs_file_close(&lfs, &file);

	 // read
    lfs_file_open(&lfs, &file, "cvbcado", LFS_O_RDONLY);
    int32_t len=lfs_file_size(&lfs, &file);
    printf("lfs_larger_test read %d\n",len);
    for (lfs_size_t i = 0; i < len/256; i++) 
    {
        lfs_size_t chunk = 256;//lfs_min(CHUNKSIZE, SIZE-i);
        memset(buffer,0x00,sizeof(buffer));
        printf("r %d\n",i);
        lfs_file_read(&lfs, &file, buffer, chunk);
    }
    lfs_file_read(&lfs, &file, buffer, CHUNKSIZE);
    lfs_file_close(&lfs, &file);
}

void lfs_custom_demo(void)
{
    lfs_file_t file;
    
    // read current count
    uint32_t boot_count = 0;
    lfs_file_open(&lfs, &file, "boot_count", LFS_O_RDWR | LFS_O_CREAT);
    lfs_file_read(&lfs, &file, &boot_count, sizeof(boot_count));

    // update boot count
    boot_count += 1;
    lfs_file_rewind(&lfs, &file);
    lfs_file_write(&lfs, &file, &boot_count, sizeof(boot_count));

    // remember the storage is not updated until the file is closed successfully
    lfs_file_close(&lfs, &file);

    // release any resources we were using
    lfs_unmount(&lfs);

    // print the boot count
    printf("boot_count: %d\n", boot_count);    
}

void lfs_custom_init(void)
{

    //create semaphroe for littlefs lock
   lfs_semaphore = xQueueGenericCreate(( UBaseType_t ) 1,
                                        semSEMAPHORE_QUEUE_ITEM_LENGTH,
                                        queueQUEUE_TYPE_BINARY_SEMAPHORE);

    xSemaphoreGive( lfs_semaphore );
 
   int err = lfs_mount(&lfs, &cfg);
    // reformat if we can't mount the filesystem
    // this should only happen on the first boot
    if (err) 
	{
        lfs_format(&lfs, &cfg);
        err = lfs_mount(&lfs, &cfg);
        printf("lfs mount result:%d\r\n", err);
    }

    if(lfs_fs_traverse(&lfs, lfs_port_traverse_cb, NULL))
    {
        printf("lfs traverse fail \r\n");
        lfs_format(&lfs, &cfg);
        err = lfs_mount(&lfs, &cfg);
    }

    printf("lfs fs size %d Byte  %d\r\n",lfs_free_size(),lfs_fs_size(&lfs)*4096);
//    lfs_larger_test();
//    lfs_custom_demo();
}
