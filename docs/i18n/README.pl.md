<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Natywne centrum dowodzenia C++20 / Qt6, wielosilnikowe reverse proxy LLM i monitor telemetrii dla lokalnych i chmurowych agentów AI

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · **Polski** · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Pierwsza Publiczna Wersja Beta (v1.0.0-beta.1)**  
> To pierwsze publiczne wydanie eksperymentalne AgentMonitorQt. Telemetria lokalna i chmurowa, proxy strumieniowe, strażnik bezpieczeństwa oraz 20 języków (RTL/LTR) są gotowe do testów.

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

## Przegląd

**AgentMonitorQt** to ultralekka (~20 MB RAM) natywna aplikacja desktopowa Linux w **C++20 i Qt6** do jednoczesnego monitorowania, zabezpieczania i analizy agentów AI lokalnych (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) oraz chmurowych (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Architektura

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

## Główne Funkcje

- **20 wbudowanych języków (pełne RTL/LTR):** Natychmiastowe przełączanie języka z paska górnego lub Ustawień.
- **Dwa nowoczesne motywy:** **Obsidian Neon (Ciemny)** i **Nordic Daylight (Jasny)** z wykresem `Sparkline` na żywo.
- **Natywna telemetria (`/proc` + GPU):** Bezpośredni odczyt CPU%/`VmRSS` oraz asynchroniczny odczyt VRAM i temperatury przez `nvidia-smi`.
- **Wielosilnikowe proxy LLM (`127.0.0.1:8888`):** Routing `/agent/<id>/<backend>/...` ze streamingiem SSE/NDJSON i pomiarem `tok/s`.
- **Wbudowany strażnik bezpieczeństwa:** Automatyczne maskowanie kluczy API, JWT i Bearer + wykrywanie pętli SHA-256 (`HTTP 429`).
- **Monitoring agentów chmurowych (`127.0.0.1:9099`):** Endpointy `/heartbeat` i `/event` z `X-Monitor-Token` i SDK Python bez zależności.
- **Odporny SQLite i raporty:** Tryb `WAL`, automatyczne czyszczenie i eksport **Markdown / CSV / JSON**.

---

## Instalacja i Kompilacja (Ubuntu 24.04 LTS)

### 1. Instalacja narzędzi budowania i Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Klonowanie, budowanie i instalacja pakietu `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Uruchamianie i odinstalowanie

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Lokalizacje Plików

| Komponent | Ścieżka Systemowa |
| :--- | :--- |
| Plik wykonywalny | `/usr/bin/agent_monitor` |
| Baza SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Ustawienia (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Chmurowe Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Skrót pulpitu | `/usr/share/applications/agent_monitor.desktop` |

---

## Podłączanie Lokalnych Agentów AI

Wszystkie żądania proxy używają ujednoliconego formatu URL (lub nagłówka `X-Agent-Id`). Kliknij **Połącz Agenta**, aby skopiować gotowy kod.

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

## Monitoring Agentów w Chmurze (Colab / Kaggle / RunPod / VPS)

1. Otwórz **Ustawienia → Bezpieczeństwo i Chmura** i ustaw silny `X-Monitor-Token`.
2. Bezpiecznie udostępnij port `9099` przez Cloudflare Tunnel (lub SSH / Tailscale).
3. Wklej bez-zależnościowy skrypt Python do notatnika Colab, Kaggle lub RunPod.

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

## Konfiguracja i Referencja HTTP API

| Endpoint | Autoryzacja | Cel |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Dostawca | Strumieniowe proxy LLM z tokenami, opóźnieniem, `tok/s` i narzędziami |
| `GET :9099/health` | Brak | Kontrola dostępności (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Przesyłanie zdarzeń do strumienia i SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Aktualizacja CPU, RAM i VRAM agenta w chmurze |

---

## Rozwiązywanie Problemów

- **Port `8888` lub `9099` zajęty:** Sprawdź `ss -tulpn | grep -E '8888|9099'` i zamknij starą instancję w zasobniku.
- **Mały rozmiar `.db` (`4 KB`):** Normalne w trybie `WAL` (`agents_monitor.db-wal`).
- **Okno chowa się po kliknięciu `X`:** Celowe działanie zasobnika systemowego. Pełne zamknięcie: **Ikona Tray → Zakończ**.

---

## 👨‍💻 O Twórcy

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** to doświadczony **Inżynier Systemów, specjalista Linux i informatyki (od połowy lat 80.), ekspert AI i Cyberbezpieczeństwa**. Twórca **The Hackers** oraz inicjatywy **PAIS**, buduje praktyczne narzędzia open-source dla lokalnego AI i bezpieczeństwa.

**Kontakt i Linki:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Współtwórcy

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Wzmocnienie bezpieczeństwa `LlmProxyServer` i `EventServer` + testy Qt Test w CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); natywne wsparcie Windows, mapowanie `Port → PID → Agent`, drzewo procesów, Budget Guard (`HTTP 429`), offline Trace Replay, raporty SARIF 2.1.0, dziennik audytu (`JSON/CSV`) i autotest ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Zapraszamy społeczność do współtworzenia poprzez Pull Requests!*
<!-- CONTRIBUTORS_END -->
