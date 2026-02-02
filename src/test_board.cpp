#include "board.hpp"

#include <iostream>

int main() {
  RR::Board b("board.txt") ;
  b.save("/tmp/cpy.txt") ;

  std::unordered_map<RR::Robot, int, RR::RobotHash> rmap ;

  return 0 ;
}
