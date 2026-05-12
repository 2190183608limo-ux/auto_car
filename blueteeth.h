#ifndef __BLUETEETH_H__
#define __BLUETEETH_H__

#include "main.h"

// 接收缓冲区大小
#define BT_RX_BUF_SIZE    128

// 蓝牙命令类型
typedef enum {
    BT_CMD_MODE = 0,       // mode:0/1/2
    BT_CMD_KP,             // kp=xx
    BT_CMD_KI,             // ki=xx
    BT_CMD_KD,             // kd=xx
    BT_CMD_UNKNOWN
} BT_CmdType;

// 蓝牙接收数据结构
typedef struct {
    uint8_t   bt_rx_buf[BT_RX_BUF_SIZE]; // DMA接收缓冲区
    uint16_t  bt_rx_len;                 // 接收到的数据长度
    uint8_t   bt_frame_ready;            // 帧接收完成标志
} BT_Handle_t;

extern BT_Handle_t bt_handle;
// ---------- 蓝牙驱动结构体封装 ----------
typedef struct {
    void (*Init)(void);
    void (*ProcessCommand)(void);
    void (*RestartRx)(void);
} Bluetooth_Driver_t;

// 全局驱动对象
extern Bluetooth_Driver_t Blueteeth;
extern volatile uint8_t g_system_mode;

#endif /* __BLUETEETH_H__ */

