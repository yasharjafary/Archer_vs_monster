#pragma once
#include "Character.h"
#include <random>
#include <stdexcept>

class Archer:public Character
{
	int health;
    int max_health;
	int damage;
protected:
	int generate_random();


public:
	Archer(std::string,int , int);
	virtual void show_info()override;
	int  get_damage()const;
	int get_health()const;
	void take_damage(int);
	virtual bool hit_target();
	int attack();
	int get_max_health()const;
	void heal(int);

};

