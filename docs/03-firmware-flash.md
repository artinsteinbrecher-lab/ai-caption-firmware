# 第 3 步：固件烧录

> 如果你只想直接使用，可以下载预编译固件跳过编译步骤。

---

## 方式一：使用预编译固件（推荐新手）

直接下载已编译好的 bin 文件烧录，无需安装 ESP-IDF。

### 下载固件

预编译固件在本仓库 [`releases/lichuang-dev-2.2.10/`](../releases/lichuang-dev-2.2.10/) 目录（这是经过实际使用验证的稳定版，含完整字幕显示效果）。下载目录下全部 5 个 bin 文件：

| 文件 | 烧录地址 |
|------|----------|
| `bootloader-2.2.10.bin` | `0x0` |
| `partition-table-2.2.10.bin` | `0x8000` |
| `ota_data_initial-2.2.10.bin` | `0xd000` |
| `xiaozhi-2.2.10.bin` | `0x20000` |
| `generated_assets-2.2.10.bin` | `0x800000` |

> 下载后可用目录里的 `SHA256SUMS.txt` 校验文件完整性。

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
  0x0 bootloader-2.2.10.bin \
  0x8000 partition-table-2.2.10.bin \
  0xd000 ota_data_initial-2.2.10.bin \
  0x20000 xiaozhi-2.2.10.bin \
  0x800000 generated_assets-2.2.10.bin
```

> 把 `COM5` 替换为你实际的端口号。
> 该命令不擦除 NVS 分区：如果设备之前配过网，WiFi 和服务器地址会保留。

---

## 方式二：自行编译（开发者）

> **注意**：主线源码编译出的字幕显示为基础版；与实机一致的完整显示效果目前以方式一的
> 预编译固件为准（其源码在 `legacy/lichuang-dev-2.2.10-source/`，向主线合并进行中）。
> 只想使用的话请走方式一。

### 前提条件

- Windows 10/11 或 Linux/macOS
- [ESP-IDF v5.5+](https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/get-started/)（安装时选 esp32s3 目标）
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

**3. 选择目标芯片和板型**
```bash
idf.py set-target esp32s3
idf.py menuconfig
# 进入 Xiaozhi Assistant → Board Type
# 选择「立创·实战派 ESP32-S3 字幕设备」，保存退出
```

> 不选板型会编译出默认的面包板固件，无法在立创实战派上正常使用。

**4. 编译**
```bash
idf.py build
```

**5. 烧录**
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
