#include "config.h"
#include <cstdlib>
#include <stdexcept>

Config Config::load() {
    Config cfg;
    const char* key = std::getenv("OPENAI_API_KEY");
    if (!key) {
        throw std::runtime_error(
            "请设置环境变量 OPENAI_API_KEY\n"
            "  Windows: set OPENAI_API_KEY=sk-xxx\n"
            "  Linux:   export OPENAI_API_KEY=sk-xxx");
    }
    cfg.api_key = key;

    const char* model = std::getenv("OPENAI_MODEL");
    if (model) {
        cfg.model = model;
    }

    const char* url = std::getenv("OPENAI_BASE_URL");
    if (url) {
        cfg.base_url = url;
    }

    return cfg;
}
