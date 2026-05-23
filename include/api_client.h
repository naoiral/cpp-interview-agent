#pragma once
#include <string>
#include <vector>
#include "config.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Message {
    std::string role;    // "system", "user", "assistant", "tool"
    std::string content;
    std::string tool_call_id;  // for tool responses
    json tool_calls;           // for assistant messages with tool calls
};

class ApiClient {
public:
    explicit ApiClient(const Config& config);

    // Send messages to OpenAI, return raw JSON response
    json chat(const std::vector<Message>& messages,
              const json& tools = json::array());

private:
    Config config_;

    // WinHTTP-based HTTPS POST
    std::string http_post(const std::string& url,
                          const std::string& body,
                          const std::vector<std::pair<std::string, std::string>>& headers);
};
