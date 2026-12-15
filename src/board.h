#pragma once
#include "types.h"
#include <cstdint>
#include <cstdlib>
#include <string>
struct Move {
  Move() = default;
  Move(int _from, int _to, Piece _promotion, MoveFlag _flag)
      : from(_from), to(_to), promotion(_promotion), flag(_flag) {}

  int from;
  int to;
  Piece promotion;
  MoveFlag flag;
};

struct MoveList {
  Move moves[256];
  int count = 0;

  void add(Move m) { moves[count++] = m; }

  Move *begin() { return moves; }
  Move *end() { return moves + count; }
};

struct StateInfo {
  int castle_rights = ALL_CASTLE;
  int en_passant_square = -1;
  int half_move_clock = 0;
  Piece captured_piece = EMPTY;
  uint64_t hash;
};

struct Board {
  Piece squares[64] = {EMPTY};
  Color side_to_move = WHITE;
  StateInfo history[1024];
  int king_sq[2];
  Piece captured_piece = EMPTY;
  int castle_rights = ALL_CASTLE;
  int en_passant_square = -1;
  int half_move_clock = 0;
  int full_move_number = 0;
  int ply = 0;
  uint64_t hash;

  bool is_repetion();
  void print() const;
  void load_fen(const std::string &fen);
  MoveList generate_moves();
  bool make_move(Move &move);
  void unmake_move(Move &move);
  uint64_t compute_hash();

  static bool is_white_piece(Piece piece) { return piece > 0; }
  static bool is_enemy(Piece piece, Color side) { return piece * side < 0; }

  static Piece char_to_piece(char c) {
    switch (c) {
    case 'P':
      return W_PAWN;
    case 'N':
      return W_KNIGHT;
    case 'B':
      return W_BISHOP;
    case 'R':
      return W_ROOK;
    case 'Q':
      return W_QUEEN;
    case 'K':
      return W_KING;
    case 'p':
      return B_PAWN;
    case 'n':
      return B_KNIGHT;
    case 'b':
      return B_BISHOP;
    case 'r':
      return B_ROOK;
    case 'q':
      return B_QUEEN;
    case 'k':
      return B_KING;
    default:
      return EMPTY;
    }
  }

  static char piece_to_char(Piece p) {
    switch (p) {
    case W_PAWN:
      return 'P';
    case W_KNIGHT:
      return 'N';
    case W_BISHOP:
      return 'B';
    case W_ROOK:
      return 'R';
    case W_QUEEN:
      return 'Q';
    case W_KING:
      return 'K';
    case B_PAWN:
      return 'p';
    case B_KNIGHT:
      return 'n';
    case B_BISHOP:
      return 'b';
    case B_ROOK:
      return 'r';
    case B_QUEEN:
      return 'q';
    case B_KING:
      return 'k';
    default:
      return '.';
    }
  };

  static int char_to_file(char c) { return static_cast<int>(c - 'a'); }
  static int char_to_rank(char c) { return static_cast<int>('8' - c); }

  static std::string sq_to_uci(int sq) {
    int file = get_file(sq);
    int rank = get_rank(sq);
    std::string uci;
    uci += static_cast<char>('a' + file);
    uci += static_cast<char>('8' - rank);
    return uci;
  }
  static int uci_to_sq(const std::string &uci) {
    int file = char_to_file(uci[0]);
    int rank = char_to_rank(uci[1]);
    return get_index(rank, file);
  }
  static std::string move_to_uci(const Move &m) {
    std::string uci = sq_to_uci(m.from) + sq_to_uci(m.to);
    if (m.flag == PROMOTION) {
      PieceType pt = static_cast<PieceType>(std::abs(m.promotion));
      switch (pt) {
      case QUEEN:
        uci += 'q';
        break;
      case BISHOP:
        uci += 'b';
        break;
      case ROOK:
        uci += 'r';
        break;
      case KNIGHT:
        uci += 'n';
        break;
      default:;
      }
    }
    return uci;
  }
  bool is_square_attacked(int sq, Color of_color);
  static int get_index(int rank, int file) { return rank * 8 + file; };
  static int get_rank(int index) { return index >> 3; };
  static int get_file(int index) { return index & 7; };
};
