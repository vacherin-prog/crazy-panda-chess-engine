#include "search.h"
#include "board.h"
#include "eval.h"
#include "types.h"

#include <cstdint>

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
SearchResult get_best_move(Board &board) {
  Move best_move{};
  int best_score = -INF;
  bool has_move = false;
  MoveList list = board.generate_moves();
  for (Move m : list) {
    if (!board.make_move(m))
      continue;
    int score = -evaluate(board);
    board.unmake_move(m);
    if (!has_move || score > best_score) {
      best_score = score;
      best_move = m;
      has_move = true;
    }
  }
  if (!has_move) {
    bool in_check = board.is_square_attacked(
        board.king_sq[(board.side_to_move == WHITE) ? 0 : 1],
        board.side_to_move);
    return {in_check ? -INF : 0, Move{}, false};
  }
  return {best_score, best_move, true};
}
