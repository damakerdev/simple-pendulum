CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -MMD -MP \
            -Ilibs/imgui -Ilibs/rlImGui
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

IMGUI_SRC := libs/imgui/imgui.cpp \
             libs/imgui/imgui_demo.cpp \
             libs/imgui/imgui_draw.cpp \
             libs/imgui/imgui_tables.cpp \
             libs/imgui/imgui_widgets.cpp
RLIMGUI_SRC := libs/rlImGui/rlImGui.cpp

SRCS   := main.cpp $(IMGUI_SRC) $(RLIMGUI_SRC)
OBJS   := $(SRCS:.cpp=.o)
DEPS   := $(OBJS:.o=.d)
TARGET := sim

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

.PHONY: all run clean