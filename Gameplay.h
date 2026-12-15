#pragma once
#include "IceArcher.h"
#include "SniperArcher.h"
#include "HealerArcher.h"
#include "Dragon.h"
#include "Golem.h"
#include <vector>
#include <memory>
#include <stdexcept>
#include <random>
class Gameplay
{
	std::vector<std::unique_ptr<Archer>>archers;
	std::vector < std::unique_ptr<Monster>> monsters;
	int coins;
	int level;
	int round;
	int difficulty;
public:
	Gameplay(int);
	void start_game();
	void start_level();
	void battle();
	void recruit_archer();
	bool check_victory()const;
	bool check_defeat()const;
	void reward(int);
	void show_team()const;
	void show_shop()const;
	int get_level()const;
	int get_coins()const;
	int get_round()const;
	void set_coins();
	void set_level();
	void set_round();
	int get_difficulty()const;
	void set_difficulty(int);
	void set_roundone();
	void set_coins(int);
	void show_menu()const;
	void create_goblin();
	void create_golem();
	void create_dragon();
	int generate_random()const;
	bool combat();
}; 

