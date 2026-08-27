#ifndef _GAF_BAP_BC_DEFINES_H_
#define _GAF_BAP_BC_DEFINES_H_

#include <stdint.h>
#include <stdbool.h>

#include "gap_api.h"

/// List of GAF_CMD command codes for Basic Audio Profile - Broadcast Source
enum gaf_bap_bc_src_cmd_code
{
    /// Add a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_ADD_GROUP = 0,
    /// Configure or reconfigure a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_SET_GROUP,
    /// Configure or reconfigure a Broadcast Subgroup.
    GAF_CMD_BAP_BC_SRC_SET_SUBGROUP,
    /// Configure or reconfigure a Broadcast Stream and set the Broadcast Subgroup it belongs to.
    GAF_CMD_BAP_BC_SRC_SET_STREAM,
    /// Remove a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_REMOVE_GROUP,
    /// Enable Periodic Advertising for a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_ENABLE_PA,
    /// Enable a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_ENABLE,
    /// Start transmission of audio data on either all streams or on a subset of streams within a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_START_STREAMING,
    /// Stop transmission of audio data for either all streams or for a subset of streams within a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_STOP_STREAMING,
    /// Disable Periodic Advertising for a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_DISABLE_PA,
    /// Disable a Broadcast Group.
    GAF_CMD_BAP_BC_SRC_DISABLE,
    /// Get the tx sync information of the specified stream
    GAF_CMD_BAP_BC_SRC_GET_TX_SYNC,
};

/// List of GAF_CMD command codes for Basic Audio Profile - Broadcast Sink
enum gaf_bap_bc_sink_cmd_code
{
    /// Enable a Broadcast Group Sink - it creates a corresponding Broadcast group.
    GAF_CMD_BAP_BC_SINK_ENABLE          = 0,
    /// Disable a Broadcast Group Sink - it removes Broadcast group and included streams.
    GAF_CMD_BAP_BC_SINK_DISABLE,
    /// Start reception of audio data onto a Broadcast stream.
    GAF_CMD_BAP_BC_SINK_START_STREAMING,
    /// Stop reception of audio data onto a Broadcast stream.
    GAF_CMD_BAP_BC_SINK_STOP_STREAMING,
};

/// List of GAF_CMD command codes for Basic Audio Profile - Broadcast Scan
enum gaf_bap_bc_scan_cmd_code
{
    /// Set scan parameters to be used for all scan procedures
    GAF_CMD_BAP_BC_SCAN_PARAMS_SET     = 0,
    /// Terminate or cancel establishment of a periodic advertising sync activity
    GAF_CMD_BAP_BC_SCAN_PA_TERMINATE,
    /// Control reception or not of periodic advertising reports
    GAF_CMD_BAP_BC_SCAN_PA_REPORT_CTRL,
    /// Start seeking for Broadcast Audio Announcements sent by Broadcast Source devices.
    GAF_CMD_BAP_BC_SCAN_START,
    /// Stop all Scan procedures currently in progress.
    GAF_CMD_BAP_BC_SCAN_STOP,
    /// Establish a periodic sync using Scanning
    GAF_CMD_BAP_BC_SCAN_PA_SYNCHRONIZE,
    /// Establish a periodic sync using connection
    GAF_CMD_BAP_BC_SCAN_PA_SYNCHRONIZE_CON,
};

/// List of GAF_CFM request indication codes for Basic Audio Profile - Broadcast Sink
enum gaf_bap_bc_sink_cfm_code
{
    /// Request to enable a Broadcast Group Sink - it creates a corresponding Broadcast group.
    GAF_CFM_BAP_BC_SINK_CFM_ENABLE       = 0,
    /// Request to disable a Broadcast Group Sink - it removes Broadcast group and included streams.
    GAF_CFM_BAP_BC_SINK_CFM_DISABLE,
};

/// List of GAF_CFM request indication codes for Basic Audio Profile - Broadcast Scan
enum gaf_bap_bc_scan_cfm_code
{
    /// Scan delegator receives request to establish a periodic advertising sync
    GAF_CFM_BAP_BC_SCAN_CFM_PA_SYNCHRONIZE      = 0,
    /// Scan delegator receives request to terminate a periodic advertising sync
    GAF_CFM_BAP_BC_SCAN_CFM_PA_TERMINATE,
};

/// Bit Field of periodic advertising information that is supposed to be report by scan module
/// Filtering level to report information about basic audio announcement present in periodic advertising report
enum gaf_bap_bc_scan_report_filter_bf
{
    /// Report Periodic advertising data (in raw format)
    GAF_BAP_BC_SCAN_REPORT_PER_ADV_DATA_BIT     = 0x01,
    GAF_BAP_BC_SCAN_REPORT_PER_ADV_DATA_POS     = 0,
    /// Report BIG Info present in ACAD data of a periodic advertising report
    GAF_BAP_BC_SCAN_REPORT_BIG_INFO_BIT         = 0x02,
    GAF_BAP_BC_SCAN_REPORT_BIG_INFO_POS         = 1,
    /// Report Broadcast Group information of basic audio announcement present in periodic advertising report
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_1_BIT   = 0x04,
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_1_POS   = 2,
    /// Report Broadcast SubGroups information of basic audio announcement present in periodic advertising report
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_2_BIT   = 0x08,
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_2_POS   = 3,
    /// Report Broadcast Stream information of basic audio announcement present in periodic advertising report
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_3_BIT   = 0x10,
    GAF_BAP_BC_SCAN_REPORT_ANNOUNCE_LVL_3_POS   = 4,
};

/// Broadcast group sink state
enum gaf_bap_bc_sink_state
{
    /// Broadcast Sink establishment succeed
    GAF_BAP_BC_SINK_STATE_ESTABLISHED     = 0x00,
    /// Broadcast Sink establishment failed due to LL error
    GAF_BAP_BC_SINK_STATE_FAILED,
    /// Broadcast Sink establishment canceled
    GAF_BAP_BC_SINK_STATE_CANCELLED,
    /// Broadcast Sink connection lost
    GAF_BAP_BC_SINK_STATE_LOST,
    /// Broadcast Sink connection stop due to peer termination
    GAF_BAP_BC_SINK_STATE_PEER_TERMINATE,
    /// Broadcast Sink connection stop due to upper layer termination
    GAF_BAP_BC_SINK_STATE_UPPER_TERMINATE,
    /// Broadcast Sink connection stop due to an encryption error
    GAF_BAP_BC_SINK_STATE_MIC_FAILURE,
};

enum gaf_bap_bc_deleg_cmd_code
{
    // Start soliciting Advertising to provide information about their Broadcast Audio capabilities and wait for
    // connection from bc assistant. This command is expected to be used by a Broadcast Scan Delegator that relies
    // on a Broadcast Scan Assistant
    GAF_CMD_BAP_BC_DELEG_SOLICIT_START,
    // Stop soliciting Advertising
    GAF_CMD_BAP_BC_DELEG_SOLICIT_STOP,
};

/// List of GAF_CFM request indication codes for Basic Audio Profile - Broadcast Delegator
enum gaf_bap_bc_deleg_cfm_code
{
    /// Confirm source add request receivced from Broadcast Assistant
    GAF_CFM_BAP_BC_DELEG_SOURCE_ADD_CFM,
    /// Confirm source update request receivced from Broadcast Assistant
    GAF_CFM_BAP_BC_DELEG_SOURCE_UPDATE_CFM,
    /// Confirm source remove request receivced from Broadcast Assistant
    GAF_CFM_BAP_BC_DELEG_SOURCE_REMOVE_CFM,
};

typedef struct gaf_bap_bc_scan_cfg
{
    /// Number of Broadcast Source information that may be stored in the cache
    uint8_t cache_size;
    /// Number of Periodic Synchronizations that may be established in parallel
    uint8_t nb_sync;
} gaf_bap_bc_scan_cfg_t;

typedef struct gaf_bap_bc_deleg_cfg
{
    /// Number of Broadcast Sources that can be managed by the Broadcast Scan Delegator
    uint8_t nb_srcs;
} gaf_bap_bc_deleg_cfg_t;

// *******************************************************************************************
// -------------------------------------------------------------------------------------------
// ------------------------ BAP Broadcast Audio API Parameter Define -------------------------
// -------------------------------------------------------------------------------------------
// *******************************************************************************************

/// BIG Info Report
typedef struct gaf_big_info
{
    /// Value of the SDU interval in microseconds (Range 0x0000FF-0x0FFFFF)
    uint32_t  sdu_interval;
    /// Value of the ISO Interval (1.25 ms unit)
    uint16_t  iso_interval;
    /// Value of the maximum PDU size (Range 0x0000-0x00FB)
    uint16_t  max_pdu;
    /// VValue of the maximum SDU size (Range 0x0000-0x0FFF)
    uint16_t  max_sdu;
    /// Number of BIS present in the group (Range 0x01-0x1F)
    uint8_t   num_bis;
    /// Number of sub-events (Range 0x01-0x1F)
    uint8_t   nse;
    /// Burst number (Range 0x01-0x07)
    uint8_t   bn;
    /// Pre-transmit offset (Range 0x00-0x0F)
    uint8_t   pto;
    /// Initial retransmission count (Range 0x01-0x0F)
    uint8_t   irc;
    /// PHY used for transmission (0x01: 1M, 0x02: 2M, 0x03: Coded, All other values: RFU)
    uint8_t   phy;
    /// Framing mode (0x00: Unframed, 0x01: Framed, All other values: RFU)
    uint8_t   framing;
    /// True if broadcast isochronous group is encrypted, False otherwise
    bool      encrypted;
} gaf_big_info_t;

typedef struct gaf_big_config
{
    /// Transmission delay time in microseconds of all BISs in the BIG (in us range 0x0000EA-0x7FFFFF)
    uint32_t sync_delay_us;
    /// The maximum delay time, in microseconds, for transmission of SDUs of all BISes
    /// (in us range 0x0000EA-0x7FFFFF)
    uint32_t tlatency_us;
    /// PHY used, bit 0: 1Mbps, bit 1: 2Mbps, bit 2: LE-Coded
    uint8_t phy;
    /// The number of subevents in each BIS event in the BIG, range 0x01-0x1E
    uint8_t nse;
    /// The number of new payloads in each BIS event, range 0x01-0x07
    uint8_t bn;
    /// Offset used for pre-transmissions, range 0x00-0x0F
    uint8_t pto;
    /// The number of times a payload is transmitted in a BIS event, range 0x01-0x0F
    uint8_t irc;
    /// Maximum size of the payload in octets, range 0x00-0xFB
    uint8_t max_pdu;
} gaf_big_config_t;

/// Broadcast Group Parameters structure
typedef struct bap_bc_grp_param
{
    /// SDU interval in microseconds
    uint32_t sdu_intv_us;
    /// Maximum size of an SDU
    uint16_t max_sdu;
    /// Maximum time (in milliseconds) between the first transmission of an SDU to the end of the last transmission
    /// of the same SDU
    uint16_t max_tlatency;
    /// Sequential or Interleaved scheduling
    uint8_t packing;
    /// Unframed or framed mode
    uint8_t framing;
    /// Bitfield indicating PHYs that can be used by the controller for transmission of SDUs
    uint8_t phy_bf;
    /// Number of times every PDU should be transmitted
    uint8_t rtn;
} bap_bc_grp_param_t;

/// Advertising Parameters structure
typedef struct bap_bc_adv_param
{
    /// Minimum advertising interval in multiple of 0.625ms. Must be higher than 20ms.
    uint32_t adv_intv_min_slot;
    /// Maximum advertising interval in multiple of 0.625ms. Must be higher than 20ms.
    uint32_t adv_intv_max_slot;
    /// Channel Map. see(@enum gap_adv_chan)
    uint8_t chnl_map;
    /// PHY for primary advertising. Only LE 1M and LE Codec PHYs are allowed
    /// see(@enum gapm_phy_type)
    uint8_t phy_prim;
    /// PHY for secondary advertising. see(@enum gapm_phy_type)
    uint8_t phy_second;
    /// Advertising SID
    uint8_t adv_sid;
} bap_bc_adv_param_t;

/// Periodic Advertising Parameters structure
typedef struct bap_bc_per_adv_param
{
    /// Minimum periodic advertising interval in multiple of 1.25ms. Must be higher than 7.5ms
    uint32_t adv_intv_min_frame;
    /// Maximum periodic advertising interval in multiple of 1.25ms. Must be higher than 7.5ms
    uint32_t adv_intv_max_frame;
} bap_bc_per_adv_param_t;

typedef struct gaf_bap_bc_src_grpup_add_cmd {
    /// Number of Streams in the Broadcast Group. Cannot be 0
    uint8_t                nb_streams;
    /// Number of Subgroups in the Broadcast Group. Cannot be 0
    uint8_t                nb_subgroups;
    /// Broadcast Group parameters
    bap_bc_grp_param_t     grp_param;
    /// Advertising parameters
    bap_bc_adv_param_t     adv_param;
    /// Periodic Advertising parameters
    bap_bc_per_adv_param_t per_adv_param;
} gaf_bap_bc_src_grpup_add_cmd_t;

typedef struct gaf_bap_bc_src_group_set_cmd
{
    /// Group local index
    uint8_t        grp_lid;
    /// Audio output presentation delay in microseconds
    uint32_t       pres_delay_us;
} gaf_bap_bc_src_group_set_cmd_t;

typedef struct gaf_bap_bc_src_subgroup_set_cmd
{
    /// Group local index
    uint8_t        grp_lid;
    /// Subgroup local index
    uint8_t        sgrp_lid;
    /// Codec ID value
    gaf_codec_id_t codec_id;
    /// Length of Codec Configuration value
    uint8_t        cfg_len;
    /// Codec Configuration value
    /// Codec Configuration part to be casted as bap_lc3_cfg_t for LC3 codec
    uint8_t        *cfg;
    /// Length of Metadata value
    uint8_t        metadata_len;
    /// Metadata value
    uint8_t       *metadata;

} gaf_bap_bc_src_subgroup_set_cmd_t;

typedef struct gaf_bap_bc_src_stream_set_cmd
{
    /// Group local index
    uint8_t        grp_lid;
    /// Subgroup local index the Stream belongs to
    uint8_t        sgrp_lid;
    /// Stream local index
    uint8_t        stream_lid;
    /// Controller delay in microseconds
    uint32_t       ctl_delay_us;
    /// Length of Codec Configuration value for the Stream
    uint8_t        cfg_len;
    /// Codec Configuration value for the Stream (in LTV format)
    uint8_t        *cfg;
} gaf_bap_bc_src_stream_set_cmd_t;

typedef struct gaf_bap_bc_src_grpup_remove_cmd {
    /// Group local index
    uint8_t        grp_lid;
} gaf_bap_bc_src_grpup_remove_cmd_t;

typedef struct gaf_bap_bc_src_enable_pa_cmd
{
    /// Group local index
    uint8_t        grp_lid;
    /// Broadcast id
    uint8_t        bcast_id[3];
    /// Length of additional advertising data
    uint8_t        adv_data_len;
    /// Advertising data
    uint8_t        *data;
    /// Length of additional periodic advertising data
    uint8_t        per_adv_data_len;
    /// Periodic advertising data
    uint8_t        *per_data;
} gaf_bap_bc_src_enable_pa_cmd_t;

typedef struct gaf_bap_bc_src_enable_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Indicate if streams are encrypted (!= 0) or not
    uint8_t             encrypted;
    /// Broadcast code. Meaningful only if encrypted parameter indicates that streams are encrypted
    gaf_bcast_code_t    bcast_code;
} gaf_bap_bc_src_enable_cmd_t;

typedef struct gaf_bap_bc_src_streaming_start_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Stream local index bit field indicating for which stream streaming must be started
    /// 0xFFFFFFFF means that streaming must be started for all BISes
    uint32_t            stream_lid_bf;
} gaf_bap_bc_src_streaming_start_cmd_t;

typedef struct gaf_bap_bc_src_streaming_stop_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Stream local index bit field indicating for which stream streaming must be stopped
    /// 0xFFFFFFFF means that streaming must be stopped for all BISes
    uint32_t            stream_lid_bf;
} gaf_bap_bc_src_streaming_stop_cmd_t;

typedef struct gaf_bap_bc_src_disable_pa_cmd
{
    /// Group local index
    uint8_t             grp_lid;
} gaf_bap_bc_src_disable_pa_cmd_t;

typedef struct gaf_bap_bc_src_disable_cmd
{
    /// Group local index
    uint8_t             grp_lid;
} gaf_bap_bc_src_disable_cmd_t;

typedef struct gaf_bap_bc_src_get_tx_sync_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Stream local index
    uint8_t             stream_lid;
} gaf_bap_bc_src_get_tx_sync_cmd_t;

typedef struct gaf_bap_bc_src_cmd
{
    /// Confirm code (@see enum gaf_bap_bc_src_cmd_code)
    enum gaf_bap_bc_src_cmd_code cmd_code;
    union {
        gaf_bap_bc_src_grpup_add_cmd_t group_add;
        gaf_bap_bc_src_group_set_cmd_t group_set;
        gaf_bap_bc_src_subgroup_set_cmd_t subgroup_set;
        gaf_bap_bc_src_stream_set_cmd_t stream_set;
        gaf_bap_bc_src_grpup_remove_cmd_t group_remove;

        gaf_bap_bc_src_enable_pa_cmd_t pa_enable;
        gaf_bap_bc_src_enable_cmd_t enable;
        gaf_bap_bc_src_streaming_start_cmd_t streaming_start;
        gaf_bap_bc_src_streaming_stop_cmd_t streaming_stop;
        gaf_bap_bc_src_disable_pa_cmd_t pa_disable;
        gaf_bap_bc_src_disable_cmd_t disable;
        gaf_bap_bc_src_get_tx_sync_cmd_t get_tx_sync;
    } p;
} gaf_bap_bc_src_cmd_t;

typedef struct gaf_bap_bc_sink_enable_cmd
{
    /// Periodic Advertising local index
    uint8_t             pa_lid;
    /// Maximum number of subevents the controller should use to receive data payloads in each interval
    uint8_t             mse;
    /// Stream position bit field indicating streams to synchronize with.
    uint32_t            stream_pos_bf;
    /// Timeout duration (10ms unit) before considering synchronization lost (Range 100 ms to 163.84 s).
    uint16_t            timeout_ms;
    /// Indicate if streams are encrypted (!= 0) or not
    uint8_t             encrypted;
    /// Broadcast code. Meaningful only if encrypted parameter indicates that streams are encrypted
    gaf_bcast_code_t    bcast_code;
} gaf_bap_bc_sink_enable_cmd_t;

typedef struct gaf_bap_bc_sink_disable_cmd
{
    /// Group local index
    uint8_t             grp_lid;
} gaf_bap_bc_sink_disable_cmd_t;

typedef struct gaf_bap_bc_sink_start_streaming_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Position of the stream in the group (range 1 to 32)
    uint8_t             stream_pos;
    /// Controller delay in microseconds
    uint32_t            ctl_delay_us;
    /// Codec ID value
    gaf_codec_id_t      codec_id;
    /// Length of Codec Configuration value - in bytes
    uint8_t             cfg_len;
    /// Codec Configuration - to be casted as bap_lc3_cfg_t for LC3 codec.
    /// Array of bytes - 32-bit aligned to be casted as a SW structure
    uint32_t            *cfg;
} gaf_bap_bc_sink_start_streaming_cmd_t;

typedef struct gaf_bap_bc_sink_stop_streaming_cmd
{
    /// Group local index
    uint8_t             grp_lid;
    /// Position of the stream in the group (range 1 to 32)
    uint8_t             stream_pos;
} gaf_bap_bc_sink_stop_streaming_cmd_t;

typedef struct gaf_bap_bc_sink_cmd
{
    /// Confirm code (@see enum gaf_bap_bc_sink_cmd_code)
    enum gaf_bap_bc_sink_cmd_code cmd_code;
    union {
        gaf_bap_bc_sink_enable_cmd_t enable;
        gaf_bap_bc_sink_disable_cmd_t disable;
        gaf_bap_bc_sink_start_streaming_cmd_t streaming_start;
        gaf_bap_bc_sink_stop_streaming_cmd_t streaming_stop;
    } p;
} gaf_bap_bc_sink_cmd_t;

typedef struct gaf_bap_bc_sink_enable_cfm
{
    /// Group local index
    uint8_t             grp_lid;
    /// True to accept broadcast sink establishment, False otherwise
    bool                accept;
    /// Timeout duration (10ms unit) before considering synchronization lost (Range 100 ms to 163.84 s).
    uint16_t            timeout_s;
    /// Maximum number of subevents the controller should use to received data payloads in each interval
    uint8_t             mse;
} gaf_bap_bc_sink_enable_cfm_t;

typedef struct gaf_bap_bc_sink_disable_cfm
{
    /// Group local index
    uint8_t             grp_lid;
    /// True to accept broadcast sink termination, False otherwise
    bool                accept;
} gaf_bap_bc_sink_disable_cfm_t;

typedef struct gaf_bap_bc_sink_cfm
{
    /// Confirm code (@see enum gaf_bap_bc_sink_cfm_code)
    enum gaf_bap_bc_sink_cfm_code cfm_code;
    union {
        gaf_bap_bc_sink_enable_cfm_t enable_cfm;
        gaf_bap_bc_sink_disable_cfm_t disable_cfm;
    } p;
} gaf_bap_bc_sink_cfm_t;

typedef struct gaf_bap_bc_scan_param
{
    /// Scan interval for LE 1M PHY in multiple of 0.625ms - Must be higher than 2.5ms
    uint16_t intv_1m_slot;
    /// Scan interval for LE Codec PHY in multiple of 0.625ms - Must be higher than 2.5ms
    uint16_t intv_coded_slot;
    /// Scan window for LE 1M PHY in multiple of 0.625ms - Must be higher than 2.5ms
    uint16_t wd_1m_slot;
    /// Scan window for LE Codec PHY in multiple of 0.625ms - Must be higher than 2.5ms
    uint16_t wd_coded_slot;
} gaf_bap_bc_scan_param_t;

typedef struct gaf_bap_bc_scan_params_set_cmd
{
    /// Scan parameters
    gaf_bap_bc_scan_param_t scan_param;
} gaf_bap_bc_scan_params_set_cmd_t;

typedef struct gaf_bap_bc_scan_pa_terminate_cmd
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
} gaf_bap_bc_scan_pa_terminate_cmd_t;

typedef struct gaf_bap_bc_scan_pa_report_ctrl_cmd
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Bit field of filtered report types (@see enum gaf_bap_bc_scan_report_filter_bf)
    uint8_t              report_filter_bf;
} gaf_bap_bc_scan_pa_report_ctrl_cmd_t;


typedef struct gaf_bap_bc_scan_start_cmd
{
    /// Timeout duration in seconds
    uint16_t       timeout_s;
} gaf_bap_bc_scan_start_cmd_t;

typedef struct gaf_bap_bc_scan_pa_synchronize_cmd
{
    /// Device Address
    struct gap_ble_addr addr;
    /// Advertising SID
    uint8_t             adv_sid;
    /// Number of periodic advertising that can be skipped after a successful receive.
    /// Maximum authorized value is 499
    uint16_t             skip;
    /// Bit field of filtered report types (@see enum gaf_bap_bc_scan_report_filter_bf)
    uint8_t              report_filter_bf;
    /// Synchronization timeout for the periodic advertising (in unit of 10ms between 100ms and 163.84s)
    uint16_t             sync_to;
    /// Scan Timeout in seconds
    uint16_t             timeout_s;
} gaf_bap_bc_scan_pa_synchronize_cmd_t;

typedef struct gaf_bap_bc_scan_pa_synchronize_con_cmd
{
    /// Connection local identifier
    uint8_t              conidx;
    /// Number of periodic advertising that can be skipped after a successful receive.
    /// Maximum authorized value is 499
    uint16_t             skip;
    /// Bit field of filtered report types (@see enum gaf_bap_bc_scan_report_filter_bf)
    uint8_t              report_filter_bf;
    /// Synchronization timeout for the periodic advertising (in unit of 10ms between 100ms and 163.84s)
    uint16_t             sync_to;
} gaf_bap_bc_scan_pa_synchronize_con_cmd_t;

typedef struct gaf_bap_bc_scan_cmd
{
    /// Confirm code (@see enum gaf_bap_bc_scan_cmd_code)
    enum gaf_bap_bc_scan_cmd_code cmd_code;
    union {
        gaf_bap_bc_scan_params_set_cmd_t scan_param_set;
        gaf_bap_bc_scan_start_cmd_t scan_start;
        gaf_bap_bc_scan_pa_synchronize_cmd_t pa_sync;
        gaf_bap_bc_scan_pa_synchronize_con_cmd_t pa_sync_by_con;
        gaf_bap_bc_scan_pa_terminate_cmd_t pa_terminate;
        gaf_bap_bc_scan_pa_report_ctrl_cmd_t pa_report_ctrl;
    } p;
} gaf_bap_bc_scan_cmd_t;

typedef struct gaf_bap_bc_scan_pa_synchronize_cfm
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// True to accept request, False to reject it
    bool                 accept;
    /// Bit field of filtered report types (@see enum gaf_bap_bc_scan_report_filter_bf)
    uint8_t              report_filter_bf;
    /// Number of periodic advertising that can be skipped after a successful receive.
    /// Maximum authorized value is 499
    uint16_t             skip;
    /// Synchronization timeout for the periodic advertising (in unit of 10ms between 100ms and 163.84s)
    uint16_t             sync_to;
    /// Sync establishment timeout in seconds
    uint16_t             timeout_s;
} gaf_bap_bc_scan_pa_synchronize_cfm_t;

typedef struct gaf_bap_bc_scan_pa_terminate_cfm
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// True to accept request, False to reject it
    bool                 accept;
} gaf_bap_bc_scan_pa_terminate_cfm_t;

typedef struct gaf_bap_bc_scan_cfm
{
    /// Confirm code (@see enum gaf_bap_bc_scan_cfm_code)
    enum gaf_bap_bc_scan_cfm_code cfm_code;
    union {
        gaf_bap_bc_scan_pa_synchronize_cfm_t pa_sync_cfm;
        gaf_bap_bc_scan_pa_terminate_cfm_t pa_terminate_cfm;
    } p;
} gaf_bap_bc_scan_cfm_t;

typedef struct gaf_bap_bc_deleg_solicit_start_cmd
{
    /// 0 means that advertising will last until stopped by the upper layer
    uint16_t           timeout_s;
    /// Audio contexts bit field, @ref Context Type Definitions
    uint32_t           context_bf;
    /// Advertising parameters
    bap_bc_adv_param_t adv_param;
    /// Advertising data length
    uint8_t            adv_len;
    /// Advertising data
    const uint8_t     *adv_data;
} gaf_bap_bc_deleg_solicit_start_cmd_t;

typedef struct gaf_bap_bc_deleg_cmd
{
    /// Confirm code (@see enum gaf_bap_bc_deleg_cmd_code)
    enum gaf_bap_bc_deleg_cmd_code cmd_code;
    union {
        gaf_bap_bc_deleg_solicit_start_cmd_t solicit_start;
    } p;
} gaf_bap_bc_deleg_cmd_t;

typedef struct gaf_bap_bc_iso_data
{
    /// Group local index
    uint8_t  grp_lid;
    /// Stream local index
    uint8_t  stream_lid;
    /// Data
    gaf_iso_data_t p;
} gaf_bap_bc_iso_data_t;

typedef struct gaf_bap_bc_deleg_cfm_param {
    /// Connection index
    uint8_t con_idx;
    /// Source index
    uint8_t src_idx;
    /// true: accept request; false: reject request
    bool accept;
    /// Indicate which BISes to synchronize with
    uint32_t bis_sync_bf;
} gaf_bap_bc_deleg_cfm_param_t;

typedef struct gaf_bap_bc_deleg_cfm
{
    /// Confirm code (@see enum gaf_bap_bc_deleg_cfm_code)
    enum gaf_bap_bc_deleg_cfm_code cfm_code;
    union {
        gaf_bap_bc_deleg_cfm_param_t add_cfm;
        gaf_bap_bc_deleg_cfm_param_t update_cfm;
        gaf_bap_bc_deleg_cfm_param_t remove_cfm;
    } p;
} gaf_bap_bc_deleg_cfm_t;

// *******************************************************************************************
// -------------------------------------------------------------------------------------------
// --------------------- BAP Broadcast Audio API Parameter Defines END -----------------------
// -------------------------------------------------------------------------------------------
// *******************************************************************************************

// *******************************************************************************************
// -------------------------------------------------------------------------------------------
// ---------------------- BAP BC Callback Parameter Defines Start-----------------------------
// -------------------------------------------------------------------------------------------
// *******************************************************************************************
typedef struct gaf_bap_bc_sink_status_ind
{
    /// Group local index
    uint8_t             grp_lid;
    /// Broadcast Sink state (@see enum gaf_bap_bc_sink_state)
    uint8_t             state;
    /// Stream position bit field in broadcast group to receive
    uint32_t            stream_pos_bf;
    /// When sync established, provides information about broadcast group else meaningless
    gaf_big_config_t    bg_cfg;
} gaf_bap_bc_sink_status_ind_t;

typedef struct gaf_bap_bc_sink_enable_req_ind
{
    /// Group local index
    uint8_t             grp_lid;
    /// Source local index
    uint8_t             src_lid;
    /// Connection Local Identifier of requester
    uint8_t             conidx;
    /// Stream position bit field indicating streams to synchronize with.
    uint32_t            stream_pos_bf;
} gaf_bap_bc_sink_enable_req_ind_t;

typedef struct gaf_bap_bc_sink_disable_req_ind
{
    /// Group local index
    uint8_t             grp_lid;
    /// Source local index
    uint8_t             src_lid;
    /// Connection Local Identifier of requester
    uint8_t             conidx;
} gaf_bap_bc_sink_disable_req_ind_t;

typedef struct gaf_bap_bc_scan_report_ind
{
    /// Device Address
    struct gap_ble_addr addr;
    /// Advertising SID
    uint8_t             adv_sid;
    /// Length of complete advertising data
    uint8_t             length;
    /// Complete advertising data containing the complete Broadcast Audio Announcement
    uint8_t             *data;
} gaf_bap_bc_scan_report_ind_t;

typedef struct gaf_bap_bc_scan_pa_established_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Periodic advertising address information
    struct gap_ble_addr  adv_addr;
    /// Advertising SID
    uint8_t              adv_sid;
    /// Only valid for a Periodic Advertising Sync Transfer, else ignore
    uint16_t             serv_data;
} gaf_bap_bc_scan_pa_established_ind_t;

typedef struct gaf_bap_bc_scan_pa_terminated_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Stop reason (@see enum gaf_err)
    uint16_t             reason;
} gaf_bap_bc_scan_pa_terminated_ind_t;

typedef struct gaf_bap_bc_scan_pa_report_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Length of advertising data
    uint8_t              length;
    /// Complete periodic advertising report
    uint8_t              *data;
} gaf_bap_bc_scan_pa_report_ind_t;

typedef struct gaf_bap_bc_scan_big_info_report_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// BIG Info Report
    gaf_big_info_t       info;
} gaf_bap_bc_scan_big_info_report_ind_t;

typedef struct gaf_bap_bc_scan_group_report_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Number of subgroups in the Broadcast Group
    uint8_t              nb_subgroups;
    /// Total number of streams in the Broadcast Group
    uint8_t              nb_streams;
    /// Audio output presentation delay in microseconds
    uint32_t             pres_delay_us;
} gaf_bap_bc_scan_group_report_ind_t;

typedef struct gaf_bap_bc_scan_subgroup_report_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Subgroup identifier
    uint8_t              sgrp_id;
    /// Codec ID value
    /// (Octet  = 0xFE if equals to group codec, surcharged otherwise)
    gaf_codec_id_t       codec_id;
    /// Stream position index bit field indicating for which streams are part of the subgroup
    uint32_t             stream_pos_bf;
    /// Length of Codec Configuration value
    uint8_t              cfg_len;
    /// Codec configuration data in LTV format
    uint8_t              *cfg;
    /// Length of Metadata value
    uint8_t              metadata_len;
    /// Metadata value
    uint8_t              *metadata;
} gaf_bap_bc_scan_subgroup_report_ind_t;

typedef struct gaf_bap_bc_scan_stream_report_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Stream position in group
    uint8_t              stream_pos;
    /// Codec configuration length
    uint8_t              cfg_len;
    /// Codec configuration data in LTV format
    uint8_t              *cfg;
} gaf_bap_bc_scan_stream_report_ind_t;

typedef struct gaf_bap_bc_scan_pa_synchronize_req_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Source local index
    uint8_t              src_lid;
    /// Connection Local Identifier of requester
    uint8_t              conidx;
    /// Targeted periodic advertiser
    struct gap_ble_addr  addr;
    /// Advertising SID
    uint8_t              adv_sid;
} gaf_bap_bc_scan_pa_synchronize_req_ind_t;

typedef struct gaf_bap_bc_scan_pa_terminate_req_ind
{
    /// Periodic Advertising local index
    uint8_t              pa_lid;
    /// Source local index
    uint8_t              src_lid;
    /// Connection Local Identifier of requester
    uint8_t              conidx;
} gaf_bap_bc_scan_pa_terminate_req_ind_t;

typedef struct gaf_bap_bc_bis_tx_sync
{
    /// Group local index
    uint8_t grp_lid;
    /// Stream local index
    uint8_t stream_lid;
    /// The packet sequence number of an SDU (Range 0x0000-0xFFFF)
    uint16_t pkt_seq_nb;
    /// The time stamp, in microseconds, of the reference anchor point of a transmitted SDU (Range 0x00000000-0xFFFFFFFF)
    uint32_t time_stamp;
    /// The time offset, in microseconds, that is associated with a transmitted SDU (Range 0x000000-0xFFFFFF)
    uint32_t time_offset;
} gaf_bc_bis_tx_sync_t;

typedef struct gaf_bap_bc_sink_cmd_cmp
{
    /// Command code (@see enum gaf_bap_bc_sink_cmd_code)
    enum gaf_bap_bc_sink_cmd_code cmd_code;
    uint16_t status;

    union {
        struct {
            /// Group local index
            uint8_t grp_lid;
            /// Stream position. 
            /// Meaningful only for GAF_CMD_BAP_BC_SINK_START_STREAMING and GAF_CMD_BAP_BC_SINK_STOP_STREAMING commands
            uint8_t stream_pos;
        } global;
    } p;
} gaf_bap_bc_sink_cmd_cmp_t;

typedef struct gaf_bap_bc_scan_cmd_cmp
{
    /// Command code (@see enum gaf_bap_bc_scan_cmd_code)
    enum gaf_bap_bc_scan_cmd_code cmd_code;
    uint16_t status;

    union {
        struct {
            /// Periodic Advertising local index
            /// Meaningful only for GAF_CMD_BAP_BC_SCAN_PA_SYNCHRONIZE and GAF_CMD_BAP_BC_SCAN_PA_SYNCHRONIZE_CON commands
            uint8_t pa_lid;
        } global;
    } p;
} gaf_bap_bc_scan_cmd_cmp_t;

typedef struct gaf_bap_bc_src_cmd_cmp
{
    /// Command code (@see enum gaf_bap_bc_src_cmd_code)
    enum gaf_bap_bc_src_cmd_code cmd_code;
    uint16_t status;

    union {
        /// Valid only for GAF_CMD_BAP_BC_SRC_SET_SUBGROUP
        struct {
            /// Group local index
            uint8_t grp_lid;
            /// Subgroup local index
            uint8_t sgrp_lid;
        } subgroup_set;

        /// Valid only for GAF_CMD_BAP_BC_SRC_SET_STREAM
        struct {
            /// Group local index
            uint8_t grp_lid;
            /// Subgroup local index
            uint8_t sgrp_lid;
            /// Stream local index
            uint8_t stream_lid;
        } stream_set;

        /// others
        struct {
            /// Group local index
            uint8_t  grp_lid;
            /// Stream local index bit field. 
            /// Meaningful only for GAF_CMD_BAP_BC_SRC_START_STREAMING and GAF_CMD_BAP_BC_SRC_STOP_STREAMING commands
            uint32_t stream_lid_bf;
        } other;

        gaf_bc_bis_tx_sync_t get_tx_sync;
    } p;
} gaf_bap_bc_src_cmd_cmp_t;

typedef struct gaf_bap_bc_deleg_cmd_cmp
{
    /// Command code (@see enum gaf_bap_bc_deleg_cmd_code)
    enum gaf_bap_bc_deleg_cmd_code cmd_code;
    uint16_t status;

    union {
        uint32_t dummy;
    } p;
} gaf_bap_bc_deleg_cmd_cmp_t;

typedef struct gaf_bap_bc_deleg_solicit_stopped_ind
{
    /// Stop reason (@see enum gaf_err)
    uint16_t reason;
} gaf_bap_bc_deleg_solicit_stopped_ind_t;

typedef struct gaf_bap_bc_deleg_bond_data_ind
{
    /// connection local index
    uint8_t con_idx;
    /// enabled notification bit
    uint16_t ccc_bits;
} gaf_bap_bc_deleg_bond_data_ind_t;

typedef struct gaf_bap_bc_deleg_remote_scan_ind
{
    /// connection local index
    uint8_t con_idx;
    /// scan state: 0 means that remote device has stopped scanning, 1 means that remote device has started scanning
    uint8_t state;
} gaf_bap_bc_deleg_remote_scan_ind_t;

typedef struct gaf_bap_bc_deleg_source_add_req
{
    /// connection local index
    uint8_t con_idx;
    /// source index
    uint8_t src_idx;
    /// broadcast source periodic advertising id
    uint8_t adv_sid;
    /// boradcast source address
    struct gap_ble_addr addr;
    /// subgroup informations: subgroup number and metadata
    const uint8_t *subgrps_info;
} gaf_bap_bc_deleg_source_add_req_t;

typedef struct gaf_bap_bc_deleg_source_update_req
{
    /// connection local index
    uint8_t con_idx;
    /// source index
    uint8_t src_idx;
    /// subgroup informations: subgroup number and metadata
    const uint8_t *subgrps_info;
} gaf_bap_bc_deleg_source_update_req_t;

typedef struct gaf_bap_bc_deleg_source_remove_req
{
    /// connection local index
    uint8_t con_idx;
    /// source index
    uint8_t src_idx;
} gaf_bap_bc_deleg_source_remove_req_t;

// *******************************************************************************************
// ------------------------------------------------------------------------------------
// ---------------------- BAP BC Callback Parameter Defines End------------------------
// ------------------------------------------------------------------------------------
// *******************************************************************************************

#endif // _GAF_BAP_BC_DEFINES_H_
