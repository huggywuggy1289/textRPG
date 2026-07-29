#pragma once
#include "Player.h"
#include "Dragon.h"
#include "Dungeon.h"
#include "GameState.h"
#include <vector>

GameState HandleShop(Player& player);
float calculateDamageReduction(Player& player, Dragon dragon);