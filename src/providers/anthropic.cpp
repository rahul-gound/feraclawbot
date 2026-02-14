#include "provider.h"
#include "http_client.h"
#include "utils.h"

namespace feraclaw {

class AnthropicProvider : public Provider {
public:
    AnthropicProvider(const std::string& api_key, const std::string& base_url)
        : api_key_(api_key), base_url_(base_url) {}

    std::string name() const override { return "anthropic"; }

    bool is_available() const override { return !api_key_.empty(); }

    CompletionResponse complete(const CompletionRequest& request) override {
        HttpClient client;

        // Anthropic uses a different message format
        // System message goes in a separate field
        std::string system_prompt;
        std::string messages_json = "[";
        bool first = true;
        for (const auto& msg : request.messages) {
            if (msg.role == "system") {
                system_prompt = msg.content;
                continue;
            }
            if (!first) messages_json += ",";
            messages_json += "{\"role\":\"" + json_escape(msg.role) +
                           "\",\"content\":\"" + json_escape(msg.content) + "\"}";
            first = false;
        }
        messages_json += "]";

        std::string body = "{\"model\":\"" + json_escape(request.model) +
                          "\",\"messages\":" + messages_json +
                          ",\"max_tokens\":" + std::to_string(request.max_tokens);

        if (!system_prompt.empty()) {
            body += ",\"system\":\"" + json_escape(system_prompt) + "\"";
        }
        body += "}";

        std::unordered_map<std::string, std::string> headers = {
            {"x-api-key", api_key_},
            {"anthropic-version", "2023-06-01"}
        };

        auto http_resp = client.post(base_url_ + "/v1/messages", body, headers);

        CompletionResponse response;
        response.model = request.model;

        if (!http_resp.success) {
            response.success = false;
            response.error = http_resp.error + ": " + http_resp.body;
            return response;
        }

        response.success = true;
        // Anthropic returns content in content[0].text
        std::string content = json_get_string(http_resp.body, "text");
        if (content.empty()) {
            content = json_get_string(http_resp.body, "content");
        }
        response.content = content;

        return response;
    }

    std::vector<std::string> available_models() const override {
        return {"claude-sonnet-4-20250514", "claude-opus-4-20250514", "claude-haiku-3-5-20241022"};
    }

private:
    std::string api_key_;
    std::string base_url_;
};

std::unique_ptr<Provider> create_anthropic_provider(const std::string& api_key, const std::string& base_url) {
    return std::make_unique<AnthropicProvider>(api_key, base_url);
}

} // namespace feraclaw
