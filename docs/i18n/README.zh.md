<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### 原生 C++20 / Qt6 本地与云端 AI 智能体指挥中心、多后端 LLM 反向代理与遥测监控平台

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · **简体中文** · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 首个公开测试版 (v1.0.0-beta.1)**  
> 这是 AgentMonitorQt 的首个公开实验版本。本地/云端遥测、流式反向代理、安全防护以及 20 种语言 RTL/LTR 界面均已完成并可供实战测试，欢迎通过 GitHub Issues 提交反馈。

---

<!-- SCREENSHOTS_START -->
## 📸 Screenshots

<table>
  <tr>
    <td align="center"><img src="../screenshots/dashboard_dark_en.png" alt="Dark Mode (English — LTR)" width="100%"/><br/><sub><b>Dark Mode (English — LTR)</b></sub></td><td align="center"><img src="../screenshots/dashboard_dark_ar.png" alt="Dark Mode (Arabic — Full RTL)" width="100%"/><br/><sub><b>Dark Mode (Arabic — Full RTL)</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="../screenshots/dashboard_light_history.png" alt="Light Mode & SQLite JSON Inspector" width="100%"/><br/><sub><b>Light Mode & SQLite JSON Inspector</b></sub></td><td align="center"><img src="../screenshots/settings_i18n.png" alt="20-Language Settings & Security Guard" width="100%"/><br/><sub><b>20-Language Settings & Security Guard</b></sub></td>
  </tr>
</table>

---
<!-- SCREENSHOTS_END -->

## 项目概述

**AgentMonitorQt** 是一款使用 **C++20 和 Qt6** 打造的超轻量级（约 20 MB 内存、单原生二进制文件）Linux 桌面监控与控制中心，支持同时监控、保护和评估本地（`/proc`、`Ollama`、`llama.cpp`、`vLLM`）及云端 GPU 平台（**Google Colab、Kaggle、RunPod、Vast.ai、VPS**）上的多个 AI 智能体。

---

## 系统架构

```text
  ┌──────────────────────────┐        ┌───────────────────────────────────────────┐
  │   Local AI Agents (PC)   │        │   Cloud AI Agents (Colab/Kaggle/RunPod)   │
  │  OpenCode • Aider • Grok │        │        cloud_agent_reporter.py            │
  │  Ollama CLI • Python SDK │        │     (CPU / RAM / GPU VRAM + Events)       │
  └──────┬─────────────┬─────┘        └─────────────────────┬─────────────────────┘
         │ /proc scan  │ HTTP/SSE                           │ HTTPS Tunnel (Cloudflare/SSH)
         ▼             ▼                                    ▼
  ┌───────────────────────────────────────────────────────────────────────────────┐
  │                 AgentMonitorQt v1.0.0-beta.1 (C++20 / Qt6)                    │
  │                                                                               │
  │  ┌──────────────┐  ┌─────────────────────────┐  ┌──────────────────────────┐  │
  │  │ ProcMonitor  │  │  LlmProxyServer (:8888) │  │   EventServer (:9099)    │  │
  │  │ /proc + GPU  │  │  • Multi-backend router │  │   • GET  /health         │  │
  │  │ (nvidia-smi) │  │  • SSE/NDJSON streaming │  │   • POST /heartbeat      │  │
  │  └──────┬───────┘  │  • Secret Redaction     │  │   • POST /event          │  │
  │         │          │  • Loop Guard (429)     │  │   • X-Monitor-Token Auth │  │
  │         │          └────────────┬────────────┘  └────────────┬─────────────┘  │
  │         ▼                       ▼                            ▼                │
  │  ┌─────────────────────────────────────────────────────────────────────────┐  │
  │  │  20-Lang RTL/LTR UI (Dark/Light) • Sparklines • Tray • SQLite (WAL)     │  │
  │  │  DbRetentionManager (Auto-Prune) • Exporter (Markdown / CSV / JSON)     │  │
  │  └─────────────────────────────────────────────────────────────────────────┘  │
  └───────────────────────────────┬───────────────────────────────────────────────┘
                                  │ Clean forwarded requests
                                  ▼
           Ollama (:11434)  •  llama-server (:8080)  •  OpenAI / xAI / vLLM
```

---

## 核心特性

- **内置 20 种全球语言（完整 RTL/LTR 支持）：** 从顶部栏或设置即时切换语言，所有窗口、表格、弹窗与托盘菜单自动重排。
- **现代双主题：** 一键切换 **Obsidian Neon（深色）** 与 **Nordic Daylight（浅色）**，内置 `QPainter` 实时内存曲线和日志语法高亮。
- **零开销系统遥测（`/proc` + GPU）：** 直接读取 `/proc/<pid>` 获取真实 CPU% 与 `VmRSS` 内存，并异步调用 `nvidia-smi` 监控显存和温度。
- **多后端流式 LLM 反向代理（`127.0.0.1:8888`）：** 通过 `/agent/<id>/<backend>/...` 同时路由 `ollama`、`llama.cpp`、`openai` 及自定义后端，保持 SSE/NDJSON 实时流式输出并统计 `tok/s`。
- **内置安全护卫（Security Guard）：** 在显示和入库前自动脱敏 API 密钥、JWT 和 Bearer 令牌，并提供基于 SHA-256 的死循环检测（可选返回 `HTTP 429` 拦截）。
- **云端智能体遥测（`127.0.0.1:9099`）：** 通过受 `X-Monitor-Token` 保护的 `/heartbeat` 与 `/event` 接口监控 Colab/Kaggle/RunPod 智能体，附带零依赖 Python SDK。
- **防断电 SQLite 与一键报告：** 启用 `WAL + synchronous=NORMAL + wal_autocheckpoint=100`，后台自动清理旧原始载荷，并支持导出 **Markdown / CSV / JSON** 报告。

---

## 安装与构建 (Ubuntu 24.04 LTS)

### 1. 安装编译工具与 Qt6 依赖

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. 克隆、编译并安装 `.deb` 安装包

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. 启动与卸载

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## 运行文件路径

| 组件 | 系统路径 |
| :--- | :--- |
| 可执行文件 | `/usr/bin/agent_monitor` |
| SQLite 数据库 (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| 用户配置 (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| 云端遥测 Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| 桌面快捷方式 | `/usr/share/applications/agent_monitor.desktop` |

---

## 连接本地 AI 智能体

所有代理请求使用统一路径格式（或传入 `X-Agent-Id` 请求头）。点击顶部 **连接智能体** 按钮即可一键生成并复制配置代码。

```text
http://127.0.0.1:8888/agent/<agent_id>/<backend>/<upstream_api_path>
```

### Ollama CLI & Named Agents
```bash
# Interactive Ollama session through the monitor proxy
OLLAMA_HOST=http://127.0.0.1:8888 ollama run qwen2.5:0.5b

# Isolate requests under custom agent IDs
curl -s http://127.0.0.1:8888/agent/coder-agent/ollama/api/chat \
  -H "Content-Type: application/json" \
  -d '{"model":"qwen2.5:0.5b","messages":[{"role":"user","content":"List open TCP ports in Linux"}],"stream":false}'
```

### OpenCode (`~/.config/opencode/opencode.json`)
```json
{
  "$schema": "https://opencode.ai/config.json",
  "provider": {
    "ollama": {
      "npm": "@ai-sdk/openai-compatible",
      "name": "Ollama (via AgentMonitor)",
      "options": {
        "baseURL": "http://127.0.0.1:8888/agent/opencode/ollama/v1"
      },
      "models": {
        "qwen2.5-coder:3b": { "name": "qwen2.5-coder:3b" }
      }
    }
  }
}
```

### Aider / OpenHands / LangGraph / CrewAI / Python SDK & Grok CLI
```bash
# OpenAI-compatible local or cloud routing
export OPENAI_BASE_URL="http://127.0.0.1:8888/agent/my-agent/ollama/v1"
export OPENAI_API_KEY="local"

# Grok CLI (add xai=https://api.x.ai in Settings -> Proxy Backends -> Custom Backends)
grok --base-url http://127.0.0.1:8888/agent/grok-cli/xai
```

---

## 监控云端智能体 (Colab / Kaggle / RunPod / VPS)

1. 打开 **设置 → 安全与云端**，在 **认证令牌 (`X-Monitor-Token`)** 中设置强密码。
2. 使用 Cloudflare Tunnel（或 SSH 反向隧道 / Tailscale）安全暴露本地 `9099` 端口。
3. 将零依赖 Python 上报代码粘贴到 Colab、Kaggle 或 RunPod 单元格中，即可实时回传 CPU、内存、GPU 显存与工具事件。

```bash
# On Ubuntu: expose port 9099 securely
cloudflared tunnel --config /dev/null --url http://127.0.0.1:9099
```

```python
# In Google Colab, Kaggle, or RunPod (zero external dependencies)
from cloud_agent_reporter import CloudAgentReporter

reporter = CloudAgentReporter(
    monitor_url="https://<YOUR-TUNNEL>.trycloudflare.com",
    agent_id="colab-agent-1",
    token="your-strong-secret-token",
).start(interval_sec=5.0)

reporter.set_task("Running inference & tool calls")
reporter.report_event("tool_call", "Step 1/5 completed")
```

---

## 配置与 HTTP API 参考

| 接口 | 认证 | 用途 |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | 上游透传 | 多后端流式 LLM 代理，记录 Token、延迟、`tok/s` 与工具调用 |
| `GET :9099/health` | 无 | 健康检查 (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | 向实时流与 SQLite 推送自定义事件 |
| `POST :9099/heartbeat` | `X-Monitor-Token` | 注册并更新云端智能体 CPU/RAM/GPU VRAM 状态 |

---

## 常见问题排查

- **端口 `8888` 或 `9099` 被占用：** 运行 `ss -tulpn | grep -E '8888|9099'` 并从系统托盘退出旧实例。
- **请求后 `.db` 文件显示很小（4 KB）：** SQLite `WAL` 模式的正常现象，最新写入位于 `agents_monitor.db-wal` 并每 100 页自动检查点合并。
- **点击关闭按钮 (`X`) 窗口隐藏：** 默认最小化到系统托盘以保持代理运行，完全退出请右键托盘图标选择退出。

---

## 👨‍💻 关于开发者

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** 是一位资深**系统工程师、Linux 与计算专家（自 1980 年代中期起）、人工智能与网络安全专家**。作为 **The Hackers** 技术平台与 **PAIS** 计划的创始人，他专注于打造轻量、经过实战检验的开源本地 AI 工程、系统可观测性与 AI 安全工具。

**联系与关注:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 贡献者

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — 加固 `LlmProxyServer` 与 `EventServer` 安全性并集成 Qt Test 自动化测试 ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1))；新增原生 Windows 支持、端口进程映射 (`Port → PID → Agent`)、进程树分组、预算守卫 (`HTTP 429`)、离线追踪重放 (`Trace Replay`)、SARIF 2.1.0 报告、审计日志 (`JSON/CSV`) 与系统自检 ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2))。

*欢迎通过 Pull Request 参与开源贡献！*
<!-- CONTRIBUTORS_END -->
