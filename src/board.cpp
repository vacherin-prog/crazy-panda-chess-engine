#include "board.h"
#include "types.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>

bool Board::is_square_attacked(int sq, Color of_color) {
  int rank = get_rank(sq);
  int file = get_file(sq);
  // Pawns

  int rd = (of_color == WHITE) ? -1 : 1;
  for (int df : {-1, 1}) {

    int attacker_sq = get_index(rank + rd, file + df);
    Piece piece = squares[attacker_sq];
    PieceType piece_type = static_cast<PieceType>(std::abs(piece));

    if (piece_type == PAWN && is_enemy(piece, of_color))
      return true;
  }

  // Knights and KINGS
  for (int index = 0; index < 8; index++) {

    int attacker_sq = get_index(rank + KNIGHT_OFFSETS[index][1],
                                file + KNIGHT_OFFSETS[index][0]);
    Piece piece = squares[attacker_sq];
    PieceType piece_type = static_cast<PieceType>(std::abs(piece));

    if (piece_type == KNIGHT && is_enemy(piece, of_color))
      return true;

    attacker_sq =
        get_index(rank + KINGOFFSETS[index][1], file + KINGOFFSETS[index][0]);

    piece = squares[attacker_sq];
    piece_type = static_cast<PieceType>(std::abs(piece));

    if (piece_type == KING && is_enemy(piece, of_color))
      return true;
  }
  // Sliders
  for (int index = 0; index < 8; index++) {
    PieceType to_check_for = (index < 4) ? ROOK : BISHOP;
    int move_rank = rank;
    int move_file = file;
    move_file += SLIDING_OFFSETS[index][0];
    move_rank += SLIDING_OFFSETS[index][1];
    while (0 <= move_rank && move_rank < 8 && 0 <= move_file && move_file < 8) {

      int target_square = get_index(move_rank, move_file);
      Piece piece = squares[target_square];
      PieceType piece_type = static_cast<PieceType>(std::abs(piece));
      if ((piece_type == QUEEN || piece_type == to_check_for) &&
          is_enemy(piece, of_color)) {
        return true;
      }
      move_file += SLIDING_OFFSETS[index][0];
      move_rank += SLIDING_OFFSETS[index][1];
    }
  }
  return false;
}

MoveList Board::generate_moves() {
  MoveList list;

  for (size_t sq = 0; sq < 64; sq++) {
    Piece piece = squares[sq];
    bool white_to_move = side_to_move == WHITE;
    if (piece == EMPTY || is_enemy(piece, side_to_move)) {
      continue;
    }
    PieceType piece_type = static_cast<PieceType>(std::abs(piece));
    int rank = get_rank(sq);
    int file = get_file(sq);
    if (piece_type == PAWN) {
      int direction = (white_to_move) ? -1 : 1;
      int start_rank = (white_to_move) ? 6 : 1;

      int r1 = rank + 1 * direction;
      int target_sq = get_index(r1, file);

      if (0 <= r1 && r1 < 8) {
        if (squares[target_sq] == EMPTY) {
          if (r1 == 0 || r1 == 7) {
            for (PieceType p : PROMOTIONS) {
              list.add(Move(sq, target_sq, static_cast<Piece>(p * side_to_move),
                            PROMOTION));
            }

          } else {
            list.add(Move(sq, target_sq, EMPTY, NORMAL));
          }
          if (rank == start_rank) {
            int r2 = rank + 2 * direction;
            int target_sq2 = get_index(r2, file);
            if (squares[target_sq2] == EMPTY) {
              list.add(Move(sq, target_sq2, EMPTY, DOUBLE_PUSH));
            }
          }
        }

        for (int df : {1, -1}) {
          int f1 = file + df;
          if (f1 >= 0 && f1 < 8) {
            target_sq = get_index(r1, f1);
            if (target_sq == en_passant_square) {
              list.add(Move(sq, target_sq, EMPTY, EN_PASSANT));
              continue;
            }

            if (is_enemy(squares[target_sq], side_to_move)) {
              if (r1 == 0 || r1 == 7) {
                for (PieceType p : PROMOTIONS) {
                  list.add(Move(sq, target_sq,
                                static_cast<Piece>(p * side_to_move),
                                PROMOTION));
                }
              } else {
                list.add(Move(sq, target_sq, EMPTY, CAPTURE));
              }
            }
          }
        }
      }
      if (piece_type == QUEEN || piece_type == ROOK || piece_type == BISHOP) {

        int start_index = (piece_type == BISHOP) ? 4 : 0;
        int end_index = (piece_type == ROOK) ? 3 : 7;

        for (int index = start_index; index <= end_index; index++) {

          int move_rank = rank;
          int move_file = file;
          move_file += SLIDING_OFFSETS[index][0];
          move_rank += SLIDING_OFFSETS[index][1];
          while (0 <= move_rank && move_rank < 8 && 0 <= move_file &&
                 move_file < 8) {

            int target_sq = get_index(move_rank, move_file);
            if (squares[target_sq] == EMPTY) {

              list.add(Move(sq, target_sq, EMPTY, NORMAL));
              continue;
            } else {
              if (is_enemy(squares[target_sq], side_to_move)) {

                list.add(Move(sq, target_sq, EMPTY, CAPTURE));
                break;
              }
              break;
            }
            move_file += SLIDING_OFFSETS[index][0];
            move_rank += SLIDING_OFFSETS[index][1];
          }
        }
      }
      if (piece_type == KNIGHT || piece_type == KING) {
        const int (&offsets)[8][2] =
            (piece_type == KNIGHT) ? KNIGHT_OFFSETS : KINGOFFSETS;

        for (int index = 0; index < 8; index++) {
          int f1 = file + offsets[index][0];
          int r1 = rank + offsets[index][1];

          if (!(0 <= f1 && f1 < 8 && 0 <= f1 && f1 < 8))
            continue;

          int target_sq = get_index(r1, f1);

          if (squares[target_sq] == EMPTY) {
            list.add(Move(sq, target_sq, EMPTY, NORMAL));
            continue;
          } else if (!is_enemy(squares[target_sq], side_to_move))
            continue;

          list.add(Move(sq, target_sq, EMPTY, CAPTURE));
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
