<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### लोकल और क्लाउड AI एजेंट्स के लिए नेटिव C++20 / Qt6 कमांड सेंटर, मल्टी-बैकएंड LLM प्रॉक्सी और टेलीमेट्री मॉनिटर

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · **हिन्दी** · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 पहला सार्वजनिक बीटा रिलीज़ (v1.0.0-beta.1)**  
> यह AgentMonitorQt का पहला प्रयोगात्मक सार्वजनिक संस्करण है। लोकल/क्लाउड मॉनिटरिंग, स्ट्रीमिंग प्रॉक्सी, सुरक्षा गार्ड और 20 भाषाएँ (RTL/LTR) परीक्षण के लिए तैयार हैं।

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

## परिचय

**AgentMonitorQt** एक अत्यंत हल्का (~20 MB RAM) नेटिव Linux डेस्कटॉप टूल है जिसे **C++20 और Qt6** में बनाया गया है। यह लोकल (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) और क्लाउड GPU (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**) पर चलने वाले कई AI एजेंट्स की निगरानी और सुरक्षा करता है।

---

## आर्किटेक्चर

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

## मुख्य विशेषताएँ

- **20 वैश्विक भाषाएँ (पूर्ण RTL/LTR):** शीर्ष बार या सेटिंग्स से तुरंत भाषा और दिशा बदलें।
- **दो आधुनिक थीम:** **Obsidian Neon (डार्क)** और **Nordic Daylight (लाइट)** के बीच तुरंत स्विच करें।
- **शून्य-ओवरहेड टेलीमेट्री (`/proc` + GPU):** सीधी CPU%/`VmRSS` रीडिंग और `nvidia-smi` द्वारा GPU VRAM व तापमान निगरानी।
- **मल्टी-बैकएंड स्ट्रीमिंग LLM प्रॉक्सी (`127.0.0.1:8888`):** `/agent/<id>/<backend>/...` के माध्यम से `tok/s` और लाइव स्ट्रीमिंग ट्रैक करें।
- **इनबिल्ट सुरक्षा गार्ड:** API कुंजी, JWT और Bearer टोकन की स्वचालित मास्किंग + SHA-256 लूप गार्ड (`HTTP 429`)।
- **क्लाउड एजेंट मॉनिटरिंग (`127.0.0.1:9099`):** `X-Monitor-Token` के साथ `/heartbeat` और `/event` सपोर्ट तथा ज़ीरो-डिपेंडेंसी Python SDK।
- **क्रैश-सेफ़ SQLite और रिपोर्ट:** `WAL` मोड, स्वचालित सफाई और **Markdown / CSV / JSON** निर्यात।

---

## इंस्टॉलेशन और बिल्ड (Ubuntu 24.04 LTS)

### 1. बिल्ड टूल्स और Qt6 निर्भरताएँ इंस्टॉल करें

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. क्लोन, बिल्ड और `.deb` पैकेज इंस्टॉल करें

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. चलाएँ और अनइंस्टॉल करें

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## फ़ाइल पथ

| घटक | सिस्टम पथ |
| :--- | :--- |
| बाइनरी फ़ाइल | `/usr/bin/agent_monitor` |
| SQLite डेटाबेस (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| सेटिंग्स (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| क्लाउड Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| डेस्कटॉप एंट्री | `/usr/share/applications/agent_monitor.desktop` |

---

## लोकल AI एजेंट्स जोड़ना

सभी प्रॉक्सी अनुरोध एक समान URL प्रारूप का पालन करते हैं। तैयार कोड कॉपी करने के लिए ऊपर **एजेंट जोड़ें** पर क्लिक करें।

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

## क्लाउड एजेंट्स की निगरानी (Colab / Kaggle / RunPod / VPS)

1. **सेटिंग्स → सुरक्षा और क्लाउड** में एक मज़बूत `X-Monitor-Token` सेट करें।
2. Cloudflare Tunnel (या SSH / Tailscale) से पोर्ट `9099` को सुरक्षित रूप से खोलें।
3. अपने Colab, Kaggle या RunPod नोटबुक में Python SDK पेस्ट करें।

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

## सेटिंग्स और HTTP API संदर्भ

| एंडपॉइंट | प्रमाणीकरण | उद्देश्य |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | अपस्ट्रीम | टोकन, लेटेंसी और `tok/s` के साथ स्ट्रीमिंग LLM प्रॉक्सी |
| `GET :9099/health` | कोई नहीं | स्वास्थ्य जाँच (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | लाइव स्ट्रीम और SQLite में कस्टम इवेंट भेजें |
| `POST :9099/heartbeat` | `X-Monitor-Token` | क्लाउड एजेंट का CPU/RAM/VRAM अपडेट करें |

---

## समस्या निवारण

- **पोर्ट `8888` या `9099` व्यस्त:** `ss -tulpn | grep -E '8888|9099'` चलाएँ और सिस्टम ट्रे से पुराना ऐप बंद करें।
- **`.db` फ़ाइल छोटी दिखना (`4 KB`):** `WAL` मोड में सामान्य है; नया डेटा `agents_monitor.db-wal` में रहता है।
- **`X` दबाने पर विंडो छिपना:** बैकग्राउंड निगरानी जारी रखने के लिए यह सिस्टम ट्रे में जाता है। पूर्ण बंद करने के लिए ट्रे आइकन से बाहर निकलें।

---

## 👨‍💻 डेवलपर के बारे में

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** एक अनुभवी **सिस्टम इंजीनियर, Linux व कंप्यूटिंग विशेषज्ञ (1980 के दशक के मध्य से), आर्टिफ़िशियल इंटेलिजेंस और साइबर सुरक्षा विशेषज्ञ** हैं। **The Hackers** और **PAIS** पहल के निर्माता के रूप में वे लोकल AI इंजीनियरिंग और सुरक्षा के लिए व्यावहारिक ओपन-सोर्स टूल बनाते हैं।

**जुड़ें और फ़ॉलो करें:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 योगदानकर्ता

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — `LlmProxyServer` व `EventServer` सुरक्षा मजबूती और CI में Qt Test सूट ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); नेटिव Windows सपोर्ट, `Port → PID → Agent` मैपिंग, प्रोसेस ट्री, बजट गार्ड (`HTTP 429`), ऑफ़लाइन ट्रेस रीप्ले, SARIF 2.1.0 रिपोर्ट, ऑडिट लॉग (`JSON/CSV`) और सिस्टम स्व-जाँच ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2))।

*Pull Requests के माध्यम से समुदाय के योगदान का स्वागत है!*
<!-- CONTRIBUTORS_END -->
