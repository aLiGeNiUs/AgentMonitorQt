<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Нативный командный центр на C++20 / Qt6, мультибэкенд LLM-прокси и монитор телеметрии для локальных и облачных ИИ-агентов

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · **Русский** · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Первый публичный бета-релиз (v1.0.0-beta.1)**  
> Это первая экспериментальная публичная версия AgentMonitorQt. Локальная и облачная телеметрия, потоковый прокси, защита секретов и интерфейс на 20 языках (RTL/LTR) готовы к тестированию.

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

## Обзор

**AgentMonitorQt** — сверхлёгкое (~20 МБ ОЗУ) нативное Linux-приложение на **C++20 и Qt6** для наблюдения, защиты и замера производительности локальных (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) и облачных ИИ-агентов (**Google Colab, Kaggle, RunPod, Vast.ai, VPS**).

---

## Архитектура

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

## Ключевые возможности

- **20 встроенных языков (полный RTL/LTR):** Мгновенное переключение языка с автоматической перестройкой макета и стилей.
- **Две современные темы:** Переключение между **Obsidian Neon (Тёмная)** и **Nordic Daylight (Светлая)** с живым графиком `Sparkline`.
- **Системная телеметрия (`/proc` + GPU):** Чтение CPU% и `VmRSS` напрямую из `/proc`, а также неблокирующий мониторинг VRAM и температуры через `nvidia-smi`.
- **Мультибэкенд потоковый LLM-прокси (`127.0.0.1:8888`):** Маршрутизация `ollama`, `llama.cpp`, `openai` и пользовательских бэкендов через `/agent/<id>/<backend>/...` с подсчётом `tok/s`.
- **Встроенная защита (Security Guard):** Автоматическое скрытие API-ключей, JWT и Bearer-токенов + защита от зацикливания SHA-256 (`HTTP 429`).
- **Облачная телеметрия (`127.0.0.1:9099`):** Приём `/heartbeat` и `/event` из Colab/Kaggle/RunPod по токену `X-Monitor-Token` с Python SDK без зависимостей.
- **Отказоустойчивый SQLite и отчёты:** Режим `WAL + synchronous=NORMAL + wal_autocheckpoint=100`, фоновая очистка и экспорт **Markdown / CSV / JSON**.

---

## Установка и сборка (Ubuntu 24.04 LTS)

### 1. Установка инструментов сборки и Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Клонирование, сборка и установка `.deb` пакета

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Запуск и удаление

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Расположение файлов

| Компонент | Путь в системе |
| :--- | :--- |
| Исполняемый файл | `/usr/bin/agent_monitor` |
| База SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Настройки (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| Облачный Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Ярлык рабочего стола | `/usr/share/applications/agent_monitor.desktop` |

---

## Подключение локальных ИИ-агентов

Все запросы прокси используют единый формат URL (или заголовок `X-Agent-Id`). Нажмите **Подключить агента** в шапке для копирования готовых команд.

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

## Мониторинг облачных агентов (Colab / Kaggle / RunPod / VPS)

1. Откройте **Настройки → Безопасность и облако** и задайте секретный **Токен (`X-Monitor-Token`)**.
2. Откройте туннель на локальный порт `9099` через Cloudflare Tunnel (или SSH Reverse Tunnel / Tailscale).
3. Вставьте Python-скрипт без зависимостей в ячейку Colab, Kaggle или RunPod для отправки метрик CPU, RAM, VRAM и событий.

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

## Настройки и справочник HTTP API

| Маршрут | Авторизация | Назначение |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Провайдер | Потоковый LLM-прокси с учётом токенов, задержки, `tok/s` и вызовов инструментов |
| `GET :9099/health` | Нет | Проверка доступности (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Отправка событий в прямой поток и SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Обновление статуса и ресурсов облачного агента |

---

## Решение проблем

- **Порт `8888` или `9099` занят:** Проверьте командой `ss -tulpn | grep -E '8888|9099'` и закройте старую копию в трее.
- **Малый размер `.db` (`4 КБ`):** Нормально для режима `WAL` — свежие записи находятся в `agents_monitor.db-wal`.
- **Окно скрывается при нажатии `X`:** Приложение продолжает работу в трее. Для полного выхода нажмите **Иконка в трее → Выход**.

---

## 👨‍💻 О разработчике

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** — опытный **системный инженер, специалист по Linux и вычислительным системам (с середины 1980-х годов), эксперт по искусственному интеллекту и кибербезопасности**. Создатель платформы **The Hackers** и инициативы **PAIS**, разрабатывает практичные open-source инструменты для локального ИИ и безопасности.

**Контакты и ссылки:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Участники разработки

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Усиление безопасности `LlmProxyServer` и `EventServer` + набор тестов Qt Test в CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); нативная поддержка Windows, карта `Port → PID → Agent`, дерево процессов, контроль бюджета (`HTTP 429`), офлайн-повтор трассировок, экспорт SARIF 2.1.0, журнал аудита (`JSON/CSV`) и самопроверка ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Мы приветствуем вклад сообщества через Pull Requests!*
<!-- CONTRIBUTORS_END -->
