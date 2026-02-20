#include "graph.hpp"
#include <array>   // ← manquait

namespace RR {

Graph build_graph(const Board& board) {

    Graph adj;

    std::array<Robot::Move, 7> all_moves = {
        Robot::Move::FORWARD_1,  Robot::Move::FORWARD_2,
        Robot::Move::FORWARD_3,  Robot::Move::BACKWARD_1,
        Robot::Move::TURN_LEFT,  Robot::Move::TURN_RIGHT,
        Robot::Move::U_TURN
    };

    std::array<Robot::Status, 4> all_status = {
        Robot::Status::NORTH, Robot::Status::SOUTH,
        Robot::Status::EAST,  Robot::Status::WEST
    };

    for (auto& [loc, tile] : board.tiles) {
        for (auto& st : all_status) {

            Robot node;
            node.location = loc;
            node.status   = st;

            std::vector<Edge> edges;

            for (auto& move : all_moves) {
                Robot result = node;
                board.play(result, move);

                // Correction : créer l'objet Edge explicitement
                Edge e;
                e.action   = move;
                e.neighbor = result;
                edges.push_back(e);
            }

            adj[node] = edges;
        }
    }
    return adj;
}

} // namespace RR