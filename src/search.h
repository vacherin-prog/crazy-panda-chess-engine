#pragma once
#include "board.h"
#include <cstdint>
constexpr int MVV_VALUE[7] = {0, 100, 300, 320, 500, 900, 0};

struct SearchResult {
  int score;
  Move best_move;
  bool has_move;
  uint64_t nodes = 0;
};
void pick_next_move(MoveList &list, int scores[], int i);
int score_move(const Board &board, const Move &m);
int nega_max(int depth, int alpha, int beta, Board &board, uint64_t &nodes);
uint64_t Perft(int depth /* assuming >= 1 */, Board &board);
SearchResult get_best_move(Board &board, int depth);
int quaso_search(Board &board, int alpha, int beta, uint64_t &nodes);
