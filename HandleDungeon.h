#pragma once
#include "Player.h"
#include "Dragon.h"
#include "Dungeon.h"
#include "GameState.h"

bool FightMonster(Player& player, Dragon dragon);
GameState HandleDungeon(Player& player);