#pragma once
#include "Archer.h"
class HealerArcher :public Archer {
public:
	HealerArcher(std::string);
	int heal_power()const;
};