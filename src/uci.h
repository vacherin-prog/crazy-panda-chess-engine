#pragma once
#include "board.h"
#include <sstream>

void parse_position(std::istringstream &iss, Board &board);

void connect_uci();
