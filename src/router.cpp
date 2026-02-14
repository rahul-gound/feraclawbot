#include "router.h"
#include <iostream>

namespace feraclaw {

// Forward declarations for provider creation
std::unique_ptr<Provider> create_openai_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_anthropic_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_gemini_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_ollama_provider(const std::string& host);
std::unique_ptr<Provider> create_custom_provider(const std::string& endpoint, const std::string& api_key);

Router::Router(const Config& config) : config_(config) {
    init_providers();
}

void Router::init_providers() {
    if (!config_.openai_api_key.empty()) {
        providers_["openai"] = create_openai_provider(config_.openai_api_key, config_.openai_base_url);
    }
    if (!config_.anthropic_api_key.empty()) {
        providers_["anthropic"] = create_anthropic_provider(config_.anthropic_api_key, config_.anthropic_base_url);
    }
    if (!config_.gemini_api_key.empty()) {
        providers_["gemini"] = create_gemini_provider(config_.gemini_api_key, config_.gemini_base_url);
    }
    // Ollama is always available (local)
    providers_["ollama"] = create_ollama_provider(config_.ollama_host);

    if (!config_.custom_endpoint.empty()) {
        providers_["custom"] = create_custom_provider(config_.custom_endpoint, config_.custom_api_key);
    }
}

Provider* Router::get_provider(const std::string& name) {
    auto it = providers_.find(name);
    if (it != providers_.end()) {
        return it->second.get();
    }
    return nullptr;
}

CompletionResponse Router::route(const CompletionRequest& request) {
    // Try default provider first
    std::string default_prov = config_.default_provider;
    auto* provider = get_provider(default_prov);

    if (provider && provider->is_available()) {
        auto req = request;
        if (req.model.empty()) {
            req.model = config_.get_model(default_prov);
        }
        return provider->complete(req);
    }

    // Fallback: try each available provider
    std::vector<std::string> fallback_order = {"openai", "anthropic", "gemini", "ollama", "custom"};
    for (const auto& name : fallback_order) {
        if (name == default_prov) continue;
        auto* p = get_provider(name);
        if (p && p->is_available()) {
            auto req = request;
            if (req.model.empty()) {
                req.model = config_.get_model(name);
            }
            return p->complete(req);
        }
    }

    return {false, "", "No available providers configured. Set API keys in .env or environment.", "", 0, 0};
}

CompletionResponse Router::route_to(const std::string& provider_name,
                                     const CompletionRequest& request) {
    auto* provider = get_provider(provider_name);
    if (!provider) {
        return {false, "", "Unknown provider: " + provider_name, "", 0, 0};
    }

    auto req = request;
    if (req.model.empty()) {
        req.model = config_.get_model(provider_name);
    }
    return provider->complete(req);
}

std::vector<std::string> Router::available_providers() const {
    std::vector<std::string> result;
    for (const auto& [name, provider] : providers_) {
        if (provider->is_available()) {
            result.push_back(name);
        }
    }
    return result;
}

std::string Router::default_provider() const {
    return config_.default_provider;
}

std::string Router::default_model(const std::string& provider) const {
    return config_.get_model(provider);
}

} // namespace feraclaw
