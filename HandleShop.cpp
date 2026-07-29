#include "Player.h"
#include "Dragon.h"
#include "Utils.h"
#include "GameState.h"
#include <iostream>
#include <cmath>

using namespace std;

// 스토어에서 판매하는 아이템 목록
vector<Item> shopList() { // <-> vector<Item> player.inventory
    return {
        {"네더라이트 헬멧", 10, 0.10f}, // 10% 경감
        {"네더라이트 흉갑", 15, 0.15f}, // 15% 경감
        {"네더라이트 바지", 5, 0.05f},  // 5% 경감
        {"네더라이트 신발", 15, 0.10f}  // 10% 경감
    };
}

// 상점 방문 및 구매로직
GameState HandleShop(Player& player) {

    vector<Item> shopItems = shopList();

    cout << "\n-----------------웰컴투 상점ㅋ-----------------" << endl;
    cout << "보유 골드 : " << player.gold << "G\n";

	while (true) {
        for (size_t i = 0; i < shopItems.size(); i++) {
            cout << "[" << (i + 1) << "] " << shopItems[i].name
                << " | 가격: " << shopItems[i].gold
                << "G | 데미지 경감: " << (shopItems[i].damageReduction * 100.0f) << "%\n";
        }

        int exitChoice = (int)shopItems.size() + 1;
        cout << "[" << exitChoice << "] 마을로 돌아가기\n";

        cout << "\n구매할 아이템 번호를 선택하세요 : ";
        int choice = GetValidChoice(1, exitChoice);

        if (choice == exitChoice) {
            cout << "상점을 나갑니다.\n";
            return GameState::TOWN;
        }

        Item selectedItem = shopItems[choice - 1];

        // 이미 구매한 상품의 재구매 불가 예외처리 필요
        bool isAlreadyBought = false;

        for (const auto& item : player.inventory)
        {
            if (item.name == selectedItem.name) {
                isAlreadyBought = true;
                break;
            }
        }

        if (isAlreadyBought) {
            cout << "\n>>> 이미 구매한 상품입니다!\n";
        }
        else if (player.gold >= selectedItem.gold) {
            player.gold -= selectedItem.gold;
            player.inventory.push_back(selectedItem);
            player.damageReduction += selectedItem.damageReduction;

            cout << "\n>>> " << selectedItem.name << "을(를) 구매하여 장착했습니다!\n";
            cout << ">>> 현재 총 데미지 경감률: " << (player.damageReduction * 100.0f) << "%\n";
        }
        else {
            cout << "\n>>> 골드가 부족합니다!\n";
            continue;
        }
	}
}

// 방어구 공격력 절감 로직
float calculateDamageReduction(Player& player, Dragon dragon) {
	int turnsToKill = (dragon.hp + player.atk - 1) / player.atk;
	float effectiveAtk = (float)dragon.atk;

	if (!player.inventory.empty()) {
		effectiveAtk = dragon.atk * (1.0f - player.damageReduction);
    }
    else
    {
        effectiveAtk;
    }

	return std::round(turnsToKill * effectiveAtk);
}