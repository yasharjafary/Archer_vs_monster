#include "HealerArcher.h"
HealerArcher::HealerArcher(std::string name) :Archer(name, 110, 15) {};
int HealerArcher::heal_power() const{
	return 10;
}
