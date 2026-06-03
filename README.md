# shirley_ai_agent

本專案提供一套「本地部署」AI Agent 平台完整架構設計，涵蓋以下需求：

- Ollama（LLM 推論）
- LangGraph（Agent Workflow Orchestration）
- Whisper（語音轉文字）
- TTS（文字轉語音）
- RAG（檢索增強生成）
- Next.js Frontend（前端介面）
- C++ 推論模組（高效能模型服務）
- Docker（容器化部署）
- RabbitMQ（非同步事件匯流排）

---

## 1) 整體架構（High-Level）

```text
[Next.js Web UI]
        |
        v
[API Gateway / BFF (Node.js or Python)]
        |
        +------------------> [LangGraph Orchestrator]
        |                           |
        |                           +--> [Ollama]
        |                           +--> [RAG Service] --> [Vector DB]
        |                           +--> [Whisper Service]
        |                           +--> [TTS Service]
        |                           +--> [C++ Inference Service]
        |
        +------------------> [RabbitMQ]
                                      |
                                      +--> async workers (indexing, long-running inference, retries)
```

---

## 2) 元件分層與責任

### A. Presentation Layer
- **Next.js Frontend**
  - 聊天 UI、語音輸入、語音播報、任務狀態顯示
  - 透過 WebSocket/SSE 顯示 LangGraph 節點執行進度

### B. API / Gateway Layer
- **BFF API**
  - 統一前端 API 入口（Auth、Rate limit、Session 管理）
  - 將請求路由到 LangGraph 或非同步工作（RabbitMQ）

### C. Agent Orchestration Layer
- **LangGraph**
  - 建立 Agent 狀態機（intent 判斷、工具呼叫、RAG、反思與重試）
  - 同步路徑：聊天/快速推論
  - 非同步路徑：長任務（大規模索引、批次推論）丟至 RabbitMQ

### D. Model & AI Services Layer
- **Ollama**：本地 LLM 推論
- **Whisper Service**：ASR（音訊 -> 文字）
- **TTS Service**：文字 -> 音訊（串流回前端）
- **C++ Inference Service**
  - 將高效能需求（例如 reranker、embedding 後處理、特定分類模型）以 C++ 實作
  - 透過 gRPC/HTTP 與 LangGraph 溝通

### E. Knowledge Layer（RAG）
- **RAG Service**
  - Ingestion：切塊、metadata 標註、embedding
  - Retrieval：top-k + rerank（可由 C++ 模組加速）
  - Generation：將檢索上下文送入 Ollama 生成答案
- **Vector DB**
  - 可使用 Qdrant / Milvus / Chroma（依本地資源選擇）

### F. Messaging Layer
- **RabbitMQ**
  - 工作佇列：`ingest_jobs`、`inference_jobs`、`tts_jobs`
  - 失敗重試 + DLQ（dead letter queue）

### G. Runtime & Ops Layer
- **Docker / Docker Compose**
  - 各服務容器化，統一啟動與網路管理
  - 便於本地開發與未來上線（可平滑遷移 K8s）

---

## 3) 核心資料流（Data Flow）

1. 使用者在 Next.js 發送文字/語音請求  
2. 語音請求先進 Whisper 轉文字  
3. BFF 呼叫 LangGraph 啟動工作流  
4. LangGraph 判斷是否需要 RAG：
   - 需要：呼叫 RAG Service 檢索知識
   - 不需要：直接呼叫 Ollama
5. 若任務屬長工序（索引/批次推論），投遞 RabbitMQ 非同步處理  
6. 需要高效能推論時，LangGraph 呼叫 C++ Inference Service  
7. 產生回答後可呼叫 TTS 將文字轉語音回傳前端  

---

## 4) 建議專案結構

```text
shirley_ai_agent/
├─ frontend/                 # Next.js
├─ services/
│  ├─ gateway/               # BFF API
│  ├─ orchestrator/          # LangGraph workflows
│  ├─ rag/                   # chunking/retrieval/generation
│  ├─ whisper/               # ASR wrapper
│  ├─ tts/                   # TTS wrapper
│  └─ cpp-infer/             # C++ inference service (gRPC/HTTP)
├─ workers/
│  ├─ ingest-worker/         # RabbitMQ consumer (RAG indexing)
│  └─ inference-worker/      # RabbitMQ consumer (long-running jobs)
├─ infra/
│  └─ docker/                # compose/env/observability config
└─ shared/
   └─ schemas/               # event/API schemas
```

---

## 5) Docker Compose 服務清單（建議）

- `frontend`（Next.js）
- `gateway`（BFF）
- `orchestrator`（LangGraph）
- `ollama`
- `whisper`
- `tts`
- `rag`
- `cpp-infer`
- `rabbitmq`
- `vector-db`（例如 qdrant）

---

## 6) RabbitMQ Topic / Queue 建議

- Exchange：`ai.events`（topic）
- Routing keys：
  - `rag.ingest.requested`
  - `rag.ingest.completed`
  - `inference.requested`
  - `inference.completed`
  - `tts.requested`
  - `tts.completed`
- Queue：
  - `q.rag.ingest`
  - `q.inference`
  - `q.tts`
  - `q.dlq.*`

---

## 7) 可觀測性與可靠性

- 統一 request-id / trace-id 串接前後端
- LangGraph 節點層級 metrics（成功率、延遲、token 使用量）
- RabbitMQ consumer 設定 retry / backoff / DLQ
- RAG 結果 cache（降低重複檢索成本）

---

## 8) 最小可行版本（MVP）建議順序

1. Next.js + Gateway + LangGraph + Ollama（先跑通文字聊天）  
2. 加入 RAG（單知識庫）  
3. 加入 Whisper 與 TTS（語音雙向）  
4. 將重任務轉 RabbitMQ 非同步  
5. 導入 C++ 推論模組做關鍵路徑加速  
=======
A local C++ CLI agent project.

## Implemented Features

1. **Interactive CLI loop** with built-in commands:
   `help`, `status`, `time`, `history`, `reset`, `name`, `name <value>`, `exit`.
2. **Prompt handling + session history**: non-command input is treated as agent input, echoed deterministically, and stored in history.
3. **Single prompt mode**: run once with `--prompt "<text>"` for scripting/automation.
4. **Cross-platform build setup** via CMake or SCons.

## Build (CMake)

```bash
cmake -S . -B build
cmake --build build
```

## Build (SCons)

```bash
scons
```

The binary will be generated at:

```bash
./build_scons/shirley_ai_agent
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

## Run

```bash
./build/shirley_ai_agent
```

If you built with SCons:

```bash
./build_scons/shirley_ai_agent
```

### Single prompt mode

```bash
./build/shirley_ai_agent --prompt "hello from script"
```

Or with the SCons build:

```bash
./build_scons/shirley_ai_agent --prompt "hello from script"
```

## Example

```text
$ ./build/shirley_ai_agent
shirley_ai_agent started. Type 'help' for commands.
> status
Agent status: ready (local deterministic mode).
Agent name: agent
Prompt history size: 0
> hello
[agent] I heard: hello
> history
1. hello
> name Shirley
Agent name updated: Shirley
> hi again
[Shirley] I heard: hi again
> time
Local time: 2026-05-31 08:00:00
> exit
Goodbye.
```
