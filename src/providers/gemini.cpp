#include "provider.h"
#include "http_client.h"
#include "utils.h"

namespace feraclaw {

class GeminiProvider : public Provider {
public:
    GeminiProvider(const std::string& api_key, const std::string& base_url)
        : api_key_(api_key), base_url_(base_url) {}

    std::string name() const override { return "gemini"; }

    bool is_available() const override { return !api_key_.empty(); }

    CompletionResponse complete(const CompletionRequest& request) override {
        HttpClient client;

        // Gemini uses a different format: contents with parts
        std::string contents_json = "[";
        bool first = true;
        for (const auto& msg : request.messages) {
            if (msg.role == "system") continue; // Gemini handles system differently
            if (!first) contents_json += ",";
            std::string role = (msg.role == "assistant") ? "model" : "user";
            contents_json += "{\"role\":\"" + role +
                           "\",\"parts\":[{\"text\":\"" + json_escape(msg.content) + "\"}]}";
            first = false;
        }
        contents_json += "]";

        std::string body = "{\"contents\":" + contents_json + "}";

        std::string url = base_url_ + "/v1beta/models/" + request.model +
                         ":generateContent?key=" + api_key_;

        std::unordered_map<std::string, std::string> headers;

        auto http_resp = client.post(url, body, headers);

        CompletionResponse response;
        response.model = request.model;

        if (!http_resp.success) {
            response.success = false;
            response.error = http_resp.error + ": " + http_resp.body;
            return response;
        }

        response.success = true;
        // Gemini returns in candidates[0].content.parts[0].text
        std::string content = json_get_string(http_resp.body, "text");
        response.content = content;

        return response;
    }

    std::vector<std::string> available_models() const override {
        return {"gemini-2.5-pro", "gemini-2.5-flash"};
    }

private:
    std::string api_key_;
    std::string base_url_;
};

std::unique_ptr<Provider> create_gemini_provider(const std::string& api_key, const std::string& base_url) {
    return std::make_unique<GeminiProvider>(api_key, base_url);
}

} // namespace feraclaw
