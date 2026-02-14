cmake_minimum_required(VERSION 3.14)
project(feraclawbot VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(CURL REQUIRED)

add_executable(feraclawbot
    src/main.cpp
    src/config.cpp
    src/router.cpp
    src/http_client.cpp
    src/chat.cpp
    src/utils.cpp
    src/providers/openai.cpp
    src/providers/anthropic.cpp
    src/providers/gemini.cpp
    src/providers/ollama.cpp
    src/providers/custom.cpp
)

target_include_directories(feraclawbot PRIVATE include)
target_link_libraries(feraclawbot PRIVATE CURL::libcurl)

# Tests
enable_testing()

add_executable(test_config tests/test_config.cpp src/config.cpp src/utils.cpp)
target_include_directories(test_config PRIVATE include)
add_test(NAME test_config COMMAND test_config)

add_executable(test_router
    tests/test_router.cpp
    src/router.cpp
    src/config.cpp
    src/utils.cpp
    src/http_client.cpp
    src/providers/openai.cpp
    src/providers/anthropic.cpp
    src/providers/gemini.cpp
    src/providers/ollama.cpp
    src/providers/custom.cpp
)
target_include_directories(test_router PRIVATE include)
target_link_libraries(test_router PRIVATE CURL::libcurl)
add_test(NAME test_router COMMAND test_router)

add_executable(test_providers
    tests/test_providers.cpp
    src/config.cpp
    src/utils.cpp
    src/http_client.cpp
    src/providers/openai.cpp
    src/providers/anthropic.cpp
    src/providers/gemini.cpp
    src/providers/ollama.cpp
    src/providers/custom.cpp
)
target_include_directories(test_providers PRIVATE include)
target_link_libraries(test_providers PRIVATE CURL::libcurl)
add_test(NAME test_providers COMMAND test_providers)
