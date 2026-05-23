#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class InterviewEngine {
public:
    InterviewEngine();

    // Tool definitions for function calling
    static json get_tool_definitions();

    // Execute a tool call and return the result
    std::string execute_tool(const std::string& tool_name, const json& arguments);

private:
    int question_count_ = 0;
    std::vector<std::string> answered_topics_;

    std::string ask_question(const json& args);
    std::string evaluate_answer(const json& args);
    std::string follow_up(const json& args);
    std::string give_hint(const json& args);
    std::string summarize_session(const json& args);
};
