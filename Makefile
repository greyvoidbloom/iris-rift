# compiler and flags
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

SRC_DIR = src
BUILD_DIR = build

# find all cpp files in src/
SRCS = $(wildcard $(SRC_DIR)/*.cpp)

# convert src/foo.cpp → build/foo.o
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

TARGET = rift

all: $(BUILD_DIR) $(TARGET)

# ensure build/ exists
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# link all object files into final binary
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# compile each cpp → object in build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run