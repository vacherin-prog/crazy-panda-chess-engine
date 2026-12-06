#pragma once
#include "types.h"
#include <string>

struct Move {
  Move() = default;
  Move(int _from, int _to, Piece _promotion, MoveFlag _flag)
      : from(_from), to(_to), promotion(_promotion), flag(_flag) {}

  int from = 0;
  int to = 0;
  Piece promotion = EMPTY;
  MoveFlag flag = NORMAL;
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
  void print() const;
  void load_fen(const std::string &fen);
  MoveList generate_moves();
  bool make_move(Move move);
  void unmake_move(Move move);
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

  static int char_to_rank(char c) {
    switch (c) {
    case 'a':
      return 0;
    case 'b':
      return 1;
    case 'c':
      return 2;
    case 'd':
      return 3;
    case 'e':
      return 4;
    case 'f':
      return 5;
    case 'g':
      return 6;
    case 'h':
      return 7;
    default:
      return -1;
    }
  }
  bool is_square_attacked(int sq, Color of_color);
  static int get_index(int rank, int file) { return rank * 8 + file; };
  static int get_rank(int index) { return index / 8; };
  static int get_file(int index) { return index % 8; };
};
