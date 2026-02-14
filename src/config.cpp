#include "config.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

namespace feraclaw {

Config::Config()
    : default_provider("openai")
    , default_model("gpt-4o")
    , openai_base_url("https://api.openai.com/v1")
    , anthropic_base_url("https://api.anthropic.com")
    , gemini_base_url("https://generativelanguage.googleapis.com")
    , ollama_host("http://localhost:11434")
{
}

bool Config::load_from_file(const std::string& path) {
    auto vars = parse_env_file(path);
    if (vars.empty()) return false;

    auto get = [&](const std::string& key) -> std::string {
        auto it = vars.find(key);
        return (it != vars.end()) ? it->second : "";
    };

    std::string val;
    if (!(val = get("FERACLAW_DEFAULT_PROVIDER")).empty()) default_provider = val;
    if (!(val = get("FERACLAW_DEFAULT_MODEL")).empty()) default_model = val;
    if (!(val = get("OPENAI_API_KEY")).empty()) openai_api_key = val;
    if (!(val = get("OPENAI_BASE_URL")).empty()) openai_base_url = val;
    if (!(val = get("ANTHROPIC_API_KEY")).empty()) anthropic_api_key = val;
    if (!(val = get("ANTHROPIC_BASE_URL")).empty()) anthropic_base_url = val;
    if (!(val = get("GEMINI_API_KEY")).empty()) gemini_api_key = val;
    if (!(val = get("GEMINI_BASE_URL")).empty()) gemini_base_url = val;
    if (!(val = get("OLLAMA_HOST")).empty()) ollama_host = val;
    if (!(val = get("CUSTOM_ENDPOINT")).empty()) custom_endpoint = val;
    if (!(val = get("CUSTOM_API_KEY")).empty()) custom_api_key = val;
    if (!(val = get("CUSTOM_MODEL")).empty()) custom_model = val;

    return true;
}

void Config::load_from_env() {
    std::string val;
    if (!(val = get_env("FERACLAW_DEFAULT_PROVIDER")).empty()) default_provider = val;
    if (!(val = get_env("FERACLAW_DEFAULT_MODEL")).empty()) default_model = val;
    if (!(val = get_env("OPENAI_API_KEY")).empty()) openai_api_key = val;
    if (!(val = get_env("OPENAI_BASE_URL")).empty()) openai_base_url = val;
    if (!(val = get_env("ANTHROPIC_API_KEY")).empty()) anthropic_api_key = val;
    if (!(val = get_env("ANTHROPIC_BASE_URL")).empty()) anthropic_base_url = val;
    if (!(val = get_env("GEMINI_API_KEY")).empty()) gemini_api_key = val;
    if (!(val = get_env("GEMINI_BASE_URL")).empty()) gemini_base_url = val;
    if (!(val = get_env("OLLAMA_HOST")).empty()) ollama_host = val;
    if (!(val = get_env("CUSTOM_ENDPOINT")).empty()) custom_endpoint = val;
    if (!(val = get_env("CUSTOM_API_KEY")).empty()) custom_api_key = val;
    if (!(val = get_env("CUSTOM_MODEL")).empty()) custom_model = val;
}

std::string Config::get_api_key(const std::string& provider) const {
    if (provider == "openai") return openai_api_key;
    if (provider == "anthropic") return anthropic_api_key;
    if (provider == "gemini") return gemini_api_key;
    if (provider == "custom") return custom_api_key;
    return "";
}

std::string Config::get_base_url(const std::string& provider) const {
    if (provider == "openai") return openai_base_url;
    if (provider == "anthropic") return anthropic_base_url;
    if (provider == "gemini") return gemini_base_url;
    if (provider == "ollama") return ollama_host;
    if (provider == "custom") return custom_endpoint;
    return "";
}

std::string Config::get_model(const std::string& provider) const {
    if (provider == "openai") return "gpt-4o";
    if (provider == "anthropic") return "claude-sonnet-4-20250514";
    if (provider == "gemini") return "gemini-2.5-pro";
    if (provider == "ollama") return "llama3";
    if (provider == "custom") return custom_model;
    return default_model;
}

std::unordered_map<std::string, std::string> parse_env_file(const std::string& path) {
    std::unordered_map<std::string, std::string> vars;
    std::ifstream file(path);
    if (!file.is_open()) return vars;

    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));

        // Remove surrounding quotes
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        vars[key] = value;
    }

    return vars;
}

} // namespace feraclaw
