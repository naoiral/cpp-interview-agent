#pragma once
#include <vector>
#include <string>
#include "api_client.h"
#include "interview_engine.h"

class Agent {
public:
    Agent(ApiClient& client, InterviewEngine& engine);

    // Send user message, run agent loop, return final response
    std::string chat(const std::string& user_input);

    // Reset conversation
    void reset();

private:
    ApiClient& client_;
    InterviewEngine& engine_;
    std::vector<Message> messages_;

    void add_system_prompt();
};
