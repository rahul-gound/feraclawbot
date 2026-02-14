#include "provider.h"
#include "http_client.h"
#include "utils.h"

namespace feraclaw {

class OllamaProvider : public Provider {
public:
    explicit OllamaProvider(const std::string& host)
        : host_(host) {}

    std::string name() const override { return "ollama"; }

    bool is_available() const override {
        // Ollama is always "available" as a local provider
        return true;
    }

    CompletionResponse complete(const CompletionRequest& request) override {
        HttpClient client;

        // Ollama uses OpenAI-compatible API
        std::string messages_json = "[";
        for (size_t i = 0; i < request.messages.size(); ++i) {
            if (i > 0) messages_json += ",";
            messages_json += "{\"role\":\"" + json_escape(request.messages[i].role) +
                           "\",\"content\":\"" + json_escape(request.messages[i].content) + "\"}";
        }
        messages_json += "]";

        std::string body = "{\"model\":\"" + json_escape(request.model) +
                          "\",\"messages\":" + messages_json +
                          ",\"stream\":false}";

        std::unordered_map<std::string, std::string> headers;

        auto http_resp = client.post(host_ + "/api/chat", body, headers);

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
        return {"llama3", "mistral", "phi3", "gemma", "codellama"};
    }

private:
    std::string host_;
};

std::unique_ptr<Provider> create_ollama_provider(const std::string& host) {
    return std::make_unique<OllamaProvider>(host);
}

} // namespace feraclaw
