# lichuang-dev 2.2.10 旧版固件

这是设备本次烧录前使用的 `lichuang-dev/2.2.10` 固件备份，保留了原有的配网和显示逻辑。

## 文件

| 文件 | 烧录地址 |
|---|---:|
| `bootloader-2.2.10.bin` | `0x0000` |
| `partition-table-2.2.10.bin` | `0x8000` |
| `ota_data_initial-2.2.10.bin` | `0xD000` |
| `xiaozhi-2.2.10.bin` | `0x20000` |
| `generated_assets-2.2.10.bin` | `0x800000` |

不要只烧录应用文件；恢复完整旧版时应使用上表中的全部文件，并保留设备现有 NVS/WiFi 配置。

