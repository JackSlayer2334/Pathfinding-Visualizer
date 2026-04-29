#ifndef GRID_H
#define GRID_H

#include <utility>
#include <vector>

class Grid {
public:
    using Position = std::pair<int, int>;

    explicit Grid(std::vector<std::vector<int>> cells);

    int rows() const;
    int cols() const;

    bool isInside(const Position& position) const;
    bool isObstacle(const Position& position) const;
    bool isWalkable(const Position& position) const;

    void print(const Position& start,
               const Position& goal,
               const std::vector<std::vector<bool>>& visited,
               const std::vector<Position>& path = {}) const;

private:
    std::vector<std::vector<int>> cells_;
};

#endif
