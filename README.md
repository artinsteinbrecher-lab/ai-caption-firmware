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
| **立创实战派 ESP32-S3** | 主控板，内置 LCD 屏幕+麦克风 | ¥180（[立创官网](https://wiki.lckfb.com/zh-hans/esp32s3-szp/)） |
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

## 仓库结构

```
ai-caption-firmware/
│
├── docs/                              # 📖 使用文档（从这里开始）
│   ├── 01-aliyun-api.md               #   Step 1：申请阿里云百炼 API Key
│   ├── 02-server-deploy.md            #   Step 2：部署后端服务器
│   ├── 03-firmware-flash.md           #   Step 3：烧录固件到设备
│   ├── 04-device-config.md            #   Step 4：配置设备 WiFi 和服务器地址
│   └── 05-troubleshooting.md          #   遇到问题看这里
│
├── main/                              # 🔧 固件源代码（ESP-IDF 项目）
│   │
│   ├── boards/                        # 硬件板型适配目录
│   │   └── lichuang-caption/          # ⭐ 立创字幕板型（本项目新增）
│   │       ├── config.h               #   引脚定义（LCD/I2C/SPI/麦克风）
│   │       ├── lichuang_caption_board.cc  # 板级初始化，功放永久关闭
│   │       └── config.json            #   构建配置（target=esp32s3）
│   │
│   ├── display/                       # 显示驱动
│   │   └── lcd_display.cc             # ⭐ 字幕显示逻辑（全屏纯色，禁表情）
│   │
│   ├── application.cc                 # ⭐ 主逻辑，含字幕模式控制
│   ├── application.h                  #   caption_mode_ 标志声明
│   ├── ota.cc                         #   设备启动时从服务器获取 WebSocket 地址
│   │
│   ├── protocols/
│   │   └── websocket_protocol.cc      #   WebSocket 连接实现
│   │
│   ├── Kconfig.projbuild              # ⭐ 板型选择 + OTA URL 默认值（可在此改默认服务器）
│   └── CMakeLists.txt                 #   构建系统，lichuang-caption 板型注册
│
├── sdkconfig                          # ⭐ 编译配置（板型/样式/OTA URL 的实际生效值）
│                                      #   修改这里的 CONFIG_OTA_URL 可永久指定服务器
│
├── releases/                          # 📦 固件成品归档
│   └── lichuang-dev-2.2.10/           # ⭐ 设备现役固件镜像（5 个 bin + SHA256 + 烧录地址表）
│
├── legacy/                            # 🗄️ 历史源码归档
│   └── lichuang-dev-2.2.10-source/    #   现役固件的源码快照（caption 协议实现参考）
│
├── build/                             # 编译产物（git 忽略，编译后自动生成）
│   ├── xiaozhi.bin                    #   主固件（烧录地址 0x20000）
│   ├── bootloader/bootloader.bin      #   引导程序（烧录地址 0x0）
│   ├── partition_table/               #   分区表（烧录地址 0x8000）
│   └── generated_assets.bin          #   字体/音效资源（烧录地址 0x800000）
│
└── README.md                          # 本文件
```

### 当前生产状态（2026-08-23）

- **设备现役固件**：`releases/lichuang-dev-2.2.10/` 中的归档镜像（回刷方法见该目录 README）。
  其源码快照在 `legacy/lichuang-dev-2.2.10-source/`，核心是 `application.cc` 的
  `UpdateCaption`（stt 消息 `caption.action` 协议：`partial` 替换活动行 / `append` 追加历史行 /
  `stream_id`+`seq` 流校验）。
- **配套后端**：[ai-caption-server](https://github.com/artinsteinbrecher-lab/ai-caption-server)
  已实现该协议（ASR 中间结果发 `partial`、定稿发 `append`）+ 阿里云 ASR 长连接。
- **主线代码**：`main/` 为 2.2.6 基线，`lichuang-caption` 板型已注册进 Kconfig/CMake，
  可通过 `idf.py menuconfig` → Board Type 选择「立创·实战派 ESP32-S3 字幕设备」编译。
  注意：主线字幕显示逻辑与 legacy 快照尚未合并，待合并前设备请使用归档镜像。

### 关键文件说明

| 文件 | 作用 | 什么时候需要改 |
|------|------|----------------|
| `main/Kconfig.projbuild` 中 `OTA_URL` | 设备开机时访问的服务器默认地址（也可在配网页面填写，无需改代码） | 想改默认服务器时 |
| `main/boards/lichuang-caption/config.h` | LCD/麦克风/IO扩展芯片引脚定义 | 移植到其他硬件时 |
| `main/display/lcd_display.cc` | 字幕显示区域、字体大小、背景颜色 | 调整显示效果时 |
| `main/application.cc` | 字幕模式逻辑、重连策略 | 调整行为时 |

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
