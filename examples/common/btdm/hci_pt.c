#include "fr30xx.h"
#include "host.h"

#include "hci_pt.h"

/* hardware handlers */
static UART_HandleTypeDef *HCI_handle;
static UART_HandleTypeDef *user_uart_handle;
static uint8_t hci_rx_c;
static uint8_t user_rx_c;

static void hci_uart_rx_callback(UART_HandleTypeDef *handle)
{
    uart_transmit(user_uart_handle, &hci_rx_c, 1);
    uart_receive_IT(HCI_handle, &hci_rx_c, 1);
}

static void user_uart_rx_callback(UART_HandleTypeDef *handle)
{
    uart_transmit(HCI_handle, &user_rx_c, 1);
    uart_receive_IT(user_uart_handle, &user_rx_c, 1);
}

/*
 * @brief  hci_pt_start, transparent transmission between HCI and user uart, 
 *         data received on one uart will be transmitted to the other uart.
 *         Used to enable HCI test mode for completed product testing.
 * @param  at_handle: AT command uart handle
 */
void hci_pt_start(UART_HandleTypeDef *at_handle)
{
    user_uart_handle = at_handle;
    user_uart_handle->RxCpltCallback = user_uart_rx_callback;
    user_uart_handle->b_RxBusy = false;
    uart_receive_IT(user_uart_handle, &user_rx_c, 1);
    
    HCI_handle = host_hci_uart_handle_get();
    HCI_handle->RxCpltCallback  = hci_uart_rx_callback;
    HCI_handle->b_RxBusy = false;
    uart_receive_IT(HCI_handle, &hci_rx_c, 1);
}
