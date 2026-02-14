#ifndef FERACLAW_PROVIDER_H
#define FERACLAW_PROVIDER_H

#include <string>
#include <vector>
#include <memory>

namespace feraclaw {

struct Message {
    std::string role;    // "system", "user", "assistant"
    std::string content;
};

struct CompletionRequest {
    std::string model;
    std::vector<Message> messages;
    double temperature = 0.7;
    int max_tokens = 4096;
};

struct CompletionResponse {
    bool success;
    std::string content;
    std::string error;
    std::string model;
    int prompt_tokens = 0;
    int completion_tokens = 0;
};

class Provider {
public:
    virtual ~Provider() = default;
    virtual std::string name() const = 0;
    virtual bool is_available() const = 0;
    virtual CompletionResponse complete(const CompletionRequest& request) = 0;
    virtual std::vector<std::string> available_models() const = 0;
};

// Provider factory
std::unique_ptr<Provider> create_provider(const std::string& name,
                                          const std::string& api_key,
                                          const std::string& base_url);

} // namespace feraclaw

#endif // FERACLAW_PROVIDER_H
