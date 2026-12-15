#include "zobrist.h"
#include "types.h"
#include <cstdint>
#include <random>

uint64_t random_int(std::mt19937_64 &rng) {
  std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);
  return dist(rng);
}

void init_hash_tables() {
  std::mt19937_64 rng(SEED);
  for (int p = PAWN; p <= KING; p++) {
    for (int sq = 0; sq < 64; sq++) {
      zobrist_piece_table[p + 6][sq] = random_int(rng);
      zobrist_piece_table[-p + 6][sq] = random_int(rng);
    }
  }
  for (int i = 1; i < 65; i++) {
    ep_table[i] = random_int(rng);
  }
  for (int i = 0; i < 2; i++) {
    side_zobrist[i] = random_int(rng);
  }
  for (int i = 0; i < 16; i++) {
    castle_tables[i] = random_int(rng);
  }
}
