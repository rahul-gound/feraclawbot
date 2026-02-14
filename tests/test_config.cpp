#include "config.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdlib>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) void name(); \
    struct name##_reg { name##_reg() { std::cout << "  " #name "... "; try { name(); tests_passed++; std::cout << "PASS\n"; } catch (...) { tests_failed++; std::cout << "FAIL\n"; } } } name##_inst; \
    void name()

#define ASSERT_EQ(a, b) do { if ((a) != (b)) { std::cerr << "  ASSERT_EQ failed: " << (a) << " != " << (b) << " at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_TRUE(x) do { if (!(x)) { std::cerr << "  ASSERT_TRUE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)
#define ASSERT_FALSE(x) do { if ((x)) { std::cerr << "  ASSERT_FALSE failed at " << __FILE__ << ":" << __LINE__ << "\n"; throw std::runtime_error("assertion failed"); } } while(0)

TEST(test_config_defaults) {
    feraclaw::Config config;
    ASSERT_EQ(config.default_provider, "openai");
    ASSERT_EQ(config.default_model, "gpt-4o");
    ASSERT_EQ(config.openai_base_url, "https://api.openai.com/v1");
    ASSERT_EQ(config.anthropic_base_url, "https://api.anthropic.com");
    ASSERT_EQ(config.ollama_host, "http://localhost:11434");
    ASSERT_TRUE(config.openai_api_key.empty());
    ASSERT_TRUE(config.anthropic_api_key.empty());
}

TEST(test_config_get_model) {
    feraclaw::Config config;
    ASSERT_EQ(config.get_model("openai"), "gpt-4o");
    ASSERT_EQ(config.get_model("anthropic"), "claude-sonnet-4-20250514");
    ASSERT_EQ(config.get_model("gemini"), "gemini-2.5-pro");
    ASSERT_EQ(config.get_model("ollama"), "llama3");
}

TEST(test_config_get_base_url) {
    feraclaw::Config config;
    ASSERT_EQ(config.get_base_url("openai"), "https://api.openai.com/v1");
    ASSERT_EQ(config.get_base_url("anthropic"), "https://api.anthropic.com");
    ASSERT_EQ(config.get_base_url("ollama"), "http://localhost:11434");
}

TEST(test_parse_env_file) {
    // Create a temp .env file
    std::string path = "/tmp/test_feraclaw.env";
    {
        std::ofstream f(path);
        f << "# Comment line\n";
        f << "KEY1=value1\n";
        f << "KEY2=\"quoted value\"\n";
        f << "KEY3='single quoted'\n";
        f << "  KEY4 = spaced  \n";
        f << "\n";
        f << "EMPTY_KEY=\n";
    }

    auto vars = feraclaw::parse_env_file(path);
    ASSERT_EQ(vars["KEY1"], "value1");
    ASSERT_EQ(vars["KEY2"], "quoted value");
    ASSERT_EQ(vars["KEY3"], "single quoted");
    ASSERT_EQ(vars["KEY4"], "spaced");
    ASSERT_TRUE(vars.find("EMPTY_KEY") != vars.end());
    ASSERT_EQ(vars["EMPTY_KEY"], "");

    std::remove(path.c_str());
}

TEST(test_config_load_from_file) {
    std::string path = "/tmp/test_feraclaw_config.env";
    {
        std::ofstream f(path);
        f << "FERACLAW_DEFAULT_PROVIDER=anthropic\n";
        f << "OPENAI_API_KEY=sk-test-key\n";
        f << "OLLAMA_HOST=http://myhost:11434\n";
    }

    feraclaw::Config config;
    bool loaded = config.load_from_file(path);
    ASSERT_TRUE(loaded);
    ASSERT_EQ(config.default_provider, "anthropic");
    ASSERT_EQ(config.openai_api_key, "sk-test-key");
    ASSERT_EQ(config.ollama_host, "http://myhost:11434");

    std::remove(path.c_str());
}

TEST(test_config_load_from_nonexistent_file) {
    feraclaw::Config config;
    bool loaded = config.load_from_file("/tmp/nonexistent_file_12345.env");
    ASSERT_FALSE(loaded);
}

TEST(test_config_get_api_key) {
    feraclaw::Config config;
    config.openai_api_key = "sk-openai";
    config.anthropic_api_key = "sk-ant";
    config.gemini_api_key = "gemini-key";
    config.custom_api_key = "custom-key";

    ASSERT_EQ(config.get_api_key("openai"), "sk-openai");
    ASSERT_EQ(config.get_api_key("anthropic"), "sk-ant");
    ASSERT_EQ(config.get_api_key("gemini"), "gemini-key");
    ASSERT_EQ(config.get_api_key("custom"), "custom-key");
    ASSERT_EQ(config.get_api_key("unknown"), "");
}

int main() {
    std::cout << "Running config tests:\n";
    // Tests already ran via static initialization
    std::cout << "\n" << tests_passed << " passed, " << tests_failed << " failed\n";
    return tests_failed > 0 ? 1 : 0;
}
