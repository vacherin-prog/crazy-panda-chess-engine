#include "eval.h"
#include "board.h"
#include "types.h"
#include <cstdlib>
int mg_table[13][64];
int eg_table[13][64];

void init_tables() {
  for (int p = PAWN; p <= KING; p++) {
    for (int sq = 0; sq < 64; sq++) {
      mg_table[p + 6][sq] = mg_value[p] + mg_pesto_table[p][sq];
      eg_table[p + 6][sq] = eg_value[p] + eg_pesto_table[p][sq];
      mg_table[-p + 6][sq] = mg_value[p] + mg_pesto_table[p][FLIP(sq)];
      eg_table[-p + 6][sq] = eg_value[p] + eg_pesto_table[p][FLIP(sq)];
    }
  }
}

int evaluate(Board &board) {
  int mg[2] = {0, 0};
  int eg[2] = {0, 0};
  int game_phase = 0;

  for (int sq = 0; sq < 64; sq++) {
    Piece p = board.squares[sq];
    if (p == EMPTY)
      continue;
    int side = (p > 0) ? 0 : 1;
    int index = p + 6;
    mg[side] += mg_table[index][sq];
    eg[side] += eg_table[index][sq];
    game_phase += gamephaseInc[std::abs(p)];
  }

  int mg_score = mg[0] - mg[1];
  int eg_score = eg[0] - eg[1];
  int mg_phase = game_phase;
  if (mg_phase > 24)
    mg_phase = 24;
  int eg_phase = 24 - mg_phase;
  int score = (mg_score * mg_phase + eg_score * eg_phase) / 24;
  return (board.side_to_move == WHITE) ? score : -score;
}
