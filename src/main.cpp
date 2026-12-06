#include "board.h"
#include "types.h"
#include <cstdint>
#include <exception>
#include <iostream>

uint64_t Perft(int depth /* assuming >= 1 */, Board board) {
  if (depth == 0)
    return 1;
  MoveList list = board.generate_moves();
  uint64_t nodes = 0;

  for (Move move : list) {
    if (board.make_move(move)) {

      nodes += Perft(depth - 1, board);
      board.unmake_move(move);
    }
  }
  return nodes;
}

int main() {
  Board game_board;
  try {
    game_board.load_fen(DEFAULT_FEN);

  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 0;
  }
  std::cout << "Nodes counted for depth 1 " << Perft(1, game_board) << "\n";
  std::cout << "Nodes counted for depth 2 " << Perft(2, game_board) << "\n";
  std::cout << "Nodes counted for depth 3 " << Perft(3, game_board) << "\n";
  std::cout << "Nodes counted for depth 4 " << Perft(4, game_board) << "\n";
}
