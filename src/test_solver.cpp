#include "board.hpp"
#include "graph.hpp"
#include "solver.hpp"
#include <iostream>
#include <cassert>

int main() {

    RR::Board board("board.txt");
    RR::Graph adj = RR::build_graph(board);

    // --- Test 1 : même case, même orientation → chemin vide ---
    RR::Robot start;
    start.location = {2, 1};
    start.status   = RR::Robot::Status::NORTH;

    auto path1 = RR::bfs(adj, start, start);
    assert(path1.empty()); // déjà sur l'objectif
    std::cout << "Test 1 OK : chemin vide si déjà à destination\n";

    // --- Test 2 : avancer d'une case vers le NORTH ---
    RR::Robot goal2;
    goal2.location = {1, 1};   // une case au nord de (2,1)
    goal2.status   = RR::Robot::Status::NORTH;

    auto path2 = RR::bfs(adj, start, goal2);
    std::cout << "Test 2 : " << path2.size() << " coup(s) pour (2,1)N → (1,1)N\n";
    assert(!path2.empty());

    // --- Test 3 : orientation quelconque ---
    auto path3 = RR::bfs_any_orientation(adj, start, {1, 1});
    std::cout << "Test 3 : " << path3.size() << " coup(s) pour atteindre (1,1) quelle orientation\n";
    assert(path3.size() <= path2.size()); // forcément ≤

    std::cout << "Tous les tests sont passés.\n";
    return 0;
}