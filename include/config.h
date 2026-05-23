#pragma once
#include <string>

struct Config {
    std::string api_key;
    std::string base_url = "https://api.openai.com/v1/chat/completions";
    std::string model = "gpt-4o-mini";

    static Config load();
};
