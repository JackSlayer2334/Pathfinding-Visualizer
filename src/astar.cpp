#include "astar.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>
#include <queue>
#include <thread>

AStar::AStar(const Grid& grid)
    : grid_(grid) {}

bool AStar::CompareNode::operator()(const Node& left, const Node& right) const {
    // std::priority_queue is a max heap by default. Returning true when left
    // has a larger f-score makes the smallest f-score rise to the top.
    return left.f > right.f;
}

int AStar::heuristic(const Position& current, const Position& goal) const {
    // Manhattan distance is ideal for a 4-direction grid because movement cost
    // is one step horizontally or vertically, with no diagonal movement.
    return std::abs(current.first - goal.first) + std::abs(current.second - goal.second);
}

std::vector<AStar::Position> AStar::findPath(const Position& start, const Position& goal) {
    if (!grid_.isWalkable(start) || !grid_.isWalkable(goal)) {
        std::cout << "Invalid start or goal. Both must be inside the grid and not blocked.\n";
        return {};
    }

    const int rows = grid_.rows();
    const int cols = grid_.cols();
    const int infinity = std::numeric_limits<int>::max();

    std::vector<std::vector<int>> gScore(rows, std::vector<int>(cols, infinity));
    std::vector<std::vector<Position>> parent(rows, std::vector<Position>(cols, {-1, -1}));
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));

    std::priority_queue<Node, std::vector<Node>, CompareNode> openSet;

    gScore[start.first][start.second] = 0;
    openSet.push({heuristic(start, goal), 0, start});

    const std::vector<Position> directions = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    while (!openSet.empty()) {
        const Node current = openSet.top();
        openSet.pop();

        const Position currentPosition = current.position;
        const auto [x, y] = currentPosition;

        if (visited[x][y]) {
            continue;
        }

        visited[x][y] = true;
        grid_.print(start, goal, visited);
        pause();

        if (currentPosition == goal) {
            std::vector<Position> path = reconstructPath(parent, start, goal);
            std::cout << "Final path:\n";
            grid_.print(start, goal, visited, path);
            return path;
        }

        for (const auto& direction : directions) {
            Position neighbor = {x + direction.first, y + direction.second};

            if (!grid_.isWalkable(neighbor)) {
                continue;
            }

            const int tentativeG = gScore[x][y] + 1;
            const auto [neighborX, neighborY] = neighbor;

            // Only update a neighbor when this route is better than any route
            // already known. This prevents revisiting worse paths and keeps
            // parent data aligned with the cheapest discovered route.
            if (tentativeG < gScore[neighborX][neighborY]) {
                parent[neighborX][neighborY] = currentPosition;
                gScore[neighborX][neighborY] = tentativeG;

                const int fScore = tentativeG + heuristic(neighbor, goal);
                openSet.push({fScore, tentativeG, neighbor});
            }
        }
    }

    std::cout << "No path found.\n";
    grid_.print(start, goal, visited);
    return {};
}

std::vector<AStar::Position> AStar::reconstructPath(
    const std::vector<std::vector<Position>>& parent,
    const Position& start,
    const Position& goal) const {
    std::vector<Position> path;

    Position current = goal;
    while (current != Position{-1, -1}) {
        path.push_back(current);
        if (current == start) {
            break;
        }
        current = parent[current.first][current.second];
    }

    std::reverse(path.begin(), path.end());
    return path;
}

void AStar::pause() const {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}
