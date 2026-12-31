<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### Centro de mando nativo C++20 / Qt6, proxy inverso LLM multimotor y monitor de telemetría para agentes IA locales y en la nube

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · **Español** · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 Primera Versión Beta Pública (v1.0.0-beta.1)**  
> Esta es la primera versión experimental de AgentMonitorQt. La telemetría local/nube, el proxy en streaming, la seguridad y la interfaz en 20 idiomas (RTL/LTR) están listos para pruebas reales.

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

## Descripción General

**AgentMonitorQt** es una aplicación de escritorio Linux nativa y ultraligera (~20 MB de RAM) creada en **C++20 y Qt6** para observar, proteger y evaluar múltiples agentes de IA en paralelo, tanto localmente (`/proc`, `Ollama`, `llama.cpp`, `vLLM`) como en plataformas GPU en la nube (**Google Colab, Kaggle, RunPod, Vast.ai y VPS**).

---

## Arquitectura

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

## Características Principales

- **20 idiomas integrados (RTL/LTR completo):** Cambio instantáneo desde la barra superior o Ajustes con adaptación automática del diseño y estilos.
- **Dos temas modernos:** Alternancia inmediata entre **Obsidian Neon (Oscuro)** y **Nordic Daylight (Claro)** con gráficos `Sparkline` en vivo.
- **Telemetría nativa (`/proc` + GPU):** Lectura directa de CPU%, `VmRSS` y monitoreo no bloqueante de VRAM y temperatura vía `nvidia-smi`.
- **Proxy LLM multimotor (`127.0.0.1:8888`):** Enruta `ollama`, `llama.cpp`, `openai` y motores personalizados mediante `/agent/<id>/<backend>/...` con streaming real y medición de `tok/s`.
- **Protector de seguridad integrado:** Ocultación automática de claves API, JWT y Bearer antes de mostrar o guardar, más detector de bucles SHA-256 (`HTTP 429`).
- **Monitoreo de agentes en la nube (`127.0.0.1:9099`):** Recibe latidos `/heartbeat` y eventos `/event` desde Colab, Kaggle y RunPod con `X-Monitor-Token` y SDK Python sin dependencias.
- **SQLite seguro ante cortes de energía:** Modo `WAL + synchronous=NORMAL + wal_autocheckpoint=100`, limpieza automática en segundo plano y exportación **Markdown / CSV / JSON**.

---

## Instalación y Compilación (Ubuntu 24.04 LTS)

### 1. Instalar dependencias de compilación y Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. Clonar, compilar e instalar el paquete `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. Ejecución y desinstalación

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## Rutas de Archivos

| Componente | Ruta del Sistema |
| :--- | :--- |
| Binario ejecutable | `/usr/bin/agent_monitor` |
| Base de datos SQLite (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| Configuración (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| SDK Python para la nube | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| Acceso directo de escritorio | `/usr/share/applications/agent_monitor.desktop` |

---

## Conexión de Agentes Locales

Todas las peticiones proxy siguen un formato unificado (o la cabecera `X-Agent-Id`). Usa el botón **Conectar Agente** en la barra superior para copiar configuraciones listas.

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

## Monitoreo de Agentes en la Nube (Colab / Kaggle / RunPod / VPS)

1. Abre **Ajustes → Seguridad y Nube** y define un secreto en **Token de Acceso (`X-Monitor-Token`)**.
2. Expón el puerto `9099` de forma segura con Cloudflare Tunnel (o SSH Reverse Tunnel / Tailscale).
3. Pega el SDK Python sin dependencias en tu cuaderno de Colab, Kaggle o RunPod para enviar CPU, RAM, VRAM y eventos en vivo.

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

## Configuración y Referencia HTTP API

| Endpoint | Auth | Propósito |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | Proveedor | Proxy LLM en streaming con métricas de tokens, latencia, `tok/s` y herramientas |
| `GET :9099/health` | Ninguna | Comprobación de estado (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | Envía eventos personalizados al flujo en vivo y a SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | Registra y actualiza CPU, RAM, VRAM y tarea del agente en la nube |

---

## Solución de Problemas

- **Puerto `8888` o `9099` ocupado:** Ejecuta `ss -tulpn | grep -E '8888|9099'` y cierra cualquier instancia previa desde la bandeja del sistema.
- **Archivo `.db` pequeño (`4 KB`) tras peticiones:** Normal en modo `WAL`; las escrituras recientes están en `agents_monitor.db-wal`.
- **La ventana se oculta al pulsar `X`:** Comportamiento intencional para mantener el proxy activo en segundo plano. Usa **Icono de bandeja → Salir** para cerrar totalmente.

---

## 👨‍💻 Acerca del Desarrollador

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** es un **Ingeniero de Sistemas veterano, especialista en Linux e informática (desde mediados de los años 80), profesional de Inteligencia Artificial y Ciberseguridad**. Creador de **The Hackers** y de la iniciativa **PAIS**, desarrolla herramientas open-source prácticas y probadas en campo para IA local, observabilidad de sistemas y seguridad en IA.

**Conectar y Seguir:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 Colaboradores

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — Endurecimiento de `LlmProxyServer` y `EventServer` + suite Qt Test en CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); soporte nativo para Windows, mapeo `Port → PID → Agent`, árbol de procesos, Budget Guard (`HTTP 429`), Trace Replay sin conexión, informes SARIF 2.1.0, registro de auditoría (`JSON/CSV`) y autodiagnóstico ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*¡Las contribuciones de la comunidad son bienvenidas mediante Pull Requests!*
<!-- CONTRIBUTORS_END -->
