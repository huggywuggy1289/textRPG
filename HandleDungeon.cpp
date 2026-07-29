#include "Player.h"
#include "Dragon.h"
#include "Dungeon.h"
#include "Utils.h"
#include "GameState.h"
#include "HandleShop.h"
#include <iostream>
#include <vector>

using namespace std;

vector<Dungeon> GetDungeonList() {
    return {
        // { Dungeon.name, {name, hp, atk, exp, gold} ,{}... }
        { "고블린 늪지", { {"고블린", 20, 4, 15, 10}, {"슬라임", 15, 3, 10, 5} } }, //[0]
        { "오크 요새",   { {"오크 정찰병", 30, 5, 20, 15}, {"오크 대장", 45, 8, 35, 30} } }, //[1]
        { "드래곤 레어", { {"어린 드래곤", 60, 10, 50, 50}, {"고대 드래곤", 90, 14, 80, 100} } } //[2]
    };
}

bool FightMonster(Player& player, Dragon dragon) {
    cout << "\n" << dragon.name << "이(가) 나타났다!\n";

    int turnsToKill = (dragon.hp + player.atk - 1) / player.atk; // 올림 나눗셈
    int damageTaken = static_cast<int>(calculateDamageReduction(player, dragon));

    if (player.hp - damageTaken > 0) {
        player.hp -= damageTaken;
        cout << dragon.name << "을(를) 물리쳤다! (받은 피해 : " << damageTaken << ")\n";

        // 승리 보상
        player.exp += dragon.exp;
        player.gold += dragon.gold;

        // 경험치 기반 레벨업 처리 (예시: 필요 경험치 100 * 현재레벨)
        int requiredExp = player.lv * 100;
        if (player.exp >= requiredExp) {
            player.exp -= requiredExp;
            player.lv += 1;
            player.sp += 1;
            cout << "레벨 업! 현재 LV : " << player.lv << " (SP +1)\n";
        }

        return true;
    }
    else {
        player.hp = 0;
        cout << dragon.name << "에게 받은 피해 : " << damageTaken << ")\n";
        cout << dragon.name << "에게 패배했다...\n";
        return false;
    }
}

GameState HandleDungeon(Player& player) {

    vector<Dungeon> dungeons = GetDungeonList();

    cout << "-----------------던전 입구-----------------" << endl;

    for (size_t i = 0; i < dungeons.size(); i++) {
        cout<< "[" << (i + 1) << "] " << dungeons[i].name
            << " (드래곤 " <<dungeons[i].dragons.size() << "마리)\n"; // 이중 벡터
    }

    // dungeons.size()가 size_t(부호 없는 정수) 타입이라 int인 GetValidChoice 인자에 넣을 때 (int)로 캐스팅
    cout << "\n어느 던전으로 가시겠습니까? : ";
    int choice = GetValidChoice(1, (int)dungeons.size() + 1); // 1~4까지

    if (choice == (int)dungeons.size() + 1) { // (int) 캐스팅이 사칙연산보다 우선순위 높음
        return GameState::TOWN;
    }

    Dungeon& selected = dungeons[choice - 1];
    cout << "\n-----------------" << selected.name << "-----------------" << endl;

    for (Dragon& dragon : selected.dragons) {
        if (!FightMonster(player, dragon)) {
            return GameState::EXIT;
        }
    }

    cout << "\n던전을 클리어하고 마을로 돌아왔다.\n";
    return GameState::TOWN;
}
