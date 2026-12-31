<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Нативний командний центр на C++20 / Qt6, мультибекенд LLM-проксі та монітор телеметрії для локальних і хмарних ШІ-агентів

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · **Українська**

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Перший публічний бета-реліз (v1.0.0-beta.1)**  
> Це перша експериментальна публічна версія AgentMonitorQt. Локальна та хмарна телеметрія, потоковий проксі, захист секретів і 20 мов (RTL/LTR) готові до тестування.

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

## Огляд

**AgentMonitorQt** — надлегкий (~20 МБ ОЗП) нативний Linux-додаток на **C++20 і Qt6** для моніторингу, захисту й оцінки продуктивності локальних (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) та хмарних ШІ-агентів (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Архітектура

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

## Ключові можливості

- **20 вбудованих мов (повний RTL/LTR):** Миттєве перемикання мови з автоматичним оновленням макета та стилів.
- **Дві сучасні теми:** **Obsidian Neon (Темна)** і **Nordic Daylight (Світла)** із живим графіком `Sparkline`.
- **Системна телеметрія (`/proc` + GPU):** Пряме зчитування CPU%/`VmRSS` та асинхронний моніторинг VRAM і температури через `nvidia-smi`.
- **Мультибекенд потоковий LLM-проксі (`127.0.0.1:8888`):** Маршрутизація `/agent/<id>/<backend>/...` із вимірюванням `tok/s`.
- **Вбудований захист (Security Guard):** Автоматичне приховування API-ключів, JWT і Bearer + захист від зациклення SHA-256 (`HTTP 429`).
- **Хмарна телеметрія (`127.0.0.1:9099`):** Прийом `/heartbeat` і `/event` із `X-Monitor-Token` та Python SDK без залежностей.
- **Надійний SQLite і звіти:** Режим `WAL + synchronous=NORMAL`, фонове очищення та експорт **Markdown / CSV / JSON**.

---

## Встановлення та збірка (Ubuntu 24.04 LTS)

### 1. Встановлення інструментів збірки та Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Клонування, збірка та встановлення `.deb` пакета

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Запуск і видалення

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Розташування файлів

| Компонент | Шлях у системі |
| :--- | :--- |
| Виконуваний файл | `/usr/bin/agent_monitor` |
| База SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Налаштування (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Хмарний Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Ярлик робочого столу | `/usr/share/applications/agent_monitor.desktop` |

---

## Підключення локальних ШІ-агентів

Усі запити проксі використовують єдиний формат URL (або заголовок `X-Agent-Id`). Натисніть **Підключити агента** у верхній панелі для швидкого копіювання.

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

## Моніторинг хмарних агентів (Colab / Kaggle / RunPod / VPS)

1. Відкрийте **Налаштування → Безпека та хмара** й задайте надійний `X-Monitor-Token`.
2. Безпечно відкрийте порт `9099` через Cloudflare Tunnel (або SSH / Tailscale).
3. Вставте Python SDK без залежностей у ноутбук Colab, Kaggle чи RunPod.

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

## Налаштування та довідник HTTP API

| Маршрут | Авторизація | Призначення |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Провайдер | Потоковий LLM-проксі з обліком токенів, затримки, `tok/s` та інструментів |
| `GET :9099/health` | Немає | Перевірка стану (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Надсилання подій у прямий потік і SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Оновлення CPU, RAM і VRAM хмарного агента |

---

## Усунення несправностей

- **Порт `8888` або `9099` зайнятий:** Перевірте `ss -tulpn | grep -E '8888|9099'` і закрийте попередній процес у треї.
- **Малий розмір `.db` (`4 КБ`):** Нормально для режиму `WAL` (`agents_monitor.db-wal`).
- **Вікно ховається при натисканні `X`:** Проксі продовжує працювати у фоні. Повний вихід — через **Іконку в треї → Вихід**.

---

## 👨‍💻 Про розробника

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** — досвідчений **системний інженер, фахівець із Linux та обчислень (із середини 1980-х років), експерт зі штучного інтелекту та кібербезпеки**. Засновник **The Hackers** та ініціативи **PAIS**, створює практичні open-source інструменти для локального ШІ та безпеки.

**Контакти та посилання:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Учасники розробки

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Посилення безпеки `LlmProxyServer` і `EventServer` + набір тестів Qt Test у CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); нативна підтримка Windows, мапа `Port → PID → Agent`, дерево процесів, контроль бюджету (`HTTP 429`), офлайн-повтор трасувань, експорт SARIF 2.1.0, журнал аудиту (`JSON/CSV`) та самоперевірка ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Вітаємо внески спільноти через Pull Requests!*
<!-- CONTRIBUTORS_END -->
