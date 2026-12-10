#include "board.h"
#include "search.h"
#include "types.h"

#include <iostream>

#include "uci.h"
#include <ostream>
#include <random>
#include <sstream>
#include <string>

void parse_position(std::istringstream &iss, Board &board) {
  std::string token;
  iss >> token;

  if (token == "startpos") {
    board.load_fen(DEFAULT_FEN);
    token.clear();
    iss >> token;
  } else if (token == "fen") {
    std::string fen, part;
    while (iss >> part && part != "moves") {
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
      int depth = 6;
      std::string token;
      while (iss >> token) {
        if (token == "depth") {
          iss >> depth;
        }
      }
      depth = std::max(1, depth);
      SearchResult result = get_best_move(board, depth);
      if (result.has_move) {
        std::cout << "info depth " << depth << " score cp " << result.score
                  << " nodes " << result.nodes << std::endl;
        std::cout << "bestmove " << board.move_to_uci(result.best_move)
                  << std::endl;
      } else {

        std::cout << "bestmove 0000" << std::endl;
      }
    } else if (cmd == "quit") {
      exit(0);
    }
  }
}
