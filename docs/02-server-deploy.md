# 第 2 步：部署后端服务器

后端负责接收设备音频、调用阿里云 ASR、把字幕文字推送回设备。

---

## 方式一：本地电脑运行（最简单，无需服务器）

**适合**：家里用，手机/设备和电脑在同一个 WiFi 下。

### 前提条件
- Python 3.10 或以上
- 电脑保持开机且联网

### 步骤

**1. 下载后端代码**
```bash
git clone https://github.com/artinsteinbrecher-lab/ai-caption-server.git
cd ai-caption-server/main/xiaozhi-server
```

**2. 安装依赖**
```bash
pip install -r requirements.txt
```

> Windows 用户：如果提示 `opuslib` 安装失败，需要先安装 [opus.dll](https://opus-codec.org/downloads/)。
> 把 `opus.dll` 放到 `C:\Windows\System32\` 目录下。

**3. 创建配置文件**

复制并编辑配置：
```bash
cp config.yaml data/.config.yaml
```

编辑 `data/.config.yaml`，只需要改这几行：
```yaml
server:
  websocket: ws://你电脑的局域网IP:8000/xiaozhi/v1/
  # 例如：ws://192.168.1.100:8000/xiaozhi/v1/

ASR:
  AliyunBLStreamASR:
    api_key: sk-你的阿里云百炼APIKey

caption_mode: true
enable_websocket_ping: true
```

> 查看本机局域网 IP：Windows 运行 `ipconfig`，Mac/Linux 运行 `ifconfig`，找 `192.168.x.x` 格式的地址。

**4. 启动后端**
```bash
python app.py
```

看到以下输出说明启动成功：
```
INFO - OTA接口：http://192.168.1.100:8003/xiaozhi/ota/
INFO - Websocket地址：ws://192.168.1.100:8000/xiaozhi/v1/
```

**记下 OTA 接口地址**，第 4 步配置设备时要用。

---

## 方式二：云服务器部署（推荐，设备随时可用）

**适合**：设备在任意网络环境下使用。

### 服务器要求
- 系统：Linux（Ubuntu 20.04+）或 Windows Server
- 内存：≥ 512MB
- 需要有公网 IP
- 开放端口：`8000`（WebSocket）和 `8003`（HTTP/OTA）

### Linux 服务器部署步骤

**1. 安装依赖**
```bash
sudo apt update
sudo apt install -y python3 python3-pip git libopus-dev
```

**2. 下载代码**
```bash
git clone https://github.com/artinsteinbrecher-lab/ai-caption-server.git
cd ai-caption-server/main/xiaozhi-server
pip3 install -r requirements.txt
```

**3. 创建配置文件**

```bash
mkdir -p data
cp config.yaml data/.config.yaml
nano data/.config.yaml
```

修改以下内容（将 `你的服务器IP` 替换为实际公网 IP）：
```yaml
server:
  websocket: ws://你的服务器IP:8000/xiaozhi/v1/
  vision_explain: http://你的服务器IP:8003/mcp/vision/explain

ASR:
  AliyunBLStreamASR:
    api_key: sk-你的阿里云百炼APIKey

caption_mode: true
enable_websocket_ping: true
```

**4. 开放防火墙端口**

```bash
# Ubuntu/Debian
sudo ufw allow 8000/tcp
sudo ufw allow 8003/tcp
```

如果是腾讯云/阿里云，还需要在控制台「安全组」中放行 TCP 端口 8000 和 8003。

**5. 后台运行（保持服务不中断）**

```bash
# 方法一：使用 nohup
nohup python3 app.py > server.log 2>&1 &

# 方法二：使用 screen（推荐）
sudo apt install screen
screen -S caption
python3 app.py
# 按 Ctrl+A 再按 D 退出，服务继续在后台运行
```

**6. 验证服务是否正常**

```bash
curl http://localhost:8003/xiaozhi/ota/
# 返回 "OTA接口运行正常..." 说明成功
```

### Windows Server 部署

参见后端仓库中的详细指南：[WINDOWS-DEPLOYMENT-GUIDE.md](https://github.com/artinsteinbrecher-lab/ai-caption-server/blob/main/docs/WINDOWS-DEPLOYMENT-GUIDE.md)

---

## 验证后端正常运行

在浏览器或命令行访问：
```
http://你的服务器IP或局域网IP:8003/xiaozhi/ota/
```
返回类似以下内容说明成功：
```
OTA接口运行正常，向设备发送的websocket地址是：ws://xxx.xxx.xxx.xxx:8000/xiaozhi/v1/
```

---

## 下一步

后端运行成功后，前往 → [docs/03-firmware-flash.md](03-firmware-flash.md)
