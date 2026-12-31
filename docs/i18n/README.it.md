<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Centro di comando nativo C++20 / Qt6, reverse proxy LLM multi-motore e monitor di telemetria per agenti IA locali e cloud

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · **Italiano** · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Prima Beta Pubblica (v1.0.0-beta.1)**  
> Questa è la prima versione sperimentale pubblica di AgentMonitorQt. Telemetria locale/cloud, proxy streaming, sicurezza e interfaccia in 20 lingue (RTL/LTR) sono pronti per il test.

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

## Panoramica

**AgentMonitorQt** è un'applicazione desktop Linux nativa ultraleggera (~20 MB RAM) in **C++20 e Qt6** per monitorare, proteggere e analizzare agenti IA locali (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) e cloud (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Architettura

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

## Funzionalità Principali

- **20 lingue integrate (RTL/LTR completo):** Cambio immediato dalla barra superiore o dalle Impostazioni.
- **Doppio tema moderno:** **Obsidian Neon (Scuro)** e **Nordic Daylight (Chiaro)** con grafici `Sparkline` in tempo reale.
- **Telemetria nativa (`/proc` + GPU):** Lettura diretta CPU%/`VmRSS` e monitoraggio asincrono VRAM/temperatura tramite `nvidia-smi`.
- **Proxy LLM streaming multi-motore (`127.0.0.1:8888`):** Instradamento `/agent/<id>/<backend>/...` con calcolo `tok/s`.
- **Guardia di sicurezza integrata:** Oscuramento automatico di chiavi API, JWT e Bearer + protezione loop SHA-256 (`HTTP 429`).
- **Monitoraggio cloud (`127.0.0.1:9099`):** Endpoint `/heartbeat` e `/event` protetti da `X-Monitor-Token` con SDK Python senza dipendenze.
- **SQLite resistente ai blackout e report:** Modalità `WAL` con pulizia automatica ed export **Markdown / CSV / JSON**.

---

## Installazione e Compilazione (Ubuntu 24.04 LTS)

### 1. Installare gli strumenti di compilazione e Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Clonare, compilare e installare il pacchetto `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Avvio e disinstallazione

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Percorsi dei File

| Componente | Percorso |
| :--- | :--- |
| Eseguibile | `/usr/bin/agent_monitor` |
| Database SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Impostazioni (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| SDK Python Cloud | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Voce Desktop | `/usr/share/applications/agent_monitor.desktop` |

---

## Collegare Agenti Locali

Tutte le richieste proxy usano un formato URL unificato (o l'intestazione `X-Agent-Id`). Usa **Collega Agente** nella barra in alto per copiare snippet pronti.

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

## Monitorare Agenti Cloud (Colab / Kaggle / RunPod / VPS)

1. Apri **Impostazioni → Sicurezza e Cloud** e imposta un `X-Monitor-Token` robusto.
2. Esponi la porta `9099` in sicurezza tramite Cloudflare Tunnel (o SSH / Tailscale).
3. Incolla l'SDK Python senza dipendenze nel notebook Colab, Kaggle o RunPod.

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

## Configurazione e Riferimento HTTP API

| Endpoint | Auth | Scopo |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Upstream | Proxy LLM streaming con token, latenza, `tok/s` e tool calls |
| `GET :9099/health` | Nessuna | Verifica stato (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Invia eventi personalizzati a Live e SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Aggiorna CPU, RAM, VRAM e task dell'agente cloud |

---

## Risoluzione dei Problemi

- **Porta `8888` o `9099` occupata:** Verifica con `ss -tulpn | grep -E '8888|9099'` e chiudi vecchie istanze dalla barra di sistema.
- **File `.db` piccolo (`4 KB`):** Normale in modalità `WAL` (`agents_monitor.db-wal`).
- **La finestra si riduce con `X`:** Comportamento voluto per mantenere attivo il proxy. Usa **Icona Tray → Esci**.

---

## 👨‍💻 Informazioni sullo Sviluppatore

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** è un esperto **Ingegnere di Sistemi, specialista Linux e informatica (dalla metà degli anni '80), professionista di Intelligenza Artificiale e Cybersecurity**. Creatore di **The Hackers** e dell'iniziativa **PAIS**, sviluppa strumenti open-source pratici per l'IA locale e la sicurezza.

**Contatti e Link:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Contributori

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Hardening di sicurezza di `LlmProxyServer` ed `EventServer` + suite Qt Test in CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); supporto nativo Windows, mappatura `Port → PID → Agent`, albero dei processi, Budget Guard (`HTTP 429`), Trace Replay offline, report SARIF 2.1.0, registro di audit (`JSON/CSV`) e autodiagnosi ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*I contributi della community tramite Pull Request sono benvenuti!*
<!-- CONTRIBUTORS_END -->
