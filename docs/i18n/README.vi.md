<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Trung tâm điều khiển Native C++20 / Qt6, Reverse Proxy LLM đa động cơ & Giám sát Tác nhân AI Cục bộ và Đám mây

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · **Tiếng Việt** · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Bản Beta Công khai Đầu tiên (v1.0.0-beta.1)**  
> Đây là bản phát hành thử nghiệm đầu tiên của AgentMonitorQt. Giám sát cục bộ/đám mây, proxy streaming, bảo vệ bảo mật và giao diện 20 ngôn ngữ (RTL/LTR) đã sẵn sàng thử nghiệm.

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

## Tổng quan

**AgentMonitorQt** là ứng dụng desktop Linux native siêu nhẹ (~20 MB RAM) viết bằng **C++20 và Qt6**, giúp giám sát, bảo mật và đo hiệu năng đồng thời nhiều tác nhân AI cục bộ (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) và đám mây (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Kiến trúc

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

## Tính năng Chính

- **20 ngôn ngữ tích hợp (RTL/LTR đầy đủ):** Chuyển đổi tức thì từ thanh tiêu đề hoặc Cài đặt.
- **Hai giao diện hiện đại:** **Obsidian Neon (Tối)** và **Nordic Daylight (Sáng)** kèm biểu đồ `Sparkline` trực tiếp.
- **Giám sát hệ thống siêu nhẹ (`/proc` + GPU):** Đọc trực tiếp CPU%/`VmRSS` và VRAM/nhiệt độ GPU qua `nvidia-smi`.
- **Proxy LLM streaming đa backend (`127.0.0.1:8888`):** Định tuyến `/agent/<id>/<backend>/...` với đo tốc độ `tok/s`.
- **Bảo vệ an ninh tích hợp:** Tự động ẩn khóa API, JWT & Bearer + chống lặp vô hạn SHA-256 (`HTTP 429`).
- **Giám sát tác nhân đám mây (`127.0.0.1:9099`):** Endpoint `/heartbeat` & `/event` với `X-Monitor-Token` và Python SDK không phụ thuộc.
- **SQLite chống mất điện & Báo cáo:** Chế độ `WAL`, tự dọn dữ liệu cũ và xuất **Markdown / CSV / JSON**.

---

## Cài đặt & Biên dịch (Ubuntu 24.04 LTS)

### 1. Cài đặt công cụ biên dịch và Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Clone, biên dịch và cài gói `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Chạy & gỡ cài đặt

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Vị trí Tệp

| Thành phần | Đường dẫn Hệ thống |
| :--- | :--- |
| Tệp thực thi | `/usr/bin/agent_monitor` |
| Cơ sở dữ liệu SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Cài đặt (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Cloud Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Lối tắt Desktop | `/usr/share/applications/agent_monitor.desktop` |

---

## Kết nối Tác nhân AI Cục bộ

Mọi yêu cầu proxy tuân theo một định dạng URL thống nhất (hoặc header `X-Agent-Id`). Nhấn **Kết nối Tác nhân** để sao chép nhanh.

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

## Giám sát Tác nhân Đám mây (Colab / Kaggle / RunPod / VPS)

1. Mở **Cài đặt → Bảo mật & Đám mây** và đặt mã `X-Monitor-Token` mạnh.
2. Mở đường hầm an toàn cho cổng `9099` bằng Cloudflare Tunnel (hoặc SSH / Tailscale).
3. Dán Python SDK không phụ thuộc vào sổ tay Colab, Kaggle hoặc RunPod.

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

## Cấu hình & Tham chiếu HTTP API

| Endpoint | Xác thực | Mục đích |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Upstream | Proxy LLM streaming ghi nhận token, độ trễ, `tok/s` và công cụ |
| `GET :9099/health` | Không | Kiểm tra hoạt động (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Đẩy sự kiện trực tiếp lên giao diện và SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Cập nhật CPU, RAM, VRAM của tác nhân đám mây |

---

## Khắc phục Sự cố

- **Cổng `8888`/`9099` đang bận:** Kiểm tra bằng `ss -tulpn | grep -E '8888|9099'` và thoát phiên bản cũ ở Khay hệ thống.
- **Tệp `.db` hiển thị nhỏ (`4 KB`):** Bình thường trong chế độ `WAL` (`agents_monitor.db-wal`).
- **Cửa sổ ẩn khi bấm `X`:** Để proxy tiếp tục chạy nền. Thoát hẳn bằng **Biểu tượng Tray → Thoát**.

---

## 👨‍💻 Về Nhà Phát triển

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** là **Kỹ sư Hệ thống kỳ cựu, chuyên gia Linux & máy tính (từ giữa thập niên 1980), chuyên gia Trí tuệ Nhân tạo và An ninh mạng**. Nhà sáng lập **The Hackers** và sáng kiến **PAIS**, ông xây dựng các công cụ mã nguồn mở thực tiễn cho AI cục bộ và bảo mật AI.

**Liên kết & Theo dõi:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Người đóng góp

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Tăng cường bảo mật `LlmProxyServer` & `EventServer` + bộ kiểm thử Qt Test trên CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); hỗ trợ Windows gốc, ánh xạ `Port → PID → Agent`, cây tiến trình, Budget Guard (`HTTP 429`), Trace Replay ngoại tuyến, báo cáo SARIF 2.1.0, nhật ký kiểm toán (`JSON/CSV`) và tự kiểm tra ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Rất hoan nghênh đóng góp từ cộng đồng qua Pull Requests!*
<!-- CONTRIBUTORS_END -->
