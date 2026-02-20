#pragma once
#include "board.hpp"
#include <unordered_map>
#include <vector>
#include <array>

namespace RR {

// operator== manquant dans board.hpp — on le définit ici
inline bool operator==(const Robot& a, const Robot& b) {
    return a.status == b.status &&
           a.location == b.location;
}

// Une arête = action jouée + robot résultant
struct Edge {
    Robot::Move action;
    Robot       neighbor;
};

// Le graphe = liste d'adjacence
using Graph = std::unordered_map<Robot, std::vector<Edge>>;

// Construction du graphe à partir du plateau
Graph build_graph(const Board& board);

} // namespace RR