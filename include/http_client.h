#ifndef FERACLAW_HTTP_CLIENT_H
#define FERACLAW_HTTP_CLIENT_H

#include <string>
#include <unordered_map>

namespace feraclaw {

struct HttpResponse {
    long status_code;
    std::string body;
    bool success;
    std::string error;
};

class HttpClient {
public:
    HttpClient();
    ~HttpClient();

    HttpResponse post(const std::string& url,
                      const std::string& body,
                      const std::unordered_map<std::string, std::string>& headers);

    HttpResponse get(const std::string& url,
                     const std::unordered_map<std::string, std::string>& headers);

private:
    bool initialized_;
};

// Initialize/cleanup global curl state (call once)
void http_global_init();
void http_global_cleanup();

} // namespace feraclaw

#endif // FERACLAW_HTTP_CLIENT_H
