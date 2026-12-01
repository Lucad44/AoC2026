CXX      ?= g++
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra
CPPFLAGS += -Icommon -I. -DAOC_ROOT='"$(CURDIR)"' -MMD -MP

SRCS := main.cpp $(wildcard common/*.cpp) $(wildcard day*/*.cpp)
OBJS := $(SRCS:%.cpp=build/%.o)
BIN  := aoc

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# make run          -> all days
# make run DAY=3    -> just day 3
run: $(BIN)
	./$(BIN) $(DAY)

clean:
	rm -rf build $(BIN)

-include $(OBJS:.o=.d)

.PHONY: all run clean
