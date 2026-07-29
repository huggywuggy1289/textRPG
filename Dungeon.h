#pragma once
#include <string>
#include <vector>
#include "Dragon.h"

struct Dungeon {
	std::string name;
	std::vector<Dragon>dragons;
};