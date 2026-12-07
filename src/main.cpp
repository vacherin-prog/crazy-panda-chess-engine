#include "board.h"
#include "types.h"
#include <cstdint>

#include <iostream>

#include <ostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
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

void parse_position(std::istringstream &iss, Board &board) {
  std::string token;
  iss >> token;

  if (token == "startpos") {
    board.load_fen(DEFAULT_FEN);
    token.clear();
    iss >> token;
  } else if (token == "fen") {
    std::string fen, part;
    while (iss >> part and part != "moves") {
      if (!fen.empty())
        fen += " ";
      fen += part;
    }
    board.load_fen(fen);
    token = part;
    board.ply = 0;
  }
  if (token == "moves") {
    std::string move_str;
    while (iss >> move_str) {
      MoveList list = board.generate_moves();

      for (Move m : list) {
        if (board.move_to_uci(m) == move_str) {
          if (board.make_move(m)) {

            break;
          }
        }
      }
    }
    board.ply = 0;
  }
}

void connect_uci() {
  Board board;
  std::mt19937 rng(std::random_device{}());
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;
    if (cmd == "uci") {
      std::cout << "id name CrazyPandaChessEngine\n";
      std::cout << "id author Vacherin\n";
      std::cout << "uciok" << std::endl;
    } else if (cmd == "isready") {
      std::cout << "readyok" << std::endl;
    } else if (cmd == "ucinewgame") {
      board.load_fen(DEFAULT_FEN);
    } else if (cmd == "position") {
      parse_position(iss, board);
    } else if (cmd == "go") {
      MoveList list = board.generate_moves();
      std::vector<Move> legal_move;
      for (Move &m : list) {
        if (board.make_move(m)) {
          legal_move.push_back(m);
          board.unmake_move(m);
        }
      }
      if (!legal_move.empty()) {
        std::uniform_int_distribution<size_t> dist(0, legal_move.size() - 1);
        Move &chosen_legal = legal_move[dist(rng)];
        std::cout << "bestmove " << board.move_to_uci(chosen_legal)
                  << std::endl;
      } else {
        std::cout << "bestmove 0000" << std::endl;
      }
    } else if (cmd == "quit") {
      exit(0);
    }
  }
}

int main() { connect_uci(); }
