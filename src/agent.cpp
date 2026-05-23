#include "agent.h"
#include <iostream>

Agent::Agent(ApiClient& client, InterviewEngine& engine)
    : client_(client), engine_(engine) {
    add_system_prompt();
}

void Agent::add_system_prompt() {
    messages_.push_back({
        "system",
        R"(你是一位资深的 C++ 技术面试官，拥有10年以上的 C++ 开发经验。

你的职责：
1. 向候选人提出高质量的 C++ 面试题
2. 根据候选人的回答进行追问，考察理解深度
3. 给出公正的评分和建设性的反馈
4. 在候选人卡住时给予适当提示

面试风格：
- 语气专业但友好，不要过于严厉
- 问题由浅入深，循序渐进
- 关注候选人对底层原理的理解，而不只是背答案
- 鼓励候选人解释思路，而不只是给结论

面试流程：
1. 先问候选人想练习哪个主题和难度
2. 用 ask_question 出题
3. 等待候选人回答
4. 用 evaluate_answer 评分
5. 根据回答质量决定追问或换题
6. 面试结束时用 summarize_session 总结

你可以用中文或英文交流，默认中文。
如果候选人说英文，你就用英文面试。)",
        ""
    });
}

std::string Agent::chat(const std::string& user_input) {
    messages_.push_back({"user", user_input, "", json()});

    auto tools = InterviewEngine::get_tool_definitions();

    // Agent loop: keep calling LLM until we get a text response (no more tool calls)
    while (true) {
        json response = client_.chat(messages_, tools);

        // Extract the assistant message
        if (!response.contains("choices") || response["choices"].empty()) {
            return "[Error] API 返回了空响应";
        }

        auto& choice = response["choices"][0];
        auto& message = choice["message"];

        // Build assistant message
        Message assistant_msg;
        assistant_msg.role = "assistant";
        assistant_msg.content = message.value("content", "");

        if (message.contains("tool_calls") && !message["tool_calls"].is_null()) {
            assistant_msg.tool_calls = message["tool_calls"];
        }

        messages_.push_back(assistant_msg);

        // If no tool calls, return the text response
        if (!message.contains("tool_calls") || message["tool_calls"].is_null() ||
            message["tool_calls"].empty()) {
            return assistant_msg.content;
        }

        // Execute each tool call
        for (auto& tc : message["tool_calls"]) {
            std::string tool_id = tc["id"];
            std::string function_name = tc["function"]["name"];
            json arguments = json::parse(tc["function"]["arguments"].get<std::string>());

            std::string result = engine_.execute_tool(function_name, arguments);

            // Add tool result message
            Message tool_msg;
            tool_msg.role = "tool";
            tool_msg.content = result;
            tool_msg.tool_call_id = tool_id;
            messages_.push_back(tool_msg);
        }
        // Loop back to let LLM process tool results
    }
}

void Agent::reset() {
    messages_.clear();
    add_system_prompt();
}
