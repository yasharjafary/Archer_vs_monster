#pragma once
#include "Archer.h"

class IceArcher:public Archer
{
public:
	IceArcher(std::string);
	bool ice_power(int);
};

