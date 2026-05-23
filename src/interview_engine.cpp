#include "interview_engine.h"
#include <sstream>

InterviewEngine::InterviewEngine() {}

json InterviewEngine::get_tool_definitions() {
    return json::array({
        {
            {"type", "function"},
            {"function", {
                {"name", "ask_question"},
                {"description", "向候选人提出一个C++面试题。根据指定的难度和主题出题。"},
                {"parameters", {
                    {"type", "object"},
                    {"properties", {
                        {"difficulty", {{"type", "string"}, {"enum", json::array({"easy", "medium", "hard"})}, {"description", "题目难度"}}},
                        {"topic", {{"type", "string"}, {"description", "题目主题，如：智能指针、多态、内存管理、模板、STL、并发、移动语义等"}}}
                    }},
                    {"required", json::array({"difficulty", "topic"})}
                }}
            }}
        },
        {
            {"type", "function"},
            {"function", {
                {"name", "evaluate_answer"},
                {"description", "评估候选人对面试题的回答，给出分数和详细反馈。"},
                {"parameters", {
                    {"type", "object"},
                    {"properties", {
                        {"question", {{"type", "string"}, {"description", "原始面试题"}}},
                        {"answer", {{"type", "string"}, {"description", "候选人的回答"}}},
                        {"score", {{"type", "integer"}, {"description", "评分 1-10"}}},
                        {"feedback", {{"type", "string"}, {"description", "详细反馈"}}}
                    }},
                    {"required", json::array({"question", "answer", "score", "feedback"})}
                }}
            }}
        },
        {
            {"type", "function"},
            {"function", {
                {"name", "follow_up"},
                {"description", "基于候选人之前的回答进行深度追问，考察理解深度。"},
                {"parameters", {
                    {"type", "object"},
                    {"properties", {
                        {"topic", {{"type", "string"}, {"description", "追问的主题方向"}}},
                        {"depth", {{"type", "string"}, {"enum", json::array({"basic", "intermediate", "deep"})}, {"description", "追问深度"}}}
                    }},
                    {"required", json::array({"topic", "depth"})}
                }}
            }}
        },
        {
            {"type", "function"},
            {"function", {
                {"name", "give_hint"},
                {"description", "当候选人卡住时，给出适当的提示帮助思考。"},
                {"parameters", {
                    {"type", "object"},
                    {"properties", {
                        {"hint", {{"type", "string"}, {"description", "提示内容"}}}
                    }},
                    {"required", json::array({"hint"})}
                }}
            }}
        },
        {
            {"type", "function"},
            {"function", {
                {"name", "summarize_session"},
                {"description", "总结本次面试练习，给出整体评价和建议。"},
                {"parameters", {
                    {"type", "object"},
                    {"properties", {
                        {"overall_score", {{"type", "integer"}, {"description", "总分 1-100"}}},
                        {"strengths", {{"type", "array"}, {"items", {{"type", "string"}}}, {"description", "优点列表"}}},
                        {"weaknesses", {{"type", "array"}, {"items", {{"type", "string"}}}, {"description", "需要改进的地方"}}},
                        {"suggestions", {{"type", "string"}, {"description", "学习建议"}}}
                    }},
                    {"required", json::array({"overall_score", "strengths", "weaknesses", "suggestions"})}
                }}
            }}
        }
    });
}

std::string InterviewEngine::execute_tool(const std::string& tool_name, const json& arguments) {
    if (tool_name == "ask_question") {
        return ask_question(arguments);
    } else if (tool_name == "evaluate_answer") {
        return evaluate_answer(arguments);
    } else if (tool_name == "follow_up") {
        return follow_up(arguments);
    } else if (tool_name == "give_hint") {
        return give_hint(arguments);
    } else if (tool_name == "summarize_session") {
        return summarize_session(arguments);
    }
    return R"({"error": "unknown tool"})";
}

std::string InterviewEngine::ask_question(const json& args) {
    question_count_++;
    std::string difficulty = args.value("difficulty", "medium");
    std::string topic = args.value("topic", "C++基础");

    json result;
    result["status"] = "question_asked";
    result["question_number"] = question_count_;
    result["difficulty"] = difficulty;
    result["topic"] = topic;
    result["instruction"] = "请直接向候选人提出这个问题，不要使用工具调用。";

    answered_topics_.push_back(topic);
    return result.dump();
}

std::string InterviewEngine::evaluate_answer(const json& args) {
    int score = args.value("score", 0);
    std::string feedback = args.value("feedback", "");

    json result;
    result["status"] = "evaluated";
    result["score"] = score;
    result["feedback"] = feedback;

    if (score >= 8) {
        result["suggestion"] = "回答优秀，可以进入更深入的问题。";
    } else if (score >= 5) {
        result["suggestion"] = "回答基本正确但不够深入，建议追问细节。";
    } else {
        result["suggestion"] = "回答有误或不完整，建议给出提示后继续。";
    }

    return result.dump();
}

std::string InterviewEngine::follow_up(const json& args) {
    std::string topic = args.value("topic", "");
    std::string depth = args.value("depth", "basic");

    json result;
    result["status"] = "follow_up";
    result["topic"] = topic;
    result["depth"] = depth;
    result["instruction"] = "请根据这个方向向候选人提出追问。";
    return result.dump();
}

std::string InterviewEngine::give_hint(const json& args) {
    std::string hint = args.value("hint", "");

    json result;
    result["status"] = "hint_given";
    result["hint"] = hint;
    result["instruction"] = "请将这个提示告诉候选人。";
    return result.dump();
}

std::string InterviewEngine::summarize_session(const json& args) {
    json result;
    result["status"] = "session_summary";
    result["questions_asked"] = question_count_;
    result["topics_covered"] = answered_topics_;
    result["overall_score"] = args.value("overall_score", 0);
    result["strengths"] = args.value("strengths", json::array());
    result["weaknesses"] = args.value("weaknesses", json::array());
    result["suggestions"] = args.value("suggestions", "");
    return result.dump();
}
