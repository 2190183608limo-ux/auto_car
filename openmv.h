#ifndef __OPENMV_H__
#define __OPENMV_H__

#include "main.h"
#include <stdint.h>

#define UART_HANDLE    huart2

#define FRAME_HEAD1    0xA5
#define FRAME_HEAD2    0xA6
#define FRAME_TAIL     0x5B
#define FRAME_LEN      8
#define RX_BUF_SIZE    64

#define OPENMV_CMD_SHAPE   0x10u   // OpenMV -> STM32：识别到图形
#define OPENMV_CMD_STATUS  0x11u   // OpenMV -> STM32：状态提示
#define STM32_CMD_MODE     0x20u   // STM32 -> OpenMV：设置模式
#define STM32_CMD_ACK      0x21u   // STM32 -> OpenMV：图形应答
#define STM32_CMD_STOP     0x22u   // STM32 -> OpenMV：停止

typedef enum {
    NAV_MODE_BASE_RUN = 0,  // 第一个题目：基础行进 A->C
    NAV_MODE_BASE_NAV = 1,  // 第二个题目：基础导航，固定位置识别图形
    NAV_MODE_AUTO_NAV = 2   // 第三个题目：发挥导航，云台扫描识别图形
} NavMode_t;

typedef enum {
    TARGET_NONE = 0,
    TARGET_A = 1,   // 圆形
    TARGET_B = 2,   // 等边三角形
    TARGET_C = 3,   // 长方形
    TARGET_D = 4    // 等边五边形
} NavTarget_t;

typedef struct {
    uint8_t data1;
    uint8_t data2;
    uint8_t data3;
    uint8_t data4;
    uint8_t data5;
} FrameData_t;

typedef struct {
    void    (*Init)(void);
    void    (*Restart_Rx)(void);
    uint8_t (*ReadData)(FrameData_t *out);
    void    (*SendFrame)(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4, uint8_t d5);
    void    (*SendMode)(uint8_t mode);
    void    (*AckShape)(uint8_t target, uint8_t mode);
    void    (*Stop)(void);
} OpenMV_Driver_t;

extern OpenMV_Driver_t OpenMV;
extern volatile FrameData_t rx_data;

#endif
