#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

/*
 * 立创实战派 ESP32-S3 字幕设备专用板级配置
 * 基于lichuang-dev，移除摄像头/触摸屏/功放，仅保留麦克风+显示屏
 *
 * 硬件：ESP32-S3-WROOM-1-N16R8 (16MB Flash, 8MB PSRAM)
 * 核对来源：https://wiki.lckfb.com/zh-hans/szpi-esp32s3/beginner/introduction.html
 */

/* ---- 音频（仅输入，不需要输出） ---- */
#define AUDIO_INPUT_SAMPLE_RATE  24000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

/* 启用回声消除参考通道（ES7210 MIC3 接 ES8311 输出）
 * 字幕模式不播放音频，但保留AEC参考通道以防硬件级回路干扰 */
#define AUDIO_INPUT_REFERENCE    true

/* I2S 引脚 — 与实战派S3原理图一致 */
#define AUDIO_I2S_GPIO_MCLK GPIO_NUM_38
#define AUDIO_I2S_GPIO_WS   GPIO_NUM_13
#define AUDIO_I2S_GPIO_BCLK GPIO_NUM_14
#define AUDIO_I2S_GPIO_DIN  GPIO_NUM_12   /* ES7210 麦克风数据 */
#define AUDIO_I2S_GPIO_DOUT GPIO_NUM_45   /* ES8311 输出（字幕模式不用，但引脚保留） */

/* 音频编解码芯片 */
#define AUDIO_CODEC_USE_PCA9557
#define AUDIO_CODEC_I2C_SDA_PIN  GPIO_NUM_1
#define AUDIO_CODEC_I2C_SCL_PIN  GPIO_NUM_2
#define AUDIO_CODEC_ES8311_ADDR  ES8311_CODEC_DEFAULT_ADDR
#define AUDIO_CODEC_ES7210_ADDR  0x82  /* 7位地址0x41左移1位 = 0x82 */

/* ---- LED & 按键 ---- */
#define BUILTIN_LED_GPIO        GPIO_NUM_48
#define BOOT_BUTTON_GPIO        GPIO_NUM_0
#define VOLUME_UP_BUTTON_GPIO   GPIO_NUM_NC   /* 实战派S3无音量键 */
#define VOLUME_DOWN_BUTTON_GPIO GPIO_NUM_NC

/* ---- 显示屏 ST7789 320x240 SPI ---- */
#define DISPLAY_WIDTH   320
#define DISPLAY_HEIGHT  240
#define DISPLAY_MIRROR_X true
#define DISPLAY_MIRROR_Y false
#define DISPLAY_SWAP_XY true

#define DISPLAY_OFFSET_X  0
#define DISPLAY_OFFSET_Y  0

#define DISPLAY_BACKLIGHT_PIN GPIO_NUM_42
#define DISPLAY_BACKLIGHT_OUTPUT_INVERT true

/* ---- 摄像头引脚已移除（字幕设备不需要） ---- */
/* 如需恢复摄像头，请从lichuang-dev/config.h复制CAMERA_PIN_*定义 */

#endif // _BOARD_CONFIG_H_
