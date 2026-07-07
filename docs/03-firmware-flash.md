# 第 3 步：固件烧录

> 如果你只想直接使用，可以下载预编译固件跳过编译步骤。

---

## 方式一：使用预编译固件（推荐新手）

直接下载已编译好的 bin 文件烧录，无需安装 ESP-IDF。

### 下载固件

在 [Releases 页面](https://github.com/artinsteinbrecher-lab/ai-caption-firmware/releases) 下载最新版本的固件包，解压得到以下文件：

| 文件 | 烧录地址 |
|------|----------|
| `bootloader.bin` | `0x0` |
| `partition-table.bin` | `0x8000` |
| `ota_data_initial.bin` | `0xd000` |
| `xiaozhi.bin` | `0x20000` |
| `generated_assets.bin` | `0x800000` |

### 安装烧录工具

下载 [esptool](https://github.com/espressif/esptool/releases) 或使用乐鑫官方图形化工具 [Flash Download Tool](https://www.espressif.com/zh-hans/support/download/other-tools)。

### 连接设备

用 USB-C 数据线连接立创实战派，设备会出现两个 COM 口（一个用于烧录）。

Windows 中打开设备管理器，找到 `USB JTAG/serial debug unit` 对应的 COM 口（通常是较小编号的那个）。

### 烧录命令

```bash
python -m esptool --chip esp32s3 -p COM5 -b 460800 \
  --before default_reset --after hard_reset write_flash \
  --flash_mode dio --flash_size 16MB --flash_freq 80m \
  0x0 bootloader.bin \
  0x8000 partition-table.bin \
  0xd000 ota_data_initial.bin \
  0x20000 xiaozhi.bin \
  0x800000 generated_assets.bin
```

> 把 `COM5` 替换为你实际的端口号。

---

## 方式二：自行编译（开发者）

### 前提条件

- Windows 10/11 或 Linux/macOS
- [ESP-IDF v5.4+](https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/get-started/)（安装时选 esp32s3 目标）
- Python 3.10+
- Git

### 编译步骤

**1. 克隆仓库**
```bash
git clone https://github.com/artinsteinbrecher-lab/ai-caption-firmware.git
cd ai-caption-firmware
```

**2. 设置 ESP-IDF 环境**

Windows（PowerShell）：
```powershell
$env:MSYSTEM = ''
. E:\esp-idf\v5.5.4\esp-idf\export.ps1
```

Linux/macOS：
```bash
. ~/esp/esp-idf/export.sh
```

**3. 编译**
```bash
idf.py build
```

**4. 烧录**
```bash
idf.py -p COM5 flash   # Windows，替换 COM5
idf.py -p /dev/ttyUSB0 flash   # Linux
```

---

### ⚠️ Windows 用户名含特殊字符的注意事项

如果你的 Windows 用户名包含 `'`（单引号）、空格、中文等特殊字符，ESP-IDF 编译时可能报链接错误。

**解决方法**：将 managed_components 中3个文件里的 `-L 路径` 格式改为完整路径格式。

详见：[ESP-IDF 路径特殊字符修复说明](https://github.com/artinsteinbrecher-lab/ai-caption-firmware/issues)

---

## 下一步

固件烧录完成后，前往 → [docs/04-device-config.md](04-device-config.md)
