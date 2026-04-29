#include "grid.h"

#include <algorithm>
#include <iostream>

Grid::Grid(std::vector<std::vector<int>> cells)
    : cells_(std::move(cells)) {}

int Grid::rows() const {
    return static_cast<int>(cells_.size());
}

int Grid::cols() const {
    return rows() == 0 ? 0 : static_cast<int>(cells_[0].size());
}

bool Grid::isInside(const Position& position) const {
    const auto [x, y] = position;
    return x >= 0 && x < rows() && y >= 0 && y < cols();
}

bool Grid::isObstacle(const Position& position) const {
    return isInside(position) && cells_[position.first][position.second] == 1;
}

bool Grid::isWalkable(const Position& position) const {
    return isInside(position) && !isObstacle(position);
}

void Grid::print(const Position& start,
                 const Position& goal,
                 const std::vector<std::vector<bool>>& visited,
                 const std::vector<Position>& path) const {
    std::vector<std::vector<char>> display(rows(), std::vector<char>(cols(), '.'));

    for (int x = 0; x < rows(); ++x) {
        for (int y = 0; y < cols(); ++y) {
            if (cells_[x][y] == 1) {
                display[x][y] = '#';
            } else if (!visited.empty() && visited[x][y]) {
                display[x][y] = 'o';
            }
        }
    }

    for (const auto& position : path) {
        if (position != start && position != goal) {
            display[position.first][position.second] = '*';
        }
    }

    if (isInside(start)) {
        display[start.first][start.second] = 'S';
    }
    if (isInside(goal)) {
        display[goal.first][goal.second] = 'G';
    }

    for (const auto& row : display) {
        for (char cell : row) {
            std::cout << cell << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}
