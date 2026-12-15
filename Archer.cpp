#include "Archer.h"
Archer::Archer(std::string name, int max, int damage) :Character(name), health(max), max_health(max), damage(damage) {
	if (damage < 0)
		throw std::invalid_argument("damage cant be less than zero");
	if (health<0 || health>max || max < 0)
		throw std::invalid_argument("invalid health values");
};
void Archer::show_info() {
	std::cout << "Archer name:" << get_name()<<'\n';
	std::cout << "health :" << get_health()<<'\n';
}
int Archer::generate_random() {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<> dist(1, 100);
	return dist(gen);

}
int  Archer::get_damage() const{
	return damage;
}
int Archer::get_health()const {
	return health;
}
void Archer::take_damage(int damage) {
	if (damage < 0)
		throw std::invalid_argument("damage cant be less than zero");
	health = health - damage;
	if (health < 0) health = 0;
}
bool Archer::hit_target() {
	if (generate_random() <= 85) {
		return 1;
	}
	else return 0;
}
int Archer::attack() {
	if (hit_target() == 1)return get_damage();
	else return 0;

}
int Archer::get_max_health()const {
	return max_health;
}
void Archer::heal(int heal) {
	health += heal;
	if (health > max_health) {
		health = max_health;
	}
}