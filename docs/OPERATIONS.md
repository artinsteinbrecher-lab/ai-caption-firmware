# 运维交接手册（OPERATIONS）

> 面向接手本项目的人或 AI 助手。读完本文即可安全操作整套系统。
> 最后更新：2026-08-27

## 一、系统架构

```
[设备] 立创实战派 ESP32-S3（字幕机）
   │  WiFi → WebSocket ws://<服务器IP>:8000/xiaozhi/v1/
   │  开机先访问 OTA http://<服务器IP>:8003/xiaozhi/ota/ 获取 WebSocket 地址
   ▼
[服务器] 腾讯云轻量 4核4G，Windows Server 2019
   C:\ai-caption-server （git 仓库，ai-caption-server master 分支）
   │  WebSocket 长连接 → 阿里云百炼
   ▼
[ASR] paraformer-realtime-v2（流式识别，中文优先）
```

- 设备固件：`lichuang-dev/2.2.10` 成品 bin（本仓库 `releases/lichuang-dev-2.2.10/`，SHA256 可验，为生产基准）
- 主线 `main/` 源码的字幕实现与该成品**逐函数同源**（见 PR #3、#4），`lichuang-caption` 板型可编译出等效固件
- 字幕协议：服务器发 `stt` 消息附 `caption:{action: partial|append, stream_id, seq}`；
  `partial` 替换屏幕活动行，`append` 定稿成历史行；设备端满屏自动淘汰顶部旧句

## 二、两个仓库

| 仓库 | 角色 | 关键分支/目录 |
|---|---|---|
| ai-caption-firmware | 固件 | `main`（可编译主线）；`releases/lichuang-dev-2.2.10/`（生产 bin 归档）；`legacy/lichuang-dev-2.2.10-source/`（生产源码归档） |
| ai-caption-server | 后端 | `production-live-backup-20260823`（**生产代码**：8月23日手工版 + 事件名修复 `530c2a6`，A/B 终审胜出）；`master`（重构版，暂不上线） |

## 三、服务器关键位置

| 路径 | 说明 |
|---|---|
| `C:\ai-caption-server\main\xiaozhi-server` | 后端工作目录，`python app.py` |
| `...\data\.config.yaml` | **运行时配置（含真实 API Key，永不入 git）** |
| `...\tmp\server.log` | 运行日志 |
| `C:\ops\caption-port-watchdog.ps1` + `C:\ops\watchdog.log` | 8000 端口守护（也在仓库 `tools/ops/`） |
| `C:\backups\` | 整目录 zip 备份（最新：`ai-caption-server-full-20260827.zip`，含 .git。注意：服务器仓库是部分克隆，`git bundle` 会因需连 GitHub 补对象而失败，备份以 zip 为准） |
| `C:\ai-caption-server-refactor-20260827` | 重构版后端目录（08-27 A/B 终审后下线暂存，随时可切回） |

计划任务：

- `AI-Caption-Backend`：启动后端（bat 内含进程崩溃自拉起循环，约 11 秒恢复）
- `AI-Caption-Watchdog`：每分钟检查 8000 监听，失效则重启后端（约 60 秒恢复）

## 四、当前生效配置（`data\.config.yaml` 关键项）

| 配置 | 当前值 | 含义/由来 |
|---|---|---|
| `caption_mode` | `true` | 纯字幕，不走 LLM/TTS |
| `semantic_punctuation_enabled` | `false` | VAD 断句（低延迟）；true 为语义断句（准但慢） |
| `max_sentence_silence` | `900` | 停顿 900ms 定稿一句 |
| `idle_timeout_sec` | `180` | 静音 3 分钟才断阿里云任务（过小会导致停顿后首句重连卡顿）。**手工版从 ASR 配置节读取，08-27 已补入现网配置** |
| `caption.partial_emit_interval_ms` | `0` | 重构版专用（手工版 partial 直发、无此配置）。设备固件自带 120ms 渲染节流，双重节流会导致字幕跳动/闪烁 |
| `caption.chinese_only`（代码默认） | `true` | 重构版专用：拦日文假名/韩文/俄文及无汉字结果（手工版不过滤） |
| `close_connection_no_voice_time` | `3600` | 设备静音 1 小时才断连 |
| `enable_websocket_ping` | `true` | 心跳保活 |

## 五、运维铁律

1. **服务器不直连 GitHub**（GFW 随机断连 + 无凭据）。代码更新路径：PC 上 `git pull` → 打包/bundle → SCP 到服务器 → 服务器 `git pull <bundle文件>` 或目录切换
2. **一切代码改动走 git**。禁止在服务器上手改代码不提交（历史上因此丢过一周源码）
3. **切换后端目录前必须先禁用 Watchdog**（`schtasks /change /tn "AI-Caption-Watchdog" /disable`），否则它会在切换中途抢跑拉起进程；完成后再启用
4. **烧录固件永不 erase-flash**，保留 NVS 里的 WiFi 配网与 OTA 地址
5. **`data\.config.yaml` 及任何真实 Key 不进 git、不进聊天记录**（仓库公开）
6. 目录切换/改名前，把当前 shell `cd C:\`，Windows 不允许重命名任何进程的当前目录

## 六、故障速查

| 症状 | 排查/处理 |
|---|---|
| 设备连上但不出字幕 | ① 查 `data\.config.yaml` 是否存在且含 Key（历史事故：切目录后配置缺失）② 看 server.log 有无 ASR 连接/鉴权错误 ③ 设备断电重连排除僵尸 WebSocket ④ `grep REDACTED` 检查源码是否被脱敏工具洗坏（08-27 事故：`task-started` 含 `sk-` 被误洗成 `ta[REDACTED]`，事件永不匹配、音频不发、任务被阿里云 1007 关闭） |
| 8000 端口死、进程还活着 | Watchdog 60 秒内自愈；根因是公网垃圾流量打挂 aiohttp（WinError 64），长期方案是防火墙限源或开 server.auth |
| 字幕跳动/闪烁 | 检查 `caption.partial_emit_interval_ms` 是否被改回非 0（双重节流） |
| 停顿后首句卡数秒 | 检查 `idle_timeout_sec`（重连成本）；测 `Resolve-DnsName dashscope.aliyuncs.com` 是否秒级（曾出现 4.3s 冷解析） |
| 识别中出现日语 | `caption.chinese_only` 应为 true |
| 修正准但慢 / 快但糙 | `semantic_punctuation_enabled` true=准慢 false=快糙，当前选 false + 900ms |
| 恢复设备固件 | 本仓库 `releases/lichuang-dev-2.2.10/`，烧录命令见其 README 与 `docs/03-firmware-flash.md` |

## 七、未决事项

1. ~~**A/B 终审**~~：**已完结（08-27）**。手工版胜出（流动感/句首跟手/闪烁/准确率 = 7/8/8/7 vs 重构版 6/8/6/7），已固定为生产版本。重构版若要复活，先改：`chinese_only` 句首拦截、`finalize_caption` 补句号、partial 稳定前缀逻辑（闪烁差 2 分是主要差距来源）
2. **8000 端口无鉴权**：公网可连。**限源 IP 方案已否决（08-27 确认设备经常换 WiFi、出口 IP 不固定）**；唯一长期方案是启用 `server.auth`（需设备固件配套改造）。现状靠 Watchdog 兜底，可接受
3. **重构版洗码残留**：快照分支中 `performance_tester\*.py`（3 个）与散落副本 `main\xiaozhi-server\aliyunbl_stream.py` 仍含 REDACTED 损坏（不影响运行），择机清理。**任何快照/备份分支使用前先 `grep REDACTED`**

## 八、历史大事记

- 08-23 上午：ASR 长连接 + caption 协议 + partial 直发（手工版，用户体验巅峰）
- 08-23 下午：受控升级到重构版（含测试/预检/中文过滤）；字体/显示与成品同源化（PR #2~#4）
- 08-23：双仓库 git 化、密钥审计、真实 2.2.10 源码找回归档
- 08-26：8000 监听器被扫挂 → 部署 Watchdog；仓库固件归档误删三天后找回（gitignore 白名单加固）；确诊双重节流并关闭服务器端节流；idle 30→180
- 08-27：A/B 终审：手工版 30 分 vs 重构版 27 分，手工版转正。终审中确诊历史脱敏事故——密钥扫描工具把源码 `task-started/finished/failed`（含 `sk-`）洗成 `ta[REDACTED]`，导致快照版完全不出字幕；修复见服务器提交 `092fe17` / GitHub `530c2a6`。现网 ASR 配置补 `idle_timeout_sec: 180`；新 zip 备份 `ai-caption-server-full-20260827.zip`；SSH 改密钥登录并禁用密码认证
