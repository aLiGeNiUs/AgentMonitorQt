<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Native C++20 / Qt6 commandocentrum, multi-backend LLM reverse proxy & telemetriemonitor voor lokale en cloud AI-agenten

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · **Nederlands** · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Eerste Publieke Bètaversie (v1.0.0-beta.1)**  
> Dit is de eerste experimentele publieke uitgave van AgentMonitorQt. Lokale/cloud-telemetrie, streaming proxy, beveiligingswacht en 20 talen (RTL/LTR) zijn klaar om te testen.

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

## Overzicht

**AgentMonitorQt** is een ultralichte (~20 MB RAM) native Linux-desktopapplicatie in **C++20 en Qt6** om lokale (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) en cloud-GPU AI-agenten (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**) gelijktijdig te monitoren en beveiligen.

---

## Architectuur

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

## Belangrijkste Functies

- **20 ingebouwde talen (volledige RTL/LTR):** Direct wisselen vanuit de bovenbalk of Instellingen.
- **Twee moderne thema's:** **Obsidian Neon (Donker)** en **Nordic Daylight (Licht)** met live `Sparkline`-grafiek.
- **Native systeemtelemetrie (`/proc` + GPU):** Directe CPU%/`VmRSS`-uitlezing en asynchrone VRAM/temperatuur via `nvidia-smi`.
- **Multi-backend streaming LLM-proxy (`127.0.0.1:8888`):** Routed via `/agent/<id>/<backend>/...` met `tok/s`-meting.
- **Ingebouwde beveiligingswacht:** Automatische maskering van API-sleutels, JWT & Bearer + SHA-256 lusdetectie (`HTTP 429`).
- **Cloud-agent monitoring (`127.0.0.1:9099`):** `/heartbeat` & `/event` beveiligd met `X-Monitor-Token` en Python SDK zonder afhankelijkheden.
- **Crashbestendige SQLite & rapporten:** `WAL`-modus, automatische opschoning en **Markdown / CSV / JSON**-export.

---

## Installatie & Build (Ubuntu 24.04 LTS)

### 1. Build-tools en Qt6-pakketten installeren

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Klonen, bouwen en `.deb`-pakket installeren

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Starten en verwijderen

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Bestandslocaties

| Onderdeel | Systeempad |
| :--- | :--- |
| Uitvoerbaar bestand | `/usr/bin/agent_monitor` |
| SQLite-database (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Instellingen (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Cloud Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Bureaubladitem | `/usr/share/applications/agent_monitor.desktop` |

---

## Lokale AI-Agenten Koppelen

Alle proxyverzoeken gebruiken één URL-patroon (of de `X-Agent-Id`-header). Klik op **Agent koppelen** om kant-en-klare code te kopiëren.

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

## Cloud-Agenten Monitoren (Colab / Kaggle / RunPod / VPS)

1. Open **Instellingen → Beveiliging & Cloud** en stel een sterk `X-Monitor-Token` in.
2. Stel poort `9099` veilig beschikbaar via Cloudflare Tunnel (of SSH / Tailscale).
3. Plak de Python SDK zonder afhankelijkheden in je Colab-, Kaggle- of RunPod-notebook.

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

## Configuratie & HTTP API-Referentie

| Endpoint | Auth | Doel |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Upstream | Streaming LLM-proxy met tokens, latentie, `tok/s` en tools |
| `GET :9099/health` | Geen | Statuscheck (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Live events naar UI en SQLite sturen |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Cloud-agent CPU/RAM/VRAM bijwerken |

---

## Probleemoplossing

- **Poort `8888` of `9099` bezet:** Controleer met `ss -tulpn | grep -E '8888|9099'` en sluit oude instanties via het systeemvak.
- **Klein `.db`-bestand (`4 KB`):** Normaal in `WAL`-modus (`agents_monitor.db-wal`).
- **Venster verbergt bij `X`:** Bewust gedrag zodat de proxy actief blijft. Gebruik **Systeemvak → Afsluiten**.

---

## 👨‍💻 Over de Ontwikkelaar

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** is een ervaren **Systeemingenieur, Linux- en computerspecialist (sinds midden jaren 80), AI-professional en Cybersecurity-expert**. Oprichter van **The Hackers** en het **PAIS**-initiatief, bouwer van praktische open-source tools voor lokale AI en beveiliging.

**Contact & Links:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Bijdragers

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Beveiligingshardening van `LlmProxyServer` & `EventServer` + Qt Test-suite in CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); native Windows-ondersteuning, `Port → PID → Agent`-koppeling, procesboom, Budget Guard (`HTTP 429`), offline Trace Replay, SARIF 2.1.0-rapporten, auditlog (`JSON/CSV`) en systeemzelftest ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Bijdragen vanuit de community via Pull Requests zijn welkom!*
<!-- CONTRIBUTORS_END -->
