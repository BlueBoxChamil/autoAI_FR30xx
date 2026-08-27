cmake_minimum_required(VERSION 3.10)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR cortex-m33)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP arm-none-eabi-objdump)
set(CMAKE_SIZE arm-none-eabi-size)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(Project LANGUAGES C ASM)

set(TOP_DIR ${CMAKE_CURRENT_SOURCE_DIR})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/output)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/output)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/output)

set(SRC_FILES
    ${TOP_DIR}/components/drivers/device/fr30xx/system_fr30xx.c
    ${TOP_DIR}/components/drivers/device/fr30xx/trim_fr30xx.c
    ${TOP_DIR}/components/drivers/device/fr30xx/gcc/syscalls.c
    ${TOP_DIR}/components/drivers/device/fr30xx/gcc/sysmem.c
    ${TOP_DIR}/components/drivers/device/fr30xx/gcc/startup_fr30xx.S
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_cali.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_efuse.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_flash.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_frspim.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_gpio.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_pmu.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_qspi.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_uart.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_trng.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_psd_dac.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_i2s.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_ipc.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_pdm.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_saradc.c
    ${TOP_DIR}/components/drivers/peripheral/Src/driver_pmu_iwdt.c
    ${TOP_DIR}/components/drivers/bsp/psram/driver_psram.c
    ${TOP_DIR}/components/modules/common/src/co_list.c
    ${TOP_DIR}/components/modules/common/src/co_log.c
    ${TOP_DIR}/components/modules/common/src/co_util.c
    ${TOP_DIR}/components/modules/crc/crc32.c
    ${TOP_DIR}/components/modules/FlashDB/flashdb/src/fdb.c
    ${TOP_DIR}/components/modules/FlashDB/flashdb/src/fdb_kvdb.c
    ${TOP_DIR}/components/modules/FlashDB/flashdb/src/fdb_utils.c
    ${TOP_DIR}/components/modules/FlashDB/port/fal/src/fal.c
    ${TOP_DIR}/components/modules/FlashDB/port/fal/src/fal_flash.c
    ${TOP_DIR}/components/modules/FlashDB/port/fal/src/fal_partition.c
    ${TOP_DIR}/components/modules/FreeRTOS/portable/ARMv8M/non_secure/portable/GCC/ARM_CM33_NTZ/portasm.c
    ${TOP_DIR}/components/modules/FreeRTOS/portable/ARMv8M/non_secure/port.c
    ${TOP_DIR}/components/modules/FreeRTOS/portable/MemMang/heap_6.c
    ${TOP_DIR}/components/modules/FreeRTOS/croutine.c
    ${TOP_DIR}/components/modules/FreeRTOS/event_groups.c
    ${TOP_DIR}/components/modules/FreeRTOS/freertos_sleep.c
    ${TOP_DIR}/components/modules/FreeRTOS/list.c
    ${TOP_DIR}/components/modules/FreeRTOS/queue.c
    ${TOP_DIR}/components/modules/FreeRTOS/stream_buffer.c
    ${TOP_DIR}/components/modules/FreeRTOS/tasks.c
    ${TOP_DIR}/components/modules/FreeRTOS/timers.c
    ${TOP_DIR}/components/modules/FreeRTOS/cpu_context_gcc.S
    ${TOP_DIR}/components/modules/heap/heap.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/autoip.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/dhcp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/etharp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/icmp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/igmp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/ip4.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/ip4_addr.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv4/ip4_frag.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/dhcp6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/ethip6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/icmp6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/inet6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/ip6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/ip6_addr.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/ip6_frag.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/mld6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ipv6/nd6.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/altcp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/altcp_alloc.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/altcp_tcp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/def.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/dns.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/inet_chksum.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/init.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/ip.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/mem.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/memp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/netif.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/pbuf.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/raw.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/stats.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/sys.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/tcp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/tcp_in.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/tcp_out.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/timeouts.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/core/udp.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/api_lib.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/api_msg.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/err.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/if_api.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/netbuf.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/netdb.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/netifapi.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/sockets.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/api/tcpip.c
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/netif/ethernet.c
    ${TOP_DIR}/examples/common/btdm/SWD.c
    ${TOP_DIR}/examples/common/btdm/btdm_mem.c
    ${TOP_DIR}/examples/common/btdm/controller.c
    ${TOP_DIR}/examples/common/btdm/host.c
    ${TOP_DIR}/examples/common/flashdb/fal_flash_port.c
    ${TOP_DIR}/examples/common/flashdb/fdb_app.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_at.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_ble.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_bt.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_btdm.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_hid_sdp.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_task.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_audio.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/app_rpmsg.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/mp3_sample.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/msbc_sample.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/sbc_sample.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/user_bt.c
    ${TOP_DIR}/examples/application/btdm_audio/Src/main.c
    ${TOP_DIR}/examples/common/lwip_port/ethernetif.c
    ${TOP_DIR}/examples/common/lwip_port/sys_arch.c
    ${TOP_DIR}/examples/common/btdm/profile/ble_simple_gatt/simple_gatt_service.c
    ${TOP_DIR}/examples/common/btdm/profile/ble_hid/hid_service.c
    ${TOP_DIR}/examples/common/btdm/profile/ble_ANCS_AMCS/AMS_client.c
    ${TOP_DIR}/examples/common/btdm/profile/ble_ANCS_AMCS/ANCS_AMS_client.c
    ${TOP_DIR}/examples/common/btdm/controller_code.s
    ${TOP_DIR}/examples/common/btdm/controller_code_revc.c
    ${TOP_DIR}/examples/common/dsp/dsp_code_rom.s
    ${TOP_DIR}/examples/common/dsp/dsp_code_rom.c
    ${TOP_DIR}/components/modules/audio/audio_a2dp_sink.c
    ${TOP_DIR}/components/modules/audio/audio_a2dp_source.c
    ${TOP_DIR}/components/modules/audio/audio_decoder.c
    ${TOP_DIR}/components/modules/audio/audio_encoder.c
    ${TOP_DIR}/components/modules/audio/audio_hw.c
    ${TOP_DIR}/components/modules/audio/audio_rpmsg.c
    ${TOP_DIR}/components/modules/audio/audio_scene.c
    ${TOP_DIR}/components/modules/audio/audio_sco.c
    ${TOP_DIR}/components/modules/audio/local_playback.c
    ${TOP_DIR}/components/modules/audio/loopback.c
    ${TOP_DIR}/components/modules/audio/recorder.c
    ${TOP_DIR}/components/modules/audio/voice_recognize.c
    ${TOP_DIR}/components/modules/audio/resample/resample.c
    ${TOP_DIR}/components/modules/audio/codec/codec.c
    ${TOP_DIR}/components/modules/audio/algorithm/algorithm.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/rpmsg.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/rpmsg_lite.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/rpmsg_ns.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/rpmsg_queue.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/common/llist.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/virtio/virtqueue.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/porting/environment/rpmsg_env_freertos.c
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/rpmsg_lite/porting/platform/fr30xx_cm33/rpmsg_platform.c
    ${TOP_DIR}/components/modules/dsp/dsp.c
    ${TOP_DIR}/components/modules/dsp/dsp_mem.c
    ${TOP_DIR}/components/modules/ext_flash_program/ext_flash_program.c
)

set(INC_PATH
    ${TOP_DIR}/components/btdm/include
    ${TOP_DIR}/components/drivers/cmsis
    ${TOP_DIR}/components/drivers/device
    ${TOP_DIR}/components/drivers/device/fr30xx
    ${TOP_DIR}/components/drivers/peripheral/Inc
    ${TOP_DIR}/components/modules/common/include
    ${TOP_DIR}/components/modules/crc
    ${TOP_DIR}/components/modules/FlashDB/flashdb/inc
    ${TOP_DIR}/components/modules/FlashDB/port/fal/inc
    ${TOP_DIR}/components/modules/FreeRTOS/include
    ${TOP_DIR}/components/modules/FreeRTOS/portable/ARMv8M/non_secure
    ${TOP_DIR}/components/modules/FreeRTOS/portable/ARMv8M/non_secure/portable/GCC/ARM_CM33_NTZ
    ${TOP_DIR}/components/modules/heap
    ${TOP_DIR}/components/modules/lwip-STABLE-2_1_3_RELEASE/src/include
    ${TOP_DIR}/components/modules/audio
    ${TOP_DIR}/components/modules/audio/codec
    ${TOP_DIR}/components/modules/audio/resample
    ${TOP_DIR}/components/modules/audio/algorithm
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/include
    ${TOP_DIR}/components/modules/rpmsg-lite/lib/include/platform/fr30xx_m33
    ${TOP_DIR}/components/modules/dsp
    ${TOP_DIR}/components/modules/ext_flash_program
    ${TOP_DIR}/examples/common/btdm
    ${TOP_DIR}/examples/common/btdm/profile/ble_simple_gatt
    ${TOP_DIR}/examples/common/btdm/profile/ble_hid
    ${TOP_DIR}/examples/common/btdm/profile/ble_ANCS_AMCS
    ${TOP_DIR}/examples/common/flashdb
    ${TOP_DIR}/examples/application/btdm_audio/Inc
    ${TOP_DIR}/examples/application/btdm_audio/Src
    ${TOP_DIR}/examples/common/lwip_port
    ${TOP_DIR}/examples/common/lwip_port/arch
    ${TOP_DIR}/examples/common/dsp
)

add_executable(Project ${SRC_FILES})

set_target_properties(Project PROPERTIES
    OUTPUT_NAME "Project.elf"
    LINK_DEPENDS "${TOP_DIR}/components/tools/gcc/ldscript.ld"
)

target_include_directories(Project PRIVATE ${INC_PATH})

target_compile_options(Project PRIVATE
    -mcpu=cortex-m33
    -mthumb
    -mfloat-abi=hard
    -Os
    -fmessage-length=0
    -fsigned-char
    -ffunction-sections
    -fdata-sections
    -g3
    -std=gnu11
    -I${TOP_DIR}/examples/common/btdm
    -I${TOP_DIR}/examples/common/dsp
)

target_link_options(Project PRIVATE
    -mcpu=cortex-m33
    -mthumb
    -mfloat-abi=hard
    -O2
    -fmessage-length=0
    -fsigned-char
    -ffunction-sections
    -fdata-sections
    -g3
    -Wl,--gc-sections
    --specs=nano.specs
    --specs=nosys.specs
    -T${TOP_DIR}/components/tools/gcc/ldscript.ld
    -Wl,-Map=${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Project.map
)

target_link_libraries(Project PRIVATE ${TOP_DIR}/components/btdm/libbtdm_host.a m)

add_custom_command(TARGET Project POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary -S $<TARGET_FILE:Project> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Project.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex -S $<TARGET_FILE:Project> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Project.hex
    COMMAND ${CMAKE_OBJDUMP} --source --all-headers --demangle --line-numbers --wide $<TARGET_FILE:Project> > ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Project.lst
    COMMAND python ${TOP_DIR}/components/tools/post_process.py Project ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:Project>
    COMMENT "Generating bin/hex/lst/burn..."
)
