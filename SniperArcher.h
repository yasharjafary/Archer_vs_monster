#pragma once
#include "Archer.h"
class SniperArcher:public Archer
{
public:
	SniperArcher(std::string);
	bool hit_target()override;
};

