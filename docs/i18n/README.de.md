<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Natives C++20 / Qt6 Kontrollzentrum, Multi-Backend LLM Reverse Proxy & Telemetrie-Monitor für lokale und Cloud-KI-Agenten

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · **Deutsch** · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Erste öffentliche Beta-Version (v1.0.0-beta.1)**  
> Dies ist die erste experimentelle Beta-Veröffentlichung von AgentMonitorQt. Lokale/Cloud-Telemetrie, Streaming-Proxy, Sicherheitsschutz und 20 Sprachen (RTL/LTR) sind vollständig einsatzbereit.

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

## Überblick

**AgentMonitorQt** ist eine extrem leichte (~20 MB RAM) native Linux-Desktop-Anwendung in **C++20 und Qt6** zur gleichzeitigen Überwachung, Absicherung und Analyse lokaler (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) sowie Cloud-KI-Agenten (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Architektur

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

## Hauptfunktionen

- **20 integrierte Sprachen (volles RTL/LTR):** Sofortige Sprachumschaltung in der Kopfzeile oder den Einstellungen mit automatischer Layout-Anpassung.
- **Zwei moderne Designs:** Direkter Wechsel zwischen **Obsidian Neon (Dunkel)** und **Nordic Daylight (Hell)** inklusive `QPainter`-RAM-Sparkline.
- **System-Telemetrie ohne Overhead (`/proc` + GPU):** Liest CPU% & `VmRSS` direkt aus `/proc` sowie GPU-VRAM und Temperatur asynchron per `nvidia-smi`.
- **Multi-Backend Streaming-Proxy (`127.0.0.1:8888`):** Routet `ollama`, `llama.cpp`, `openai` und eigene Backends über `/agent/<id>/<backend>/...` mit Live-Streaming und `tok/s`-Messung.
- **Integrierter Sicherheitsschutz:** Automatische Schwärzung von API-Schlüsseln, JWTs & Bearer-Tokens sowie SHA-256-Schleifenschutz (`HTTP 429`).
- **Cloud-Agenten-Überwachung (`127.0.0.1:9099`):** Empfängt `/heartbeat` und `/event` mit `X-Monitor-Token` inkl. Python-SDK ohne externe Abhängigkeiten.
- **Absturzsicheres SQLite & Berichte:** `WAL + synchronous=NORMAL + wal_autocheckpoint=100`, automatische Bereinigung und Export als **Markdown / CSV / JSON**.

---

## Installation & Build (Ubuntu 24.04 LTS)

### 1. Build-Tools und Qt6-Abhängigkeiten installieren

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Klonen, kompilieren und `.deb`-Paket installieren

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Starten und Deinstallieren

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Dateipfade

| Komponente | Systempfad |
| :--- | :--- |
| Ausführbare Datei | `/usr/bin/agent_monitor` |
| SQLite-Datenbank (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Einstellungen (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Cloud Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Desktop-Eintrag | `/usr/share/applications/agent_monitor.desktop` |

---

## Lokale KI-Agenten verbinden

Alle Proxy-Anfragen nutzen ein einheitliches URL-Schema (oder den Header `X-Agent-Id`). Klicken Sie oben auf **Agent verbinden**, um fertige Snippets zu kopieren.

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

## Cloud-Agenten überwachen (Colab / Kaggle / RunPod / VPS)

1. Öffnen Sie **Einstellungen → Sicherheit & Cloud** und setzen Sie ein sicheres **Auth-Token (`X-Monitor-Token`)**.
2. Veröffentlichen Sie Port `9099` sicher über Cloudflare Tunnel (oder SSH Reverse Tunnel / Tailscale).
3. Fügen Sie das abhängigkeitsfreie Python-Skript in Ihr Colab-, Kaggle- oder RunPod-Notebook ein.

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

## Konfiguration & HTTP-API-Referenz

| Endpunkt | Auth | Funktion |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Upstream | Multi-Backend LLM-Proxy mit Token-, Latenz-, `tok/s`- und Tool-Logging |
| `GET :9099/health` | Keine | Statusprüfung (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Live-Ereignisse an UI und SQLite senden |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Cloud-Agenten-Ressourcen (CPU/RAM/VRAM) melden |

---

## Fehlerbehebung

- **Port `8888` oder `9099` belegt:** Prüfen Sie mit `ss -tulpn | grep -E '8888|9099'` und beenden Sie alte Instanzen über das System-Tray.
- **Kleine `.db`-Datei (`4 KB`):** Normal im `WAL`-Modus; aktuelle Schreibvorgänge liegen in `agents_monitor.db-wal`.
- **Fenster minimiert beim Schließen (`X`):** Beabsichtigt, damit der Proxy aktiv bleibt. Zum Beenden **Tray-Icon → Beenden** wählen.

---

## 👨‍💻 Über den Entwickler

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** ist ein erfahrener **Systemingenieur, Linux- und Computerexperte (seit Mitte der 1980er Jahre), KI-Spezialist und Cybersicherheitsexperte**. Als Gründer von **The Hackers** und der **PAIS**-Initiative entwickelt er praxiserprobte Open-Source-Werkzeuge für lokale KI-Systeme und KI-Sicherheit.

**Kontakt & Links:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Mitwirkende

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Sicherheits-Hardening von `LlmProxyServer` & `EventServer` + Qt-Test-Suite in der CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); native Windows-Unterstützung, `Port → PID → Agent`-Zuordnung, Prozessbaum, Budget Guard (`HTTP 429`), Offline-Trace-Replay, SARIF-2.1.0-Export, Audit-Log (`JSON/CSV`) und System-Selbsttest ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Beiträge aus der Community über Pull Requests sind herzlich willkommen!*
<!-- CONTRIBUTORS_END -->
