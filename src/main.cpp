#include "board.h"
#include "types.h"
#include <cstdint>
#include <exception>
#include <iostream>

uint64_t Perft(int depth /* assuming >= 1 */, Board &board) {

  MoveList list = board.generate_moves();

  if (depth == 1) {
    uint64_t nodes = 0;
    for (Move move : list) {
      if (board.make_move(move)) {
        nodes++;
        board.unmake_move(move);
      }
    }
    return nodes;
  }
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
  std::cout << "Nodes counted for depth 5 " << Perft(5, game_board) << "\n";
  std::cout << "Nodes counted for depth 6 " << Perft(6, game_board) << "\n";
}
