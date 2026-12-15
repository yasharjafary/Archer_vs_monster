#include "Dragon.h"
Dragon::Dragon(std::string name,int max,int damage):Monster(name,max,damage){}
bool Dragon::fire(int round)const {
	return round % 2 == 0;

}