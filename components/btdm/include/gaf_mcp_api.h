#ifndef __GAF_MCP_API_H__
#define __GAF_MCP_API_H__

#include <stdint.h>

// ------------------------------------------------------------------------------
// Table 3.7: Media Control Point characteristic values (opcodes)
// ------------------------------------------------------------------------------
enum gaf_mc_opcode
{
    GAF_MC_OPCODE_PLAY           = 0x01,
    GAF_MC_OPCODE_PAUSE          = 0x02,
    GAF_MC_OPCODE_FAST_REWIND    = 0x03,
    GAF_MC_OPCODE_FAST_FORWARD   = 0x04,
    GAF_MC_OPCODE_STOP           = 0x05,
    // 0x06-0x0F: RFU

    GAF_MC_OPCODE_MOVE_RELATIVE  = 0x10,
    // 0x11-0x1F: RFU

    GAF_MC_OPCODE_PREV_SEGMENT   = 0x20,
    GAF_MC_OPCODE_NEXT_SEGMENT   = 0x21,
    GAF_MC_OPCODE_FIRST_SEGMENT  = 0x22,
    GAF_MC_OPCODE_LAST_SEGMENT   = 0x23,
    GAF_MC_OPCODE_GOTO_SEGMENT   = 0x24,
    // 0x25-0x2F: RFU

    GAF_MC_OPCODE_PREV_TRACK     = 0x30,
    GAF_MC_OPCODE_NEXT_TRACK     = 0x31,
    GAF_MC_OPCODE_FIRST_TRACK    = 0x32,
    GAF_MC_OPCODE_LAST_TRACK     = 0x33,
    GAF_MC_OPCODE_GOTO_TRACK     = 0x34,
    // 0x35-0x3F: RFU

    GAF_MC_OPCODE_PREV_GROUP     = 0x40,
    GAF_MC_OPCODE_NEXT_GROUP     = 0x41,
    GAF_MC_OPCODE_FIRST_GROUP    = 0x42,
    GAF_MC_OPCODE_LAST_GROUP     = 0x43,
    GAF_MC_OPCODE_GOTO_GROUP     = 0x44,
    // 0x45-0xFE: RFU

    GAF_MC_OPCODE_MAX            = 0xFF
};

// ------------------------------------------------------------------------------
// Table 3.3: Playing Order characteristic values
// ------------------------------------------------------------------------------
enum gaf_mc_playing_order
{
    GAF_MC_PLAYING_ORDER_SINGLE_ONCE       = 0x01,
    GAF_MC_PLAYING_ORDER_SINGLE_REPEAT     = 0x02,
    GAF_MC_PLAYING_ORDER_IN_ORDER_ONCE     = 0x03,
    GAF_MC_PLAYING_ORDER_IN_ORDER_REPEAT   = 0x04,
    GAF_MC_PLAYING_ORDER_OLDEST_ONCE       = 0x05,
    GAF_MC_PLAYING_ORDER_OLDEST_REPEAT     = 0x06,
    GAF_MC_PLAYING_ORDER_NEWEST_ONCE       = 0x07,
    GAF_MC_PLAYING_ORDER_NEWEST_REPEAT     = 0x08,
    GAF_MC_PLAYING_ORDER_SHUFFLE_ONCE      = 0x09,
    GAF_MC_PLAYING_ORDER_SHUFFLE_REPEAT    = 0x0A,
};

// ------------------------------------------------------------------------------
// Table 3.4: Playing Orders Supported characteristic bit values
// ------------------------------------------------------------------------------
#define GAF_MC_PLAYING_ORDER_SUPP_SINGLE_ONCE       (0x0001u << 0)
#define GAF_MC_PLAYING_ORDER_SUPP_SINGLE_REPEAT     (0x0001u << 1)
#define GAF_MC_PLAYING_ORDER_SUPP_IN_ORDER_ONCE     (0x0001u << 2)
#define GAF_MC_PLAYING_ORDER_SUPP_IN_ORDER_REPEAT   (0x0001u << 3)
#define GAF_MC_PLAYING_ORDER_SUPP_OLDEST_ONCE       (0x0001u << 4)
#define GAF_MC_PLAYING_ORDER_SUPP_OLDEST_REPEAT     (0x0001u << 5)
#define GAF_MC_PLAYING_ORDER_SUPP_NEWEST_ONCE       (0x0001u << 6)
#define GAF_MC_PLAYING_ORDER_SUPP_NEWEST_REPEAT     (0x0001u << 7)
#define GAF_MC_PLAYING_ORDER_SUPP_SHUFFLE_ONCE      (0x0001u << 8)
#define GAF_MC_PLAYING_ORDER_SUPP_SHUFFLE_REPEAT    (0x0001u << 9)

// ------------------------------------------------------------------------------
// Table 3.5: Media State characteristic values
// ------------------------------------------------------------------------------
enum gaf_mc_media_state
{
    GAF_MC_MEDIA_STATE_INACTIVE  = 0x00,
    GAF_MC_MEDIA_STATE_PLAYING   = 0x01,
    GAF_MC_MEDIA_STATE_PAUSED    = 0x02,
    GAF_MC_MEDIA_STATE_SEEKING   = 0x03,
};

// ------------------------------------------------------------------------------
// Table 3.9: Media Control Point Notification Result Codes
// ------------------------------------------------------------------------------
enum gaf_mc_cp_result_code
{
    GAF_MC_CP_RESULT_SUCCESS                  = 0x01,
    GAF_MC_CP_RESULT_OPCODE_NOT_SUPPORTED     = 0x02,
    GAF_MC_CP_RESULT_MEDIA_PLAYER_INACTIVE    = 0x03,
    GAF_MC_CP_RESULT_COMMAND_CANNOT_COMPLETE   = 0x04,
};

// ------------------------------------------------------------------------------
// Table 3.10: Media Control Point Opcodes Supported characteristic bit values
// ------------------------------------------------------------------------------
#define GAF_MC_CP_OPCODE_SUPP_PLAY             (0x00000001u << 0)
#define GAF_MC_CP_OPCODE_SUPP_PAUSE            (0x00000001u << 1)
#define GAF_MC_CP_OPCODE_SUPP_FAST_REWIND      (0x00000001u << 2)
#define GAF_MC_CP_OPCODE_SUPP_FAST_FORWARD     (0x00000001u << 3)
#define GAF_MC_CP_OPCODE_SUPP_STOP             (0x00000001u << 4)
#define GAF_MC_CP_OPCODE_SUPP_MOVE_RELATIVE    (0x00000001u << 5)
#define GAF_MC_CP_OPCODE_SUPP_PREV_SEGMENT     (0x00000001u << 6)
#define GAF_MC_CP_OPCODE_SUPP_NEXT_SEGMENT     (0x00000001u << 7)
#define GAF_MC_CP_OPCODE_SUPP_FIRST_SEGMENT    (0x00000001u << 8)
#define GAF_MC_CP_OPCODE_SUPP_LAST_SEGMENT     (0x00000001u << 9)
#define GAF_MC_CP_OPCODE_SUPP_GOTO_SEGMENT     (0x00000001u << 10)
#define GAF_MC_CP_OPCODE_SUPP_PREV_TRACK       (0x00000001u << 11)
#define GAF_MC_CP_OPCODE_SUPP_NEXT_TRACK       (0x00000001u << 12)
#define GAF_MC_CP_OPCODE_SUPP_FIRST_TRACK      (0x00000001u << 13)
#define GAF_MC_CP_OPCODE_SUPP_LAST_TRACK       (0x00000001u << 14)
#define GAF_MC_CP_OPCODE_SUPP_GOTO_TRACK       (0x00000001u << 15)
#define GAF_MC_CP_OPCODE_SUPP_PREV_GROUP       (0x00000001u << 16)
#define GAF_MC_CP_OPCODE_SUPP_NEXT_GROUP       (0x00000001u << 17)
#define GAF_MC_CP_OPCODE_SUPP_FIRST_GROUP      (0x00000001u << 18)
#define GAF_MC_CP_OPCODE_SUPP_LAST_GROUP       (0x00000001u << 19)
#define GAF_MC_CP_OPCODE_SUPP_GOTO_GROUP       (0x00000001u << 20)

enum gaf_mc_char
{
    /// Media Player Name characteristic
    GAF_MC_CHAR_PLAYER_NAME = 0,
    /// Track Changed characteristic
    GAF_MC_CHAR_TRACK_CHANGED,
    /// Track Title characteristic
    GAF_MC_CHAR_TRACK_TITLE,
    /// Track Duration characteristic
    GAF_MC_CHAR_TRACK_DURATION,
    /// Track Position characteristic
    GAF_MC_CHAR_TRACK_POSITION,
    /// Playback Speed characteristic
    GAF_MC_CHAR_PLAYBACK_SPEED,
    /// Seeking Speed characteristic
    GAF_MC_CHAR_SEEKING_SPEED,
    /// Current Track Object ID characteristic
    GAF_MC_CHAR_CUR_TRACK_OBJ_ID,
    /// Next Track Object ID characteristic
    GAF_MC_CHAR_NEXT_TRACK_OBJ_ID,
    /// Parent Group Object ID characteristic
    GAF_MC_CHAR_PARENT_GROUP_OBJ_ID,
    /// Current Group Object ID characteristic
    GAF_MC_CHAR_CUR_GROUP_OBJ_ID,
    /// Playing Order characteristic
    GAF_MC_CHAR_PLAYING_ORDER,
    /// Media State characteristic
    GAF_MC_CHAR_MEDIA_STATE,
    /// Media Control Point
    GAF_MC_CHAR_MEDIA_CP,
    /// Media Control Point Opcodes Supported
    GAF_MC_CHAR_MEDIA_CP_OPCODES_SUPP,
    /// Search Results Object ID
    GAF_MC_CHAR_SEARCH_RESULTS_OBJ_ID,
    /// Search Control Point
    GAF_MC_CHAR_SEARCH_CP,
    /// Current Track Segments Object ID characteristic
    GAF_MC_CHAR_CUR_TRACK_SEG_OBJ_ID,
    /// Media Player Icon Object ID characteristic
    GAF_MC_CHAR_PLAYER_ICON_OBJ_ID,
    /// Media Player Icon URL characteristic
    GAF_MC_CHAR_PLAYER_ICON_URL,
    /// Playing Order Supported characteristic
    GAF_MC_CHAR_PLAYING_ORDER_SUPP,
    /// Content Control ID
    GAF_MC_CHAR_CCID,
};

// *******************************************************************************************
// ------------------------------------------------------------------------------
// ---------------------- MCP Callback Parameter Defines ------------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

typedef struct gaf_mcc_bond_data_ind
{
    uint8_t con_idx;
    uint8_t media_id;
} gaf_mcc_bond_data_ind_t;

typedef struct gaf_mcc_discover_cmp
{
    uint8_t con_idx;
    uint16_t status;
} gaf_mcc_discover_cmp_t;

typedef struct gaf_mcc_included_svc
{
    uint8_t con_idx;
    uint16_t start_hdl;
    uint16_t end_hdl;
} gaf_mcc_included_svc_t;

typedef struct gaf_mcc_object_id
{
    uint8_t con_idx;
    uint8_t media_lid;
    uint8_t char_type;
    uint8_t object_id[6];
} gaf_mcc_object_id_t;

typedef struct gaf_mcc_track_changed
{
    uint8_t con_idx;
    uint8_t media_lid;
} gaf_mcc_track_changed_t;

typedef struct gaf_mcc_value
{
    uint8_t con_idx;
    uint8_t media_lid;
    uint8_t char_type;
    uint16_t length;
    uint8_t *data;
} gaf_mcc_value_t;

typedef struct gaf_mcc_value_fix_length
{
    uint8_t con_idx;
    uint8_t media_lid;
    uint8_t char_type;
    union
    {
        int8_t playback_speed;
        int8_t seeking_speed;
        uint8_t media_state;
        uint32_t mc_support_opcode;
        uint8_t playing_order;
        uint32_t playing_order_support;
        int32_t track_duration;
        int32_t track_position;
        uint8_t content_control_id;

        // internal usage
        uint32_t v;
    } p;
} gaf_mcc_value_fix_length_t;

typedef union gaf_mcc_callback_param {
    // Param of event GAF_EVT_MCC_BOND_DATA
    gaf_mcc_bond_data_ind_t mcc_bond_data_ind;

    // Param of event GAF_EVT_MCC_DISCOVER_CMP
    gaf_mcc_discover_cmp_t mcc_discover_cmp;

    // Param of event GAF_EVT_MCC_INCLUDED_SVC
    gaf_mcc_included_svc_t mcc_included_svc_ind;

    // Param of event GAF_EVT_MCC_OBJECT_ID
    gaf_mcc_object_id_t mcc_object_id_ind;

    // Param of event GAF_EVT_MCC_VALUE
    gaf_mcc_value_t mcc_value_ind;

    // Param of event GAF_EVT_MCC_VALUE_FIX_LENGTH
    gaf_mcc_value_fix_length_t mcc_value_fix_length_ind;

    // Param of event GAF_EVT_MCC_TRACK_CHANGED
    gaf_mcc_track_changed_t mcc_track_changed_ind;
} gaf_mcc_callback_param_t;

// *******************************************************************************************
// ------------------------------------------------------------------------------
// -------------------- MCP Callback Parameter Defines END ----------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

/*
 * @fn          gaf_mcc_cfg
 *
 * @brief       Used to initialize the configuration of media control service as client
 */
void gaf_mcc_cfg(void);

/*
 * @fn          gaf_mcc_discover
 *
 * @brief       Used to discover media control service in peer device.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   all_media_control_service : true - generic media control service and media control service
 *                                                 will be search during this procedure.
 *                                          false - only generic media control service will be search.
 */
void gaf_mcc_discover(uint8_t con_idx, bool all_media_control_service);

/*
 * @fn          gaf_mcc_set_cfg
 *
 * @brief       Used to set Client Characteristic Configuration in specific media service.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   media_id : which service to control, this value is drived from GAF_EVT_MCC_BOND_DATA event.
 * @param[in]   char_type : which Characteristic to configure. @ref gaf_mc_char.
 * @param[in]   enable : 0-disable, 1- enable.
 */
void gaf_mcc_set_cfg(uint8_t con_idx, uint8_t media_id, uint8_t char_type, uint8_t enable);

/*
 * @fn          gaf_mcc_get
 *
 * @brief       Read the value of specific Characteristi in specific media service.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   media_id : which service to control, this value is drived from GAF_EVT_MCC_BOND_DATA event.
 * @param[in]   char_type : which Characteristic to read. @ref gaf_mc_char.
 */
void gaf_mcc_get(uint8_t con_idx, uint8_t media_id, uint8_t char_type);

/*
 * @fn          gaf_mcc_set
 *
 * @brief       Used to set track position, playback speed and playint order.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   media_id : which service to control, this value is drived from GAF_EVT_MCC_BOND_DATA event.
 * @param[in]   char_type : which Characteristic to write. @ref gaf_mc_char.
 * @param[in]   need_rsp : whether need response from server when write this characteristic.
 * @param[in]   data : the value to be written, the format of this data should be parsed according to the characteristic type.
 */
void gaf_mcc_set(uint8_t con_idx, uint8_t media_id, uint8_t char_type, bool need_rsp, uint32_t data);

/*
 * @fn          gaf_mcc_control
 *
 * @brief       Used to control media playback.
 *
 * @param[in]   con_idx : connection index.
 * @param[in]   media_id : which service to control, this value is drived from GAF_EVT_MCC_BOND_DATA event.
 * @param[in]   opcode : operation code. @ref gaf_mc_opcode.
 * @param[in]   need_rsp : whether need response from server when write this characteristic.
 */
void gaf_mcc_control(uint8_t con_idx, uint8_t media_id, uint8_t opcode, bool need_rsp);

#endif  // _GAF_MCP_API_H__

