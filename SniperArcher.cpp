#include "SniperArcher.h"
SniperArcher::SniperArcher(std::string name) :Archer(name, 90, 30) {};
bool SniperArcher::hit_target() {
	if (Archer::generate_random() < 96) return 1;
	else return 0;
}