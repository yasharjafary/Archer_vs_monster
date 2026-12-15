#include "Character.h"
Character::Character(std::string name) :name(name) {};
const std::string& Character::get_name()const {
	return name;
}