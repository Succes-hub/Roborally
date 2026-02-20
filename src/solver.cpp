#include "solver.hpp"
#include <queue>
#include <array>
#include <algorithm>

namespace RR {

std::vector<Robot::Move> bfs(
    const Graph& adj,
    const Robot& start,
    const Robot& goal)
{
    std::queue<Robot> file;
    std::unordered_map<Robot, Predecessor> predecessors;

    file.push(start);
    Predecessor sentinelle;
    sentinelle.parent = start;
    sentinelle.action = Robot::Move::FORWARD_1;
    predecessors[start] = sentinelle;

    while (!file.empty()) {

        Robot current = file.front();
        file.pop();

        // Utilise operator== qu'on a défini dans graph.hpp
        if (current == goal) break;

        for (const Edge& edge : adj.at(current)) {

            if (edge.neighbor.status == Robot::Status::DEAD) continue;

            if (predecessors.find(edge.neighbor) == predecessors.end()) {
                Predecessor pred;
                pred.parent = current;
                pred.action = edge.action;
                predecessors[edge.neighbor] = pred;
                file.push(edge.neighbor);
            }
        }
    }

    std::vector<Robot::Move> path;

    if (predecessors.find(goal) == predecessors.end())
        return path;

    Robot current = goal;
    while (!(current == start)) {
        Predecessor pred = predecessors[current];
        path.push_back(pred.action);
        current = pred.parent;
    }

    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<Robot::Move> bfs_any_orientation(
    const Graph& adj,
    const Robot& start,
    const Location& target)
{
    std::array<Robot::Status, 4> all_status = {
        Robot::Status::NORTH, Robot::Status::SOUTH,
        Robot::Status::EAST,  Robot::Status::WEST
    };

    std::vector<Robot::Move> shortest;

    for (auto& st : all_status) {
        Robot goal;
        goal.location = target;
        goal.status   = st;

        auto path = bfs(adj, start, goal);

        if (!path.empty() &&
           (shortest.empty() || path.size() < shortest.size()))
            shortest = path;
    }

    return shortest;
}

} // namespace RR