#ifndef _GAF_COMMON_H_
#define _GAF_COMMON_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct gaf_iso_data {
    /// Packet status, meaningful only for receiving iso data
    bool     valid;
    /// SDU sequence number
    uint16_t sdu_seq;
    /// Data length
    uint16_t length;
    /// ts is valid or not
    bool ts_exist;
    /// Time stamp
    uint32_t ts;
    /// Data buffer
    uint8_t *buffer;
} gaf_iso_data_t;

#endif  // _GAF_COMMON_H_
