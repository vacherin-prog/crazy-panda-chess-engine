#include "board.h"
#include "types.h"
#include <cctype>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>

MoveList Board::generate_moves() {
  MoveList list;

  for (size_t sq = 0; sq < 64; sq++) {
    Piece piece = squares[sq];
    bool white_to_move = side_to_move == WHITE;
    if (piece == EMPTY || is_white_piece(piece) != white_to_move) {
      continue;
    }
    int rank = get_rank(sq);
    int file = get_file(sq);
    if (piece == W_PAWN || piece == B_PAWN) {
      int direction = (white_to_move) ? -1 : 1;
      int start_rank = (white_to_move) ? 6 : 1;

      int r1 = rank + 1 * direction;
      int target_sq = get_index(r1, file);

      if (0 <= r1 && r1 < 8) {
        if (squares[target_sq] == EMPTY) {
          if (r1 == 0 || r1 == 7) {
            if (white_to_move) {
              for (Piece p : WHITE_PROMOTIONS) {
                list.add(Move(sq, target_sq, p, PROMOTION));
              }

            } else {
              for (Piece p : BLACK_PROMOTIONS) {
                list.add(Move(sq, target_sq, p, PROMOTION));
              }
            }
          } else {
            list.add(Move(sq, target_sq, EMPTY, NORMAL));
          }
          int r2 = rank + 2 * direction;
          int target_sq2 = get_index(r2, file);
          if (rank == start_rank && squares[target_sq2] == EMPTY) {
            list.add(Move(sq, target_sq2, EMPTY, DOUBLE_PUSH));
          }
        }
      }
      for (int df : {1, -1}) {
        int f1 = file + df;
        if (f1 >= 0 && f1 < 8) {
          target_sq = get_index(r1, f1);

          if (is_enemy(squares[target_sq], side_to_move)) {
            if (r1 == 0 || r1 == 7) {
              if (white_to_move) {
                for (Piece p : WHITE_PROMOTIONS) {
                  list.add(Move(sq, target_sq, p, PROMOTION));
                }

              } else {
                for (Piece p : BLACK_PROMOTIONS) {
                  list.add(Move(sq, target_sq, p, PROMOTION));
                }
              }
            } else {
              list.add(Move(sq, target_sq, EMPTY, CAPTURE));
            }
          } else if (target_sq == en_passant_square) {
            list.add(Move(sq, target_sq, EMPTY, EN_PASSANT));
          }
        }
      }
    }
  }
  return list;
}

void Board::load_fen(const std::string &fen) {

  for (size_t i = 0; i < std::size(squares); i++) {
    squares[i] = EMPTY;
  }
  side_to_move = WHITE;
  castle_rights = NO_CASTLE;
  en_passant_square = -1;
  half_move_clock = 0;
  full_move_number = 0;

  std::istringstream iss(fen);
  std::string placement, turn, castling, ep;
  int half_move, full_move;

  if (!(iss >> placement >> turn >> castling >> ep >> half_move >> full_move)) {
    throw std::invalid_argument("Invalid FEN passed");
  }

  int rank = 0;
  int file = 0;
  for (char c : placement) {
    if (c == '/') {
      if (file != 8)
        throw std::invalid_argument("Invalid rank width");
      rank++;
      file = 0;
    } else if (std::isdigit(c)) {
      int empty_squares = c - '0';
      for (int i = 0; i < empty_squares; i++) {
        if (file >= 8)
          throw std::invalid_argument("Rank overflow");
        squares[get_index(rank, file++)] = EMPTY;
      }
    } else {
      if (file >= 8)
        throw std::invalid_argument("Rank overflow");
      squares[get_index(rank, file++)] = char_to_piece(c);
    }
  }
  if (rank != 7 || file != 8)
    throw std::invalid_argument("Incomplete Board in FEN");

  switch (turn[0]) {
  case 'w':
    side_to_move = WHITE;
    break;
  case 'b':
    side_to_move = BLACK;
    break;
  default:
    throw std::invalid_argument("Invalid turn");
  };

  if (castling != "-") {
    for (char c : castling) {
      switch (c) {
      case 'K':
        castle_rights |= WK_CASTLE;
        break;
      case 'Q':
        castle_rights |= WQ_CASTLE;
        break;
      case 'k':
        castle_rights |= BK_CASTLE;
        break;
      case 'q':
        castle_rights |= BQ_CASTLE;
        break;
      default:
        throw std::invalid_argument("Invalid castling rights");
      }
    }
  }

  if (ep != "-") {
    en_passant_square = get_index(char_to_rank(ep[0]), (ep[1] - '0') - 1);
  }
  half_move_clock = half_move;
  full_move_number = full_move;
}
void Board::print() const {
  for (int i = 0; i < 8; i++) {

    for (int j = 0; j < 8; j++) {
      int index = get_index(i, j);
      char notation = piece_to_char(static_cast<Piece>(squares[index]));
      std::cout << notation << "  ";
    }
    std::cout << "\n";
  }
}
