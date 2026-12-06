#pragma once

#include <string>

const std::string DEFAULT_FEN =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

enum Color { WHITE = 1, BLACK = -1 };

constexpr int KNIGHT_OFFSETS[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                      {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};

constexpr int KINGOFFSETS[8][2] = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0},
                                   {1, 0},   {-1, 1}, {0, 1},  {1, 1}};

constexpr int SLIDING_OFFSETS[8][2] = {{1, 0}, {0, 1},   {-1, 0}, {0, -1},
                                       {1, 1}, {-1, -1}, {1, -1}, {-1, 1}};

enum MoveFlag {
  NORMAL = 0,
  CAPTURE = 1,
  KING_CASTLE = 2,
  EN_PASSANT = 3,
  PROMOTION = 4,
  QUEEN_CASTLE = 5,
  DOUBLE_PUSH = 6
};

enum Piece {
  EMPTY = 0,
  W_PAWN = 1,
  W_KNIGHT = 2,
  W_BISHOP = 3,
  W_ROOK = 4,
  W_QUEEN = 5,
  W_KING = 6,
  B_PAWN = -1,
  B_KNIGHT = -2,
  B_BISHOP = -3,
  B_ROOK = -4,
  B_QUEEN = -5,
  B_KING = -6
};

enum PieceType {
  NO_PIECE = 0,
  PAWN = 1,
  KNIGHT = 2,
  BISHOP = 3,
  ROOK = 4,
  QUEEN = 5,
  KING = 6
};

enum Castling {
  NO_CASTLE = 0b0000,
  ALL_CASTLE = 0b1111,
  WHITE_CASTLE = 0b0011,
  WK_CASTLE = 0b0001,
  WQ_CASTLE = 0b0010,
  BLACK_CASTLE = 0b1100,
  BK_CASTLE = 0b0100,
  BQ_CASTLE = 0b1000
};
constexpr PieceType PROMOTIONS[4] = {QUEEN, ROOK, BISHOP, KNIGHT};

constexpr int operator*(Color c, Piece p) noexcept {
  return static_cast<int>(c) * static_cast<int>(p);
};
constexpr int operator*(Piece p, Color c) noexcept {
  return static_cast<int>(p) * static_cast<int>(c);
};

constexpr int operator*(PieceType p, Color c) noexcept {
  return static_cast<int>(p) * static_cast<int>(c);
};

constexpr int operator*(Color c, PieceType p) noexcept {
  return static_cast<int>(c) * static_cast<int>(p);
};
