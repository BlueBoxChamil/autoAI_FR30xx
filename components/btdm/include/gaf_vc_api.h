#ifndef _GAF_VC_API_H
#define _GAF_VC_API_H

#include <stdint.h>

/// Volume Control Point opcode values (VCS Table 3.3)
enum gaf_vcs_opcode
{
    GAF_VCS_OPCODE_VOL_DOWN        = 0x00,   ///< Relative Volume Down
    GAF_VCS_OPCODE_VOL_UP          = 0x01,   ///< Relative Volume Up
    GAF_VCS_OPCODE_VOL_DOWN_UNMUTE = 0x02,   ///< Unmute/Relative Volume Down
    GAF_VCS_OPCODE_VOL_UP_UNMUTE   = 0x03,   ///< Unmute/Relative Volume Up
    GAF_VCS_OPCODE_VOL_SET_ABS     = 0x04,   ///< Set Absolute Volume
    GAF_VCS_OPCODE_VOL_UNMUTE      = 0x05,   ///< Unmute
    GAF_VCS_OPCODE_VOL_MUTE        = 0x06,   ///< Mute
};

/// VCS Volume indication
typedef struct gaf_vcs_volume_ind {
    uint8_t volume;
    uint8_t mute;
} gaf_vcs_volume_ind_t;

typedef union gaf_vcs_callback_param {
    /// Param of event GAF_EVT_VCS_VOLUME
    gaf_vcs_volume_ind_t vcs_volume;
} gaf_vcs_callback_param_t;

/*
 * @fn          gaf_vcs_update
 *
 * @brief       Used to update the volume and mute state of voice control service as server
 *
 * @param[in]   opcode : operation code defined in VCS specification, @ref enum gaf_vcs_opcode
 * @param[in]   volume : volume value for set absolute volume operation, the value should be
 *                       between 0 and 255.
 */
void gaf_vcs_update(uint8_t opcode, uint8_t volume);

/*
 * @fn          gaf_vcs_cfg
 *
 * @brief       Used to initialize the configuration of voice control service as server
 *
 * @param[in]   vol_step : voice step size for increase or decrease operation, the
 *                         value should be non-zero.
 */
void gaf_vcs_cfg(uint8_t vol_step);

#endif // _GAF_VC_API_H
