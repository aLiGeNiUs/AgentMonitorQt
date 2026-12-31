<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Yerel ve Bulut Yapay Zeka Ajanları için Yerel C++20 / Qt6 Komuta Merkezi, Çok Motorlu LLM Proxy ve Telemetri İzleyici

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · **Türkçe** · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 İlk Genel Beta Sürümü (v1.0.0-beta.1)**  
> Bu, AgentMonitorQt'nin ilk deneysel genel sürümüdür. Yerel/bulut telemetrisi, akış proxy'si, güvenlik koruması ve 20 dilli RTL/LTR arayüz saha testine hazırdır.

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

## Genel Bakış

**AgentMonitorQt**, **C++20 ve Qt6** ile geliştirilmiş son derece hafif (~20 MB RAM) bir yerel Linux masaüstü uygulamasıdır. Yerel (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) ve bulut GPU (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**) ajanlarını tek merkezden izler ve korur.

---

## Mimari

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

## Temel Özellikler

- **20 Yerleşik Dil (Tam RTL/LTR):** Üst çubuktan veya Ayarlardan anında dil ve yön değişimi.
- **İki Modern Tema:** **Obsidian Neon (Koyu)** ve **Nordic Daylight (Açık)** + canlı `Sparkline` bellek grafiği.
- **Sıfır Yük Sistem Telemetrisi (`/proc` + GPU):** Doğrudan CPU%/`VmRSS` ve `nvidia-smi` ile GPU VRAM/sıcaklık ölçümü.
- **Çok Motorlu Akış LLM Proxy (`127.0.0.1:8888`):** `/agent/<id>/<backend>/...` ile `tok/s` ve gerçek zamanlı SSE/NDJSON akışı.
- **Yerleşik Güvenlik Koruması:** API anahtarları, JWT ve Bearer token maskeleme + SHA-256 Döngü Koruması (`HTTP 429`).
- **Bulut Ajan İzleme (`127.0.0.1:9099`):** `X-Monitor-Token` korumalı `/heartbeat` ve `/event` uç noktaları + bağımlılıksız Python SDK.
- **Kesintiye Dayanıklı SQLite ve Raporlar:** `WAL` modu, otomatik temizlik ve **Markdown / CSV / JSON** dışa aktarma.

---

## Kurulum ve Derleme (Ubuntu 24.04 LTS)

### 1. Derleme araçları ve Qt6 bağımlılıklarını kurun

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Klonlayın, derleyin ve `.deb` paketini kurun

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Çalıştırma ve kaldırma

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Dosya Konumları

| Bileşen | Sistem Yolu |
| :--- | :--- |
| Çalıştırılabilir Dosya | `/usr/bin/agent_monitor` |
| SQLite Veritabanı (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Ayarlar (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Bulut Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Masaüstü Girişi | `/usr/share/applications/agent_monitor.desktop` |

---

## Yerel Ajanları Bağlama

Tüm proxy istekleri birleşik URL formatını (veya `X-Agent-Id` başlığını) kullanır. Hazır kodları kopyalamak için üst çubuktan **Ajan Bağla**'ya tıklayın.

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

## Bulut Ajanlarını İzleme (Colab / Kaggle / RunPod / VPS)

1. **Ayarlar → Güvenlik ve Bulut** bölümünde güçlü bir `X-Monitor-Token` belirleyin.
2. Cloudflare Tunnel (veya SSH / Tailscale) ile `9099` portunu güvenle açın.
3. Bağımlılıksız Python SDK'yı Colab, Kaggle veya RunPod defterinize yapıştırın.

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

## Yapılandırma ve HTTP API Referansı

| Uç Nokta | Yetkilendirme | Amaç |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Sağlayıcı | Token, gecikme, `tok/s` ve araç kaydıyla akış LLM proxy |
| `GET :9099/health` | Yok | Sağlık kontrolü (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Canlı akışa ve SQLite'a özel olay gönderme |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Bulut ajanının CPU/RAM/VRAM durumunu güncelleme |

---

## Sorun Giderme

- **`8888` veya `9099` portu kullanımda:** `ss -tulpn | grep -E '8888|9099'` ile kontrol edin ve sistem tepsisindeki eski örneği kapatın.
- **`.db` dosyası küçük görünüyor (`4 KB`):** `WAL` modunda normaldir; son yazmalar `agents_monitor.db-wal` içindedir.
- **`X` ile pencere gizleniyor:** Proxy'nin arka planda sürmesi için sistem tepsisine küçülür. Tam çıkış için **Tepsi Simgesi → Çıkış** kullanın.

---

## 👨‍💻 Geliştirici Hakkında

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs**, 1980'lerin ortalarından beri **Linux ve bilişim alanında deneyimli kıdemli bir Sistem Mühendisi, Yapay Zeka ve Siber Güvenlik uzmanıdır**. **The Hackers** ve **PAIS** girişiminin kurucusu olarak yerel yapay zeka ve güvenlik için sahada test edilmiş açık kaynaklı araçlar geliştirmektedir.

**Bağlantılar:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Katkıda Bulunanlar

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — `LlmProxyServer` ve `EventServer` güvenlik sıkılaştırması + CI Qt Test paketi ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); yerel Windows desteği, `Port → PID → Agent` eşlemesi, işlem ağacı, Bütçe Koruması (`HTTP 429`), çevrimdışı Trace Replay, SARIF 2.1.0 raporları, denetim günlüğü (`JSON/CSV`) ve öz denetim ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Pull Request aracılığıyla topluluk katkılarını memnuniyetle karşılıyoruz!*
<!-- CONTRIBUTORS_END -->
