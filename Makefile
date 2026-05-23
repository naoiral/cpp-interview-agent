CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I include -I third_party
LDFLAGS = -lwinhttp -static-libgcc -static-libstdc++

SRCS = src/main.cpp src/agent.cpp src/api_client.cpp src/interview_engine.cpp src/config.cpp
TARGET = agent.exe

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)
