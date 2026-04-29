#ifndef ASTAR_H
#define ASTAR_H

#include "grid.h"

#include <vector>

class AStar {
public:
    using Position = Grid::Position;

    explicit AStar(const Grid& grid);

    std::vector<Position> findPath(const Position& start, const Position& goal);

private:
    struct Node {
        int f;
        int g;
        Position position;
    };

    struct CompareNode {
        bool operator()(const Node& left, const Node& right) const;
    };

    int heuristic(const Position& current, const Position& goal) const;
    std::vector<Position> reconstructPath(
        const std::vector<std::vector<Position>>& parent,
        const Position& start,
        const Position& goal) const;
    void pause() const;

    const Grid& grid_;
};

#endif
