#include "board.hpp"

#include <iostream>
#include <string>
#include <filesystem>

int main(int argc, char** argv) {

  std::filesystem::path board_file = "board.txt" ;
  if(argc > 1) {
    board_file = argv[1] ;
  }

  if(!std::filesystem::exists(board_file)) {
    std::cout << "the board file \"" << board_file.string() << "\" cannot be found." << std::endl ;
    return 1 ;
  }

  RR::Board b(board_file) ;
  b.save("/tmp/cpy.txt") ;

  std::unordered_map<RR::Robot, int> rmap ;

  return 0 ;
}
