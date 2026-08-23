# AI Caption Firmware 优化进度（2.2.8，待屏幕验收）

更新时间：2026-07-19

## 当前目标

ESP32-S3 立创·实战派作为纯字幕机：接收语音、实时识别、全屏显示字幕。它不是 AI 对话机，也不显示聊天气泡、头像、状态栏或历史查询界面。

## 当前文件

完整项目目录：

```text
E:\改版
```

当前纯字幕烧录包：

```text
E:\改版\firmware\merged-binary-lichuang-caption-2.2.8-pure-caption.bin
```

当前发布压缩包：

```text
E:\改版\firmware\releases\lichuang-caption-2.2.8-pure-caption.zip
```

核心源码：

```text
E:\改版\firmware\main\application.cc
E:\改版\firmware\main\display\display.h
E:\改版\firmware\main\display\display.cc
E:\改版\firmware\main\display\lcd_display.h
E:\改版\firmware\main\display\lcd_display.cc
```

## 已完成并验证

- 编译成功：ESP-IDF 5.5.4，应用大小约 2.93 MB，目标分区保留 29% 空间。
- 已烧录至 COM5，固定地址写入，未擦除 Wi-Fi/NVS。
- 启动日志确认：`App version: 2.2.8`、`SKU=lichuang-dev`。
- 设备已请求 OTA `111.230.92.145:8003`，并连接 WebSocket `ws://111.230.92.145:8000/xiaozhi/v1/`。
- 设备启动后进入 `listening` 状态。

## 2.2.8 显示实现

- 上电和原有白屏配网流程没有修改。
- Wi-Fi 连通后，立即进入黑底、白字、左对齐的全屏“等待语音…”字幕界面。
- `partial` ASR 包只替换底部正在识别的活动字幕，不加入历史。
- `append` ASR 包才将完整句子追加为一条历史字幕；下一次说话从下一行开始。
- 字幕缓存由 LCD 显示层持有，应用层不保留对话历史。
- 每次渲染后，按 LVGL 实际标签高度检查是否超出 320×240 可视区域；超出时从顶部删除最旧的已完成句子。
- 如果单个超长句子自身超过屏幕，则从其开头裁掉，保留最新部分。
- 触摸滚动、气泡、表情、预览图、状态栏和通知层在字幕模式下隐藏或忽略。
- 固件忽略 `tts` 和 `llm` JSON 消息，防止回退成普通对话界面。
- WebSocket 重连会清空字幕并回到“等待语音…”，不会加载旧会话。

## 尚待人工验收

串口只能验证固件、网络和协议链路；屏幕交互需要在设备上说话确认。请按以下顺序测试：

1. 连续说三句话：第一句完成后应留在上方，第二、三句各自从新行追加。
2. 说一段足够长的内容填满屏幕：最上面的旧句子应自动消失，最新句子始终处于底部。
3. 用手滑动屏幕：字幕不应停在旧位置，也不应出现历史查询。
4. 断开并重连服务器：旧字幕应清空，显示“等待语音…”。
5. 确认没有 LLM 回复、TTS 播放、聊天气泡或图标。

在完成这五项实机验证前，2.2.8 仍标记为“待屏幕验收”，不应称为最终交付版。
