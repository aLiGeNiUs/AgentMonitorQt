<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Centre de commande natif C++20 / Qt6, proxy inverse LLM multi-moteurs et moniteur de télémétrie pour agents IA locaux et cloud

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · **Français** · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Première Version Bêta Publique (v1.0.0-beta.1)**  
> Ceci est la première version expérimentale publique d'AgentMonitorQt. La télémétrie locale/cloud, le proxy streaming, la sécurité et l'interface en 20 langues (RTL/LTR) sont prêts pour vos tests.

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

## Présentation

**AgentMonitorQt** est une application Linux native ultra-légère (~20 Mo RAM) conçue en **C++20 et Qt6** pour observer, sécuriser et évaluer simultanément des agents IA locaux (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) et distants sur **Google Colab, Kaggle, RunPod, Vast.ai et VPS**.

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

## Fonctionnalités Clés

- **20 langues intégrées (RTL/LTR complet) :** Changement instantané depuis la barre supérieure ou les Paramètres avec adaptation complète de la mise en page.
- **Double thème moderne :** Bascule instantanée entre **Obsidian Neon (Sombre)** et **Nordic Daylight (Clair)** avec courbes `Sparkline` en temps réel.
- **Télémétrie système native (`/proc` + GPU) :** Lecture directe CPU% / `VmRSS` et suivi asynchrone VRAM et température via `nvidia-smi`.
- **Proxy LLM streaming multi-moteurs (`127.0.0.1:8888`) :** Routage `ollama`, `llama.cpp`, `openai` et moteurs personnalisés via `/agent/<id>/<backend>/...` avec calcul `tok/s`.
- **Garde de sécurité intégré :** Masquage automatique des clés API, JWT et Bearer avant affichage/stockage, plus garde-boucle SHA-256 (`HTTP 429`).
- **Supervision d'agents cloud (`127.0.0.1:9099`) :** Endpoints `/heartbeat` et `/event` protégés par `X-Monitor-Token` avec SDK Python sans dépendance.
- **SQLite résilient aux coupures de courant :** Mode `WAL + synchronous=NORMAL + wal_autocheckpoint=100`, purge automatique et export **Markdown / CSV / JSON**.

---

## Installation et Compilation (Ubuntu 24.04 LTS)

### 1. Installer les dépendances de compilation et Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Cloner, compiler et installer le paquet `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Lancement et désinstallation

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Emplacements des Fichiers

| Composant | Chemin Système |
| :--- | :--- |
| Binaire exécutable | `/usr/bin/agent_monitor` |
| Base SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Paramètres (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| SDK Python Cloud | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Entrée Desktop | `/usr/share/applications/agent_monitor.desktop` |

---

## Connecter des Agents Locaux

Toutes les requêtes suivent un format d'URL unifié (ou l'en-tête `X-Agent-Id`). Cliquez sur **Connecter Agent** dans l'en-tête pour générer et copier vos extraits.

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

## Superviser des Agents Cloud (Colab / Kaggle / RunPod / VPS)

1. Ouvrez **Paramètres → Sécurité & Cloud** et définissez un secret dans **Jeton d'Accès (`X-Monitor-Token`)**.
2. Exposez le port `9099` en toute sécurité via Cloudflare Tunnel (ou SSH Reverse Tunnel / Tailscale).
3. Collez le rapporteur Python sans dépendance dans votre notebook Colab, Kaggle ou RunPod.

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

## Configuration et Référence HTTP API

| Endpoint | Auth | Rôle |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Fournisseur | Proxy LLM streaming avec jetons, latence, `tok/s` et appels d'outils |
| `GET :9099/health` | Aucune | Vérification de disponibilité (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Envoi d'événements en direct vers l'interface et SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Enregistrement et mise à jour CPU/RAM/VRAM des agents cloud |

---

## Dépannage

- **Port `8888` ou `9099` occupé :** Exécutez `ss -tulpn | grep -E '8888|9099'` et fermez toute ancienne instance depuis la zone de notification.
- **Fichier `.db` de petite taille (`4 Ko`) :** Normal en mode `WAL` ; les écritures récentes résident dans `agents_monitor.db-wal`.
- **La fenêtre se réduit au clic sur `X` :** Comportement prévu pour garder le proxy actif. Utilisez **Icône Tray → Quitter** pour arrêter complètement.

---

## 👨‍💻 À propos du Développeur

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** est un **Ingénieur Systèmes chevronné, spécialiste Linux et informatique (depuis le milieu des années 1980), expert en Intelligence Artificielle et Cybersécurité**. Créateur de **The Hackers** et de l'initiative **PAIS**, il conçoit des outils open-source légers et éprouvés sur le terrain pour l'IA locale et la sécurité.

**Liens & Réseaux:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Contributeurs

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Renforcement sécuritaire de `LlmProxyServer` et `EventServer` + suite Qt Test dans le CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)) ; support natif Windows, mappage `Port → PID → Agent`, arborescence des processus, Budget Guard (`HTTP 429`), Trace Replay hors ligne, rapports SARIF 2.1.0, journal d'audit (`JSON/CSV`) et autodiagnostic ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Les contributions communautaires via Pull Requests sont les bienvenues !*
<!-- CONTRIBUTORS_END -->
