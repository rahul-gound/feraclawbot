#ifndef FERACLAW_CHAT_H
#define FERACLAW_CHAT_H

#include "provider.h"
#include "router.h"
#include <string>
#include <vector>

namespace feraclaw {

class Chat {
public:
    explicit Chat(Router& router);

    // Set the provider and model to use
    void set_provider(const std::string& provider);
    void set_model(const std::string& model);

    // Set system prompt
    void set_system_prompt(const std::string& prompt);

    // Send a message and get response
    CompletionResponse send(const std::string& message);

    // Get conversation history
    const std::vector<Message>& history() const;

    // Clear conversation history
    void clear();

private:
    Router& router_;
    std::string provider_;
    std::string model_;
    std::string system_prompt_;
    std::vector<Message> history_;
};

} // namespace feraclaw

#endif // FERACLAW_CHAT_H
