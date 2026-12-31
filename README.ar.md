<!-- HERO_BANNER_START -->
<p align="center">
  <img src="docs/screenshots/hero_banner.png" alt="AgentMonitorQt — Local & Cloud AI Agent Command Center" width="100%"/>
</p>
<!-- HERO_BANNER_END -->

<div align="center" dir="rtl">

# ⚡ AgentMonitorQt

### منصة قيادة ومراقبة Native بـ C++20 و Qt6، مع Proxy متعدد المحركات ومراقبة للوكلاء المحليين والسحابيين بـ 20 لغة عالمية

[![Release](https://img.shields.io/badge/release-v1.0.0--beta.1-f59e0b?style=for-the-badge)](https://github.com/aLiGeNiUs/AgentMonitorQt/releases)
[![Platform](https://img.shields.io/badge/Ubuntu-24.04%20LTS-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![SQLite](https://img.shields.io/badge/SQLite-WAL%20Crash--Safe-003B57?style=for-the-badge&logo=sqlite&logoColor=white)](https://www.sqlite.org/)
[![Languages](https://img.shields.io/badge/Languages-20%20(RTL%2FLTR)-06b6d4?style=for-the-badge)](I18N_LANGUAGES.md)
[![License](https://img.shields.io/badge/License-MIT-10b981?style=for-the-badge)](LICENSE)

<br/>

🌐 [English](README.md) · **العربية** · [简体中文](docs/i18n/README.zh.md) · [Español](docs/i18n/README.es.md) · [Français](docs/i18n/README.fr.md) · [Deutsch](docs/i18n/README.de.md) · [Русский](docs/i18n/README.ru.md) · [Português](docs/i18n/README.pt.md) · [हिन्दी](docs/i18n/README.hi.md) · [日本語](docs/i18n/README.ja.md) · [한국어](docs/i18n/README.ko.md) · [Türkçe](docs/i18n/README.tr.md) · [Italiano](docs/i18n/README.it.md) · [Bahasa Indonesia](docs/i18n/README.id.md) · [فارسی](docs/i18n/README.fa.md) · [اردو](docs/i18n/README.ur.md) · [Nederlands](docs/i18n/README.nl.md) · [Polski](docs/i18n/README.pl.md) · [Tiếng Việt](docs/i18n/README.vi.md) · [Українська](docs/i18n/README.uk.md)

<br/>

📘 [PDF Complete Manual](docs/AgentMonitorQt_Manual_v1.0.0-beta.1.pdf) • 📋 [20 Languages Matrix](I18N_LANGUAGES.md) • 🐛 [Report Issue](https://github.com/aLiGeNiUs/AgentMonitorQt/issues)

</div>

---

> **🧪 الإصدار التجريبي الأول (v1.0.0-beta.1)**  
> هذه هي النسخة التجريبية العامة الأولى من تطبيق AgentMonitorQt. جميع الوحدات الأساسية (المراقبة المحلية والسحابية، البروكسي متعدد المحركات، حارس الأمان، والواجهة بـ 20 لغة مع RTL/LTR) مكتملة وجاهزة للاختبار الميداني. يسعدنا استقبال ملاحظاتكم وتقارير الأخطاء عبر GitHub Issues.

---

<!-- SCREENSHOTS_START -->
## 📸 لقطات الشاشة

<table>
  <tr>
    <td align="center"><img src="docs/screenshots/dashboard_dark_en.png" alt="الوضع الليلي (الإنكليزية — LTR)" width="100%"/><br/><sub><b>الوضع الليلي (الإنكليزية — LTR)</b></sub></td><td align="center"><img src="docs/screenshots/dashboard_dark_ar.png" alt="الوضع الليلي (العربية — RTL كامل)" width="100%"/><br/><sub><b>الوضع الليلي (العربية — RTL كامل)</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/dashboard_light_history.png" alt="الوضع النهاري ومعاين السجل التاريخي (SQLite)" width="100%"/><br/><sub><b>الوضع النهاري ومعاين السجل التاريخي (SQLite)</b></sub></td><td align="center"><img src="docs/screenshots/settings_i18n.png" alt="إعدادات اللغات الـ 20 وحارس الأمان" width="100%"/><br/><sub><b>إعدادات اللغات الـ 20 وحارس الأمان</b></sub></td>
  </tr>
</table>

---
<!-- SCREENSHOTS_END -->

## نظرة عامة

**AgentMonitorQt** تطبيق سطح مكتب أصلي (Native) فائق الخفة (~20 MB من الذاكرة فقط، وملف تنفيذي واحد) مبني بلغة **C++20 و Qt6**. يمكّن المطورين ومهندسي الأنظمة والأمن السيبراني من مراقبة وتأمين وقياس أداء عدة وكلاء ذكاء اصطناعي في وقت واحد — سواءً كانوا يعملون **محلياً** عبر `/proc` ومحركات التشغيل (`Ollama`، `llama.cpp`، `vLLM`) أو **سحابياً** على منصات GPU مثل (**Google Colab، Kaggle، RunPod، Vast.ai، وأي VPS**).

---

## الهيكلية المعمارية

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

## المميزات الرئيسية

- **20 لغة عالمية مدمجة بالكامل (RTL/LTR):** تبديل فوري للغة من الشريط العلوي أو الإعدادات مع إعادة ضبط شاملة لاتجاه الواجهة والـ QSS في جميع النوافذ والحوارات والجداول وقائمة شريط النظام.
- **وضعان عصريان للتصميم:** تبديل بضغطة زر بين **الوضع الليلي (Obsidian Neon)** و**الوضع النهاري (Nordic Daylight)** مع رسم بياني حي للذاكرة (`Sparkline`) وتلوين تلقائي للبث الحي.
- **مراقبة فائقة الخفة من نواة النظام (`/proc` + GPU):** قراءة مباشرة لملفات `/proc/<pid>/{stat,status,cmdline}` لحساب `CPU%` والذاكرة الفعلية `VmRSS`، إضافةً إلى رصد غير حاجب لذاكرة وحرارة كرت الشاشة عبر `nvidia-smi`.
- **خادم بروكسي متعدد المحركات (`127.0.0.1:8888`):** يوجّه الطلبات بالتوازي إلى `ollama` و `llama.cpp` و `openai` وأي محركات مخصصة (`vllm`, `xai`, `openrouter`) عبر `/agent/<id>/<backend>/...` مع الحفاظ على البث الحي (SSE/NDJSON) وحساب سرعة التوليد (`tok/s`).
- **حارس الأمان المدمج (`SecurityGuard`):** **حجب تلقائي للأسرار** (`sk-`, `xai-`, `gsk_`, `hf_`, `ghp_`, `AKIA`, `AIza`, `JWT`, `Bearer`) قبل العرض أو الحفظ في `SQLite` دون تعديل الطلب الأصلي، إضافةً إلى **كاشف الحلقات المفرغة (Loop Guard)** ببصمة SHA-256 مع خيار الحجب (`HTTP 429`).
- **مراقبة الوكلاء السحابيين (`127.0.0.1:9099`):** متابعة وكلاء Colab و Kaggle و RunPod و VPS عبر `POST /heartbeat` و `POST /event` محمية بتوكن `X-Monitor-Token`، مع مكتبة بايثون بدون أي اعتماديات (`cloud_sdk/cloud_agent_reporter.py`).
- **قاعدة SQLite محصّنة ضد انقطاع الكهرباء وتقارير احترافية:** تعمل بوضع `WAL + synchronous=NORMAL + wal_autocheckpoint=100 + auto_vacuum=INCREMENTAL` مع تدوير خلفي تلقائي وتصدير تقارير **Markdown / CSV / JSON** بضغطة زر.

---

## التنصيب والبناء (Ubuntu 24.04 LTS)

### 1. تثبيت المتطلبات الأساسية وحزم Qt6

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build dpkg-dev qt6-base-dev libqt6sql6-sqlite
```

### 2. استنساخ المستودع وبناء وتثبيت حزمة `.deb`

```bash
git clone https://github.com/aLiGeNiUs/AgentMonitorQt.git
cd AgentMonitorQt
chmod +x build_deb.sh
./build_deb.sh
sudo apt install -y ./dist/agent-monitor_1.0.0_amd64.deb
```

### 3. التشغيل وإزالة التثبيت

```bash
# Launch from terminal (or open "AI Agents Monitor" from your desktop menu)
agent_monitor &

# Uninstall
sudo apt remove -y agent-monitor
```

---

## مسارات الملفات بعد التثبيت

| المكوّن | المسار على النظام |
| :--- | :--- |
| الملف التنفيذي | `/usr/bin/agent_monitor` |
| قاعدة البيانات (`SQLite WAL`) | `~/.local/share/AgentMonitorQt/agent_monitor/agents_monitor.db` |
| ملف الإعدادات (`QSettings`) | `~/.config/AgentMonitorQt/agent_monitor.conf` |
| مكتبة المراقبة السحابية (Python SDK) | `/usr/share/agent_monitor/cloud_sdk/cloud_agent_reporter.py` |
| اختصار قائمة التطبيقات والأيقونة | `/usr/share/applications/agent_monitor.desktop` |

---

## ربط الوكلاء المحليين

تتبع جميع طلبات البروكسي صيغة موحدة وبسيطة (أو عبر تمرير الترويسة `X-Agent-Id`). كما يمكنك الضغط على زر **ربط وكيل** في الشريط العلوي لتوليد ونسخ أوامر الربط جاهزة لأي وكيل.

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

## مراقبة الوكلاء السحابيين (Colab / Kaggle / RunPod / VPS)

1. افتح **الإعدادات ← الأمان والسحابة** وضع توكن سري قوي في حقل **توكن الحماية (`X-Monitor-Token`)**.
2. افتح نفقاً آمناً لمنفذ الاستقبال المحلي `9099` عبر Cloudflare Tunnel (أو SSH Reverse Tunnel / Tailscale).
3. الصق كود المراقب الخفيف (بدون أي مكتبات خارجية) داخل خلية Colab أو Kaggle أو RunPod لبث قراءات CPU و RAM و GPU VRAM وأحداث الأدوات مباشرة إلى شاشة جهازك.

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

## الإعدادات ومرجع نقاط الاتصال (HTTP API)

| نقطة الاتصال | التوثيق | الوظيفة |
| :--- | :--- | :--- |
| `ANY :8888/agent/<id>/<backend>/<path>` | المزود | بروكسي متعدد المحركات مع بث حي وحساب التوكنز والزمن و `tok/s` والأدوات |
| `GET :9099/health` | بدون | فحص جاهزية النفق والخادم (`{"status":"ok","version":"1.0.0"}`) |
| `POST :9099/event` | `X-Monitor-Token` | إرسال أحداث مخصصة (`info`, `tool_call`, `error`, `cloud`) للبث الحي و SQLite |
| `POST :9099/heartbeat` | `X-Monitor-Token` | تسجيل وتحديث موارد وحالة الوكيل السحابي (CPU/RAM/VRAM/Task) |

---

## استكشاف الأخطاء وحلها

- **المنفذ `8888` أو `9099` مشغول بالفعل:** نفّذ `ss -tulpn | grep -E '8888|9099'` وأغلق أي نسخة سابقة من قائمة الـ System Tray.
- **ظهور حجم ملف `.db` صغيراً (`4 KB`) بعد الطلبات:** سلوك طبيعي في وضع `WAL`؛ أحدث الكتابات تُحفظ مؤقتاً في `agents_monitor.db-wal` وتُدمج تلقائياً كل 100 صفحة.
- **اختفاء النافذة عند الضغط على (`X`):** سلوك مقصود لإبقاء المراقب والبروكسي شغالين في الـ System Tray. للخروج الكامل انقر بزر الفأرة الأيمن على الأيقونة واختر **خروج نهائي**.

---

## 👨‍💻 عن مطوّر التطبيق

**علي عاصف — Ali Al-Kazaly (aLi GeNiUs)** مهندس أنظمة مخضرم وخبير في **لينكس والحوسبة منذ منتصف الثمانينات**، ومتخصص في **الذكاء الاصطناعي العملي والأمن السيبراني**. مؤسس منصة **The Hackers** و**مبادرة بايس (PAIS)**، يبني أدوات مفتوحة المصدر خفيفة ومجرّبة ميدانياً لهندسة الوكلاء المحليين، ومراقبة الأنظمة، وأمن الذكاء الاصطناعي.

**للتواصل والمتابعة:**
- 🎥 **YouTube:** [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)
- 💻 **GitHub:** [https://github.com/aLiGeNiUs](https://github.com/aLiGeNiUs)

---

<div align="center" dir="ltr">

**© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs**  
🔗 [https://www.youtube.com/@aLiGeNiUs.TheHackers](https://www.youtube.com/@aLiGeNiUs.TheHackers)

</div>

---

<!-- CONTRIBUTORS_START -->
<div dir="rtl">

## 🤝 المساهمون في التطوير

- **[@DonAdnan2002](https://github.com/DonAdnan2002)** — التقوية الأمنية لخادم البروكسي (`LlmProxyServer`) وخادم الأحداث (`EventServer`) وإضافة حزمة اختبارات `Qt Test` في CI ([PR #1](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/1))؛ ودعم Windows الأصلي، خريطة المنافذ (`Port → PID → Agent`)، شجرة العمليات، حارس الميزانية (`HTTP 429`)، إعادة تشغيل التتبعات محلياً (`Trace Replay`)، تقارير `SARIF 2.1.0`، سجل التدقيق (`JSON/CSV`)، ونافذة التشخيص الذاتي ([PR #2](https://github.com/aLiGeNiUs/AgentMonitorQt/pull/2)).

*نرحّب بجميع المساهمات المفتوحة المصدر عبر Pull Requests!*

</div>
<!-- CONTRIBUTORS_END -->
