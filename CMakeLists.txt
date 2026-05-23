cmake_minimum_required(VERSION 3.16)
project(cpp_interview_agent LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# nlohmann/json (header-only)
add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE third_party)

add_executable(agent
    src/main.cpp
    src/agent.cpp
    src/api_client.cpp
    src/interview_engine.cpp
    src/config.cpp
)

target_include_directories(agent PRIVATE include)
target_link_libraries(agent PRIVATE nlohmann_json winhttp)
