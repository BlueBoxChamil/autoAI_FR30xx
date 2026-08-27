/**
 * Copyright (c) 2026, Freqchip
 *
 * All rights reserved.
 */

#ifndef HOGP_ISO_API_H
#define HOGP_ISO_API_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief HOGP ISO abstraction layer.
 *
 * This layer wraps IAP for HOGP use and hides all IAP types from upper modules.
 */
/*
 * MACROS
 */
/// Codec ID length used by HOGP ISO wrapper.
#define HOGP_ISO_CODEC_ID_LEN (5)

/*
 * STATUS CODES
 */
enum hogp_iso_status
{
    /// Operation succeeds.
    HOGP_ISO_STATUS_OK = 0,
    HOGP_ISO_STATUS_INVALID_PARAM = 0x1001,
    HOGP_ISO_STATUS_COMMAND_DISALLOWED = 0x1002,
    HOGP_ISO_STATUS_INSUFFICIENT_RESOURCES = 0x1003,
    HOGP_ISO_STATUS_STREAM_NOT_FOUND = 0x1004,
    HOGP_ISO_STATUS_GROUP_NOT_FOUND = 0x1005,
    HOGP_ISO_STATUS_LL_ERROR = 0x1006,
    HOGP_ISO_STATUS_BUSY = 0x1007,
    HOGP_ISO_STATUS_NO_GROUP_AVAILABLE = 0x1008,
    HOGP_ISO_STATUS_NO_STREAM_AVAILABLE = 0x1009,
    HOGP_ISO_STATUS_GROUP_ALREADY_EXISTS = 0x100A,
    HOGP_ISO_STATUS_UNEXPECTED_ERROR = 0x100B,
    HOGP_ISO_STATUS_UNKNOWN_REQUEST = 0x100C,
    HOGP_ISO_STATUS_UNKNOWN_COMMAND = 0x100D,
    HOGP_ISO_STATUS_CANCELLED = 0x100E,
    HOGP_ISO_STATUS_SYNC_LOST = 0x100F,
    HOGP_ISO_STATUS_INTF_EXISTS = 0x1010,
    HOGP_ISO_STATUS_NO_INTF_AVAILABLE = 0x1011,
    HOGP_ISO_STATUS_UNKNOWN_INTERFACE = 0x1012,
    HOGP_ISO_STATUS_STREAM_NOT_ENABLED = 0x1013,
    HOGP_ISO_STATUS_DP_SETUP = 0x1014,
    HOGP_ISO_STATUS_DP_NOT_SETUP = 0x1015,
    HOGP_ISO_STATUS_DP_NOT_CONFIGURED = 0x1016,
};

/*
 * ENUMS
 */
enum hogp_iso_cmd_code
{
    /// Unknown command mapping.
    HOGP_ISO_CMD_UNKNOWN = 0xFFFF,
    HOGP_ISO_CMD_GET_QUALITY = 0,
    HOGP_ISO_CMD_GET_TX_SYNC,
    HOGP_ISO_CMD_GROUP_UPDATE,
    HOGP_ISO_CMD_STREAM_ENABLE,
    HOGP_ISO_CMD_STREAM_DISABLE,
    HOGP_ISO_CMD_GROUP_REMOVE,
    HOGP_ISO_CMD_DP_VS_SET_TRIGGER,
};

enum hogp_iso_direction
{
    /// Host to controller.
    HOGP_ISO_DIRECTION_INPUT = 0,
    /// Controller to host.
    HOGP_ISO_DIRECTION_OUTPUT,
    HOGP_ISO_DIRECTION_MAX,
};

enum hogp_iso_direction_bf
{
    HOGP_ISO_DIRECTION_IN_BIT = 0x01,
    HOGP_ISO_DIRECTION_OUT_BIT = 0x02,
    HOGP_ISO_DIRECTION_BOTH = HOGP_ISO_DIRECTION_IN_BIT | HOGP_ISO_DIRECTION_OUT_BIT,
};

enum hogp_iso_dp_update
{
    /// Data path setup result.
    HOGP_ISO_DP_UPDATE_SETUP = 0,
    /// Data path remove result.
    HOGP_ISO_DP_UPDATE_REMOVE,
};

enum hogp_iso_datapath_id
{
    HOGP_ISO_DP_ID_HCI = 0x00,
    HOGP_ISO_DP_ID_ISO_OVER_HCI = 0xF0,
    HOGP_ISO_DP_ID_ISO_PAYLOAD_GENERATOR = 0xF2,
    HOGP_ISO_DP_ID_DISABLED = 0xFF,
};

enum hogp_iso_reason
{
    HOGP_ISO_REASON_UPPER_REQUEST = 0,
    HOGP_ISO_REASON_PEER_REQUEST,
    HOGP_ISO_REASON_SYNC_LOST,
    HOGP_ISO_REASON_MIC_ERROR,
};

/*
 * TYPE DEFINITIONS
 */
typedef struct hogp_iso_group_param
{
    /// SDU interval in us, master -> slave.
    uint32_t sdu_intv_m2s_us;
    /// SDU interval in us, slave -> master.
    uint32_t sdu_intv_s2m_us;
    /// Packing mode.
    uint8_t packing;
    /// Framing mode.
    uint8_t framing;
    /// Sleep clock accuracy.
    uint8_t sca;
    /// Transport latency in ms, master -> slave.
    uint16_t tlatency_m2s_ms;
    /// Transport latency in ms, slave -> master.
    uint16_t tlatency_s2m_ms;
    /// Note: tlatency fields are ignored when using test CIG params.
    /// Flush timeout in ms, master -> slave (test params).
    uint16_t ft_m2s_ms;
    /// Flush timeout in ms, slave -> master (test params).
    uint16_t ft_s2m_ms;
    /// ISO interval, units of 1.25ms, range from 0x4 (5ms) to 0xc80 (4s) (test params).
    uint16_t iso_intv;
} hogp_iso_group_param_t;

typedef struct hogp_iso_stream_param
{
    /// Max SDU size, master -> slave.
    uint16_t max_sdu_m2s;
    /// Max SDU size, slave -> master.
    uint16_t max_sdu_s2m;
    /// PHY, master -> slave.
    uint8_t phy_m2s;
    /// PHY, slave -> master.
    uint8_t phy_s2m;
    /// Retransmission number, master -> slave.
    uint8_t rtn_m2s;
    /// Retransmission number, slave -> master.
    uint8_t rtn_s2m;
    /// Note: rtn fields are ignored when using test CIG params.
    /// Max PDU size, master -> slave (test params).
    uint8_t max_pdu_m2s;
    /// Max PDU size, slave -> master (test params).
    uint8_t max_pdu_s2m;
    /// Burst number, master -> slave (test params).
    uint8_t bn_m2s;
    /// Burst number, slave -> master (test params).
    uint8_t bn_s2m;
    /// Number of subevents (test params).
    uint8_t nse;
} hogp_iso_stream_param_t;

typedef struct hogp_iso_group_cfg
{
    uint32_t sync_delay_us;
    uint32_t tlatency_m2s_us;
    uint32_t tlatency_s2m_us;
    uint16_t iso_interval;
} hogp_iso_group_cfg_t;

typedef struct hogp_iso_stream_cfg
{
    uint32_t sync_delay_us;
    uint8_t phy_m2s;
    uint8_t phy_s2m;
    uint8_t nse;
    uint8_t bn_m2s;
    uint8_t bn_s2m;
    uint8_t ft_m2s;
    uint8_t ft_s2m;
    uint16_t max_pdu_m2s;
    uint16_t max_pdu_s2m;
} hogp_iso_stream_cfg_t;

typedef struct hogp_iso_datapath_cfg
{
    /// Controller delay in us.
    uint32_t ctl_delay_us;
    /// Codec ID.
    uint8_t codec_id[HOGP_ISO_CODEC_ID_LEN];
    /// Data path identifier.
    uint8_t dp_id;
    /// Codec configuration length.
    uint8_t cfg_len;
    /// Additional codec configuration length.
    uint8_t add_cfg_len;
    /// Codec configuration payload.
    const uint8_t *p_cfg;
    /// Additional codec configuration payload.
    const uint8_t *p_add_cfg;
} hogp_iso_datapath_cfg_t;

typedef void (*hogp_iso_cmp_evt_cb_t)(uint16_t cmd_code, uint16_t status, uint8_t group_lid, uint8_t stream_lid);
typedef void (*hogp_iso_stream_enabled_cb_t)(uint8_t group_lid, uint8_t stream_lid,
                                             const hogp_iso_group_cfg_t *p_group_cfg,
                                             const hogp_iso_stream_cfg_t *p_stream_cfg);
typedef void (*hogp_iso_stream_disabled_cb_t)(uint8_t stream_lid, uint8_t reason);
typedef void (*hogp_iso_dp_update_cb_t)(uint8_t group_lid, uint8_t stream_lid, uint8_t dp_update,
                                        uint8_t direction, uint16_t status);
typedef void (*hogp_iso_rx_data_cb_t)(uint8_t stream_lid, bool ts_exist, uint32_t ts, uint16_t sdu_seq,
                                      uint16_t length, uint8_t *buffer, uint8_t pkt_status);
typedef void (*hogp_iso_quality_cb_t)(uint16_t status, uint8_t stream_lid,
                                      uint32_t tx_unacked_packets, uint32_t tx_flushed_packets,
                                      uint32_t tx_last_subevent_packets, uint32_t retransmitted_packets,
                                      uint32_t crc_error_packets, uint32_t rx_unreceived_packets,
                                      uint32_t duplicate_packets);
typedef void (*hogp_iso_tx_sync_cb_t)(uint16_t status, uint8_t group_lid, uint8_t stream_lid,
                                      uint16_t pkt_seq_nb, uint32_t time_stamp, uint32_t time_offset);
typedef void (*hogp_iso_err_cb_t)(uint8_t stream_lid, uint8_t reason);

typedef struct hogp_iso_cb
{
    /// Command completion callback.
    hogp_iso_cmp_evt_cb_t cb_cmp_evt;
    /// Stream established callback.
    hogp_iso_stream_enabled_cb_t cb_stream_enabled;
    /// Stream disabled callback.
    hogp_iso_stream_disabled_cb_t cb_stream_disabled;
    /// Data path setup/remove callback.
    hogp_iso_dp_update_cb_t cb_dp_update;
    /// ISO RX data callback.
    hogp_iso_rx_data_cb_t cb_rx_data;
    /// Link quality callback.
    hogp_iso_quality_cb_t cb_quality;
    /// TX sync callback.
    hogp_iso_tx_sync_cb_t cb_tx_sync;
    /// Error callback.
    hogp_iso_err_cb_t cb_err;
} hogp_iso_cb_t;

/*
 * API
 */
/**
 * @brief Initialize HOGP ISO wrapper and register one IAP interface.
 *
 * @param[in] p_cb          Callback table. Can be NULL.
 * @param[out] p_intf_lid   Returned interface id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_init(const hogp_iso_cb_t *p_cb, uint8_t *p_intf_lid);

/**
 * @brief Get current interface id.
 *
 * @param[out] p_intf_lid   Returned interface id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_get_intf_lid(uint8_t *p_intf_lid);

/**
 * @brief Create one CIS group using test CIG parameters, used for Master role.
 *
 * @param[in] p_group_param Group QoS parameters.
 * @param[in] cig_id        CIG ID.
 * @param[out] p_group_lid  Returned group local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_create_group(const hogp_iso_group_param_t *p_group_param, uint8_t cig_id, uint8_t *p_group_lid);

/**
 * @brief Configure one stream using test CIS parameters, used for Master role.
 *
 * @param[in] group_lid      Group local id.
 * @param[in] p_stream_param Stream QoS parameters.
 * @param[in] cis_id         CIS ID.
 * @param[out] p_stream_lid  Returned stream local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_config_stream(uint8_t group_lid, const hogp_iso_stream_param_t *p_stream_param,
                                uint8_t cis_id, uint8_t *p_stream_lid);

/**
 * @brief Prepare one stream for peer initiated CIS request, used for Slave role.
 *
 * @param[in] cig_id         CIG ID.
 * @param[in] cis_id         CIS ID.
 * @param[in] con_lid        ACL connection local id.
 * @param[out] p_group_lid   Returned group local id.
 * @param[out] p_stream_lid  Returned stream local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_prepare_stream(uint8_t cig_id, uint8_t cis_id, uint8_t con_lid,
                                 uint8_t *p_group_lid, uint8_t *p_stream_lid);

/**
 * @brief Bind one stream to ACL connection, used for Master role.
 *
 * @param[in] stream_lid Stream local id.
 * @param[in] con_lid    ACL connection local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_bind_stream(uint8_t stream_lid, uint8_t con_lid);

/**
 * @brief Release configured stream, used for Master role.
 *
 * @param[in] group_lid Group local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_release_stream(uint8_t stream_lid);

/**
 * @brief Remove created group, used for Master role.
 *
 * @param[in] group_lid Group local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_remove_group(uint8_t group_lid);

/*
 * @brief Update group parameters on controller. Only parameters related to established streams can be updated.
 *        An cb_cmp_evt with cmd_code = HOGP_ISO_CMD_GROUP_UPDATE will be triggered when update completes, 
 *        regardless of success or failure.
 *        User can call hogp_iso_enable_group after receiving the callback to trigger stream enable if update 
 *        succeeds.
 * 
 * @param[in] group_lid Group local id.
 * 
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_update_group(uint8_t group_lid);

/*
 * @brief Trigger stream enable.
 *
 * @param[in] group_lid Group local id.
 *
 * @return @see enum hogp_iso_status
 */
uint16_t hogp_iso_enable_group(uint8_t group_lid);

/**
 * @brief Configure one data path direction.
 *
 * The wrapper copies p_cfg / p_add_cfg to internal memory.
 * Caller does not need to keep them alive after this API returns.
 */
uint16_t hogp_iso_config_datapath(uint8_t stream_lid, uint8_t direction, const hogp_iso_datapath_cfg_t *p_dp_cfg);
/// Setup one data path direction.
uint16_t hogp_iso_setup_datapath(uint8_t stream_lid, uint8_t direction);
/// Remove one or both data path directions.
uint16_t hogp_iso_remove_datapath(uint8_t stream_lid, uint8_t direction_bf);

/// Send one SDU on ISO data path.
uint16_t hogp_iso_send_data(uint8_t stream_lid, uint16_t sdu_seq, uint16_t length, const uint8_t *p_data,
                            bool ts_exist, uint32_t ts);

#endif // HOGP_ISO_API_H
