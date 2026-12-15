#pragma once
#include "Character.h"
class Monster:public Character
{
	int health;
	int max_health;
    int damage;
public:
	Monster(std::string, int, int);
	void show_info()override;
	int get_health()const;
	int get_damage()const;
	void take_damage(int);



};

