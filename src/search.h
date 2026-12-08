#pragma once
#include "board.h"
#include <cstdint>

struct SearchResult {
  int score;
  Move best_move;
  bool has_move;
};

uint64_t Perft(int depth /* assuming >= 1 */, Board &board);
SearchResult get_best_move(Board &board);
