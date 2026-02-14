#ifndef FERACLAW_ROUTER_H
#define FERACLAW_ROUTER_H

#include "provider.h"
#include "config.h"
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>

namespace feraclaw {

class Router {
public:
    explicit Router(const Config& config);

    // Route to the best available provider
    CompletionResponse route(const CompletionRequest& request);

    // Route to a specific provider
    CompletionResponse route_to(const std::string& provider_name,
                                const CompletionRequest& request);

    // List available providers
    std::vector<std::string> available_providers() const;

    // Get default provider name
    std::string default_provider() const;

    // Get default model for provider
    std::string default_model(const std::string& provider) const;

private:
    Config config_;
    std::unordered_map<std::string, std::unique_ptr<Provider>> providers_;

    void init_providers();
    Provider* get_provider(const std::string& name);
};

} // namespace feraclaw

#endif // FERACLAW_ROUTER_H
