# AI 实时字幕设备

> 听障辅助工具 — 麦克风采集语音，实时显示字幕文字，无需联网对话

[![硬件](https://img.shields.io/badge/硬件-立创实战派_ESP32--S3-blue)](https://wiki.lckfb.com/zh-hans/esp32s3-szp/)
[![ASR](https://img.shields.io/badge/ASR-阿里云百炼_Paraformer-orange)](https://dashscope.aliyun.com/)
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

---

## 效果

设备开机后自动联网，麦克风持续监听，说话时屏幕实时显示识别到的文字（黑底白字大字幕），停止说话后字幕保持不清空。**没有语音回复，没有对话，只有字幕。**

---

## 所需材料

| 物品 | 说明 | 参考价格 |
|------|------|----------|
| **立创实战派 ESP32-S3** | 主控板，内置 LCD 屏幕+麦克风 | ¥59 |
| **USB-C 数据线** | 用于烧录固件和供电 | — |
| **服务器**（可选） | 公网 IP 的 VPS，用于部署后端 | ¥24/月起 |
| **阿里云百炼 API Key** | 免费额度足够个人使用 | 免费 |

> **没有服务器？** 也可以在本地电脑上运行后端，手机和设备连同一个 WiFi 即可。

---

## 工作原理

```
麦克风
  │ 音频(Opus编码)
  ▼
立创实战派 ESP32-S3
  │ WebSocket 实时传输
  ▼
后端服务器 (Python)
  │ PCM音频
  ▼
阿里云百炼 Paraformer ASR
  │ 识别文字
  ▼
后端服务器
  │ WebSocket 推送字幕
  ▼
立创实战派屏幕显示字幕
```

---

## 快速开始（4 步）

### 第 1 步：申请阿里云百炼 API Key

→ 详见 [docs/01-aliyun-api.md](docs/01-aliyun-api.md)

### 第 2 步：部署后端服务器

→ 详见 [docs/02-server-deploy.md](docs/02-server-deploy.md)

配套后端仓库：[ai-caption-server](https://github.com/artinsteinbrecher-lab/ai-caption-server)

### 第 3 步：烧录固件

→ 详见 [docs/03-firmware-flash.md](docs/03-firmware-flash.md)

### 第 4 步：配网并连接后端

→ 详见 [docs/04-device-config.md](docs/04-device-config.md)

---

## 目录结构

```
ai-caption-firmware/
├── docs/
│   ├── 01-aliyun-api.md        # 阿里云 API Key 申请
│   ├── 02-server-deploy.md     # 后端部署
│   ├── 03-firmware-flash.md    # 固件烧录
│   ├── 04-device-config.md     # 设备配置
│   └── 05-troubleshooting.md   # 故障排查
├── main/
│   ├── boards/lichuang-caption/  # 立创字幕板型文件
│   └── display/lcd_display.cc   # 字幕显示逻辑
└── README.md
```

---

## 技术规格

| 项目 | 参数 |
|------|------|
| 主控 | ESP32-S3, 240MHz, 8MB Flash, 8MB PSRAM |
| 屏幕 | ST7789 320×240 SPI LCD |
| 音频采集 | ES7210 MEMS 麦克风, 16kHz 单声道 |
| 连接协议 | WebSocket (ws://) |
| ASR 模型 | 阿里云 paraformer-realtime-v2 |
| 延迟 | ~300ms（局域网），~500ms（公网） |

---

## 常见问题

→ 详见 [docs/05-troubleshooting.md](docs/05-troubleshooting.md)

---

## 致谢

- 固件基于 [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) 二次开发
- 后端基于 [xiaozhi-esp32-server](https://github.com/xinnan-tech/xiaozhi-esp32-server) 二次开发
- ASR 服务由 [阿里云百炼](https://bailian.aliyun.com/) 提供

---

## License

MIT
