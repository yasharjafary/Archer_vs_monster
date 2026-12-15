#include "Golem.h"
Golem::Golem(std::string name,int max,int damage,int lives):Monster(name,max,damage),lives(lives){}
int Golem::get_lives()const {
	return lives;
}
bool Golem::split() {
	if (lives == 1) {
		lives = 0;
		return 1;
	}
	else return 0;
}
	
