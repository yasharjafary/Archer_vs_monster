#pragma once
#include "Monster.h"
class Golem:public Monster
{
	int lives;
public:
	Golem(std::string,int,int,int);
	int get_lives()const;
	bool split();

};

