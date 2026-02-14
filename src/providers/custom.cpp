#include "provider.h"
#include "http_client.h"
#include "utils.h"

namespace feraclaw {

class CustomProvider : public Provider {
public:
    CustomProvider(const std::string& endpoint, const std::string& api_key)
        : endpoint_(endpoint), api_key_(api_key) {}

    std::string name() const override { return "custom"; }

    bool is_available() const override { return !endpoint_.empty(); }

    CompletionResponse complete(const CompletionRequest& request) override {
        HttpClient client;

        // Custom provider uses OpenAI-compatible format
        std::string messages_json = "[";
        for (size_t i = 0; i < request.messages.size(); ++i) {
            if (i > 0) messages_json += ",";
            messages_json += "{\"role\":\"" + json_escape(request.messages[i].role) +
                           "\",\"content\":\"" + json_escape(request.messages[i].content) + "\"}";
        }
        messages_json += "]";

        std::string body = "{\"model\":\"" + json_escape(request.model) +
                          "\",\"messages\":" + messages_json +
                          ",\"temperature\":" + std::to_string(request.temperature) +
                          ",\"max_tokens\":" + std::to_string(request.max_tokens) + "}";

        std::unordered_map<std::string, std::string> headers;
        if (!api_key_.empty()) {
            headers["Authorization"] = "Bearer " + api_key_;
        }

        auto http_resp = client.post(endpoint_, body, headers);

        CompletionResponse response;
        response.model = request.model;

        if (!http_resp.success) {
            response.success = false;
            response.error = http_resp.error + ": " + http_resp.body;
            return response;
        }

        response.success = true;
        std::string content = json_get_string(http_resp.body, "content");
        response.content = content;

        return response;
    }

    std::vector<std::string> available_models() const override {
        return {}; // Custom provider models are user-defined
    }

private:
    std::string endpoint_;
    std::string api_key_;
};

std::unique_ptr<Provider> create_custom_provider(const std::string& endpoint, const std::string& api_key) {
    return std::make_unique<CustomProvider>(endpoint, api_key);
}

} // namespace feraclaw
