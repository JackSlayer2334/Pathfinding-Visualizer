CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic
TARGET := pathfinding_visualizer
SRC := src/main.cpp src/grid.cpp src/astar.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
