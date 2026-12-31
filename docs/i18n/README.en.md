<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Native C++20 / Qt6 Command Center, Multi-Backend LLM Reverse Proxy & Telemetry Monitor for Local and Cloud AI Agents

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 **English** · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 First Public Beta Release (v1.0.0-beta.1)**  
> This is the first experimental public release of AgentMonitorQt. Core local/cloud telemetry, streaming proxy, security guard, and 20-language RTL/LTR UI are complete and ready for field testing. Please report any issues or suggestions via GitHub Issues.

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

## Overview

**AgentMonitorQt** is an ultra-lightweight (~20 MB RAM, single native binary) Linux desktop command center engineered in **C++20 and Qt6**. It lets developers and security engineers observe, protect, and benchmark multiple AI agents simultaneously—whether running locally via `/proc` and local inference engines (`Ollama`, `llama.cpp`, `vLLM`) or remotely on cloud GPU platforms (**Google Colab, Kaggle, RunPod, Vast.ai, and Linux VPS**).

---

## Architecture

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

## Key Features

- **20 Global Languages Built-In (Full RTL/LTR):** Instant language switching from the header bar or Settings with automatic `QApplication` direction and RTL/LTR QSS stylesheet re-polishing across every window, dialog, table, and tray menu.
- **Dual Modern Themes:** One-click switch between **Obsidian Neon (Dark)** and **Nordic Daylight (Light)** with live `QPainter` RAM sparklines and syntax-highlighted logs.
- **Zero-Overhead System Telemetry (`/proc` + GPU):** Directly reads Linux `/proc/<pid>/{stat,status,cmdline}` for accurate CPU% and `VmRSS` memory, plus non-blocking `nvidia-smi` GPU VRAM and temperature tracking.
- **Multi-Backend Streaming LLM Proxy (`127.0.0.1:8888`):** Simultaneously routes `ollama`, `llama.cpp`, `openai`, and unlimited custom backends (`vllm`, `xai`, `openrouter`) using `/agent/<id>/<backend>/...` while preserving real-time SSE/NDJSON streaming and measuring `tok/s`.
- **Built-In Security Guard:** Automatic **Secret Redaction** (`sk-`, `xai-`, `gsk_`, `hf_`, `ghp_`, `AKIA`, `AIza`, `JWT`, `Bearer`) before display or SQLite storage (without altering upstream requests), plus a SHA-256 **Loop Guard** with optional `HTTP 429` blocking.
- **Cloud Agent Monitoring (`127.0.0.1:9099`):** Track remote agents on Colab, Kaggle, RunPod, and VPS via `POST /heartbeat` and `POST /event` secured by `X-Monitor-Token`, bundled with a zero-dependency Python SDK (`cloud_sdk/cloud_agent_reporter.py`).
- **Crash-Safe SQLite & Reporting:** Runs in `WAL + synchronous=NORMAL + wal_autocheckpoint=100 + auto_vacuum=INCREMENTAL` mode to survive power outages, with automatic background pruning and one-click **Markdown / CSV / JSON** report exports.

---

## Installation & Build (Ubuntu 24.04 LTS)

### 1. Install Build & Qt6 Prerequisites

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Clone, Build & Install `.deb` Package

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Launch & Uninstall

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Runtime File Locations

| Component | System Path |
| :--- | :--- |
| Executable Binary | `/usr/bin/agent_monitor` |
| SQLite Database (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| User Settings (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Cloud Telemetry Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Desktop Entry & Icon | `/usr/share/applications/agent_monitor.desktop` |

---

## Connecting Local AI Agents

All local proxy requests follow one unified routing format (or pass the `X-Agent-Id` header). You can also click **Connect Agent** inside the app header to generate and copy ready-to-use snippets.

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

## Monitoring Cloud Agents (Colab / Kaggle / RunPod / VPS)

1. Open **Settings → Security & Cloud** and set a strong secret in **Auth Token (`X-Monitor-Token`)**.
2. Expose local port `9099` securely using Cloudflare Tunnel (or SSH Reverse Tunnel / Tailscale).
3. Paste the zero-dependency Python reporter into your Colab, Kaggle, or RunPod notebook to stream CPU, RAM, GPU VRAM heartbeats and live tool events directly into your desktop monitor.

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

## Configuration & HTTP API Reference

| Endpoint | Auth | Purpose |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Upstream | Multi-backend streaming LLM proxy with token, latency, `tok/s`, and tool-call logging |
| `GET :9099/health` | None | Liveness probe (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Stream custom events (`info`, `tool_call`, `error`, `cloud`) to Live view & SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Register and update remote cloud agent CPU, RAM, GPU VRAM, and active task |

---

## Troubleshooting

- **Port `8888` or `9099` already in use:** Run `ss -tulpn | grep -E '8888|9099'` and quit any running instance from the System Tray.
- **Small `.db` size (`4 KB`) after requests:** Normal in SQLite `WAL` mode; recent writes are buffered in `agents_monitor.db-wal` and checkpointed automatically every 100 pages.
- **Window minimizes on close (`X`):** Intentional System Tray behavior so the proxy stays alive in the background. Use **Tray Icon → Quit** for a full exit.

---

## 👨‍💻 About the Developer

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** is a veteran **Systems Engineer, Linux & Computing Specialist (since the mid-1980s), Artificial Intelligence Professional, and Cybersecurity Practitioner**. Creator of **The Hackers** technical platform and the **PAIS** initiative, he builds practical, field-tested open-source tools for local AI engineering, systems observability, and AI security.

**Connect & Follow:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Contributors

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Security hardening of `LlmProxyServer` & `EventServer` + automated Qt Test suite in CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); Native Windows support (Win32 process monitor, `.ico` resource, MSVC CI), `Port → PID → Agent` mapping, process tree grouping, Budget Guard (`HTTP 429`), offline Trace Replay, SAST/SARIF 2.1.0 secret findings, exportable Audit Log (JSON/CSV), and Self-Check diagnostics ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Community contributions are welcome via Pull Requests!*
<!-- CONTRIBUTORS_END -->
