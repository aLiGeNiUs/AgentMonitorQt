<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center" dir="rtl">

# ⚡ AgentMonitorQt

### مقامی اور کلاؤڈ AI ایجنٹس کے لیے نیٹو C++20 / Qt6 کمانڈ سینٹر، ملٹی بیک اینڈ LLM پراکسی اور ٹیلی میٹری مانیٹر

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · **اردو** · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 پہلا عوامی بیٹا ورژن (v1.0.0-beta.1)**  
> یہ AgentMonitorQt کا پہلا تجرباتی عوامی اجرا ہے۔ مقامی و کلاؤڈ مانیٹرنگ، اسٹریمنگ پراکسی، سیکیورٹی گارڈ اور 20 زبانوں (RTL/LTR) کا انٹرفیس ٹیسٹنگ کے لیے تیار ہے۔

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

## جائزہ

**AgentMonitorQt** ایک انتہائی ہلکا (~20 MB ریم) نیٹو لینکس ڈیسک ٹاپ ایپ ہے جو **C++20 اور Qt6** میں تیار کیا گیا ہے تاکہ مقامی (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) اور کلاؤڈ GPU (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**) ایجنٹس کی بیک وقت نگرانی کی جا سکے۔

---

## آرکیٹیکچر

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

## اہم خصوصیات

- **20 عالمی زبانیں (مکمل RTL/LTR):** اوپری بار یا ترتیبات سے فوری زبان اور سمت کی تبدیلی۔
- **دو جدید تھیمز:** **Obsidian Neon (تاریک)** اور **Nordic Daylight (روشن)** بمعہ لائیو `Sparkline` گراف۔
- **کم بوجھ سسٹم ٹیلی میٹری (`/proc` + GPU):** براہ راست CPU%/`VmRSS` اور `nvidia-smi` کے ذریعے GPU VRAM و درجہ حرارت۔
- **ملٹی بیک اینڈ LLM پراکسی (`127.0.0.1:8888`):** `/agent/<id>/<backend>/...` کے ذریعے لائیو اسٹریمنگ اور `tok/s` پیمائش۔
- **سیکیورٹی گارڈ:** API کلیدوں، JWT اور Bearer ٹوکنز کی خودکار پردہ پوشی + SHA-256 لوپ گارڈ (`HTTP 429`)۔
- **کلاؤڈ ایجنٹ مانیٹرنگ (`127.0.0.1:9099`):** `X-Monitor-Token` کے ساتھ `/heartbeat` اور `/event` اور بغیر انحصار Python SDK۔
- **محفوظ SQLite اور رپورٹس:** `WAL` موڈ، خودکار صفائی اور **Markdown / CSV / JSON** برآمد۔

---

## تنصیب اور بلڈ (Ubuntu 24.04 LTS)

### 1. بلڈ ٹولز اور Qt6 پیکجز انسٹال کریں

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. کلون، بلڈ اور `.deb` پیکج انسٹال کریں

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. چلانا اور ان انسٹال کرنا

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## فائل کے مقامات

| جزو | سسٹم پاتھ |
| :--- | :--- |
| ایگزیکیوٹیبل فائل | `/usr/bin/agent_monitor` |
| SQLite ڈیٹابیس (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| ترتیبات (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| کلاؤڈ Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| ڈیسک ٹاپ شارٹ کٹ | `/usr/share/applications/agent_monitor.desktop` |

---

## مقامی AI ایجنٹس جوڑنا

تمام پراکسی درخواستیں ایک متحد URL فارمیٹ استعمال کرتی ہیں۔ تیار کوڈ کاپی کرنے کے لیے اوپر **ایجنٹ جوڑیں** پر کلک کریں۔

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

## کلاؤڈ ایجنٹس کی نگرانی (Colab / Kaggle / RunPod / VPS)

1. **ترتیبات ← سیکیورٹی اور کلاؤڈ** میں مضبوط `X-Monitor-Token` مقرر کریں۔
2. Cloudflare Tunnel (یا SSH / Tailscale) سے پورٹ `9099` کو محفوظ طریقے سے کھولیں۔
3. اپنی Colab، Kaggle یا RunPod نوٹ بک میں Python SDK شامل کریں۔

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

## ترتیبات اور HTTP API حوالہ

| اینڈ پوائنٹ | تصدیق | مقصد |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | فراہم کنندہ | ٹوکن، تاخیر، `tok/s` اور ٹولز کے ساتھ اسٹریمنگ LLM پراکسی |
| `GET :9099/health` | کوئی نہیں | صحت کی جانچ (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | لائیو اسٹریم اور SQLite میں ایونٹ بھیجنا |
| `POST :9099/heartbeat` | `X-Monitor-Token` | کلاؤڈ ایجنٹ کا CPU/RAM/VRAM اپ ڈیٹ کرنا |

---

## مسائل کا حل

- **پورٹ `8888` یا `9099` مصروف:** `ss -tulpn | grep -E '8888|9099'` چلائیں اور سسٹم ٹرے سے پرانی کاپی بند کریں۔
- **`.db` فائل چھوٹی نظر آنا (`4 KB`):** `WAL` موڈ میں معمول کی بات ہے (`agents_monitor.db-wal`)۔
- **`X` پر ونڈو چھپ جانا:** پس منظر میں پراکسی جاری رکھنے کے لیے ٹرے میں جاتا ہے۔ مکمل بند کرنے کے لیے ٹرے آئیکن سے باہر نکلیں۔

---

## 👨‍💻 ڈویلپر کا تعارف

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** ایک تجربہ کار **سسٹم انجینئر، لینکس اور کمپیوٹنگ ماہر (1980 کی دہائی کے وسط سے)، مصنوعی ذہانت اور سائبر سیکیورٹی پروفیشنل** ہیں۔ **The Hackers** اور **PAIS** اقدام کے بانی کی حیثیت سے وہ مقامی AI اور سیکیورٹی کے لیے عملی اوپن سورس ٹولز تیار کرتے ہیں۔

**روابط:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
<div dir="rtl">

## 🤝 معاونین (Contributors)

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — `LlmProxyServer` اور `EventServer` کی سیکیورٹی مضبوطی اور CI میں `Qt Test` سویٹ ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1))؛ مقامی Windows سپورٹ، `Port → PID → Agent` میپنگ، پراسیس ٹری، بجٹ گارڈ (`HTTP 429`)، آف لائن Trace Replay، SARIF 2.1.0 رپورٹس، آڈٹ لاگ (`JSON/CSV`) اور خود تشخیصی ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2))۔

*Pull Requests کے ذریعے کمیونٹی کی شراکت کا خیرمقدم ہے!*

</div>
<!-- CONTRIBUTORS_END -->
