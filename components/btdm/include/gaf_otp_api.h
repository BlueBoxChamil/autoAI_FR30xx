#ifndef __GAF_OTP_API_H__
#define __GAF_OTP_API_H__

#include <stdint.h>

/// Indication-capable characteristic type values for Object Transfer Service
enum gaf_otp_char
{
    /// Object Action Control Point characteristic
    GAF_OTP_IND_CHAR_OACP = 0,
    /// Client Characteristic Configuration descriptor for Object List Control Point  characteristic
    GAF_OTP_IND_CHAR_OLCP,
    /// Client Characteristic Configuration descriptor for Object Changed characteristic
    GAF_OTP_IND_CHAR_CHANGED,
};

// *******************************************************************************************
// ------------------------------------------------------------------------------
// -------------------- OTP Callback Parameter Defines END ----------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

typedef struct gaf_otc_bond_data_ind {
    uint8_t con_idx;
    uint8_t trans_id;
} gaf_otc_bond_data_ind_t;

typedef struct gaf_otc_discover_cmp
{
    uint8_t con_idx;
    uint16_t status;
} gaf_otc_discover_cmp_t;

typedef struct gaf_otc_obj_len_ind {
    uint8_t con_idx;
    uint8_t trans_id;
    uint32_t obj_len;
} gaf_otc_obj_len_ind_t;

typedef struct gaf_otc_coc_connected_ind {
    uint8_t con_idx;
    uint16_t local_rx_mtu;
    uint16_t remote_rx_mtu;
} gaf_otc_coc_connected_ind_t;

typedef struct gaf_otc_coc_data_ind {
    uint8_t con_idx;
    uint16_t length;
    uint8_t *data;
} gaf_otc_coc_data_ind_t;

typedef struct gaf_otc_list_goto_cmp
{
    uint8_t con_idx;
    uint16_t status;
} gaf_otc_list_goto_cmp_t;

typedef union gaf_otc_callback_param {
    // Param of event GAF_EVT_OTC_BOND_DATA
    gaf_otc_bond_data_ind_t otc_bond_data_ind;

    // Param of event GAF_EVT_OTC_DISCOVER_CMP
    gaf_otc_discover_cmp_t otc_discover_cmp;

    // Param of event GAF_EVT_OTC_OBJ_LEN
    gaf_otc_obj_len_ind_t otc_obj_len_ind;

    // Param of event GAF_EVT_OTC_COC_CONNECTED_IND
    gaf_otc_coc_connected_ind_t otc_coc_connected_ind;

    // Param of event GAF_EVT_OTC_COC_DATA_IND
    gaf_otc_coc_data_ind_t otc_coc_data_ind;

    // Param of event GAF_EVT_OTC_LIST_GOTO_CMP
    gaf_otc_list_goto_cmp_t otc_list_goto_cmp;
} gaf_otc_callback_param_t;

// *******************************************************************************************
// ------------------------------------------------------------------------------
// -------------------- OTP Callback Parameter Defines END ----------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

/*
 * @fn          gaf_mcc_cfg
 *
 * @brief       Used to initialize the configuration of object transfer service as client
 */
void gaf_otc_cfg(void);

/*
 * @fn          gaf_otc_discover
 *
 * @brief       Used to discover object transfer service in peer device as secondary service, the
 *              start handle and end handle should have been obtained during the media control
 *              service discovery process. @GAF_EVT_MCC_INCLUDED_SVC
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   start_hdl : start handle.
 * @param[in]   end_hdl : end handle.
 */
void gaf_otc_discover(uint8_t con_idx, uint16_t start_hdl, uint16_t end_hdl);

/*
 * @fn          gaf_otc_set_cfg
 *
 * @brief       Used to set Client Characteristic Configuration in specific media service.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   rsv : reserve for future usage.
 * @param[in]   char_type : which Characteristic to configure. @ref gaf_otp_char.
 * @param[in]   enable : 0-disable, 1- enable.
 */
void gaf_otc_set_cfg(uint8_t con_idx, uint8_t rsv, uint8_t char_type, uint8_t enable);

/*
 * @fn          gaf_otc_get_obj_len
 *
 * @brief       Used to get object length.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   rsv : reserve for future usage.
 */
void gaf_otc_get_obj_len(uint8_t con_idx, uint8_t rsv);

/*
 * @fn          gaf_otc_coc_connect
 *
 * @brief       Used to create COC channel for object transfer, the local_max_sdu 
 *              is used to indicate the maximum SDU size that local side can receive, 
 *              and the actual SDU size will be decided during the connection procedure 
 *              based on both local and remote capability.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   local_max_sdu : maximum SDU size that local side can receive.
 */
void gaf_otc_coc_connect(uint8_t con_idx, uint16_t local_max_sdu);

/*
 * @fn          gaf_otc_olcp_goto
 *
 * @brief       Used to go to a specific object in the list.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   rsv : reserve for future usage.
 * @param[in]   obj_id : object ID to go to. This value should be obtained from the 
 *                       GAF_EVT_MCC_OBJECT_ID indication which is triggered by @ref gaf_mcc_get.
 */
void gaf_otc_olcp_goto(uint8_t con_idx, uint8_t rsv, uint8_t *obj_id);

/*
 * @fn          gaf_otc_oacp_read
 *
 * @brief       Used to read a specific range of the object with given offset and length.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   rsv : reserve for future usage.
 * @param[in]   offset : the offset of the object to read.
 * @param[in]   length : the length of the data to read.
 */
void gaf_otc_oacp_read(uint8_t con_idx, uint8_t rsv, uint32_t offset, uint32_t length);

#endif  // __GAF_OTP_API_H__

