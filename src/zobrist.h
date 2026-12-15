#pragma once
#include <cstdint>
#include <random>

inline uint64_t zobrist_piece_table[13][64];
inline uint64_t ep_table[65];
inline uint64_t castle_tables[16];
inline uint64_t side_zobrist[2];
const uint64_t SEED = 14071995ULL;

uint64_t random_int(std::mt19937 &mt);
void init_hash_tables();
