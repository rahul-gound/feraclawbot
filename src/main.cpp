#include "config.h"
#include "router.h"
#include "chat.h"
#include "http_client.h"
#include "utils.h"

#include <iostream>
#include <string>
#include <cstring>

static void print_usage() {
    std::cout << "Usage: feraclawbot [OPTIONS]\n"
              << "\n"
              << "Options:\n"
              << "  --message, -m <text>     Send a single message\n"
              << "  --chat, -c               Start interactive chat mode\n"
              << "  --provider, -p <name>    Provider (openai, anthropic, gemini, ollama, custom)\n"
              << "  --model <name>           Model to use\n"
              << "  --endpoint <url>         Custom endpoint URL\n"
              << "  --api-key <key>          API key for custom provider\n"
              << "  --env <path>             Path to .env file (default: .env)\n"
              << "  --list-providers         List available providers\n"
              << "  --version, -v            Show version\n"
              << "  --help, -h               Show this help\n";
}

int main(int argc, char* argv[]) {
    feraclaw::http_global_init();

    std::string message;
    std::string provider;
    std::string model;
    std::string endpoint;
    std::string api_key;
    std::string env_path = ".env";
    bool chat_mode = false;
    bool list_providers = false;

    // Parse arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            feraclaw::print_banner();
            print_usage();
            feraclaw::http_global_cleanup();
            return 0;
        }
        if (arg == "--version" || arg == "-v") {
            feraclaw::print_version();
            feraclaw::http_global_cleanup();
            return 0;
        }
        if (arg == "--chat" || arg == "-c") {
            chat_mode = true;
            continue;
        }
        if (arg == "--list-providers") {
            list_providers = true;
            continue;
        }
        if ((arg == "--message" || arg == "-m") && i + 1 < argc) {
            message = argv[++i];
            continue;
        }
        if ((arg == "--provider" || arg == "-p") && i + 1 < argc) {
            provider = argv[++i];
            continue;
        }
        if (arg == "--model" && i + 1 < argc) {
            model = argv[++i];
            continue;
        }
        if (arg == "--endpoint" && i + 1 < argc) {
            endpoint = argv[++i];
            continue;
        }
        if (arg == "--api-key" && i + 1 < argc) {
            api_key = argv[++i];
            continue;
        }
        if (arg == "--env" && i + 1 < argc) {
            env_path = argv[++i];
            continue;
        }
        std::cerr << "Unknown option: " << arg << "\n";
        print_usage();
        feraclaw::http_global_cleanup();
        return 1;
    }

    // Load config
    feraclaw::Config config;
    config.load_from_file(env_path);
    config.load_from_env(); // env vars override .env file

    // Override with CLI flags
    if (!endpoint.empty()) config.custom_endpoint = endpoint;
    if (!api_key.empty()) config.custom_api_key = api_key;
    if (!provider.empty()) config.default_provider = provider;

    // Create router
    feraclaw::Router router(config);

    // List providers
    if (list_providers) {
        feraclaw::print_banner();
        auto providers = router.available_providers();
        std::cout << "Available providers:\n";
        for (const auto& p : providers) {
            std::string mark = (p == router.default_provider()) ? " (default)" : "";
            std::cout << "  - " << p << mark << "  [model: " << router.default_model(p) << "]\n";
        }
        feraclaw::http_global_cleanup();
        return 0;
    }

    // No action specified
    if (message.empty() && !chat_mode) {
        feraclaw::print_banner();
        print_usage();
        feraclaw::http_global_cleanup();
        return 0;
    }

    // Create chat
    feraclaw::Chat chat(router);
    if (!provider.empty()) chat.set_provider(provider);
    if (!model.empty()) chat.set_model(model);

    if (chat_mode) {
        // Interactive chat mode
        feraclaw::print_banner();
        std::cout << "Type your message (or 'quit' to exit, 'clear' to reset):\n\n";

        std::string line;
        while (true) {
            std::cout << "\033[1;32mYou>\033[0m ";
            if (!std::getline(std::cin, line)) break;

            line = feraclaw::trim(line);
            if (line.empty()) continue;
            if (line == "quit" || line == "exit") break;
            if (line == "clear") {
                chat.clear();
                std::cout << "Conversation cleared.\n\n";
                continue;
            }

            auto response = chat.send(line);
            if (response.success) {
                std::cout << "\033[1;34m\xF0\x9F\x90\x84>\033[0m " << response.content << "\n\n";
            } else {
                std::cerr << "\033[1;31mError:\033[0m " << response.error << "\n\n";
            }
        }
    } else {
        // Single message mode
        auto response = chat.send(message);
        if (response.success) {
            std::cout << response.content << "\n";
        } else {
            std::cerr << "Error: " << response.error << "\n";
            feraclaw::http_global_cleanup();
            return 1;
        }
    }

    feraclaw::http_global_cleanup();
    return 0;
}
