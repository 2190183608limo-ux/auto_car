#include "openmv.h"
#include "usart.h"
#include "string.h"
#include "blueteeth.h"



static uint8_t rx_dma_buf[RX_BUF_SIZE] = {0};
static uint8_t rx_parse_buf[RX_BUF_SIZE] = {0};
static volatile uint16_t rx_parse_len = 0;
static volatile uint8_t rx_frame_flag = 0;
volatile FrameData_t rx_data = {0};

static void Open_MV_RestartRx(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&UART_HANDLE, rx_dma_buf, RX_BUF_SIZE);
    __HAL_DMA_DISABLE_IT(UART_HANDLE.hdmarx, DMA_IT_HT);
}

static void Open_MV_SendFrame(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4, uint8_t d5)
{
    uint8_t tx[FRAME_LEN] = {FRAME_HEAD1, FRAME_HEAD2, d1, d2, d3, d4, d5, FRAME_TAIL};
    HAL_UART_Transmit(&UART_HANDLE, tx, FRAME_LEN, 20);
}

static void Open_MV_SendMode(uint8_t mode)
{
    Open_MV_SendFrame(STM32_CMD_MODE, mode, 0, 0, 0);
}

static void Open_MV_AckShape(uint8_t target, uint8_t mode)
{
    Open_MV_SendFrame(STM32_CMD_ACK, target, mode, 1, 0);
}

static void Open_MV_Stop(void)
{
    Open_MV_SendFrame(STM32_CMD_STOP, 0, 0, 0, 0);
}

static void Open_MV_Init(void)
{
    memset(rx_dma_buf, 0, sizeof(rx_dma_buf));
    memset(rx_parse_buf, 0, sizeof(rx_parse_buf));
    rx_parse_len = 0;
    rx_frame_flag = 0;
    Open_MV_RestartRx();
}

static uint8_t Frame_Parse(const uint8_t *buf, uint16_t len, FrameData_t *data)
{
    if (buf == 0 || data == 0 || len < FRAME_LEN) return 1;

    for (uint16_t i = 0; i <= len - FRAME_LEN; i++)
    {
        if (buf[i] == FRAME_HEAD1 && buf[i + 1] == FRAME_HEAD2 && buf[i + 7] == FRAME_TAIL)
        {
            data->data1 = buf[i + 2];
            data->data2 = buf[i + 3];
            data->data3 = buf[i + 4];
            data->data4 = buf[i + 5];
            data->data5 = buf[i + 6];
            return 0;
        }
    }
    return 2;
}

static uint8_t Openmv_Read_data(FrameData_t *out)
{
    FrameData_t tmp;

    if (rx_frame_flag == 0) return 0;

    __disable_irq();
    uint16_t len = rx_parse_len;
    rx_frame_flag = 0;
    __enable_irq();

    if (Frame_Parse(rx_parse_buf, len, &tmp) == 0)
    {
        rx_data = tmp;
        if (out != 0) *out = tmp;
        return 1;
    }
    return 0;
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART2)
    {
        if (Size > RX_BUF_SIZE) Size = RX_BUF_SIZE;
        memcpy(rx_parse_buf, rx_dma_buf, Size);
        rx_parse_len = Size;
        rx_frame_flag = 1;
        Open_MV_RestartRx();
    }else
	if (huart->Instance == USART3)
		{
			bt_handle.bt_rx_len = Size; 
			bt_handle.bt_frame_ready = 1;
	}
}

OpenMV_Driver_t OpenMV = {
    .Init       = Open_MV_Init,
    .Restart_Rx = Open_MV_RestartRx,
    .ReadData   = Openmv_Read_data,
    .SendFrame  = Open_MV_SendFrame,
    .SendMode   = Open_MV_SendMode,
    .AckShape   = Open_MV_AckShape,
    .Stop       = Open_MV_Stop,
};
