#include "search.h"
#include "board.h"
#include "eval.h"
#include "types.h"

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <utility>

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

int quaso_search(Board &board, int alpha, int beta, uint64_t &nodes) {
  nodes++;
  int static_eval = evaluate(board);
  int best_value = static_eval;
  if (best_value >= beta) {
    return best_value;
  }
  if (best_value > alpha) {
    alpha = best_value;
  }
  MoveList list = board.generate_moves();
  int move_precedence_scores[256];
  for (int i = 0; i < list.count; i++) {
    move_precedence_scores[i] = score_move(board, list.moves[i]);
  }
  for (int i = 0; i < list.count; i++) {
    pick_next_move(list, move_precedence_scores, i);
    if (move_precedence_scores[i] == 0)
      break;
    Move m = list.moves[i];
    if (!board.make_move(m))
      continue;
    int score = -quaso_search(board, -beta, -alpha, nodes);
    board.unmake_move(m);

    if (score >= beta)
      return score;
    if (score > best_value)
      best_value = score;
    if (score > alpha)
      alpha = score;
  }
  return best_value;
}

SearchResult get_best_move(Board &board, int search_depth) {
  Move best_move{};
  int best_score = -INF;
  bool has_move = false;
  int alpha = -INF;
  int beta = INF;
  MoveList list = board.generate_moves();
  uint64_t nodes = 1;
  int move_precedence_scores[256];
  for (int i = 0; i < list.count; i++) {
    move_precedence_scores[i] = score_move(board, list.moves[i]);
  }

  for (int i = 0; i < list.count; i++) {
    pick_next_move(list, move_precedence_scores, i);
    Move m = list.moves[i];

    if (!board.make_move(m))
      continue;
    int score = -nega_max(search_depth - 1, -beta, -alpha, board, nodes);
    board.unmake_move(m);
    if (!has_move || score > best_score) {
      best_score = score;
      best_move = m;
      has_move = true;
    }
    if (score > alpha) {
      alpha = score;
    }
  }
  if (!has_move) {
    bool in_check = board.is_square_attacked(
        board.king_sq[(board.side_to_move == WHITE) ? 0 : 1],
        board.side_to_move);
    return {in_check ? -MATE + board.ply : 0, Move{}, false, nodes};
  }
  return {best_score, best_move, true, nodes};
}

int nega_max(int depth, int alpha, int beta, Board &board, uint64_t &nodes) {

  if (board.is_repetion()) {
    nodes++;
    return 0;
  }

  if (board.half_move_clock >= 100) {
    nodes++;
    MoveList list = board.generate_moves();
    for (Move m : list) {
      if (board.make_move(m)) {
        board.unmake_move(m);
        return 0;
      }
    }
    bool in_check = board.is_square_attacked(
        board.king_sq[(board.side_to_move == WHITE) ? 0 : 1],
        board.side_to_move);
    return in_check ? -MATE + board.ply : 0;
  }
  if (depth <= 0) {
    bool in_check = board.is_square_attacked(
        board.king_sq[(board.side_to_move == WHITE) ? 0 : 1],
        board.side_to_move);
    if (!in_check) {
      return quaso_search(board, alpha, beta, nodes);
    }
    depth = 1;
  }
  nodes++;

  int best_score = -INF;
  bool has_move = false;
  MoveList list = board.generate_moves();

  int move_precedence_scores[256];
  for (int i = 0; i < list.count; i++) {
    move_precedence_scores[i] = score_move(board, list.moves[i]);
  }
  for (int i = 0; i < list.count; i++) {
    pick_next_move(list, move_precedence_scores, i);
    Move m = list.moves[i];
    if (!board.make_move(m))
      continue;

    int score = -nega_max(depth - 1, -beta, -alpha, board, nodes);

    board.unmake_move(m);
    if (!has_move || score > best_score) {
      best_score = score;
      has_move = true;
    }
    if (score > alpha) {
      alpha = score;
    }
    if (alpha >= beta) {
      break;
    }
  }
  if (!has_move) {
    bool in_check = board.is_square_attacked(
        board.king_sq[(board.side_to_move == WHITE) ? 0 : 1],
        board.side_to_move);
    return (in_check) ? -MATE + board.ply : 0;
  }
  return best_score;
}
int score_move(const Board &board, const Move &m) {
  int score = 0;

  if (m.flag == PROMOTION) {
    score += 9000 + MVV_VALUE[std::abs(m.promotion)];
  }
  if (m.flag == EN_PASSANT) {
    score += 10000 + 10 * MVV_VALUE[PAWN] - MVV_VALUE[PAWN];

  } else if (board.squares[m.to] != EMPTY) {
    int victim = std::abs(board.squares[m.to]);
    int attacker = std::abs(board.squares[m.from]);
    score += 10000 + 10 * MVV_VALUE[victim] - MVV_VALUE[attacker];
  }
  return score;
}
void pick_next_move(MoveList &list, int scores[], int i) {
  int best = i;
  for (int j = i + 1; j < list.count; j++) {
    if (scores[j] > scores[best]) {
      best = j;
    }
  }
  std::swap(list.moves[i], list.moves[best]);
  std::swap(scores[i], scores[best]);
}
