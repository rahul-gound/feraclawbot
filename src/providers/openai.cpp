#include "provider.h"
#include "http_client.h"
#include "utils.h"

namespace feraclaw {

class OpenAIProvider : public Provider {
public:
    OpenAIProvider(const std::string& api_key, const std::string& base_url)
        : api_key_(api_key), base_url_(base_url) {}

    std::string name() const override { return "openai"; }

    bool is_available() const override { return !api_key_.empty(); }

    CompletionResponse complete(const CompletionRequest& request) override {
        HttpClient client;

        // Build messages JSON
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

        std::unordered_map<std::string, std::string> headers = {
            {"Authorization", "Bearer " + api_key_}
        };

        auto http_resp = client.post(base_url_ + "/chat/completions", body, headers);

        CompletionResponse response;
        response.model = request.model;

        if (!http_resp.success) {
            response.success = false;
            response.error = http_resp.error + ": " + http_resp.body;
            return response;
        }

        response.success = true;
        // Parse content from response
        // Find "content" in choices[0].message.content
        std::string content = json_get_string(http_resp.body, "content");
        response.content = content;
        response.prompt_tokens = json_get_int(http_resp.body, "prompt_tokens");
        response.completion_tokens = json_get_int(http_resp.body, "completion_tokens");

        return response;
    }

    std::vector<std::string> available_models() const override {
        return {"gpt-4o", "gpt-4", "gpt-3.5-turbo", "o1", "o3"};
    }

private:
    std::string api_key_;
    std::string base_url_;
};

std::unique_ptr<Provider> create_openai_provider(const std::string& api_key, const std::string& base_url) {
    return std::make_unique<OpenAIProvider>(api_key, base_url);
}

} // namespace feraclaw
