# 🐄 FeraClaw Bot — Lightweight Personal AI Assistant

<p align="center">
  <strong>🐄 MOO! Your fast, lightweight AI assistant — written in C++.</strong>
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPL--2.0-blue.svg?style=for-the-badge" alt="GPL-2.0 License"></a>
  <a href="https://github.com/rahul-gound/feraclawbot"><img src="https://img.shields.io/badge/lang-C%2B%2B17-blue?style=for-the-badge" alt="C++17"></a>
</p>

**FeraClaw Bot** is a _lightweight, blazing-fast_ personal AI assistant built in **C++17**.
Inspired by [OpenClaw](https://github.com/openclaw/openclaw), FeraClaw Bot gives you the power of multiple inference providers in a single, portable binary — no heavy runtimes, no bloated dependencies.

Talk to **any LLM** — OpenAI, Anthropic, Google Gemini, Ollama (local), or your own custom endpoint — all from one CLI.

## ✨ Features

- 🚀 **Blazing fast** — native C++ binary, sub-millisecond startup
- 🧠 **Smart routing** — automatically picks the best provider for your task
- 🔌 **Multi-provider** — OpenAI, Anthropic, Google Gemini, Ollama, and custom HTTP endpoints
- 🏠 **Local-first** — works with Ollama and any local model server
- ⚙️ **Custom providers** — plug in any OpenAI-compatible API with a simple config
- 💬 **Interactive chat** — conversational mode with history
- 📦 **Single binary** — no Node.js, no Python, no runtime dependencies
- 🔒 **Privacy-focused** — your keys stay on your machine, config is local
- 🐧 **Cross-platform** — Linux, macOS, Windows (via WSL2)

## 📦 Quick Start

### Prerequisites

- C++17 compiler (GCC 9+, Clang 10+, or MSVC 2019+)
- CMake 3.14+
- libcurl development headers

### Build

```bash
git clone https://github.com/rahul-gound/feraclawbot.git
cd feraclawbot

mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Configure

```bash
# Copy the example config
cp .env.example .env

# Edit with your API keys
# OPENAI_API_KEY=sk-...
# ANTHROPIC_API_KEY=sk-ant-...
# GEMINI_API_KEY=...
# OLLAMA_HOST=http://localhost:11434
```

### Run

```bash
# One-shot message
./feraclawbot --message "Hello, FeraClaw!"

# Interactive chat mode
./feraclawbot --chat

# Choose a specific provider
./feraclawbot --provider openai --model gpt-4o --message "Explain quantum computing"

# Use a local model via Ollama
./feraclawbot --provider ollama --model llama3 --message "Write a haiku"

# Use a custom endpoint
./feraclawbot --provider custom --endpoint "https://my-api.example.com/v1/chat/completions" --message "Hi"
```

## 🧠 Supported Providers

| Provider       | Models                                | Auth              |
| -------------- | ------------------------------------- | ----------------- |
| **OpenAI**     | GPT-4o, GPT-4, GPT-3.5-turbo, o1, o3 | `OPENAI_API_KEY`  |
| **Anthropic**  | Claude 4 Opus, Sonnet, Haiku          | `ANTHROPIC_API_KEY` |
| **Gemini**     | Gemini 2.5 Pro, Flash                 | `GEMINI_API_KEY`  |
| **Ollama**     | Llama 3, Mistral, Phi, any local      | Local (no key)    |
| **Custom**     | Any OpenAI-compatible API             | Configurable      |

## 🔌 Custom Providers

FeraClaw Bot supports any OpenAI-compatible HTTP endpoint. Add your own in the config or via CLI flags:

```bash
# Via CLI
./feraclawbot \
  --provider custom \
  --endpoint "https://my-llm.example.com/v1/chat/completions" \
  --api-key "my-secret-key" \
  --model "my-model" \
  --message "Hello from custom provider"
```

```bash
# Via environment variables
export CUSTOM_ENDPOINT="https://my-llm.example.com/v1/chat/completions"
export CUSTOM_API_KEY="my-secret-key"
export CUSTOM_MODEL="my-model"
./feraclawbot --provider custom --message "Hello"
```

## 🏗️ Architecture

```
feraclawbot/
├── CMakeLists.txt          # Build system
├── include/
│   ├── config.h            # Configuration management
│   ├── provider.h          # Base provider interface
│   ├── router.h            # Smart model routing
│   ├── http_client.h       # HTTP client (libcurl wrapper)
│   ├── chat.h              # Chat/conversation management
│   └── utils.h             # Utility functions
├── src/
│   ├── main.cpp            # CLI entry point
│   ├── config.cpp          # Configuration implementation
│   ├── router.cpp          # Smart routing logic
│   ├── http_client.cpp     # HTTP client implementation
│   ├── chat.cpp            # Chat implementation
│   └── providers/
│       ├── openai.cpp      # OpenAI provider
│       ├── anthropic.cpp   # Anthropic provider
│       ├── gemini.cpp      # Google Gemini provider
│       ├── ollama.cpp      # Ollama (local) provider
│       └── custom.cpp      # Custom endpoint provider
├── tests/
│   ├── test_config.cpp     # Config tests
│   ├── test_router.cpp     # Router tests
│   └── test_providers.cpp  # Provider tests
└── .env.example            # Example configuration
```

## 🆚 Why FeraClaw Bot?

| Feature            | OpenClaw          | FeraClaw Bot       |
| ------------------ | ----------------- | ------------------ |
| Language           | TypeScript/Node   | C++17              |
| Startup time       | ~2-5s             | <50ms              |
| Memory usage       | ~150MB+           | ~5MB               |
| Binary size        | N/A (runtime)     | ~2MB               |
| Runtime deps       | Node.js ≥22       | None (static)      |
| Providers          | Multi-provider    | Multi-provider     |
| Custom endpoints   | Plugin system     | Built-in           |
| Logo               | 🦞                | 🐄                 |

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the GPL-2.0 License — see the [LICENSE](LICENSE) file for details.

## 💰 Donate

If you want to donate and support the development of FeraClaw Bot, please contact:

**[himanhu711foundation.com](https://himanhu711foundation.com)**

---

<p align="center">
  🐄 <em>FeraClaw Bot — Fast. Light. Smart. MOO!</em> 🐄
</p>
