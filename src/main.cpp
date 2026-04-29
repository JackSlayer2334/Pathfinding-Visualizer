#include "astar.h"
#include "grid.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> cells = {
        {0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 1, 0},
        {1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0}
    };

    Grid grid(cells);

    Grid::Position start;
    Grid::Position goal;

    std::cout << "Pathfinding Visualizer using A*\n";
    std::cout << "Grid coordinates are zero-based: x = row, y = column.\n";
    std::cout << "Enter start position (x y): ";
    if (!(std::cin >> start.first >> start.second)) {
        std::cerr << "Invalid input. Please enter two integers for the start position.\n";
        return 1;
    }

    std::cout << "Enter goal position (x y): ";
    if (!(std::cin >> goal.first >> goal.second)) {
        std::cerr << "Invalid input. Please enter two integers for the goal position.\n";
        return 1;
    }

    std::cout << '\n';

    AStar astar(grid);
    std::vector<Grid::Position> path = astar.findPath(start, goal);

    if (!path.empty()) {
        std::cout << "Path length: " << path.size() - 1 << " moves\n";
    }

    return 0;
}
