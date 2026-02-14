#include "provider.h"
#include "utils.h"
#include "http_client.h"
#include <cassert>
#include <iostream>
#include <memory>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) void name(); \
    struct name##_reg { name##_reg() { std::cout << "  " #name "... "; try { name(); tests_passed++; std::cout << "PASS\n"; } catch (...) { tests_failed++; std::cout << "FAIL\n"; } } } name##_inst; \
    void name()

#define ASSERT_EQ(a, b) do { if ((a) != (b)) { std::cerr << "  ASSERT_EQ failed: " << (a) << " != " << (b) << " at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_TRUE(x) do { if (!(x)) { std::cerr << "  ASSERT_TRUE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_FALSE(x) do { if ((x)) { std::cerr << "  ASSERT_FALSE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)

// Forward declarations
namespace feraclaw {
std::unique_ptr<Provider> create_openai_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_anthropic_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_gemini_provider(const std::string& api_key, const std::string& base_url);
std::unique_ptr<Provider> create_ollama_provider(const std::string& host);
std::unique_ptr<Provider> create_custom_provider(const std::string& endpoint, const std::string& api_key);
}

TEST(test_openai_provider_name) {
    auto provider = feraclaw::create_openai_provider("test-key", "https://api.openai.com/v1");
    ASSERT_EQ(provider->name(), "openai");
}

TEST(test_openai_provider_available_with_key) {
    auto provider = feraclaw::create_openai_provider("sk-test", "https://api.openai.com/v1");
    ASSERT_TRUE(provider->is_available());
}

TEST(test_openai_provider_unavailable_without_key) {
    auto provider = feraclaw::create_openai_provider("", "https://api.openai.com/v1");
    ASSERT_FALSE(provider->is_available());
}

TEST(test_openai_provider_models) {
    auto provider = feraclaw::create_openai_provider("test-key", "https://api.openai.com/v1");
    auto models = provider->available_models();
    ASSERT_TRUE(models.size() > 0);
    bool has_gpt4o = false;
    for (const auto& m : models) {
        if (m == "gpt-4o") has_gpt4o = true;
    }
    ASSERT_TRUE(has_gpt4o);
}

TEST(test_anthropic_provider_name) {
    auto provider = feraclaw::create_anthropic_provider("test-key", "https://api.anthropic.com");
    ASSERT_EQ(provider->name(), "anthropic");
}

TEST(test_anthropic_provider_available) {
    auto provider = feraclaw::create_anthropic_provider("sk-ant-test", "https://api.anthropic.com");
    ASSERT_TRUE(provider->is_available());
}

TEST(test_gemini_provider_name) {
    auto provider = feraclaw::create_gemini_provider("test-key", "https://generativelanguage.googleapis.com");
    ASSERT_EQ(provider->name(), "gemini");
}

TEST(test_ollama_provider_always_available) {
    auto provider = feraclaw::create_ollama_provider("http://localhost:11434");
    ASSERT_TRUE(provider->is_available());
    ASSERT_EQ(provider->name(), "ollama");
}

TEST(test_custom_provider_name) {
    auto provider = feraclaw::create_custom_provider("http://my-api.com/v1/chat", "key");
    ASSERT_EQ(provider->name(), "custom");
}

TEST(test_custom_provider_available_with_endpoint) {
    auto provider = feraclaw::create_custom_provider("http://my-api.com/v1/chat", "key");
    ASSERT_TRUE(provider->is_available());
}

TEST(test_custom_provider_unavailable_without_endpoint) {
    auto provider = feraclaw::create_custom_provider("", "key");
    ASSERT_FALSE(provider->is_available());
}

TEST(test_json_escape) {
    ASSERT_EQ(feraclaw::json_escape("hello"), "hello");
    ASSERT_EQ(feraclaw::json_escape("he\"llo"), "he\\\"llo");
    ASSERT_EQ(feraclaw::json_escape("line1\nline2"), "line1\\nline2");
    ASSERT_EQ(feraclaw::json_escape("tab\there"), "tab\\there");
}

TEST(test_json_get_string) {
    std::string json = R"({"name":"FeraClaw","version":"0.1.0"})";
    ASSERT_EQ(feraclaw::json_get_string(json, "name"), "FeraClaw");
    ASSERT_EQ(feraclaw::json_get_string(json, "version"), "0.1.0");
    ASSERT_EQ(feraclaw::json_get_string(json, "missing"), "");
}

TEST(test_json_get_int) {
    std::string json = R"({"count":42,"zero":0})";
    ASSERT_EQ(feraclaw::json_get_int(json, "count"), 42);
    ASSERT_EQ(feraclaw::json_get_int(json, "zero"), 0);
    ASSERT_EQ(feraclaw::json_get_int(json, "missing"), 0);
}

TEST(test_trim) {
    ASSERT_EQ(feraclaw::trim("  hello  "), "hello");
    ASSERT_EQ(feraclaw::trim("hello"), "hello");
    ASSERT_EQ(feraclaw::trim("  "), "");
    ASSERT_EQ(feraclaw::trim(""), "");
    ASSERT_EQ(feraclaw::trim("\t\nhello\r\n"), "hello");
}

int main() {
    std::cout << "Running provider tests:\n";
    std::cout << "\n" << tests_passed << " passed, " << tests_failed << " failed\n";
    return tests_failed > 0 ? 1 : 0;
}
