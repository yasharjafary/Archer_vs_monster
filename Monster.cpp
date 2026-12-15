#include "Monster.h"
Monster::Monster(std::string name, int max_health, int damage) :Character(name), health(max_health), max_health(max_health), damage(damage) {
	if (damage < 0)
		throw std::invalid_argument("damage should be positive");
	if (max_health <0)
		throw std::invalid_argument("health should implement corectly");
	
}
void Monster::show_info() {
	std::cout<<"Monster name :" << get_name() <<'\n';
	std::cout << "health :" << get_health() << '\n';
}
int Monster::get_health()const {
	return health;
}
int Monster::get_damage()const {
	return damage;
}
void Monster::take_damage(int damage) {
	health = health - damage;
	if (health < 0) health =0;
}
