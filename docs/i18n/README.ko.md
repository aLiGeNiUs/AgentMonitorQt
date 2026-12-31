<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### 로컬 및 클라우드 AI 에이전트를 위한 네이티브 C++20 / Qt6 커맨드 센터 및 멀티 백엔드 LLM 프록시

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · [日本語](README.ja.md) · **한국어** · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 첫 번째 공개 베타 릴리스 (v1.0.0-beta.1)**  
> AgentMonitorQt의 첫 번째 실험적 공개 버전입니다. 로컬/클라우드 모니터링, 스트리밍 프록시, 보안 가드 및 20개 언어(RTL/LTR) UI가 실전 테스트 준비를 마쳤습니다.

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

## 개요

**AgentMonitorQt**는 **C++20과 Qt6**으로 제작된 초경량(~20 MB RAM) 네이티브 Linux 데스크톱 도구입니다. 로컬(`/proc`, `Ollama`, `llama.cpp`, `vLLM`)과 클라우드 GPU(**Google Colab, Kaggle, RunPod, Vast.ai, VPS**)의 여러 AI 에이전트를 동시에 관찰하고 보호합니다.

---

## 아키텍처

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

## 주요 기능

- **20개 언어 기본 내장 (완벽한 RTL/LTR):** 상단 바 또는 설정에서 즉시 언어 및 방향 전환.
- **모던 듀얼 테마:** **Obsidian Neon(다크)** 및 **Nordic Daylight(라이트)** 즉시 전환, 실시간 `Sparkline` 그래프.
- **초경량 시스템 텔레메트리 (`/proc` + GPU):** `/proc`에서 CPU%/`VmRSS` 직접 수집 및 `nvidia-smi` 비동기 VRAM/온도 모니터링.
- **멀티 백엔드 스트리밍 LLM 프록시 (`127.0.0.1:8888`):** `/agent/<id>/<backend>/...` 경로로 실시간 SSE/NDJSON 스트리밍 및 `tok/s` 측정.
- **내장 보안 가드:** API 키, JWT, Bearer 토큰 자동 마스킹 + SHA-256 루프 감지(`HTTP 429` 차단 선택 가능).
- **클라우드 에이전트 모니터링 (`127.0.0.1:9099`):** `X-Monitor-Token` 인증 기반 `/heartbeat`·`/event` 및 무의존성 Python SDK.
- **정전 안전 SQLite 및 리포트:** `WAL + synchronous=NORMAL`, 백그라운드 자동 정리, **Markdown / CSV / JSON** 내보내기.

---

## 설치 및 빌드 (Ubuntu 24.04 LTS)

### 1. 빌드 도구 및 Qt6 패키지 설치

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. 클론, 빌드 및 `.deb` 패키지 설치

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. 실행 및 제거

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## 파일 위치

| 구성 요소 | 시스템 경로 |
| :--- | :--- |
| 실행 바이너리 | `/usr/bin/agent_monitor` |
| SQLite 데이터베이스 (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| 사용자 설정 (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| 클라우드 Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| 데스크톱 항목 | `/usr/share/applications/agent_monitor.desktop` |

---

## 로컬 AI 에이전트 연결

모든 프록시 요청은 통합 URL 형식(또는 `X-Agent-Id` 헤더)을 따릅니다. 상단의 **에이전트 연결** 버튼으로 코드를 바로 복사할 수 있습니다.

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

## 클라우드 에이전트 모니터링 (Colab / Kaggle / RunPod / VPS)

1. **설정 → 보안 및 클라우드**에서 강력한 `X-Monitor-Token`을 설정합니다.
2. Cloudflare Tunnel(또는 SSH / Tailscale)로 로컬 `9099` 포트를 안전하게 노출합니다.
3. Colab, Kaggle 또는 RunPod 노트북에 무의존성 Python SDK를 붙여넣어 실행합니다.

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

## 설정 및 HTTP API 참조

| 엔드포인트 | 인증 | 용도 |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | 업스트림 | 토큰, 지연 시간, `tok/s`, 도구 호출을 기록하는 스트리밍 LLM 프록시 |
| `GET :9099/health` | 없음 | 상태 확인 (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | 실시간 스트림 및 SQLite에 사용자 이벤트 기록 |
| `POST :9099/heartbeat` | `X-Monitor-Token` | 클라우드 에이전트 CPU/RAM/VRAM 상태 업데이트 |

---

## 문제 해결

- **`8888`/`9099` 포트 사용 중:** `ss -tulpn | grep -E '8888|9099'`로 확인 후 트레이에서 기존 인스턴스를 종료하세요.
- **`.db` 파일이 작게 표시됨 (`4 KB`):** `WAL` 모드의 정상 동작입니다(`agents_monitor.db-wal`).
- **`X` 클릭 시 창 숨김:** 백그라운드 유지를 위한 시스템 트레이 동작입니다. 완전 종료는 트레이 아이콘에서 **종료**를 선택하세요.

---

## 👨‍💻 개발자 소개

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs**는 1980년대 중반부터 활동해 온 베테랑 **시스템 엔지니어, Linux 및 컴퓨팅 전문가, 인공지능 및 사이버 보안 전문가**입니다. **The Hackers**와 **PAIS** 이니셔티브의 창립자로서 로컬 AI 엔지니어링과 보안을 위한 실용적인 오픈소스 도구를 개발합니다.

**연락처 및 링크:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 기여자

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — `LlmProxyServer` 및 `EventServer` 보안 강화와 CI용 Qt Test 추가 ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1)); 네이티브 Windows 지원, `Port → PID → Agent` 매핑, 프로세스 트리, 예산 가드 (`HTTP 429`), 오프라인 Trace Replay, SARIF 2.1.0 보고서, 감사 로그 (`JSON/CSV`), 자가 진단 ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*Pull Request를 통한 커뮤니티 기여를 환영합니다!*
<!-- CONTRIBUTORS_END -->
