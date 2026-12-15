
#include "eval.h"

#include "uci.h"
#include "zobrist.h"

int main() {
  init_hash_tables();
  init_tables();

  connect_uci();
  return 0;
}
