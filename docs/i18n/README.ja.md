<!-- HERO_BANNER_START -->
<p align="center">
  <img src="../screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center">

# ⚡ AgentMonitorQt

### ローカル＆クラウド AI エージェント向けネイティブ C++20 / Qt6 コマンドセンター・マルチバックエンド LLM プロキシ

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](../../I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](../../LICENSE)

<br/>

🌐 [English](../../README.md) · [العربية](../../README.ar.md) · [简体中文](README.zh.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Русский](README.ru.md) · [Português](README.pt.md) · [हिन्दी](README.hi.md) · **日本語** · [한국어](README.ko.md) · [Türkçe](README.tr.md) · [Italiano](README.it.md) · [Bahasa Indonesia](README.id.md) · [فارسی](README.fa.md) · [اردو](README.ur.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Tiếng Việt](README.vi.md) · [Українська](README.uk.md)

<br/>

📘 [PDF Complete Manual](../AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](../../I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 初回パブリックベータ版 (v1.0.0-beta.1)**  
> AgentMonitorQt の初回実験リリースです。ローカル/クラウド監視、ストリーミングプロキシ、セキュリティガード、20言語 (RTL/LTR) UI がテスト可能です。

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

## 概要

**AgentMonitorQt** は **C++20 / Qt6** で構築された超軽量（約 20 MB RAM）のネイティブ Linux デスクトップアプリです。ローカル（`/proc`, `Ollama`, `llama.cpp`, `vLLM`）およびクラウド GPU（**Google Colab, Kaggle, RunPod, Vast.ai, VPS**）上の複数 AI エージェントを一元監視・保護します。

---

## アーキテクチャ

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

## 主な機能

- **20言語標準搭載（完全 RTL/LTR 対応）：** ヘッダーや設定から即座に切替可能。
- **2つのモダンテーマ：** **Obsidian Neon (ダーク)** と **Nordic Daylight (ライト)**、`QPainter` リアルタイムメモリグラフ搭載。
- **低負荷テレメトリ（`/proc` + GPU）：** `/proc` から CPU%・`VmRSS` を直接取得し、`nvidia-smi` で VRAM と温度を非同期監視。
- **マルチバックエンド LLM プロキシ（`127.0.0.1:8888`）：** `/agent/<id>/<backend>/...` により SSE/NDJSON ストリーミングと `tok/s` 計測を両立。
- **内蔵セキュリティガード：** API キー・JWT・Bearer トークンの自動マスクと SHA-256 ループ検知（`HTTP 429` ブロック対応）。
- **クラウドエージェント監視（`127.0.0.1:9099`）：** `X-Monitor-Token` 認証付き `/heartbeat`・`/event` と依存ゼロ Python SDK。
- **耐停電 SQLite とレポート出力：** `WAL + synchronous=NORMAL`、自動データ整理、**Markdown / CSV / JSON** 出力。

---

## インストールとビルド (Ubuntu 24.04 LTS)

### 1. ビルドツールと Qt6 依存パッケージのインストール

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. クローン・ビルド・`.deb` パッケージのインストール

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. 起動とアンインストール

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## ファイル配置

| コンポーネント | パス |
| :--- | :--- |
| 実行ファイル | `/usr/bin/agent_monitor` |
| SQLite データベース (WAL) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| 設定ファイル (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| クラウド用 Python SDK | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| デスクトップエントリ | `/usr/share/applications/agent_monitor.desktop` |

---

## ローカル AI エージェントの接続

すべてのプロキシ通信は統一 URL 形式（または `X-Agent-Id` ヘッダー）を使用します。ヘッダーの **エージェント接続** から設定を即コピーできます。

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

## クラウドエージェントの監視 (Colab / Kaggle / RunPod / VPS)

1. **設定 → セキュリティとクラウド** で `X-Monitor-Token` を設定します。
2. Cloudflare Tunnel（または SSH / Tailscale）でポート `9099` を安全に公開します。
3. Colab・Kaggle・RunPod のノートブックに Python SDK を貼り付けて実行します。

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

## 設定と HTTP API リファレンス

| エンドポイント | 認証 | 用途 |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | 上流継承 | トークン・遅延・`tok/s`・ツール呼び出し記録付きストリーミングプロキシ |
| `GET :9099/health` | なし | ヘルスチェック (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | ライブログおよび SQLite へのカスタムイベント送信 |
| `POST :9099/heartbeat` | `X-Monitor-Token` | クラウドエージェントの CPU/RAM/VRAM ステータス更新 |

---

## トラブルシューティング

- **ポート `8888`/`9099` 使用中：** `ss -tulpn | grep -E '8888|9099'` で確認し、トレイから旧インスタンスを終了してください。
- **`.db` が小さく表示される (`4 KB`)：** `WAL` モードの正常挙動です（`agents_monitor.db-wal` に一時記録）。
- **`X` でウィンドウが隠れる：** プロキシ継続のためシステムトレイに常駐します。完全終了はトレイメニューから行ってください。

---

## 👨‍💻 開発者について

**Ali Al-Kazaly (علي عاصف) — aLi GeNiUs** は 1980 年代半ばからの豊富な経験を持つ**システムエンジニア、Linux・コンピューティング専門家、AI およびサイバーセキュリティ専門家**です。**The Hackers** と **PAIS** イニシアチブの創設者として、実践的で軽量なオープンソース AI・セキュリティツールを開発しています。

**リンクとフォロー:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
## 🤝 コントリビューター

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — `LlmProxyServer`・`EventServer` のセキュリティ強化と CI 向け Qt Test 追加 ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1))、ネイティブ Windows 対応、`Port → PID → Agent` マッピング、プロセスツリー、予算ガード (`HTTP 429`)、オフライン Trace Replay、SARIF 2.1.0、監査ログ (`JSON/CSV`)、セルフチェック ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2))。

*Pull Request によるコミュニティからの貢献を歓迎します！*
<!-- CONTRIBUTORS_END -->
