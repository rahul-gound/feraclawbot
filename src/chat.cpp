#include "chat.h"

namespace feraclaw {

Chat::Chat(Router& router)
    : router_(router)
    , system_prompt_("You are FeraClaw Bot, a helpful, fast, and lightweight AI assistant.")
{
}

void Chat::set_provider(const std::string& provider) {
    provider_ = provider;
}

void Chat::set_model(const std::string& model) {
    model_ = model;
}

void Chat::set_system_prompt(const std::string& prompt) {
    system_prompt_ = prompt;
}

CompletionResponse Chat::send(const std::string& message) {
    // Add user message to history
    history_.push_back({"user", message});

    // Build request
    CompletionRequest request;
    request.model = model_;

    // Add system prompt
    if (!system_prompt_.empty()) {
        request.messages.push_back({"system", system_prompt_});
    }

    // Add conversation history
    for (const auto& msg : history_) {
        request.messages.push_back(msg);
    }

    // Route to provider
    CompletionResponse response;
    if (!provider_.empty()) {
        response = router_.route_to(provider_, request);
    } else {
        response = router_.route(request);
    }

    // Add assistant response to history
    if (response.success) {
        history_.push_back({"assistant", response.content});
    }

    return response;
}

const std::vector<Message>& Chat::history() const {
    return history_;
}

void Chat::clear() {
    history_.clear();
}

} // namespace feraclaw
