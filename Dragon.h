#pragma once
#include "Monster.h"
class Dragon:public Monster
{
public:
	Dragon(std::string, int, int);
	bool fire(int)const;

};

