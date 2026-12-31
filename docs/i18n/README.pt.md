<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Centro de comando nativo C++20 / Qt6, proxy reverso LLM multimotor e monitor de telemetria para agentes de IA locais e na nuvem

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · **Português** · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Primeira Versão Beta Pública (v1.0.0-beta.1)**  
> Esta é a primeira versão experimental pública do AgentMonitorQt. Telemetria local/nuvem, proxy em streaming, proteção de segurança e interface em 20 idiomas (RTL/LTR) estão prontos para testes.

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

## Visão Geral

**AgentMonitorQt** é um aplicativo desktop Linux nativo e ultraleve (~20 MB de RAM) em **C++20 e Qt6** para monitorar, proteger e medir o desempenho de múltiplos agentes de IA locais (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) e na nuvem (**Google Colab, Kaggle, RunPod, Vast.ai e VPS**).

---

## Arquitetura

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

## Principais Recursos

- **20 idiomas integrados (RTL/LTR completo):** Troca imediata na barra superior ou em Configurações.
- **Dois temas modernos:** Alternância instantânea entre **Obsidian Neon (Escuro)** e **Nordic Daylight (Claro)** com gráficos `Sparkline` ao vivo.
- **Telemetria nativa (`/proc` + GPU):** Leitura direta de CPU% e `VmRSS`, além de VRAM e temperatura via `nvidia-smi`.
- **Proxy LLM multimotor (`127.0.0.1:8888`):** Roteia `ollama`, `llama.cpp`, `openai` e motores personalizados com streaming SSE/NDJSON e medição de `tok/s`.
- **Guarda de segurança integrado:** Ocultação automática de chaves API, JWT e Bearer + proteção contra loops SHA-256 (`HTTP 429`).
- **Monitoramento na nuvem (`127.0.0.1:9099`):** Endpoints `/heartbeat` e `/event` com `X-Monitor-Token` e SDK Python sem dependências.
- **SQLite resistente a quedas de energia:** Modo `WAL + synchronous=NORMAL + wal_autocheckpoint=100` e exportação **Markdown / CSV / JSON**.

---

## Instalação e Compilação (Ubuntu 24.04 LTS)

### 1. Instalar dependências de compilação e Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Clonar, compilar e instalar o pacote `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Executar e desinstalar

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Locais dos Arquivos

| Componente | Caminho no Sistema |
| :--- | :--- |
| Binário executável | `/usr/bin/agent_monitor` |
| Banco SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Configurações (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| SDK Python Nuvem | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Atalho do sistema | `/usr/share/applications/agent_monitor.desktop` |

---

## Conectando Agentes Locais

Todas as requisições seguem o padrão unificado de URL (ou cabeçalho `X-Agent-Id`). Clique em **Conectar Agente** no topo para copiar snippets prontos.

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

## Monitorando Agentes na Nuvem (Colab / Kaggle / RunPod / VPS)

1. Abra **Configurações → Segurança e Nuvem** e defina um segredo em **Token (`X-Monitor-Token`)**.
2. Exponha a porta `9099` com segurança via Cloudflare Tunnel (ou SSH Reverse Tunnel / Tailscale).
3. Cole o SDK Python sem dependências no seu notebook Colab, Kaggle ou RunPod.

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

## Configuração e Referência HTTP API

| Endpoint | Auth | Finalidade |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Provedor | Proxy LLM em streaming com tokens, latência, `tok/s` e ferramentas |
| `GET :9099/health` | Nenhuma | Verificação de saúde (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Envia eventos ao vivo para a interface e SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Atualiza CPU, RAM, VRAM e tarefa do agente na nuvem |

---

## Solução de Problemas

- **Porta `8888` ou `9099` em uso:** Execute `ss -tulpn | grep -E '8888|9099'` e feche instâncias antigas na bandeja.
- **Arquivo `.db` pequeno (`4 KB`):** Comportamento normal em modo `WAL` (`agents_monitor.db-wal`).
- **Janela minimiza ao clicar em `X`:** Mantém o proxy ativo em segundo plano. Use **Ícone da bandeja → Sair**.

---

## 👨‍💻 Sobre o Desenvolvedor

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** é um **Engenheiro de Sistemas veterano, especialista em Linux e computação (desde meados dos anos 1980), profissional de Inteligência Artificial e Cibersegurança**. Criador da plataforma **The Hackers** e da iniciativa **PAIS**, constrói ferramentas open-source práticas para IA local e segurança.

**Contato e Redes:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Contribuidores

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Reforço de segurança de `LlmProxyServer` e `EventServer` + suíte Qt Test no CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); suporte nativo ao Windows, mapeamento `Port → PID → Agent`, árvore de processos, Budget Guard (`HTTP 429`), Trace Replay offline, relatórios SARIF 2.1.0, log de auditoria (`JSON/CSV`) e autoverificação ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Contribuições da comunidade via Pull Requests são muito bem-vindas!*
<!-- CONTRIBUTORS_END -->
