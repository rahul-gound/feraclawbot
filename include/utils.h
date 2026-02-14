#ifndef FERACLAW_UTILS_H
#define FERACLAW_UTILS_H

#include <string>

namespace feraclaw {

// Trim whitespace from both ends
std::string trim(const std::string& s);

// Simple JSON string escaping
std::string json_escape(const std::string& s);

// Extract a string value from a JSON object (simple parser)
std::string json_get_string(const std::string& json, const std::string& key);

// Extract an int value from a JSON object (simple parser)
int json_get_int(const std::string& json, const std::string& key);

// Get environment variable with default
std::string get_env(const std::string& name, const std::string& default_value = "");

// Print version info
void print_version();

// Print banner
void print_banner();

} // namespace feraclaw

#endif // FERACLAW_UTILS_H
