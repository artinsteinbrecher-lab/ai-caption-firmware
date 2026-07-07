# 故障排查

---

## 设备无法连接后端

### 症状：OTA 失败 code=104

**原因**：后端服务器未启动，或端口被防火墙拦截。

**排查步骤**：
1. 确认后端已启动（终端没有报错，进程还在运行）
2. 在浏览器访问 `http://服务器IP:8003/xiaozhi/ota/`，应返回正常文字
3. 云服务器用户：检查安全组是否放行了 TCP 8003 端口

---

### 症状：设备一直显示"重连中..."

**原因**：WebSocket 连接失败（端口 8000 被拦截）。

**排查步骤**：
1. 云服务器：控制台安全组放行 TCP 8000 端口
2. 本地电脑：检查 Windows 防火墙是否拦截了 8000 端口

---

### 症状：连接成功但没有字幕

**可能原因**：
- `caption_mode` 未设置为 `true`
- 阿里云 API Key 填写错误
- 麦克风未拾音（靠近设备说话）

**检查配置**：
```yaml
# data/.config.yaml 确认这两项
caption_mode: true
ASR:
  AliyunBLStreamASR:
    api_key: sk-你的key（不是占位符）
```

---

## 字幕识别问题

### 识别延迟大

正常延迟：局域网 ~300ms，公网 ~500ms。如果超过 1 秒：
- 检查网络延迟：`ping 服务器IP`
- 检查阿里云百炼 API 响应：账号欠费会导致请求超时

### 识别错字多

- 靠麦克风近一点说话，保持安静环境
- 可在配置中启用语义标点：`semantic_punctuation_enabled: true`

### 说话停止后字幕消失

这是正常行为（静音超时触发）。如需延长保留时间，修改：
```yaml
ASR:
  AliyunBLStreamASR:
    max_sentence_silence: 800   # 单位毫秒，默认200
```

---

## 后端服务问题

### 后端启动报错 opuslib

**Windows**：下载 [opus.dll](https://opus-codec.org/downloads/)，放到 `C:\Windows\System32\`

**Linux**：`sudo apt install libopus-dev`

### 后端启动后自动退出

通过 SSH 启动的后端进程可能在断开 SSH 时自动退出。使用以下方式保持后台运行：

**Linux**：
```bash
nohup python3 app.py > server.log 2>&1 &
# 或
screen -S caption -dm python3 app.py
```

**Windows Server**（任务计划程序）：
```
schtasks /create /tn BackendServer /tr "python C:\path\to\app.py" /sc onstart /ru SYSTEM
```

---

## 固件编译问题

### 用户名含特殊字符（单引号/空格/中文）导致链接失败

ESP-IDF 编译时，`managed_components` 中部分组件的 CMakeLists.txt 生成的 `-L` 路径未加引号，导致链接器报错。

**修复**：在以下3个文件中，将 `target_link_libraries` 中的 `-L路径` + 库名 改为完整 `.a` 路径：
- `managed_components/espressif__esp_audio_effects/CMakeLists.txt`
- `managed_components/espressif__esp_image_effects/CMakeLists.txt`
- `managed_components/espressif__esp_audio_codec/CMakeLists.txt`

修改示例：
```cmake
# 修改前（会报错）
target_link_libraries(${COMPONENT_LIB} PRIVATE "-L ${CMAKE_CURRENT_SOURCE_DIR}/lib" "libXXX")

# 修改后（正确）
target_link_libraries(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib/libXXX.a")
```

> ⚠️ 每次执行 `idf.py set-target` 重新下载组件后需要重新打此补丁。

---

## 仍然无法解决？

请在 [GitHub Issues](https://github.com/artinsteinbrecher-lab/ai-caption-firmware/issues) 提交问题，附上：
- 设备屏幕显示的错误信息
- 后端 `server.log` 末尾 50 行
- 你的 `data/.config.yaml`（隐去 API Key）
