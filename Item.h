#pragma once
#include <vector>
#include <string>

/*
방어구 : 공격력 1% 절감용
*/
struct Item {
	std::string name;
	int gold = 0; // 비용(cost)
	float damageReduction = 0.0f; // 데미지절감
};