#include <iostream>
#include <string>
#include "config.h"
#include "api_client.h"
#include "interview_engine.h"
#include "agent.h"

void print_banner() {
    std::cout << R"(
  ╔══════════════════════════════════════════╗
  ║       C++ 面试陪练 Agent                ║
  ║       ───────────────────                ║
  ║       AI 驱动的技术面试模拟器            ║
  ╚══════════════════════════════════════════╝

  命令:
    /start   - 开始新的面试
    /topic   - 选择面试主题
    /end     - 结束当前面试，查看总结
    /quit    - 退出程序
    /help    - 显示帮助

)" << std::endl;
}

void print_topics() {
    std::cout << R"(
  可选主题:
  ─────────────────────────────────
  1. 智能指针 (unique_ptr, shared_ptr, weak_ptr)
  2. 移动语义 (右值引用, move, 转发)
  3. 多态与虚函数 (vtable, 虚析构)
  4. 模板编程 (SFINAE, concepts, CRTP)
  5. 内存管理 (new/delete, 内存泄漏, RAII)
  6. STL 容器与算法 (迭代器, 空间复杂度)
  7. 并发编程 (thread, mutex, atomic, async)
  8. C++11/14/17/20 新特性
  9. 编译与链接 (预处理, 编译, ODR)
  10. 设计模式在 C++ 中的应用
  ─────────────────────────────────
)" << std::endl;
}

int main() {
    try {
        Config config = Config::load();
        ApiClient client(config);
        InterviewEngine engine;
        Agent agent(client, engine);

        print_banner();

        std::string input;
        while (true) {
            std::cout << "你> ";
            if (!std::getline(std::cin, input)) break;

            if (input.empty()) continue;

            if (input == "/quit") {
                std::cout << "\n再见！祝你面试顺利！\n" << std::endl;
                break;
            }

            if (input == "/help") {
                print_banner();
                continue;
            }

            if (input == "/topic") {
                print_topics();
                continue;
            }

            if (input == "/start") {
                agent.reset();
                input = "请开始面试，先问我想要练习什么主题和难度。";
            }

            if (input == "/end") {
                input = "请结束面试，用 summarize_session 给出本次练习的总结评价。";
            }

            try {
                std::string response = agent.chat(input);
                std::cout << "\n面试官> " << response << "\n" << std::endl;
            } catch (const std::exception& e) {
                std::cerr << "\n[错误] " << e.what() << "\n" << std::endl;
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "[启动失败] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
