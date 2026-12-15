#include "board.h"
#include "types.h"
#include "zobrist.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
bool Board::is_repetion() {
  int limit = std::max(0, ply - half_move_clock);
  for (int i = ply - 2; i >= limit; i -= 2) {
    if (hash == history[i].hash)
      return true;
  }
  return false;
}

bool Board::make_move(Move &move) {
  history[ply].castle_rights = castle_rights;
  history[ply].en_passant_square = en_passant_square;
  history[ply].half_move_clock = half_move_clock;
  history[ply].captured_piece = captured_piece;
  history[ply].hash = hash;
  ply++;
  hash ^= castle_tables[castle_rights];
  hash ^= ep_table[en_passant_square + 1];
  hash ^= side_zobrist[(side_to_move == WHITE) ? 0 : 1];

  en_passant_square = -1;
  Color current = side_to_move;
  Piece piece = squares[move.from];

  captured_piece = squares[move.to];
  hash ^= zobrist_piece_table[captured_piece + 6][move.to];
  hash ^= zobrist_piece_table[piece + 6][move.from];
  hash ^= zobrist_piece_table[piece + 6][move.to];
  squares[move.to] = piece;
  squares[move.from] = EMPTY;
  if (move.from == 0 || move.to == 0) {
    castle_rights &= ~BQ_CASTLE;
  }
  if (move.from == 7 || move.to == 7)
    castle_rights &= ~BK_CASTLE;
  if (move.from == 56 || move.to == 56)
    castle_rights &= ~WQ_CASTLE;
  if (move.from == 63 || move.to == 63)
    castle_rights &= ~WK_CASTLE;
  if (piece == B_PAWN || piece == W_PAWN || captured_piece != EMPTY) {
    half_move_clock = 0;
  } else {
    half_move_clock++;
  }
  const int behind_pawn_dir = (current == WHITE) ? 1 : -1;
  int original_rook_square;
  switch (move.flag) {
  case PROMOTION:
    squares[move.to] = move.promotion;
    hash ^= zobrist_piece_table[piece + 6][move.to];

    hash ^= zobrist_piece_table[move.promotion + 6][move.to];
    break;
  case EN_PASSANT:
    captured_piece = squares[move.to + behind_pawn_dir * 8];
    squares[move.to + behind_pawn_dir * 8] = EMPTY;
    hash ^=
        zobrist_piece_table[captured_piece + 6][move.to + behind_pawn_dir * 8];
    break;
  case DOUBLE_PUSH:
    en_passant_square = move.to + behind_pawn_dir * 8;
    hash ^= ep_table[en_passant_square + 1];
    break;
  case KING_CASTLE:
    original_rook_square = (current == WHITE) ? 63 : 7;
    hash ^= zobrist_piece_table[squares[original_rook_square] + 6]
                               [original_rook_square];
    squares[move.to - 1] = squares[original_rook_square];
    hash ^= zobrist_piece_table[squares[move.to - 1] + 6][move.to - 1];
    squares[original_rook_square] = EMPTY;
    break;
  case QUEEN_CASTLE:
    original_rook_square = (current == WHITE) ? 56 : 0;
    hash ^= zobrist_piece_table[squares[original_rook_square] + 6]
                               [original_rook_square];
    squares[move.to + 1] = squares[original_rook_square];
    hash ^= zobrist_piece_table[squares[move.to + 1] + 6][move.to + 1];
    squares[original_rook_square] = EMPTY;
    break;

  default:;
  }
  if (piece == W_KING) {
    castle_rights &= ~WHITE_CASTLE;
    king_sq[0] = move.to;
  } else if (piece == B_KING) {
    castle_rights &= ~BLACK_CASTLE;
    king_sq[1] = move.to;
  }
  side_to_move = (current == WHITE) ? BLACK : WHITE;
  hash ^= side_zobrist[(side_to_move == WHITE) ? 0 : 1];
  hash ^= castle_tables[castle_rights];
  int king_index = (current == WHITE) ? 0 : 1;
  if (is_square_attacked(king_sq[king_index], current)) {
    unmake_move(move);
    return false;
  }
  return true;
}

void Board::unmake_move(Move &move) {
  Piece piece = squares[move.to];
  squares[move.to] = EMPTY;
  squares[move.from] = piece;
  const int behind_pawn_dir = (side_to_move == BLACK) ? 1 : -1;
  int original_rook_square;

  switch (move.flag) {
  case NORMAL:
  case CAPTURE:
    squares[move.to] = captured_piece;
    break;
  case EN_PASSANT:
    squares[move.to + behind_pawn_dir * 8] = captured_piece;
    break;
  case PROMOTION:
    squares[move.from] = (side_to_move == BLACK) ? W_PAWN : B_PAWN;
    squares[move.to] = captured_piece;
    break;
  case KING_CASTLE:
    original_rook_square = (side_to_move == BLACK) ? 63 : 7;
    squares[original_rook_square] = squares[move.to - 1];
    squares[move.to - 1] = EMPTY;
    break;
  case QUEEN_CASTLE:
    original_rook_square = (side_to_move == BLACK) ? 56 : 0;
    squares[original_rook_square] = squares[move.to + 1];
    squares[move.to + 1] = EMPTY;
    break;

  default:;
  }

  if (piece == W_KING) {
    king_sq[0] = move.from;
  } else if (piece == B_KING) {
    king_sq[1] = move.from;
  }

  ply--;
  hash = history[ply].hash;
  side_to_move = (side_to_move == WHITE) ? BLACK : WHITE;
  castle_rights = history[ply].castle_rights;
  en_passant_square = history[ply].en_passant_square;
  half_move_clock = history[ply].half_move_clock;
  captured_piece = history[ply].captured_piece;
}

bool Board::is_square_attacked(int sq, Color of_color) {
  int rank = get_rank(sq);
  int file = get_file(sq);
  // Pawns

  int rd = (of_color == WHITE) ? -1 : 1;
  for (int df : {-1, 1}) {
    int r1 = rank + rd;
    int f1 = file + df;
    if (0 <= r1 && r1 < 8 && 0 <= f1 && f1 < 8) {
      int attacker_sq = get_index(r1, f1);
      Piece piece = squares[attacker_sq];
      PieceType piece_type = static_cast<PieceType>(std::abs(piece));

      if (piece_type == PAWN && is_enemy(piece, of_color))
        return true;
    }
  }

  // Knights and KINGS
  for (int index = 0; index < 8; index++) {
    int r1 = rank + KNIGHT_OFFSETS[index][1];
    int f1 = file + KNIGHT_OFFSETS[index][0];
    if (0 <= r1 && r1 < 8 && 0 <= f1 && f1 < 8) {
      int attacker_sq = get_index(r1, f1);
      Piece piece = squares[attacker_sq];
      PieceType piece_type = static_cast<PieceType>(std::abs(piece));

      if (piece_type == KNIGHT && is_enemy(piece, of_color))
        return true;
    }
    int r2 = rank + KINGOFFSETS[index][1];
    int f2 = file + KINGOFFSETS[index][0];

    if (0 <= r2 && r2 < 8 && 0 <= f2 && f2 < 8) {
      int attacker_sq = get_index(r2, f2);

      Piece piece = squares[attacker_sq];
      PieceType piece_type = static_cast<PieceType>(std::abs(piece));

      if (piece_type == KING && is_enemy(piece, of_color))
        return true;
    }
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
      if (piece != EMPTY) {
        if ((piece_type == QUEEN || piece_type == to_check_for) &&
            is_enemy(piece, of_color)) {
          return true;
        }
        break;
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
          } else {
            if (is_enemy(squares[target_sq], side_to_move)) {

              list.add(Move(sq, target_sq, EMPTY, CAPTURE));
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

        if (!(0 <= f1 && f1 < 8 && 0 <= r1 && r1 < 8))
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
    if (piece_type == KING) {
      int side_castle_mask =
          (side_to_move == WHITE) ? WHITE_CASTLE : BLACK_CASTLE;
      if ((castle_rights & side_castle_mask) == 0)
        continue;
      if (is_square_attacked(sq, side_to_move))
        continue;
      int qc_dir = -1;
      int kc_dir = 1;
      Castling castle_masks[2];
      if (side_to_move == WHITE) {
        castle_masks[0] = WK_CASTLE;
        castle_masks[1] = WQ_CASTLE;
      } else {
        castle_masks[0] = BK_CASTLE;
        castle_masks[1] = BQ_CASTLE;
      }
      if ((castle_rights & castle_masks[0]) == WK_CASTLE ||
          (castle_rights & castle_masks[0]) == BK_CASTLE) {
        int check_file = file;
        bool valid_castle = true;

        check_file = file + 1 * kc_dir;
        int check_square = get_index(rank, check_file);
        if (squares[check_square] != EMPTY ||
            is_square_attacked(check_square, side_to_move)) {
          valid_castle = false;
        }
        check_file = file + 2 * kc_dir;
        check_square = get_index(rank, check_file);
        if (squares[check_square] != EMPTY) {
          valid_castle = false;
        }
        if (valid_castle) {
          list.add(Move(sq, check_square, EMPTY, KING_CASTLE));
        }
      }
      if ((castle_rights & castle_masks[1]) == WQ_CASTLE ||
          (castle_rights & castle_masks[1]) == BQ_CASTLE) {
        int check_file = file;
        bool valid_castle = true;

        check_file = file + 1 * qc_dir;
        int check_square = get_index(rank, check_file);
        if (squares[check_square] != EMPTY ||
            is_square_attacked(check_square, side_to_move)) {
          valid_castle = false;
        }
        check_file = file + 2 * qc_dir;
        check_square = get_index(rank, check_file);
        if (squares[check_square] != EMPTY) {
          valid_castle = false;
        }
        check_file = file + 3 * qc_dir;
        check_square = get_index(rank, check_file);
        if (squares[check_square] != EMPTY) {
          valid_castle = false;
        }

        if (valid_castle) {
          list.add(Move(sq, get_index(rank, file + 2 * qc_dir), EMPTY,
                        QUEEN_CASTLE));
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
  captured_piece = EMPTY;
  ply = 0;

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
      int sq = get_index(rank, file++);
      Piece p = char_to_piece(c);
      squares[sq] = p;
      if (p == W_KING)
        king_sq[0] = sq;
      else if (p == B_KING)
        king_sq[1] = sq;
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
    en_passant_square = get_index(char_to_rank(ep[1]), char_to_file(ep[0]));
  }
  half_move_clock = half_move;
  full_move_number = full_move;
  hash = compute_hash();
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

uint64_t Board::compute_hash() {
  uint64_t hash = 0ULL;
  hash ^= ep_table[en_passant_square + 1];
  hash ^= castle_tables[castle_rights];
  hash ^= side_zobrist[(side_to_move == WHITE) ? 0 : 1];
  for (int sq = 0; sq < 64; sq++) {
    hash ^= zobrist_piece_table[squares[sq] + 6][sq];
  }
  return hash;
}
