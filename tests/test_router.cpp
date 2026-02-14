#include "router.h"
#include "http_client.h"
#include <cassert>
#include <iostream>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) void name(); \
    struct name##_reg { name##_reg() { std::cout << "  " #name "... "; try { name(); tests_passed++; std::cout << "PASS\n"; } catch (...) { tests_failed++; std::cout << "FAIL\n"; } } } name##_inst; \
    void name()

#define ASSERT_EQ(a, b) do { if ((a) != (b)) { std::cerr << "  ASSERT_EQ failed: " << (a) << " != " << (b) << " at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_TRUE(x) do { if (!(x)) { std::cerr << "  ASSERT_TRUE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_FALSE(x) do { if ((x)) { std::cerr << "  ASSERT_FALSE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)

TEST(test_router_default_provider) {
    feraclaw::Config config;
    config.default_provider = "openai";

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    ASSERT_EQ(router.default_provider(), "openai");
    feraclaw::http_global_cleanup();
}

TEST(test_router_available_providers_with_no_keys) {
    feraclaw::Config config;
    // No API keys set, only Ollama should be "available"

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    auto providers = router.available_providers();
    // Ollama is always available
    bool has_ollama = false;
    for (const auto& p : providers) {
        if (p == "ollama") has_ollama = true;
    }
    ASSERT_TRUE(has_ollama);
    feraclaw::http_global_cleanup();
}

TEST(test_router_available_providers_with_keys) {
    feraclaw::Config config;
    config.openai_api_key = "sk-test";
    config.anthropic_api_key = "sk-ant-test";

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    auto providers = router.available_providers();
    bool has_openai = false, has_anthropic = false;
    for (const auto& p : providers) {
        if (p == "openai") has_openai = true;
        if (p == "anthropic") has_anthropic = true;
    }
    ASSERT_TRUE(has_openai);
    ASSERT_TRUE(has_anthropic);
    feraclaw::http_global_cleanup();
}

TEST(test_router_default_model) {
    feraclaw::Config config;

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    ASSERT_EQ(router.default_model("openai"), "gpt-4o");
    ASSERT_EQ(router.default_model("anthropic"), "claude-sonnet-4-20250514");
    ASSERT_EQ(router.default_model("ollama"), "llama3");
    feraclaw::http_global_cleanup();
}

TEST(test_router_route_to_unknown_provider) {
    feraclaw::Config config;

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    feraclaw::CompletionRequest request;
    request.model = "test-model";
    request.messages = {{"user", "hello"}};

    auto response = router.route_to("nonexistent", request);
    ASSERT_FALSE(response.success);
    ASSERT_TRUE(response.error.find("Unknown provider") != std::string::npos);
    feraclaw::http_global_cleanup();
}

TEST(test_router_custom_provider) {
    feraclaw::Config config;
    config.custom_endpoint = "http://localhost:9999/v1/chat";
    config.custom_api_key = "test-key";
    config.custom_model = "test-model";

    feraclaw::http_global_init();
    feraclaw::Router router(config);

    auto providers = router.available_providers();
    bool has_custom = false;
    for (const auto& p : providers) {
        if (p == "custom") has_custom = true;
    }
    ASSERT_TRUE(has_custom);
    feraclaw::http_global_cleanup();
}

int main() {
    std::cout << "Running router tests:\n";
    std::cout << "\n" << tests_passed << " passed, " << tests_failed << " failed\n";
    return tests_failed > 0 ? 1 : 0;
}
