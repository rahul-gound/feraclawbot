#ifndef FERACLAW_CONFIG_H
#define FERACLAW_CONFIG_H

#include <string>
#include <unordered_map>

namespace feraclaw {

struct Config {
    std::string default_provider;
    std::string default_model;

    // OpenAI
    std::string openai_api_key;
    std::string openai_base_url;

    // Anthropic
    std::string anthropic_api_key;
    std::string anthropic_base_url;

    // Gemini
    std::string gemini_api_key;
    std::string gemini_base_url;

    // Ollama
    std::string ollama_host;

    // Custom
    std::string custom_endpoint;
    std::string custom_api_key;
    std::string custom_model;

    Config();

    // Load from .env file
    bool load_from_file(const std::string& path);

    // Load from environment variables
    void load_from_env();

    // Get provider for name
    std::string get_api_key(const std::string& provider) const;
    std::string get_base_url(const std::string& provider) const;
    std::string get_model(const std::string& provider) const;
};

// Parse a .env file into key-value pairs
std::unordered_map<std::string, std::string> parse_env_file(const std::string& path);

} // namespace feraclaw

#endif // FERACLAW_CONFIG_H
