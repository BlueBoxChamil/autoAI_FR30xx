#ifndef _GAF_API_H
#define _GAF_API_H

#include <stdint.h>

#include "gap_api.h"
#include "gaf_common.h"
#include "gaf_sig_defines.h"

#include "gaf_bap_bc_defines.h"

#include "gaf_mcp_api.h"
#include "gaf_otp_api.h"
#include "gaf_vc_api.h"

/// Event ID for callback
enum gaf_cb_event_id
{
    GAF_EVT_INIT_EVENT_START,
    /// Used for GAF Init
    GAF_EVT_BAP_CONFIGURED,                     //!< GAF stack inited
    GAF_EVT_INIT_EVENT_MAX,

    GAF_EVT_BAP_BC_EVENT_START = GAF_EVT_INIT_EVENT_MAX + 1,
    /// Used for BC

    GAF_EVT_BAP_BC_SRC_CMD_CMP,                 //!< Complete event for the enumeration table(@see enum gaf_bap_bc_src_cmd_code)
    GAF_EVT_BAP_BC_SRC_SEND_ISO_CMP,

    GAF_EVT_BAP_BC_SINK_STATUS,                 //!< Indicates the status of synchronization with a Broadcast Group
    GAF_EVT_BAP_BC_SINK_ENABLE_REQ,             //!<
    GAF_EVT_BAP_BC_SINK_DISABLE_REQ,            //!< 
    GAF_EVT_BAP_BC_SINK_ISO_DATA,               //!< Audio data received
    GAF_EVT_BAP_BC_SINK_CMD_CMP,                //!< Complete event for the enumeration table(@see enum gaf_bap_bc_sink_cmd_code)

    GAF_EVT_BAP_BC_SCAN_TIMEOUT,                //!< Indicates that the scanning operation has timed out and ended(for GAF_CMD_BAP_BC_SCAN_START)
    GAF_EVT_BAP_BC_SCAN_REPORT,                 //!< Scan result report
    GAF_EVT_BAP_BC_SCAN_PA_ESTABLISHED,         //!< Indicates that a periodic advertising sync has been established
    GAF_EVT_BAP_BC_SCAN_PA_TERMINATED,          //!< Indicates that a periodic advertising sync has been terminated, lost or establishment has been aborted
    GAF_EVT_BAP_BC_SCAN_PA_REPORT,              //!< Indicates that a periodic advertising report has been received
    GAF_EVT_BAP_BC_SCAN_BIG_INFO_REPORT,        //!< Indicates that a BIG Info advertising report has been received
    GAF_EVT_BAP_BC_SCAN_GROUP_REPORT,           //!< Indicates that a Broadcast group info in basic audio announcement advertising data
    GAF_EVT_BAP_BC_SCAN_SUBGROUP_REPORT,        //!< Indicates that a Broadcast sub-group info in basic audio announcement advertising data
    GAF_EVT_BAP_BC_SCAN_STREAM_REPORT,          //!< Indicates that a Broadcast stream info in basic audio announcement advertising data
    GAF_EVT_BAP_BC_SCAN_PA_SYNCHRONIZE_REQ,     //!< 
    GAF_EVT_BAP_BC_SCAN_PA_TERMINATE_REQ,       //!< 
    GAF_EVT_BAP_BC_SCAN_CMD_CMP,                //!< Complete event for the enumeration table(@see enum gaf_bap_bc_scan_cmd_code)

    GAF_EVT_BAP_BC_DELEG_SOLICIT_STOPPED,       //!< Inform upper layer that solicitation advertising has been stopped.
    GAF_EVT_BAP_BC_DELEG_BOND_DATA,             //!< Inform upper layer about bonded data related to Broadcast Audio Scan Service.
    GAF_EVT_BAP_BC_DELEG_REMOTE_SCAN,           //!< Inform upper layer about broadcast assistant scanning state update
    GAF_EVT_BAP_BC_DELEG_SOURCE_ADD_REQ,        //!< Inform upper layer that a Broadcast Scan Assistant device asking to add new Broadcast Source.
    GAF_EVT_BAP_BC_DELEG_SOURCE_UPDATE_REQ,     //!< Inform upper layer that a Broadcast Scan Assistant device asking to update metadata of a Broadcast Source.
    GAF_EVT_BAP_BC_DELEG_SOURCE_REMOVE_REQ,     //!< Inform upper layer that a Broadcast Scan Assistant device asking to remove a Broadcast Source.
    GAF_EVT_BAP_BC_DELEG_CMD_CMP,               //!< Complete event for the enumeration table(@see enum gaf_bap_bc_deleg_cmd_code)

    GAF_EVT_BAP_BC_EVENT_MAX,

    GAF_EVT_BAP_UC_EVENT_START = GAF_EVT_BAP_BC_EVENT_MAX + 1,
    /// Used for PACS Client
    GAF_EVT_BAP_UC_CAPA_CLI_BOND_DATA ,         //!< Result of PACS(Published Audio Capabilities Service) service discovery
    GAF_EVT_BAP_UC_CAPA_CLI_RECORD,             //!< PAC(Published Audio Capabilities) characteristic value of PACS Server
    GAF_EVT_BAP_UC_CAPA_CLI_LOCATION,           //!< Sink/Soure Audio Location characteristic value of PACS Server
    GAF_EVT_BAP_UC_CAPA_CLI_CONTEXT,            //!< Available/Supported Audio Contexts characteristic value of PACS Server
    GAF_EVT_BAP_UC_CAPA_CLI_SVC_CHANGED,        //!< Received notification of PACS service changed
    GAF_EVT_BAP_UC_CAPA_CLI_CMD_CMP,            //!< Complete event for the enumeration table(@see enum gaf_bap_uc_capa_cli_cmd_code)

    /// Used for PACS Server
    GAF_EVT_BAP_UC_CAPA_SRV_BOND_DATA,          //!< Indicate if sending of notifications(CCC) is enabled
    GAF_EVT_BAP_UC_CAPA_SRV_LOCATION,           //!< Sink/Soure Audio Location characteristic has been written
    GAF_EVT_BAP_UC_CAPA_SRV_CMD_CMP,            //!< Complete event for the enumeration table(@see enum gaf_bap_uc_capa_srv_cmd_code)
    
    /// Used for ASCS Client
    GAF_EVT_BAP_UC_ASCS_CLI_BOND_DATA,          //!< Result of ASCS(Audio Stream Control Service) service discovery
    GAF_EVT_BAP_UC_ASCS_CLI_CIS_STATE,          //!< Indicate the state of a CIS(Connected Isochronous Stream)
    GAF_EVT_BAP_UC_ASCS_CLI_STATE_EMPTY,        //!< Indicate that the state of an ASE(Audio Stream Endpoint) is in Empty
    GAF_EVT_BAP_UC_ASCS_CLI_STATE_CODEC,        //!< Indicate that the state of an ASE is in Codec Configured
    GAF_EVT_BAP_UC_ASCS_CLI_STATE_QOS,          //!< Indicate that the state of an ASE is in Qos(Quality of Service) Configured
    GAF_EVT_BAP_UC_ASCS_CLI_STATE_METADATA,     //!< Indicate that the metadata of an ASE has been updated
    GAF_EVT_BAP_UC_ASCS_CLI_ERROR,              //!< Indicate Aa error occurred during an ASE operation
    GAF_EVT_BAP_UC_ASCS_CLI_SVC_CHANGED,        //!< Received notification of ASCS service changed
    GAF_EVT_BAP_UC_ASCS_CLI_ISO_DATA,           //!< Audio data received
    GAF_EVT_BAP_UC_ASCS_CLI_CMD_CMP,            //!< Complete event for the enumeration table(@see enum gaf_bap_uc_ascs_cli_cmd_code)
    GAF_EVT_BAP_UC_ASCS_CLI_SEND_ISO_CMP,       //!< 

    /// Used for ASCS Server
    GAF_EVT_BAP_UC_ASCS_SRV_BOND_DATA,          //!< Indicate if sending of notifications(CCC) is enabled
    GAF_EVT_BAP_UC_ASCS_SRV_ASE_STATE,          //!< Indicate the state of an ASE
    GAF_EVT_BAP_UC_ASCS_SRV_CIS_STATE,          //!< Indicate the state of a CIS
    GAF_EVT_BAP_UC_ASCS_SRV_ISO_DATA,           //!< Audio data received
    GAF_EVT_BAP_UC_ASCS_SRV_CFG_CODEC_REQ,      //!< Indicate that a codec configuration request has been received
    GAF_EVT_BAP_UC_ASCS_SRV_ASE_ENABLE_REQ,     //!< Indicate that a request to enable an ASE has been received
    GAF_EVT_BAP_UC_ASCS_SRV_UPDATE_METADATA_REQ,//!< Indicate that a request to update metadata for an ASE has been received
    GAF_EVT_BAP_UC_ASCS_SRV_ASE_RELEASE_REQ,    //!< Indicate that a request to release an ASE has been received
    GAF_EVT_BAP_UC_ASCS_SRV_CMD_CMP,            //!< Complete event for the enumeration table(@see enum gaf_bap_uc_ascs_srv_cmd_code)
    GAF_EVT_BAP_UC_ASCS_SRV_SEND_ISO_CMP,
    GAF_EVT_BAP_UC_EVENT_MAX,

    /// Used for MCS Client
    GAF_EVT_MCC_CONFIGURED,
    GAF_EVT_MCC_BOND_DATA,
    GAF_EVT_MCC_DISCOVER_CMP,
    GAF_EVT_MCC_INCLUDED_SVC,
    GAF_EVT_MCC_OBJECT_ID,
    GAF_EVT_MCC_VALUE,
    GAF_EVT_MCC_VALUE_FIX_LENGTH,
    GAF_EVT_MCC_TRACK_CHANGED,

    /// Used for OTC Client
    GAF_EVT_OTC_CONFIGURED,
    GAF_EVT_OTC_BOND_DATA,
    GAF_EVT_OTC_DISCOVER_CMP,
    GAF_EVT_OTC_OBJ_LEN,
    GAF_EVT_OTC_COC_CONNECTED,
    GAF_EVT_OTC_COC_DATA,
    GAF_EVT_OTC_LIST_GOTO_CMP,

    /// Used for CAPS
    GAF_EVT_CAPS_CONFIGURED,
    GAF_EVT_CAPS_VCS_CONFIGURED,
    GAF_EVT_CAPS_CSISMS_CONFIGURED,
    GAF_EVT_CAPS_CSISM_ADD_CMP,

    /// Used for VCS
    GAF_EVT_VCS_VOLUME,                 //!< Volume State characteristic has been updated

    GAF_EVT_UNHANDLED_MSG,
};

/// List of GAF_CMD command codes for BAP PACS Client
enum gaf_bap_uc_capa_cli_cmd_code
{
    /// Used to resotre the PACS service configuration of the UC server during reconnection without rediscovering the service
    GAF_CMD_BAP_UC_CAPA_CLI_RESTORE_BOND_DATA = 0,
    /// Discovery of PACS service on UC server
    GAF_CMD_BAP_UC_CAPA_CLI_DISCOVER,
    /// Get the characteristic value of specified characteristic
    GAF_CMD_BAP_UC_CAPA_CLI_GET_CHAR,
    /// Change the characteristic value of Audio Locations for the peer service
    GAF_CMD_BAP_UC_CAPA_CLI_SET_LOCATION,
};

/// List of GAF_CMD command codes for BAP PACS Server
enum gaf_bap_uc_capa_srv_cmd_code
{
    /// Change the characteristic value of specified PAC 
    GAF_CMD_BAP_UC_CAPA_SRV_SET_RECORD = 0,
    /// Remove the characteristic value of specified PAC 
    GAF_CMD_BAP_UC_CAPA_SRV_REMOVE_RECORD,
    /// Reset Local PACS service vaule
    /// Used to resotre the PACS configuration during reconnection without rediscovering the service
    GAF_CMD_BAP_UC_CAPA_SRV_RESTORE_BOND_DATA,
    /// Change the characteristic value of Audio Locations
    GAF_CMD_BAP_UC_CAPA_SRV_SET_LOCATION,
    /// Change the characteristic value of Available Audio Contexts
    GAF_CMD_BAP_UC_CAPA_SRV_SET_CONTEXT,
};

/// List of GAF_CMD command codes for BAP ASCS Client
enum gaf_bap_uc_ascs_cli_cmd_code
{
    /// Used to resotre the ASCS configuration of the UC server during reconnection without rediscovering the service
    GAF_CMD_BAP_UC_ASCS_CLI_RESTORE_BOND_DATA = 0,
    /// Used to resotre the configuration of the codec without reconfiguring the codec
    GAF_CMD_BAP_UC_ASCS_CLI_RESTORE_BOND_DATA_CODEC,
    /// Used to initialize CIG parameters
    GAF_CMD_BAP_UC_ASCS_CLI_CREATE_GROUP,
    /// Used to remove a specified CIG
    GAF_CMD_BAP_UC_ASCS_CLI_REMOVE_GROUP,
    /// Discovery of ASCS service on UC server
    GAF_CMD_BAP_UC_ASCS_CLI_DISCOVER,
    /// Used to request a codec configuration with the server
    GAF_CMD_BAP_UC_ASCS_CLI_CONFIGURE_CODEC,
    /// Used to request a CIS configuration preference with the server and to assign identifiers to the CIS. 
    GAF_CMD_BAP_UC_ASCS_CLI_CONFIGURE_QOS,
    /// Used to request the server to enable an ASE and to provide any Metadata applicable for that ASE. 
    GAF_CMD_BAP_UC_ASCS_CLI_ASE_ENABLE,
    /// Used to provide the server with Metadata to be applied to an ASE
    GAF_CMD_BAP_UC_ASCS_CLI_UPDATE_METADATA,
    /// Used to request the server to disable an ASE
    GAF_CMD_BAP_UC_ASCS_CLI_ASE_DISABLE,
    /// Used to request the server to release an ASE and all resources associated with that ASE.  
    GAF_CMD_BAP_UC_ASCS_CLI_ASE_RELEASE,
    /// Get the quality of the specified ASE
    GAF_CMD_BAP_UC_ASCS_CLI_GET_QUALITY,
    /// Get the tx sync information of the specified ASE
    GAF_CMD_BAP_UC_ASCS_CLI_GET_TX_SYNC,
};

/// List of GAF_CMD command codes for BAP ASCS Server
enum gaf_bap_uc_ascs_srv_cmd_code
{
    /// Used to resotre the ASCS configuration during reconnection without rediscovering the service
    GAF_CMD_BAP_UC_ASCS_SRV_RESTORE_BOND_DATA = 0,
    /// Used to resotre the configuration of the codec without reconfiguring the codec
    GAF_CMD_BAP_UC_ASCS_SRV_RESTORE_BOND_DATA_CODEC,
    /// Used to request a codec configuration and send a notification to the client
    GAF_CMD_BAP_UC_ASCS_SRV_CONFIGURE_CODEC,
    /// Used to provide the client with Metadata to be applied to an ASE
    GAF_CMD_BAP_UC_ASCS_SRV_UPDATE_METADATA,
    /// Used for server to disable an ASE
    GAF_CMD_BAP_UC_ASCS_SRV_ASE_DISABLE,
    /// Used for server to release an ASE and all resources associated with that ASE
    GAF_CMD_BAP_UC_ASCS_SRV_ASE_RELEASE,
    /// Get the quality of the specified ASE
    GAF_CMD_BAP_UC_ASCS_SRV_GET_QUALITY,
    /// Get the tx sync information of the specified ASE
    GAF_CMD_BAP_UC_ASCS_SRV_GET_TX_SYNC,
};

/// List of GAF_CFM command codes for BAP ASCS Server
enum gaf_bap_uc_ascs_srv_cfm_code
{
    /// Used to confirm the request for a codec configuration sent by the client
    GAF_CFM_BAP_UC_ASCS_SRV_CFM_CONFIGURE_CODEC = 0,
    /// Used to confirm the request to enable an ASE sent by the client
    GAF_CFM_BAP_UC_ASCS_SRV_CFM_ASE_ENABLE,
    /// Used to confirm the metadata request sent by the client
    GAF_CFM_BAP_UC_ASCS_SRV_CFM_UPDATE_METADATA,
    /// Used to confirm the request to release an ASE sent by the client
    GAF_CFM_BAP_UC_ASCS_SRV_CFM_ASE_RELEASE,
};

/// Supported Roles bit field meaning
enum gaf_bap_role_bf
{
    /// Capabilities Server supported
    GAF_BAP_ROLE_SUPP_UC_CAPA_SRV_BIT = 0x0001,
    GAF_BAP_ROLE_SUPP_UC_CAPA_SRV_POS = 0,
    /// Capabilities Client supported
    GAF_BAP_ROLE_SUPP_UC_CAPA_CLI_BIT = 0x0002,
    GAF_BAP_ROLE_SUPP_UC_CAPA_CLI_POS = 1,
    /// Unicast Server supported
    GAF_BAP_ROLE_SUPP_UC_ASCS_SRV_BIT = 0x0004,
    GAF_BAP_ROLE_SUPP_UC_ASCS_SRV_POS = 2,
    /// Unicast Client supported
    GAF_BAP_ROLE_SUPP_UC_ASCS_CLI_BIT = 0x0008,
    GAF_BAP_ROLE_SUPP_UC_ASCS_CLI_POS = 3,
    /// Broadcast Source supported
    GAF_BAP_ROLE_SUPP_BC_SRC_BIT = 0x0010,
    GAF_BAP_ROLE_SUPP_BC_SRC_POS = 4,
    /// Broadcast Sink supported
    GAF_BAP_ROLE_SUPP_BC_SINK_BIT = 0x0020,
    GAF_BAP_ROLE_SUPP_BC_SINK_POS = 5,
    /// Broadcast Scan supported
    GAF_BAP_ROLE_SUPP_BC_SCAN_BIT = 0x0040,
    GAF_BAP_ROLE_SUPP_BC_SCAN_POS = 6,
    /// Broadcast Scan Assistant supported
    GAF_BAP_ROLE_SUPP_BC_ASSIST_BIT = 0x0080,
    GAF_BAP_ROLE_SUPP_BC_ASSIST_POS = 7,
    /// Broadcast Scan Delegator supported
    GAF_BAP_ROLE_SUPP_BC_DELEG_BIT  = 0x0100,
    GAF_BAP_ROLE_SUPP_BC_DELEG_POS  = 8,
};

/// ASE Direction
enum gaf_hl_direction
{
    /// Sink direction
    GAF_HL_DIRECTION_SINK = 0,
    /// Source direction
    GAF_HL_DIRECTION_SRC,

    GAF_HL_DIRECTION_MAX,
};

/// Context type values
enum gaf_bap_uc_capa_context_type
{
    /// Supported Audio Contexts
    GAF_BAP_UC_CAPA_CONTEXT_TYPE_SUPP = 0,
    /// Available Audio Contexts
    GAF_BAP_UC_CAPA_CONTEXT_TYPE_AVA,

    GAF_BAP_UC_CAPA_CONTEXT_TYPE_MAX
};

/// Characteristic type values for Published Audio Capabilities Service
enum gaf_bap_uc_capa_char_type
{
    /// Available Audio Contexts characteristic
    GAF_BAP_UC_CAPA_CHAR_TYPE_CONTEXT_AVA = 0,
    /// Supported Audio Contexts characteristic
    GAF_BAP_UC_CAPA_CHAR_TYPE_CONTEXT_SUPP,
    /// Sink Audio Locations characteristic
    GAF_BAP_UC_CAPA_CHAR_TYPE_LOC_SINK,
    /// Source Audio Locations characteristic
    GAF_BAP_UC_CAPA_CHAR_TYPE_LOC_SRC,
    /// PAC characteristic
    GAF_BAP_UC_CAPA_CHAR_TYPE_PAC,

    GAF_BAP_UC_CAPA_CHAR_TYPE_MAX,
};

/// List of Audio Stream Control Service characteristics
enum gaf_bap_uc_char_type
{
    /// ASE Control Point characteristic
    GAF_BAP_UC_CHAR_TYPE_CP = 0,
    /// ASE characteristic
    GAF_BAP_UC_CHAR_TYPE_ASE,

    GAF_BAP_UC_CHAR_TYPE_MAX,
};

/// ASE State values
enum gaf_bap_uc_ase_state
{
    /// Idle
    GAF_BAP_UC_ASE_STATE_IDLE = 0,
    /// Codec configured
    GAF_BAP_UC_ASE_STATE_CODEC_CONFIGURED,
    /// QoS configured
    GAF_BAP_UC_ASE_STATE_QOS_CONFIGURED,
    /// Enabling
    GAF_BAP_UC_ASE_STATE_ENABLING,
    /// Streaming
    GAF_BAP_UC_ASE_STATE_STREAMING,
    /// Disabling
    GAF_BAP_UC_ASE_STATE_DISABLING,
    /// Releasing
    GAF_BAP_UC_ASE_STATE_RELEASING,

    GAF_BAP_UC_ASE_STATE_MAX,
};

/// Target Latency values
enum gaf_bap_uc_tgt_latency
{
    GAF_BAP_UC_TGT_LATENCY_MIN = 1,

    /// Target lower latency
    GAF_BAP_UC_TGT_LATENCY_LOWER = GAF_BAP_UC_TGT_LATENCY_MIN,
    /// Target balanced latency and reliability
    GAF_BAP_UC_TGT_LATENCY_BALENCED,
    /// Target higher reliability
    GAF_BAP_UC_TGT_LATENCY_RELIABLE,

    GAF_BAP_UC_TGT_LATENCY_MAX,
};

/// Target PHY values
enum gaf_bap_uc_tgt_phy
{
    GAF_BAP_UC_TGT_PHY_MIN = 1,

    /// 1M PHY
    GAF_BAP_UC_TGT_PHY_1M = GAF_BAP_UC_TGT_PHY_MIN,
    /// 2M PHY
    GAF_BAP_UC_TGT_PHY_2M,
    /// Coded PHY
    GAF_BAP_UC_TGT_PHY_CODED,

    GAF_BAP_UC_TGT_PHY_MAX,
};


enum gaf_bap_uc_cis_state 
{
    /// CIS disconnect
    GAF_BAP_UC_CIS_STATE_LOST,
    /// CIS establishment
    GAF_BAP_UC_CIS_STATE_CON,
}; 

/// LC3 Parameters structure
typedef struct gaf_bap_lc3_param
{
    /// Audio Locations of audio channels being configured for the codec
    uint32_t location_bf;
    /// Number of octets for a codec frame
    uint16_t frame_octet;
    /// Sampling frequency
    uint8_t sampling_freq;
    /// Frame duration
    uint8_t frame_dur;
    /// Number of blocks of LC3 codec frames per SDU
    uint8_t nb_lc3_frames;
} gaf_bap_lc3_param_t;

/// LC3 Configuration structure
typedef struct gaf_bap_lc3_cfg
{
    /// LC3 parameters
    gaf_bap_lc3_param_t params;
    /// Length of Codec Configuration value
    uint8_t cfg_len;
    /// Codec Configuration value (in LTV format)
    uint8_t *cfg;
} gaf_bap_lc3_cfg_t;

/// QoS Requirement structure
typedef struct bap_qos_req
{
    /// Preferred Presentation delay minimum in microseconds
    uint32_t pref_pres_delay_min_us;
    /// Preferred Presentation delay maximum in microseconds
    uint32_t pref_pres_delay_max_us;
    /// Presentation delay minimum in microseconds
    uint32_t pres_delay_min_us;
    /// Presentation delay maximum in microseconds
    uint32_t pres_delay_max_us;
    /// Preferred Transport latency maximum in milliseconds
    /// From 5ms (0x5) to 4000ms (0xFA0)
    uint16_t trans_latency_max_ms;
    /// Preferred PDU framing arrangement
    uint8_t framing;
    /// Preferred PHY bit field
    uint8_t phy_bf;
    /// Preferred maximum number of retransmissions for each CIS Data PDU
    /// From 0 to 15
    uint8_t retx_nb;
} bap_qos_req_t;

typedef struct gaf_bap_uc_capa_srv_cfg
{
    /// Number of PAC Groups for Sink direction
    uint8_t nb_pacs_sink;
    /// Number of PAC Groups for Source direction
    uint8_t nb_pacs_src;
    /// Required start handle
    /// If set to GATT_INVALID_HDL, the start handle will be automatically chosen
    uint16_t shdl;
    /// Supported Audio Locations bit field for Sink direction
    /// Meaningful only if nb_pac_sink is different than 0
    /// See @defgroup Audio Location Definitions
    uint32_t location_bf_sink;
    /// Supported Audio Locations bit field for Source direction
    /// Meaningful only if nb_pac_src is different than 0
    /// See @defgroup Audio Location Definitions
    uint32_t location_bf_src;
    /// Supported Audio Contexts bit field for Sink direction
    /// Meaningful only if nb_pac_sink is different than 0
    /// See @defgroup Context Type Definitions
    uint16_t supp_context_bf_sink;
    /// Supported Audio Contexts bit field for Source direction
    /// Meaningful only if nb_pac_src is different than 0
    /// See @defgroup Context Type Definitions
    uint16_t supp_context_bf_src;
} gaf_bap_uc_capa_srv_cfg_t;

typedef struct gaf_bap_uc_capa_cli_cfg
{
    /// Reserved
    /// fix IAR compile error
    uint32_t dummpy;
} gaf_bap_uc_capa_cli_cfg_t;

typedef struct gaf_bap_uc_ascs_srv_cfg
{
    /// Number of instances of the ASE characteristic
    /// Shall be in the range [0, 15]
    uint8_t nb_ase_chars;
    /// Number of ASE configurations that can be maintained
    /// Shall be at least equal to nb_ase_chars
    /// Should be a multiple of nb_ase_chars
    /// Shall not be larger than nb_ase_chars * BLE_CONNECTION_MAX
    uint8_t nb_ases_cfg;
    /// Required start handle
    /// If set to GATT_INVALID_HDL, the start handle will automatically chosen
    uint16_t shdl;
    /// Direction bit field
    /// Each bit represents an ASE
    /// 0 mean sink, 1 mean source
    uint16_t direction_bf;
} gaf_bap_uc_ascs_srv_cfg_t;

typedef struct gaf_bap_uc_ascs_cli_cfg
{
    /// Number of ASE configurations that can be maintained
    /// Shall be at least equal to nb_ase_chars
    /// Should be a multiple of nb_ase_chars
    /// Shall not be larger than nb_ase_chars * BLE_CONNECTION_MAX
    uint8_t nb_ases_cfg;
} gaf_bap_uc_ascs_cli_cfg_t;

typedef struct gaf_configure_param
{
    uint32_t role_bf;
    /// Capabilities Server configuration
    gaf_bap_uc_capa_srv_cfg_t capa_srv_cfg;
    /// Capabilities Client configuration
    gaf_bap_uc_capa_cli_cfg_t capa_cli_cfg;
    /// Unicast Server configuration
    gaf_bap_uc_ascs_srv_cfg_t uc_ascs_srv_cfg;
    /// Unicast Client configuration
    gaf_bap_uc_ascs_cli_cfg_t uc_ascs_cli_cfg;
    /// Broadcast Scan configuration
    gaf_bap_bc_scan_cfg_t bc_scan_cfg;
    /// Broadcast Delegator configuration
    gaf_bap_bc_deleg_cfg_t bc_deleg_cfg;
    /// Broadcast Assistant configuration
    // gaf_bap_bc_assist_cfg_t bc_assist_cfg;
} gaf_configure_param_t;

// *******************************************************************************************
// ---------------------------------------------------------------------------------------
// ---------------------- BAP Unicast Audio API Parameter Defines ------------------------
// ---------------------------------------------------------------------------------------
// *******************************************************************************************

typedef struct gaf_bap_uc_ascs_cli_disc_cmd
{
    /// Connection local index
    uint8_t conidx;
} gaf_bap_uc_ascs_cli_disc_cmd_t;

typedef struct gaf_bap_uc_cis_quality
{
    /// ASE local index
    uint8_t ase_lid;
    /// Number of packets transmitted and unacked
    uint32_t tx_unacked_packets;
    /// Number of flushed transmitted packets
    uint32_t tx_flushed_packets;
    /// Number of packets transmitted during last subevent
    uint32_t tx_last_subevent_packets;
    /// Number of retransmitted packets
    uint32_t retx_packets;
    /// Number of packets received with a CRC error
    uint32_t crc_error_packets;
    /// Number of unreceived packets
    uint32_t rx_unrx_packets;
    /// Number of duplicate packets received
    uint32_t duplicate_packets;
} gaf_bap_uc_cis_quality_t;

typedef struct gaf_bap_uc_cis_tx_sync
{
    /// ASE local index
    uint8_t ase_lid;
    /// The packet sequence number of an SDU (Range 0x0000-0xFFFF)
    uint16_t pkt_seq_nb;
    /// The time stamp, in microseconds, of the reference anchor point of a transmitted SDU (Range 0x00000000-0xFFFFFFFF)
    uint32_t time_stamp;
    /// The time offset, in microseconds, that is associated with a transmitted SDU (Range 0x000000-0xFFFFFF)
    uint32_t time_offset;
} gaf_bap_uc_cis_tx_sync_t;

typedef struct gaf_bap_uc_ascs_cli_cfg_codec_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// ASE local index
    uint8_t ase_lid;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Target Latency (@see enum gaf_bap_uc_tgt_latency)
    uint8_t tgt_latency;
    /// Target PHY (@see enum gaf_bap_uc_tgt_phy)
    uint8_t tgt_phy;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// Length of Codec Configuration value
    uint16_t cfg_len;
    /// Codec Configuration value, length is cfg_len
    uint8_t *cfg;
} gaf_bap_uc_ascs_cli_cfg_codec_cmd_t;

/// QoS Configuration structure (short)
typedef struct gaf_bap_uc_qos_cfg
{
    /// PHY
    uint8_t phy;
    /// Maximum number of retransmissions for each CIS Data PDU
    /// From 0 to 15
    uint8_t retx_nb;
    /// Maximum SDU size
    /// From 0 to 4095 bytes (0xFFF)
    uint16_t max_sdu_size;
    /// Presentation delay in microseconds
    uint32_t pres_delay_us;
} gaf_bap_uc_qos_cfg_t;

typedef struct gaf_bap_uc_ascs_cli_cfg_qos_cmd
{
    /// ASE local index
    uint8_t ase_lid;
    /// Group local index
    uint8_t grp_lid;
    /// CIS ID
    uint8_t cis_id;
    /// QoS Configuration
    gaf_bap_uc_qos_cfg_t qos_cfg;
} gaf_bap_uc_ascs_cli_cfg_qos_cmd_t;

/// Metadata for Codec Configuration structure
typedef struct gaf_bap_metadata_cfg
{
    /// Streaming audio context bit field
    uint16_t context_bf;
    /// Length of Metadata value
    uint8_t metadata_len;
    /// Metadata value
    uint8_t *metadata;
} gaf_bap_metadata_cfg_t;

typedef struct gaf_bap_uc_ascs_cli_ase_enable_cmd
{
    /// ASE local index
    uint8_t ase_lid;
    /// Metadata
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_cli_ase_enable_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_update_meta_cmd
{
    /// ASE local index
    uint8_t ase_lid;
    /// Metadata
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_cli_update_meta_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_ase_disable_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_cli_ase_disable_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_ase_release_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_cli_ase_release_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_get_quality_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_cli_get_quality_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_get_tx_sync_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_cli_get_tx_sync_cmd_t;

typedef struct gaf_bap_uc_char
{
    /// Characteristic value handle
    uint16_t val_hdl;
    /// Client Characteristic Configuration descriptor handle
    uint16_t desc_hdl;
} gaf_bap_uc_char_t;

/// Audio Stream Control Service characteristic description structure
typedef struct gaf_bap_uc_ase_char
{
    /// Characteristic value handle
    uint16_t val_hdl;
    /// Client Characteristic Configuration descriptor handle
    uint16_t desc_hdl;
    /// ASE ID
    uint8_t ase_id;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// ASE instance index
    uint8_t ase_instance_idx;
} gaf_bap_uc_ase_char_t;

/// Audio Stream Control Service content description structure
typedef struct gaf_bap_uc_ascs_info
{
    /// start handle
    uint16_t svc_shdl;
    /// end handle
    uint16_t svc_ehdl;
    /// Number of discovered ASE characteristics
    uint8_t nb_ases;
    /// ASE Control Point characteristic information structures
    gaf_bap_uc_char_t ase_cp_char_info;
    /// ASE Characteristic information structures
    /// The element length is nb_ases
    gaf_bap_uc_ase_char_t *ase_char_info;
} gaf_bap_uc_ascs_info_t;

typedef struct gaf_bap_uc_ascs_cli_restore_bond_data_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// Audio Stream Control Service content description
    gaf_bap_uc_ascs_info_t ascs_info;
} gaf_bap_uc_ascs_cli_restore_bond_data_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_restore_bond_data_codec_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// ASE local index
    uint8_t ase_lid;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// Controller Delay in microseconds
    uint32_t ctl_delay_us;
    /// Length of Codec Configuration value
    uint16_t cfg_len;
    /// Codec Configuration value, length is cfg_len
    uint8_t *cfg;
} gaf_bap_uc_ascs_cli_restore_bond_data_codec_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_grp
{
    /// SDU interval from Master to Slave in microseconds
    /// From 0xFF (255us) to 0xFFFF (1.048575s)
    uint32_t sdu_intv_m2s_us;
    /// SDU interval from Slave to Master in microseconds
    /// From 0xFF (255us) to 0xFFFF (1.048575s)
    uint32_t sdu_intv_s2m_us;
    /// Maximum time (in milliseconds) for an SDU to be transported from master controller to slave
    /// controller. From 0x5 (5ms) to 0xFA0 (4s)
    uint16_t tlatency_m2s_ms;
    /// Maximum time (in milliseconds) for an SDU to be transported from slave controller to master
    /// controller. From 0x5 (5ms) to 0xFA0 (4s)
    uint16_t tlatency_s2m_ms;
    /// Sequential or interleaved scheduling
    /// 0: Sequential, 1: interleaved
    uint8_t packing;
    /// Unframed or framed mode
    /// 0: Unframed, 1: framed
    uint8_t framing;
    /// Worst slow clock accuracy of slaves
    uint8_t sca;
} gaf_bap_uc_ascs_cli_grp_t;

typedef struct gaf_bap_uc_ascs_cli_create_group_cmd
{
    /// Group local index
    uint8_t grp_lid;
    /// Group parameters
    gaf_bap_uc_ascs_cli_grp_t params;
} gaf_bap_uc_ascs_cli_create_group_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_remove_group_cmd
{
    /// Group local index
    uint8_t grp_lid;
} gaf_bap_uc_ascs_cli_remove_group_cmd_t;

typedef struct gaf_bap_uc_ascs_cli_cmd
{
    /// Command code (@see enum gaf_bap_uc_ascs_cli_cmd_code)
    enum gaf_bap_uc_ascs_cli_cmd_code cmd_code;
    union
    {
        gaf_bap_uc_ascs_cli_restore_bond_data_cmd_t restore_bd;
        gaf_bap_uc_ascs_cli_restore_bond_data_codec_cmd_t restore_bd_codec;
        gaf_bap_uc_ascs_cli_create_group_cmd_t create_group;
        gaf_bap_uc_ascs_cli_remove_group_cmd_t remove_group;

        gaf_bap_uc_ascs_cli_disc_cmd_t disc;
        gaf_bap_uc_ascs_cli_cfg_codec_cmd_t cfg_codec;
        gaf_bap_uc_ascs_cli_cfg_qos_cmd_t cfg_qos;
        gaf_bap_uc_ascs_cli_ase_enable_cmd_t ase_enable;
        gaf_bap_uc_ascs_cli_update_meta_cmd_t update_meta;
        gaf_bap_uc_ascs_cli_ase_disable_cmd_t ase_disable;
        gaf_bap_uc_ascs_cli_ase_release_cmd_t ase_release;
        gaf_bap_uc_ascs_cli_get_quality_cmd_t get_quality;
        gaf_bap_uc_ascs_cli_get_tx_sync_cmd_t get_tx_sync;
    } p;
} gaf_bap_uc_ascs_cli_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_ase_disable_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_srv_ase_disable_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_ase_release_cmd
{
    /// ASE local index
    uint8_t ase_lid;
    /// Indicate if ASE next state will be Idle or Codec Configured
    uint8_t idle;
} gaf_bap_uc_ascs_srv_ase_release_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_get_quality_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_srv_get_quality_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_get_tx_sync_cmd
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_srv_get_tx_sync_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_restore_bond_data_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// ASE Control Point Client configuration for Audio Stream Control Service
    uint8_t cp_cli_cfg;
    /// Client configuration bit field for instances of the ASE characteristics
    /// Each bit correspond to an instance of the ASE characteristic
    uint16_t ase_cli_cfg_bf;
} gaf_bap_uc_ascs_srv_restore_bond_data_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_restore_bond_data_codec_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// ASE local index
    uint8_t ase_lid;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// QoS Requirements
    bap_qos_req_t qos_req;
    /// Controller delay in microseconds
    uint32_t ctl_delay_us;
    /// Length of Codec Configuration structure value
    uint16_t cfg_len;
    /// Codec Configuration structure value, length is cfg_len
    uint8_t *cfg;
} gaf_bap_uc_ascs_srv_restore_bond_data_codec_cmd_t;

/// Structure for BAP_uc_ascs_srv_CONFIGURE_CODEC request message
typedef struct gaf_bap_uc_ascs_srv_cfg_codec_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// ASE local index
    uint8_t ase_lid;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// Direction
    uint8_t direction;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// QoS Requirements
    bap_qos_req_t qos_req;
    /// Controller delay in microseconds
    uint32_t ctl_delay_us;
    /// Length of Codec Configuration structure value
    uint16_t cfg_len;
    /// Codec Configuration structure value, length is cfg_len
    uint8_t *cfg;
} gaf_bap_uc_ascs_srv_cfg_codec_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_update_metadata_cmd
{
    /// ASE local index
    uint8_t ase_lid;
    /// Metadata structure
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_srv_update_metadata_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_cmd
{
    /// Command code (@see enum gaf_bap_uc_ascs_srv_cmd_code)
    enum gaf_bap_uc_ascs_srv_cmd_code cmd_code;
    union
    {
        gaf_bap_uc_ascs_srv_restore_bond_data_cmd_t restore_bd;
        gaf_bap_uc_ascs_srv_restore_bond_data_codec_cmd_t restore_bd_codec;
        gaf_bap_uc_ascs_srv_cfg_codec_cmd_t cfg_codec;
        gaf_bap_uc_ascs_srv_update_metadata_cmd_t update_meta;

        gaf_bap_uc_ascs_srv_ase_disable_cmd_t ase_disable;
        gaf_bap_uc_ascs_srv_ase_release_cmd_t ase_release;
        gaf_bap_uc_ascs_srv_get_quality_cmd_t get_quality;
        gaf_bap_uc_ascs_srv_get_tx_sync_cmd_t get_tx_sync;
    } p;
} gaf_bap_uc_ascs_srv_cmd_t;

typedef struct gaf_bap_uc_ascs_srv_cfg_codec_cfm
{
    /// Response code (@see enum bap_uc_cp_rsp_code)
    /// BAP_UC_CP_RSP_CODE_SUCCESS means accepting the request
    enum bap_uc_cp_rsp_code rsp_code;
    /// Reason (@see enum bap_uc_cp_reason)
    enum bap_uc_cp_reason reason;
    /// ASE local index
    uint8_t ase_lid;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// QoS Requirements
    bap_qos_req_t qos_req;
    /// Length of Codec Configuration value
    uint16_t cfg_len;
    /// Codec Configuration value, length is cfg_len
    /// To be casted as @see bap_lc3_cfg_t for LC3
    /// To be casted as @see bap_vendor_codec_cfg_t for Vendor Codec
    uint8_t *cfg;
} gaf_bap_uc_ascs_srv_cfg_codec_cfm_t;

typedef struct gaf_bap_uc_ascs_srv_ase_enable_cfm
{
    /// Response code (@see enum bap_uc_cp_rsp_code)
    /// BAP_UC_CP_RSP_CODE_SUCCESS means accepting the request
    enum bap_uc_cp_rsp_code rsp_code;
    /// Reason (@see enum bap_uc_cp_reason)
    enum bap_uc_cp_reason reason;
    /// Metadata structure
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_srv_ase_enable_cfm_t;

typedef struct gaf_bap_uc_ascs_srv_update_meta_cfm
{
    /// Response code (@see enum bap_uc_cp_rsp_code)
    /// BAP_UC_CP_RSP_CODE_SUCCESS means accepting the request
    enum bap_uc_cp_rsp_code rsp_code;
    /// Reason (@see enum bap_uc_cp_reason)
    enum bap_uc_cp_reason reason;
    /// Metadata structure
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_srv_update_meta_cfm_t;

typedef struct gaf_bap_uc_ascs_srv_ase_release_cfm
{
    /// Response code (@see enum bap_uc_cp_rsp_code)
    /// BAP_UC_CP_RSP_CODE_SUCCESS means accepting the request
    enum bap_uc_cp_rsp_code rsp_code;
    /// Reason (@see enum bap_uc_cp_reason)
    enum bap_uc_cp_reason reason;
    /// Indicate if ASE next state will be Idle or Codec Configured
    uint8_t idle;
} gaf_bap_uc_ascs_srv_ase_release_cfm_t;

typedef struct gaf_bap_uc_ascs_srv_cfm
{
    /// Confirm code (@see enum gaf_bap_uc_ascs_srv_cfm_code)
    enum gaf_bap_uc_ascs_srv_cfm_code cfm_code;
    union
    {
        gaf_bap_uc_ascs_srv_cfg_codec_cfm_t cfg_codec;
        gaf_bap_uc_ascs_srv_ase_enable_cfm_t ase_enable;
        gaf_bap_uc_ascs_srv_update_meta_cfm_t update_meta;
        gaf_bap_uc_ascs_srv_ase_release_cfm_t ase_release;
    } p;
} gaf_bap_uc_ascs_srv_cfm_t;

typedef struct gaf_bap_uc_capa_cli_discover_cmd
{
    /// Connection local index
    uint8_t conidx;
} gaf_bap_uc_capa_cli_discover_cmd_t;

typedef struct gaf_bap_uc_capa_cli_get_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// Characteristic type (@enum enum gaf_bap_uc_capa_char_type)
    uint8_t char_type;
    /// PAC local index
    uint8_t pac_lid;
} gaf_bap_uc_capa_cli_get_cmd_t;

typedef struct gaf_bap_uc_capa_cli_set_location_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Location bit field
    /// See @defgroup Audio Location Definitions
    uint32_t location_bf;
} gaf_bap_uc_capa_cli_set_location_cmd_t;

typedef struct gaf_bap_uc_pac_char
{
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Characteristic value handle
    uint16_t val_hdl;
    /// Client Characteristic Configuration descriptor handle
    uint16_t desc_hdl;
} gaf_bap_uc_pac_char_t;

typedef struct gaf_bap_uc_pacs_info
{
    /// start handle
    uint16_t svc_shdl;
    /// end handle
    uint16_t svc_ehdl;
    /// Number of PAC Groups for Sink direction
    uint8_t nb_pacs_sink;
    /// Number of PAC Group for Source direction
    uint8_t nb_pacs_src;
    /// Optional features bit field
    uint8_t opt_feat_bf;
    /// Available Audio Contexts characteristic information structures
    gaf_bap_uc_char_t aac_char_info;
    /// Supported Audio Contexts characteristic information structures
    gaf_bap_uc_char_t sac_char_info;
    /// Sink/Soure characteristic information structures
    /// If nb_pacs is 0, then the hdl(val_hdl and desc_hdl) corresponding to the direction is 0xFFFF
    gaf_bap_uc_char_t location_char_info[GAF_HL_DIRECTION_MAX];
    /// PAC characteristic information structures
    /// The element length is (nb_pacs_sink + nb_pacs_src)
    gaf_bap_uc_pac_char_t *pac_char_info;
} gaf_bap_uc_pacs_info_t;

typedef struct gaf_bap_uc_capa_cli_restore_bond_data_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// Published Audio Capabilities Service content description
    gaf_bap_uc_pacs_info_t pacs_info;
} gaf_bap_uc_capa_cli_restore_bond_data_cmd_t;

typedef struct gaf_bap_uc_capa_cli_cmd
{
    /// Command code (@see enum gaf_bap_uc_capa_cli_cmd_code)
    enum gaf_bap_uc_capa_cli_cmd_code cmd_code;
    union 
    {
        gaf_bap_uc_capa_cli_restore_bond_data_cmd_t restore_bd;
        gaf_bap_uc_capa_cli_discover_cmd_t disc;
        gaf_bap_uc_capa_cli_get_cmd_t get_value;
        gaf_bap_uc_capa_cli_set_location_cmd_t set_location;
    } p;
} gaf_bap_uc_capa_cli_cmd_t;

typedef struct gaf_bap_uc_capa_srv_restore_bond_data_cmd
{
    /// Connection local index
    uint8_t conidx;
    /// Client configuration bit field
    /// Each bit corresponds to a characteristic in the range [0, GAF_BAP_UC_CAPA_CHAR_TYPE_PAC]
    uint8_t cli_cfg_bf;
    /// Client configuration bit field for Sink/Source PAC characteristic
    /// Each bit corresponds to an instance of the Sink/Source PAC characteristic (Sink placed first)
    uint16_t pac_cli_cfg_bf;
    /// Event bit field
    /// Each bit corresponds to a characteristic in the range [0, GAF_BAP_UC_CAPA_CHAR_TYPE_PAC]
    /// If ((evt_bf & cli_cfg_bf) != 0), a notification will be sent to the Capa client(Available Audio Contexts Characteristic)
    uint8_t evt_bf;
    /// Event configuration bit field for Sink/Source PAC characteristics
    /// Each bit corresponds to an instance of the Sink/Source PAC characteristic (Sink placed first)
    /// If ((pac_evt_bf & pac_cli_cfg_bf) != 0), a notification will be sent to the Capa client(PAC Characteristic)
    uint16_t pac_evt_bf;
    /// Available Audio Contexts for Sink direction
    uint16_t context_bf_sink;
    /// Available Audio Contexts for Source direction
    uint16_t context_bf_src;
} gaf_bap_uc_capa_srv_restore_bond_data_cmd_t;

/// LC3 Capabilities structure
typedef struct gaf_bap_lc3_capa
{
    /// Supported sampling frequencies bit field
    uint16_t sampling_freq_bf;
    /// Minimum number of octets supported per codec frame
    uint16_t frame_octet_min;
    /// Maximum number of octets supported per codec frame
    uint16_t frame_octet_max;
    /// Preferred Audio Context bit field
    uint16_t context_bf;
    /// Supported frame durations bit field
    uint8_t frame_dur_bf;
    /// Channel count supported
    uint8_t chan_cnt;
    /// Maximum supported LC3 frames per SDU
    /// Shall be either equal to 0 or >= to chan_cnt
    /// Part of Codec Specific Capabilities only if different than 0
    uint8_t max_lc3_frame_sdu;
    /// Length of additional Codec Capabilities value
    uint8_t add_capa_len;
    /// Length of additional Metadata value
    uint8_t add_metadata_len;
    /// Additional Codec Capabilities value (in LTV format) followed by additional Metadata value
    /// (in LTV format)
    uint8_t *val;
} gaf_bap_lc3_capa_t;

typedef struct gaf_bap_uc_capa_srv_set_record_cmd
{
    /// PAC local index
    uint8_t pac_lid;
    /// Record identifier
    uint8_t record_id;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// Length of Codec Capabilities structure value
    uint16_t capa_len;
    /// Codec Capabilities structure value
    /// To be casted as bap_lc3_capa_t for LC3.
    /// To be casted as bap_vendor_codec_capa_t for Vendor Codec
    uint8_t *capa;
} gaf_bap_uc_capa_srv_set_record_cmd_t;

typedef struct gaf_bap_uc_capa_srv_remove_record_cmd
{
    /// Record identifier
    uint8_t record_id;
} gaf_bap_uc_capa_srv_remove_record_cmd_t;

typedef struct gaf_bap_uc_capa_srv_set_location_cmd
{
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Location bit field
    uint32_t location_bf;
} gaf_bap_uc_capa_srv_set_location_cmd_t;

typedef struct gaf_bap_uc_capa_srv_set_context_cmd
{
    /// Context type (@see enum gaf_bap_uc_capa_context_type)
    uint8_t context_type;
    /// Connection local index
    /// Meaningful only for Available Audio Contexts value
    /// Must be set to GAP_INVALID_CONIDX if indicated audio contexts are available for all connections
    uint8_t conidx;
    /// Context bit field value for Sink direction
    uint16_t context_bf_sink;
    /// Context bit field value for Source direction
    uint16_t context_bf_src;
} gaf_bap_uc_capa_srv_set_context_cmd_t;

typedef struct gaf_bap_uc_capa_srv_cmd
{
    /// Request code (@see enum gaf_bap_uc_capa_srv_cmd_code)
    enum gaf_bap_uc_capa_srv_cmd_code cmd_code;
    union 
    {
        gaf_bap_uc_capa_srv_restore_bond_data_cmd_t restore_bd;
        gaf_bap_uc_capa_srv_set_record_cmd_t set_record;
        gaf_bap_uc_capa_srv_remove_record_cmd_t remove_record;
        gaf_bap_uc_capa_srv_set_location_cmd_t set_location;
        gaf_bap_uc_capa_srv_set_context_cmd_t set_context;
    } p;
} gaf_bap_uc_capa_srv_cmd_t;

typedef struct gaf_bap_uc_iso_data
{
    /// ASE local index
    uint8_t ase_lid;
    /// Data
    gaf_iso_data_t p;
} gaf_bap_uc_iso_data_t;

// *******************************************************************************************
// -------------------------------------------------------------------------------------------
// ---------------------- BAP Unicast Audio API Parameter Defines END ------------------------
// -------------------------------------------------------------------------------------------
// *******************************************************************************************

// *******************************************************************************************
// ------------------------------------------------------------------------------
// ---------------------- GAF Callback Parameter Defines ------------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

typedef struct gaf_uc_bap_bc_send_iso_cmp
{
    /// Status
    uint16_t status;
    /// Group local index
    uint8_t grp_lid;
    /// Stream local index bit field. 
    uint32_t stream_lid_bf;
} gaf_uc_bap_bc_send_iso_cmp_t;

typedef struct gaf_bap_uc_capa_cli_bond_data_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Published Audio Capabilities Service content description
    gaf_bap_uc_pacs_info_t pacs_info;
} gaf_bap_uc_capa_cli_bond_data_ind_t;

typedef struct gaf_bap_uc_capa_cli_record_ind
{
    /// Connection local index
    uint8_t conidx;
    /// PAC local index
    uint8_t pac_lid;
    /// Record local index
    uint8_t record_lid;
    /// Number of records
    uint8_t nb_records;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// Length of Codec Capabilities value
    uint16_t capa_len;
    /// Codec Capabilities value
    uint8_t *capa;
} gaf_bap_uc_capa_cli_record_ind_t;

typedef struct gaf_bap_uc_capa_cli_context_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Context type (@see enum enum gaf_bap_uc_capa_context_type)
    uint8_t context_type;
    /// Context type bit field for Sink direction
    uint16_t context_bf_sink;
    /// Context type bit field for Source direction
    uint16_t context_bf_src;
} gaf_bap_uc_capa_cli_context_ind_t;

typedef struct gaf_bap_uc_capa_cli_location_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Location bit field
    uint32_t location_bf;
} gaf_bap_uc_capa_cli_location_ind_t;

typedef struct gaf_bap_uc_capa_cli_svc_changed_ind
{
    /// Connection local index
    uint8_t conidx;
} gaf_bap_uc_capa_cli_svc_changed_ind_t;

typedef struct gaf_bap_uc_capa_srv_bond_data_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Client configuration bit field
    /// Each bit corresponds to a characteristic in the range [0, GAF_BAP_UC_CAPA_CHAR_TYPE_PAC]
    uint8_t cli_cfg_bf;
    /// Client configuration bit field for Sink/Source PAC characteristic
    /// Each bit corresponds to an instance of the Sink/Source PAC characteristic (Sink placed first)
    uint16_t pac_cli_cfg_bf;
} gaf_bap_uc_capa_srv_bond_data_ind_t;

typedef struct gaf_bap_uc_capa_srv_location_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Location bit field
    uint32_t location_bf;
} gaf_bap_uc_capa_srv_location_ind_t;

typedef struct gaf_bap_uc_ascs_cli_bond_data_ind
{
    /// Connection local index
    uint8_t conidx;
    /// Audio Stream Control Service content description
    gaf_bap_uc_ascs_info_t ascs_info;
} gaf_bap_uc_ascs_cli_bond_data_ind_t;

typedef struct gaf_bap_uc_ascs_cli_state_empty_ind
{
    /// Connection local index
    uint8_t conidx;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// ASE local index
    uint8_t ase_lid;
    /// ASE State
    uint8_t state;
} gaf_bap_uc_ascs_cli_state_empty_ind_t;

typedef struct gaf_bap_uc_ascs_cli_state_codec_ind
{
    /// Connection local index
    uint8_t conidx;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// ASE local index
    uint8_t ase_lid;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// QoS Requirements
    bap_qos_req_t qos_req;
    /// Length of Codec Configuration value
    uint16_t cfg_len;
    /// Codec Configuration value, length is cfg_len
    /// To be casted as @see bap_lc3_cfg_t for LC3
    /// To be casted as @see bap_vendor_codec_cfg_t for Vendor Codec
    uint8_t *cfg;
} gaf_bap_uc_ascs_cli_state_codec_ind_t;

typedef struct gaf_bap_qos_cfg
{
    /// PDU framing arrangement
    uint8_t framing;
    /// PHY
    uint8_t phy;
    /// Maximum number of retransmissions for each CIS Data PDU
    /// From 0 to 15
    uint8_t retx_nb;
    /// Maximum SDU size
    /// From 0 to 4095 bytes (0xFFF)
    uint16_t max_sdu_size;
    /// Transport latency in milliseconds
    /// From 5ms (0x5) to 4000ms (0xFA0)
    uint16_t trans_latency_ms;
    /// Presentation delay in microseconds
    uint32_t pres_delay_us;
    /// SDU interval in microseconds
    /// From 255us (0xFF) to 16777215us (0xFFFFFF)
    uint32_t sdu_intv_us;
} gaf_bap_qos_cfg_t;

typedef struct gaf_bap_uc_ascs_cli_state_qos_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// QoS Configuration
    gaf_bap_qos_cfg_t qos_cfg;
} gaf_bap_uc_ascs_cli_state_qos_ind_t;

typedef struct gaf_bap_uc_ascs_cli_state_metadata_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// State
    uint8_t state;
    /// Metadata
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_cli_state_metadata_ind_t;

typedef struct gaf_bap_uc_ascs_cli_svc_changed_ind
{
    /// Connection local index
    uint8_t conidx;
} gaf_bap_uc_ascs_cli_svc_changed_ind_t;

typedef struct gaf_bap_uc_ascs_cli_error_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// Operation code
    uint8_t opcode;
    /// Response code
    uint8_t rsp_code;
    /// Reason
    uint8_t reason;
} gaf_bap_uc_ascs_cli_error_ind_t;

typedef struct gaf_bap_uc_ascs_srv_bond_data_ind
{
    /// Connection local index
    uint8_t conidx;
    /// ASE Control Point Client configuration for Audio Stream Control Service
    uint8_t cp_cli_cfg;
    /// Client configuration bit field for instances of the ASE characteristics
    /// Each bit correspond to an instance of the ASE characteristic
    uint16_t ase_cli_cfg_bf;
} gaf_bap_uc_ascs_srv_bond_data_ind_t;

typedef struct gaf_bap_uc_ascs_srv_ase_state_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// Connection local index
    uint8_t conidx;
    /// State (@see enum enum gaf_bap_uc_ase_state)
    uint8_t state;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
} gaf_bap_uc_ascs_srv_ase_state_ind_t;

typedef struct gaf_bap_uc_ascs_srv_configure_codec_req_ind
{
    /// Connection local index
    uint8_t conidx;
    /// ASE instance index
    uint8_t ase_instance_idx;
    /// ASE local index
    uint8_t ase_lid;
    /// Direction (@see enum gaf_hl_direction)
    uint8_t direction;
    /// Target Latency (@see enum gaf_bap_uc_tgt_latency)
    uint8_t tgt_latency;
    /// Target PHY (@see enum gaf_bap_uc_tgt_phy)
    uint8_t tgt_phy;
    /// Codec ID
    gaf_codec_id_t codec_id;
    /// Length of Codec Configuration value
    uint16_t cfg_len;
    /// Codec Configuration value, length is cfg_len
    /// To be casted as @see bap_lc3_cfg_t for LC3
    /// To be casted as @see bap_vendor_codec_cfg_t for Vendor Codec
    uint8_t *cfg;
} gaf_bap_uc_ascs_srv_configure_codec_req_ind_t;

typedef struct gaf_bap_uc_ascs_srv_enable_req_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// Metadata structure
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_srv_enable_req_ind_t;

typedef struct gaf_bap_uc_ascs_srv_update_metadata_req_ind
{
    /// ASE local index
    uint8_t ase_lid;
    /// Metadata structure
    gaf_bap_metadata_cfg_t metadata;
} gaf_bap_uc_ascs_srv_update_metadata_req_ind_t;

typedef struct gaf_bap_uc_ascs_srv_release_req_ind
{
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_srv_release_req_ind_t;

typedef struct gaf_bap_uc_ascs_cis_param
{
    /// The CIG synchronization delay time in microseconds
    uint32_t cig_sync_delay;
    /// The CIS synchronization delay time in microseconds
    uint32_t cis_sync_delay;
    /// The maximum time, in microseconds, for transmission of SDUs of all CISes from master to slave
    /// (range 0x0000EA to 0x7FFFFF)
    uint32_t trans_latency_m2s;
    /// The maximum time, in microseconds, for transmission of SDUs of all CISes from slave to master
    /// (range 0x0000EA to 0x7FFFFF)
    uint32_t trans_latency_s2m;
    /// Master to slave PHY, 0x01: 1Mbps, 0x02: 2Mbps, 0x03: LE-Coded
    uint8_t  phy_m2s;
    /// Slave to master PHY, 0x01: 1Mbps, 0x02: 2Mbps, 0x03: LE-Coded
    uint8_t  phy_s2m;
    /// Maximum number of subevents in each isochronous event (Range: 0x01-0x1E)
    uint8_t  nse;
    /// The burst number for master to slave transmission (0x00: no isochronous data from the master to the slave, range 0x01-0x0F)
    uint8_t  bn_m2s;
    /// The burst number for slave to master transmission (0x00: no isochronous data from the slave to the master, range 0x01-0x0F)
    uint8_t  bn_s2m;
    /// The flush timeout, in multiples of the ISO_Interval, for each payload sent from the master to the slave (Range: 0x01-0x1F)
    uint8_t  ft_m2s;
    /// The flush timeout, in multiples of the ISO_Interval, for each payload sent from the slave to the master (Range: 0x01-0x1F)
    uint8_t  ft_s2m;
    /// ISO interval (1.25ms unit, range: 5ms to 4s)
    uint16_t iso_interval;
} gaf_bap_uc_ascs_cis_param_t;

typedef struct gaf_bap_uc_ascs_cis_state_ind
{
    /// ASE local index for Sink direction
    uint8_t ase_lid_sink;
    /// ASE local index for Source direction
    uint8_t ase_lid_src;
    /// Group local index
    uint8_t grp_lid;
    /// CIS ID
    uint8_t cis_id;
    /// CIS state (@see enum gaf_bap_cis_state)
    uint8_t cis_state;
    /// Connection handle allocated by the controller
    /// Not equal to conidx
    uint16_t conhdl;
    /// CIS param, valid if cis_state == GAF_BAP_UC_CIS_STATE_CON
    gaf_bap_uc_ascs_cis_param_t cis_param;
} gaf_bap_uc_ascs_cis_state_ind_t;

typedef struct gaf_bap_uc_capa_cli_cmd_cmp
{
    /// Command code (@see enum gaf_bap_uc_capa_cli_cmd_code)
    enum gaf_bap_uc_capa_cli_cmd_code cmd_code;
    /// Status
    uint16_t status;

    union {
        struct {
            /// Connection local index
            uint8_t conidx;
        } restore_bd;
        
        struct {
            /// Connection local index
            uint8_t conidx;
        } discovery;

        struct {
            /// Connection local index
            uint8_t conidx;
            /// Characteristic type (@enum enum gaf_bap_uc_capa_char_type)
            uint8_t char_type;
            /// PAC local index
            uint8_t pac_lid;
        } get_char;

        struct {
            /// Connection local index
            uint8_t conidx;
            /// Direction (@see enum gaf_hl_direction)
            uint8_t direction;
        } set_location;
    } p;
} gaf_bap_uc_capa_cli_cmd_cmp_t;

typedef struct gaf_bap_uc_capa_srv_cmd_cmp
{
    /// Request code (@see enum gaf_bap_uc_capa_srv_cmd_code)
    enum gaf_bap_uc_capa_srv_cmd_code cmd_code;
    /// Status
    uint16_t status;

    union {
        struct {
            /// PAC local index
            uint8_t pac_lid;
            /// Record identifier
            uint8_t record_id;
        } set_record;

        struct {
            /// Record identifier
            uint8_t record_id;
        } remove_record;

        struct {
            /// Connection local index
            uint8_t conidx;
        } restore_bd;

        struct {
            /// Connection local index
            uint8_t conidx;
            /// Context type (@see enum enum gaf_bap_capa_context_type)
            uint8_t context_type;
        } set_context;

        struct {
            /// Direction (@see enum gaf_hl_direction)
            uint8_t direction;
        } set_location;
    } p;
} gaf_bap_uc_capa_srv_cmd_cmp_t;

typedef struct gaf_bap_uc_ascs_cli_cmd_cmp
{
    /// Command code (@see enum gaf_bap_uc_ascs_cli_cmd_code)
    enum gaf_bap_uc_ascs_cli_cmd_code cmd_code;
    /// Status
    uint16_t status;

    union {
        struct {
            /// Connection local index
            uint8_t conidx;
        } restore_bd;

        struct {
            /// Connection local index
            uint8_t conidx;
        } restore_bd_codec;

        struct {
            // Group local index
            uint8_t grp_lid;
        } create_group;

        struct {
            // Group local index
            uint8_t grp_lid;
        } remove_group;

        struct {
            /// Connection local index
            uint8_t conidx;
        } discovery;

        struct {
            /// ASE local index
            uint8_t ase_lid;
        } ase_op;

        gaf_bap_uc_cis_quality_t quality;
        gaf_bap_uc_cis_tx_sync_t tx_sync;
    } p;
} gaf_bap_uc_ascs_cli_cmd_cmp_t;

typedef struct gaf_bap_uc_ascs_srv_cmd_cmp
{
    /// Command code (@see enum gaf_bap_uc_ascs_srv_cmd_code)
    enum gaf_bap_uc_ascs_srv_cmd_code cmd_code;
    /// Status
    uint16_t status;

    union {
        struct {
            /// Connection local index
            uint8_t conidx;
        } restore_bd;

        struct {
            /// Connection local index
            uint8_t conidx;
            /// ASE local index
            uint8_t ase_lid;
        } restore_bd_codec;

        struct {
            /// Connection local index
            uint8_t conidx;
            /// ASE local index
            uint8_t ase_lid;
        } cfg_codec;

        struct {
            /// ASE local index
            uint8_t ase_lid;
        } update_meta;

        struct {
            /// ASE local index
            uint8_t ase_lid;
        } ase_disable;

        struct {
            /// ASE local index
            uint8_t ase_lid;
        } ase_release;

        gaf_bap_uc_cis_quality_t quality;
        gaf_bap_uc_cis_tx_sync_t tx_sync;
    } p;
} gaf_bap_uc_ascs_srv_cmd_cmp_t;

typedef struct gaf_uc_bap_ascs_send_iso_cmp
{
    /// Status
    uint16_t status;
    /// ASE local index
    uint8_t ase_lid;
} gaf_bap_uc_ascs_send_iso_cmp_t;

typedef union gaf_bap_callback_param
{
    /// Param of event GAF_EVT_BAP_CONFIGURED
    uint16_t bap_cfg_status;

    /// Param of event GAF_BAP_BC_SINK_STATUS
    gaf_bap_bc_sink_status_ind_t bc_sink_status;
    /// Param of event GAF_BAP_BC_SINK_ISO_DATA
    gaf_bap_bc_iso_data_t bc_sink_iso_data;

    /// Param of event GAF_BAP_BC_SINK_ENABLE_REQ
    gaf_bap_bc_sink_enable_req_ind_t bc_sink_enable_req;
    /// Param of event GAF_BAP_BC_SINK_DISABLE_REQ
    gaf_bap_bc_sink_disable_req_ind_t bc_sink_disable_req;

    /// Param of event GAF_BAP_BC_SCAN_REPORT
    gaf_bap_bc_scan_report_ind_t bc_scan_report;
    /// Param of event GAF_BAP_BC_SCAN_PA_ESTABLISHED
    gaf_bap_bc_scan_pa_established_ind_t bc_scan_pa_established;
    /// Param of event GAF_BAP_BC_SCAN_PA_TERMINATED
    gaf_bap_bc_scan_pa_terminated_ind_t bc_scan_pa_terminated;
    /// Param of event GAF_BAP_BC_SCAN_PA_REPORT
    gaf_bap_bc_scan_pa_report_ind_t bc_scan_pa_report;
    /// Param of event GAF_BAP_BC_SCAN_BIG_INFO_REPORT
    gaf_bap_bc_scan_big_info_report_ind_t bc_scan_big_info_report;
    /// Param of event GAF_BAP_BC_SCAN_GROUP_REPORT
    gaf_bap_bc_scan_group_report_ind_t bc_scan_group_report;
    /// Param of event GAF_BAP_BC_SCAN_SUBGROUP_REPORT
    gaf_bap_bc_scan_subgroup_report_ind_t bc_scan_subgroup_report;
    /// Param of event GAF_BAP_BC_SCAN_STREAM_REPORT
    gaf_bap_bc_scan_stream_report_ind_t bc_scan_stream_report;

    /// Param of event GAF_EVT_BAP_BC_DELEG_SOLICIT_STOPPED
    gaf_bap_bc_deleg_solicit_stopped_ind_t bc_deleg_solicit_stopped;
    /// Param of event GAF_EVT_BAP_BC_DELEG_BOND_DATA
    gaf_bap_bc_deleg_bond_data_ind_t bc_deleg_bond_data;
    /// Param of event GAF_EVT_BAP_BC_DELEG_REMOTE_SCAN
    gaf_bap_bc_deleg_remote_scan_ind_t bc_deleg_remote_scan;

    /// Param of event GAF_EVT_BAP_BC_DELEG_SOURCE_ADD_REQ
    gaf_bap_bc_deleg_source_add_req_t bc_deleg_source_add;
    /// Param of event GAF_EVT_BAP_BC_DELEG_SOURCE_UPDATE_REQ
    gaf_bap_bc_deleg_source_update_req_t bc_deleg_source_update;
    /// Param of event GAF_EVT_BAP_BC_DELEG_SOURCE_REMOVE_REQ
    gaf_bap_bc_deleg_source_remove_req_t bc_deleg_source_remove;
    
    /// Param of event GAF_BAP_BC_SCAN_PA_SYNCHRONIZE_REQ
    gaf_bap_bc_scan_pa_synchronize_req_ind_t bc_scan_pa_synchronize_req;
    /// Param of event GAF_BAP_BC_SCAN_PA_TERMINATE_REQ
    gaf_bap_bc_scan_pa_terminate_req_ind_t bc_scan_pa_terminate_req;

    /// Param of event GAF_BAP_BC_SRC_CMD_CMP
    gaf_bap_bc_src_cmd_cmp_t bc_src_cmd_cmp;
    /// Param of event GAF_BAP_BC_SINK_CMD_CMP
    gaf_bap_bc_sink_cmd_cmp_t bc_sink_cmd_cmp;
    /// Param of event GAF_BAP_BC_SCAN_CMD_CMP
    gaf_bap_bc_scan_cmd_cmp_t bc_scan_cmd_cmp;
    /// Param of event GAF_BAP_BC_DELEG_CMD_CMP
    gaf_bap_bc_deleg_cmd_cmp_t bc_deleg_cmd_cmp;
    /// Param of event GAF_EVT_BAP_BC_SRC_SEND_ISO_CMP
    gaf_uc_bap_bc_send_iso_cmp_t bc_src_send_iso_cmp;
    
    /// Param of event GAF_BAP_UC_CAPA_CLI_BOND_DATA
    gaf_bap_uc_capa_cli_bond_data_ind_t capa_cli_bond_data;
    /// Param of event GAF_BAP_UC_CAPA_CLI_RECORD
    gaf_bap_uc_capa_cli_record_ind_t capa_cli_record;
    /// Param of event GAF_BAP_UC_CAPA_CLI_CONTEXT
    gaf_bap_uc_capa_cli_context_ind_t capa_cli_context;
    /// Param of event GAF_BAP_UC_CAPA_CLI_LOCATION
    gaf_bap_uc_capa_cli_location_ind_t capa_cli_location;
    /// Param of event GAF_BAP_UC_CAPA_CLI_SVC_CHANGED
    gaf_bap_uc_capa_cli_svc_changed_ind_t capa_cli_svc_changed;
    
    /// Param of event GAF_BAP_UC_CAPA_SRV_BOND_DATA
    gaf_bap_uc_capa_srv_bond_data_ind_t capa_srv_bond_data;
    /// Param of event GAF_BAP_UC_CAPA_SRV_LOCATION
    gaf_bap_uc_capa_srv_location_ind_t capa_srv_location;

    /// Param of event GAF_BAP_UC_ASCS_CLI_BOND_DATA
    gaf_bap_uc_ascs_cli_bond_data_ind_t uc_ascs_cli_bond_data;
    /// Param of event GAF_BAP_UC_ASCS_CLI_CIS_STATE
    gaf_bap_uc_ascs_cis_state_ind_t uc_ascs_cli_cis_state;
    /// Param of event GAF_BAP_UC_ASCS_CLI_STATE_EMPTY
    gaf_bap_uc_ascs_cli_state_empty_ind_t uc_ascs_cli_state_empty;
    /// Param of event GAF_BAP_UC_ASCS_CLI_STATE_CODEC
    gaf_bap_uc_ascs_cli_state_codec_ind_t uc_ascs_cli_state_codec;
    /// Param of event GAF_BAP_UC_ASCS_CLI_STATE_QOS
    gaf_bap_uc_ascs_cli_state_qos_ind_t uc_ascs_cli_state_qos;
    /// Param of event GAF_BAP_UC_ASCS_CLI_STATE_METADATA
    gaf_bap_uc_ascs_cli_state_metadata_ind_t uc_ascs_cli_state_metadata;
    /// Param of event GAF_BAP_UC_ASCS_CLI_ERROR
    gaf_bap_uc_ascs_cli_error_ind_t uc_ascs_cli_error;
    /// Param of event GAF_BAP_UC_ASCS_CLI_SVC_CHANGED
    gaf_bap_uc_ascs_cli_svc_changed_ind_t uc_ascs_cli_svc_changed;
    /// Param of event GAF_BAP_UC_ASCS_CLI_ISO_DATA
    gaf_bap_uc_iso_data_t uc_ascs_cli_iso_data;
    /// Param of event GAF_EVT_BAP_UC_ASCS_CLI_SEND_ISO_CMP
    gaf_bap_uc_ascs_send_iso_cmp_t uc_ascs_cli_send_iso_cmp;

    /// Param of event GAF_BAP_UC_ASCS_SRV_BOND_DATA
    gaf_bap_uc_ascs_srv_bond_data_ind_t uc_ascs_srv_bond_data;
    /// Param of event GAF_BAP_UC_ASCS_SRV_ASE_STATE
    gaf_bap_uc_ascs_srv_ase_state_ind_t uc_ascs_srv_ase_state;
    /// Param of event GAF_BAP_UC_ASCS_SRV_CIS_STATE
    gaf_bap_uc_ascs_cis_state_ind_t uc_ascs_srv_cis_state;
    /// Param of event GAF_BAP_UC_ASCS_SRV_ISO_DATA
    gaf_bap_uc_iso_data_t uc_ascs_srv_iso_data;
    /// Param of event GAF_EVT_BAP_UC_ASCS_SRV_SEND_ISO_CMP
    gaf_bap_uc_ascs_send_iso_cmp_t uc_ascs_srv_send_iso_cmp;

    /// Param of event GAF_BAP_UC_ASCS_SRV_CFG_CODEC_REQ
    gaf_bap_uc_ascs_srv_configure_codec_req_ind_t uc_ascs_srv_cfg_codec_req;
    /// Param of event GAF_BAP_UC_ASCS_SRV_ASE_ENABLE_REQ
    gaf_bap_uc_ascs_srv_enable_req_ind_t uc_ascs_srv_aes_enable_req;
    /// Param of event GAF_BAP_UC_ASCS_SRV_UPDATE_METADATA_REQ
    gaf_bap_uc_ascs_srv_update_metadata_req_ind_t uc_ascs_srv_update_metadata_req;
    /// Param of event GAF_BAP_UC_ASCS_SRV_ASE_RELEASE_REQ
    gaf_bap_uc_ascs_srv_release_req_ind_t uc_ascs_srv_ase_release_req;

    /// Param of event GAF_BAP_UC_CAPA_CLI_CMD_CMP
    gaf_bap_uc_capa_cli_cmd_cmp_t capa_cli_cmd_cmp;
    /// Param of event GAF_BAP_UC_CAPA_SRV_cmd_CMP
    gaf_bap_uc_capa_srv_cmd_cmp_t capa_srv_cmd_cmp;
    /// Param of event GAF_BAP_UC_ASCS_CLI_CMD_CMP
    gaf_bap_uc_ascs_cli_cmd_cmp_t uc_ascs_cli_cmd_cmp;
    /// Param of event GAF_BAP_UC_ASCS_SRV_CMD_CMP
    gaf_bap_uc_ascs_srv_cmd_cmp_t uc_ascs_srv_cmd_cmp;
} gaf_bap_callback_param_t;

typedef struct gaf_cap_csism_add_cmp {
    /// Status
    uint16_t status;
    /// rsi
    uint8_t rsi[6];
} gaf_cap_csism_add_cmp_t;

typedef struct gaf_cap_callback_param {
    union {
        gaf_cap_csism_add_cmp_t csism_add_cmp;
        // Other profile callback param can be added here
    } p;
} gaf_cap_callback_param_t;

typedef union _gaf_callback_param {
    uint16_t status;

    /// Param of BAP profile
    gaf_bap_callback_param_t bap;

    /// Param of media control profile
    gaf_mcc_callback_param_t mcc;

    /// Param of object transfer profile
    gaf_otc_callback_param_t otc;

    /// param of common audio profile
    gaf_cap_callback_param_t cap;

    /// Param of VCS profile
    gaf_vcs_callback_param_t vcs;

    struct {
        uint16_t msg_type;
        uint16_t cmd_code;
        uint16_t status;
    } unhandled_msg;
} gaf_callback_param_t;

typedef void (*gaf_callback_t)(uint8_t event, gaf_callback_param_t *param);

// *******************************************************************************************
// ------------------------------------------------------------------------------
// -------------------- GAF Callback Parameter Defines END ----------------------
// ------------------------------------------------------------------------------
// *******************************************************************************************

/*
 * @fn          gaf_cfg
 *
 * @brief       Used to initialize the configuration of the GAF layer
 *
 * @param[in]   cb : Application layer callback function, defined in application layer.
 * @param[in]   param : Configuration of the GAF layer
 * 
 * @return      @ref ble_api_err_t
 */
void gaf_cfg(gaf_callback_t cb, gaf_configure_param_t *param);

/*
 * @fn          gaf_bap_uc_capa_cli_cmd
 *
 * @brief       Used to discover the PACS(Published Audio Capabilities Service) and control the Location of the UC server
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_uc_capa_cli_cmd(gaf_bap_uc_capa_cli_cmd_t const* p_cmd);

/*
 * @fn          gaf_bap_uc_capa_srv_cmd
 *
 * @brief       Used to control local PACS(Published Audio Capabilities Service)
 *
 * @param[in]   p_cmd : param of request
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_uc_capa_srv_cmd(gaf_bap_uc_capa_srv_cmd_t const* p_cmd);


/*
 * @fn          gaf_bap_uc_ascs_cli_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_uc_ascs_cli_cmd_code)
 *
 * @param[in]   p_cmd : param of request
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_uc_ascs_cli_cmd(gaf_bap_uc_ascs_cli_cmd_t const* p_cmd);

/*
 * @fn          gaf_bap_uc_ascs_srv_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_uc_ascs_srv_cmd_code)
 *
 * @param[in]   p_cmd : param of request
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_uc_ascs_srv_cmd(gaf_bap_uc_ascs_srv_cmd_t const* p_cmd);

/*
 * @fn          gaf_bap_uc_ascs_srv_cfm
 *
 * @brief       Used to confirm the operation of UC client on local ASEs
 *
 * @param[in]   p_cmd : param of confirm
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_uc_ascs_srv_cfm(gaf_bap_uc_ascs_srv_cfm_t const* p_cfm);

/*
 * @fn          gaf_bap_uc_srv_send_iso_data
 *
 * @brief       Used to send data to remote device via established CIS channel when working
 *              as server.
 *
 * @param[in]   p_cmd : param of iso data
 */
void gaf_bap_uc_srv_send_iso_data(gaf_bap_uc_iso_data_t const* p_cmd);

/*
 * @fn          gaf_bap_uc_cli_send_iso_data
 *
 * @brief       Used to send data to remote device via established CIS channel when working
 *              as client.
 *
 * @param[in]   p_cmd : param of iso data
 */
void gaf_bap_uc_cli_send_iso_data(gaf_bap_uc_iso_data_t const* p_cmd);

/*
 * @fn          gaf_bap_bc_src_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_src_cmd_code)
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_src_cmd(gaf_bap_bc_src_cmd_t const *p_cmd);

/*
 * @fn          gaf_bap_bc_sink_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_sink_cmd_code)
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_sink_cmd(gaf_bap_bc_sink_cmd_t const *p_cmd);

/*
 * @fn          gaf_bap_bc_sink_cfm
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_sink_cfm_code)
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_sink_cfm(gaf_bap_bc_sink_cfm_t const *p_cfm);

/*
 * @fn          gaf_bap_bc_scan_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_scan_cmd_code)
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_scan_cmd(gaf_bap_bc_scan_cmd_t const *p_cmd);

/*
 * @fn          gaf_bap_bc_scan_cfm
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_scan_cfm_code)
 *
 * @param[in]   p_cmd : param of confirm
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_scan_cfm(gaf_bap_bc_scan_cfm_t const *p_cfm);

/*
 * @fn          gaf_bap_bc_src_send_data
 *
 * @brief       Used to broad data via BIS channel.
 *
 * @param[in]   p_cmd : param of iso data
 */
void gaf_bap_bc_src_send_data(gaf_bap_bc_iso_data_t const *p_cmd);

/*
 * @fn          gaf_cas_cfg
 *
 * @brief       Used to initialize the configuration of common audio service as server
 *
 * @param[in]   include_csis : whether to include the CSIS instance that identifies the
 *                             Coordinated Set as an included service.
 *                             true - include CSIS in CAS
 *                             false - do not include CSIS in CAS
 */
void gaf_cas_cfg(bool include_csis);

/*
 * @fn          gaf_csism_cfg
 *
 * @brief       Used to initialize the configuration of coordinated set audio service as server
 */
void gaf_csism_cfg(void);

/*
 * @fn          gaf_csism_add
 *
 * @brief       Used to add settings to configured coordinated set
 *
 * @param[in]   nb : number of devices belong to the same set, the value should be in the range of [2, 8]
 * @param[in]   rank : rank of the device in the set, the value should be in the range of [1, 8]
 * @param[in]   sirk : pointer to the SIRK value of the coordinated set, which is used to identify the set 
 *                     and should be the same among devices in the same set.
 */
void gaf_csism_add(uint8_t nb, uint8_t rank, const uint8_t *sirk);

/*
 * @fn          gaf_bap_bc_deleg_cmd
 *
 * @brief       Used to execute requests in the enumeration table(@see enum gaf_bap_bc_deleg_cmd_code)
 *
 * @param[in]   p_cmd : param of command
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_deleg_cmd(gaf_bap_bc_deleg_cmd_t const *p_cmd);

/*
 * @fn          gaf_bap_bc_deleg_cfm
 *
 * @brief       Used to confirm the operation from remote BC assistant
 *
 * @param[in]   p_cmd : param of confirm
 * 
 * @return      @ref ble_api_err_t
 */
ble_api_err_t gaf_bap_bc_deleg_cfm(gaf_bap_bc_deleg_cfm_t const *p_cfm);

#endif  // _GAF_API_H

