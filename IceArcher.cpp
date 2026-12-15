#include "IceArcher.h"
IceArcher::IceArcher(std::string name) :Archer(name, 100, 15) {};
bool IceArcher::ice_power(int round) {
	return round % 3 == 0;
}
