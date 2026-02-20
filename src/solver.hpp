#pragma once
#include "graph.hpp"
#include <vector>

namespace RR {

// Prédécesseur pour reconstruire le chemin
struct Predecessor {
    Robot       parent;
    Robot::Move action;
};

// Cas 1 : position ET orientation précises
std::vector<Robot::Move> bfs(
    const Graph& adj,
    const Robot& start,
    const Robot& goal);

// Cas 2 : position donnée, orientation quelconque
std::vector<Robot::Move> bfs_any_orientation(
    const Graph& adj,
    const Robot& start,
    const Location& target);

} // namespace RR