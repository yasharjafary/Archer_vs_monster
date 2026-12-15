#include "Gameplay.h"
Gameplay::Gameplay(int difficulty):level(1),coins(0), round(1), difficulty(difficulty) {
	set_difficulty(difficulty);
	set_coins();
}
void  Gameplay::set_difficulty(int number) {
	if (number <1 || number>3) throw std::invalid_argument("number must between 1 to 3 ");
	else {
		difficulty = number;
	}
}
int Gameplay::get_difficulty()const {
	return difficulty;
}
void Gameplay::set_coins() {
	if (get_difficulty() == 1) coins = 180;
	else if (get_difficulty() == 2)coins = 130;
	else coins = 90;
}
int Gameplay::get_coins()const {
	return coins;
}
void Gameplay::set_level() {
	level++;
}
int Gameplay::get_level()const {
	return level;
}
void Gameplay::set_round() {
	round++;
}
void Gameplay::set_roundone() {
	round = 1;
}
int Gameplay::get_round()const {
	return round;
}
void Gameplay::set_coins(int amount) {
	if (coins + amount < 0)throw std::invalid_argument("check your amount ");
	else coins += amount;
}
void Gameplay::reward(int reward) {
	set_coins(reward);
}
void Gameplay::show_team() const {
	if (archers.empty()) {
		std::cout << "Your team is currently empty.\n";
	}
	else {
		for (const auto& i : archers) {
			i->show_info();
		}
	}
}
void Gameplay::show_shop()const {
	std::cout << "\n========== ARCHER SHOP ==========\n";
	std::cout << "1. Normal Archer  | HP: 100 | Damage: 20 | Accuracy: 85% | Price: 40 coins\n";
	std::cout << "2. Sniper Archer  | HP: 90  | Damage: 30 | Accuracy: 95% | Price: 65 coins\n";
	std::cout << "3. Ice Archer     | HP: 100 | Damage: 15 | Accuracy: 85% | Price: 60 coins\n";
	std::cout << "4. Healer Archer  | HP: 110 | Damage: 15 | Accuracy: 85% | Price: 70 coins\n";
	std::cout << "5. Return to recruitment menu\n";
	std::cout << "=================================\n";
	std::cout << "Your coins: " << get_coins() << '\n';
}
bool Gameplay::check_victory()const {
	return monsters.empty();
}
bool Gameplay::check_defeat()const {
	return archers.empty();
}
void Gameplay::recruit_archer() {
	int choice;
	std::string name;

	do {
		show_shop();
		std::cin >> choice;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "please enter a number\n";
			choice = 0;
		}else if (choice > 5 || choice < 1)std::cout << "you must chose valid number\n";
		else if (choice == 1) {
			if (get_coins() < 40)std::cout << "not enough coins!\n";
			else {
				std::cout << "name your archer= \n";
				std::cin >> name;
				archers.push_back(std::make_unique<Archer>(name, 100, 20));
				set_coins(-40);
			}
		}
		else if (choice == 2) {
			if (get_coins() < 65)std::cout << "not enough coins!\n";
			else {
				std::cout << "name your archer= \n";
				std::cin >> name;
				archers.push_back(std::make_unique<SniperArcher>(name));
				set_coins(-65);
			}
		}
		else if (choice == 3) {
			if (get_coins() < 60)std::cout << "not enough coins!\n";
			else {
				std::cout << "name your archer= \n";
				std::cin >> name;
				archers.push_back(std::make_unique<IceArcher>(name));
				set_coins(-60);
			}
		}
		else if (choice == 4) {
			if (get_coins() < 70)std::cout << "not enough coins!\n";
			else {
				std::cout << "name your archer= \n";
				std::cin >> name;
				archers.push_back(std::make_unique<HealerArcher>(name));
				set_coins(-70);
			}

		}
	} while (choice != 5);
	return;
}
void Gameplay::show_menu()const {
	std::cout << "\n========== MAIN MENU ==========\n";
	std::cout << "1. Recruit Archers\n";
	std::cout << "2. View Current Team\n";
	std::cout << "3. Check Coins\n";
	std::cout << "4. Start Battle\n";
	std::cout << "5. Exit Game\n";
	std::cout << "================================\n";
	std::cout << "Your choice: ";
}
void Gameplay::start_game() {
	int choice;

	do {
		show_menu();
		std::cin >> choice;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "please enter a number\n";
			choice = 0;
		}
		else if (choice < 1 || choice>5)std::cout << "you need to chose between 1 to 5\n";
		else if (choice == 1) {
			recruit_archer();
		}
		else if (choice == 2) {
			 show_team();
		}
		else if (choice == 3) {
			std::cout << "your coins :  " << get_coins()<<'\n';
		}
		else if (choice == 4) {
			if (check_defeat() == true) {
				std::cout << "you dont have any archer\n";
				choice = 0;
			}
			else battle();
		}
	} while (choice!=5);
}
void Gameplay::start_level() {

	int goblin_count;
	int golem_count;
	int dragon_count;
	if (get_difficulty() == 1) {
		goblin_count = 3 + (get_level() - 1);
		golem_count = 0;
		dragon_count = 0;
	}
	else if (get_difficulty() == 2) {
		goblin_count = 2 + (get_level() - 1);
		golem_count = get_level() >= 2 ? get_level()-1 : 0;
		dragon_count = get_level() > 3 ? get_level() - 2 : 0;
	}
	else {
		goblin_count = 1 + (get_level() - 1);
		golem_count = 1 + (get_level() >= 2 ? get_level()-1 : 0);
		dragon_count = get_level() >= 3 ? get_level()-2 : 0;
	}
	for (size_t i = 0; i < goblin_count; i++) {
		create_goblin();
	}
	for (size_t i = 0; i < dragon_count; i++) {
		create_dragon();
	}
	for (size_t i = 0; i < golem_count; i++) {
		create_golem();
	}

}

void Gameplay::create_goblin() {
	int normal_base_health = 50;
	int normal_base_damage = 10;
	if (get_difficulty() == 1) {
		monsters.push_back(std::make_unique<Monster>("Goblin", normal_base_health+(get_level()-1)*10, normal_base_damage+(get_level()-1)*2));
	}
	else if (get_difficulty() == 2) {
		monsters.push_back(std::make_unique<Monster>("Goblin", normal_base_health*1.2 + (get_level() - 1) * 10, normal_base_damage*1.2 + (get_level() - 1) * 2));


	}
	else {
		monsters.push_back(std::make_unique<Monster>("Goblin", normal_base_health*1.4 + (get_level() - 1) * 10, normal_base_damage*1.4 + (get_level() - 1) * 2));

	}
}
void Gameplay::create_golem() {
	int golem_base_health = 80;
	int golem_base_damage = 15;
	if (get_difficulty() == 1) {
		monsters.push_back(std::make_unique<Golem>("Golem ", golem_base_health + (get_level()-1)*10, golem_base_damage+(get_level()-1)*2, 1));
	}
	else if (get_difficulty() == 2) {
		monsters.push_back(std::make_unique<Golem>("Golem ", golem_base_health * 1.2+(get_level()-1)*10, golem_base_damage * 1.2+(get_level()-1)*2, 1));


	}
	else {
		monsters.push_back(std::make_unique<Golem>("Golem ", golem_base_health * 1.4+(get_level()-1)*10, golem_base_damage * 1.4+(get_level()-1)*2, 1));

	}
}
void Gameplay::create_dragon() {

	int dragon_base_health = 120;
	int dragon_base_damage = 20;
	if (get_difficulty() == 1) {
		monsters.push_back(std::make_unique<Dragon>("Dragon ", dragon_base_health + (get_level() - 1) * 10, dragon_base_damage + (get_level() - 1) * 2));
	}
	else if (get_difficulty() == 2) {
		monsters.push_back(std::make_unique<Dragon>("Dragon ", dragon_base_health * 1.2 + (get_level() - 1) * 10, dragon_base_damage * 1.2 + (get_level() - 1) * 2));


	}
	else {
		monsters.push_back(std::make_unique<Dragon>("Dragon ", dragon_base_health * 1.4 + (get_level() - 1) * 10, dragon_base_damage * 1.4 + (get_level() - 1) * 2));

	}
}
void Gameplay::battle() {
	do {
		set_roundone();
		int choice = 0;

		if (level == 1) {
			start_level();

			if (combat()) {
				int amount = 0;

				if (get_difficulty() == 1)
					amount = 50 + (get_level() - 1) * 10;
				else if (get_difficulty() == 2)
					amount = 70 + (get_level() - 1) * 15;
				else
					amount = 90 + (get_level() - 1) * 20;

				reward(amount);
				std::cout << "Level completed! You earned "
					<< amount << " coins!\n";

				set_level();
			}
		}
		else {
			std::cout << "\n================================\n";
			std::cout << "          LEVEL COMPLETED\n";
			std::cout << "================================\n";
			std::cout << "          WHAT'S NEXT?\n\n";
			std::cout << "  1. Continue to the next level\n";
			std::cout << "  2. Visit the Archer Shop\n";
			std::cout << "  3. Exit Game\n";
			std::cout << "================================\n";
			std::cout << "  Enter your choice: ";

			std::cin >> choice;

			if (std::cin.fail()) {
				std::cin.clear();
				std::cin.ignore(
					std::numeric_limits<std::streamsize>::max(), '\n'
				);
				std::cout << "please enter a number\n";
			}
			else if (choice == 1 || choice == 2) {

				if (choice == 2) {
					recruit_archer();
				}

				start_level();

				if (combat()) {
					int amount = 0;

					if (get_difficulty() == 1)
						amount = 50 + (get_level() - 1) * 10;
					else if (get_difficulty() == 2)
						amount = 70 + (get_level() - 1) * 15;
					else
						amount = 90 + (get_level() - 1) * 20;

					reward(amount);
					std::cout << "Level completed! You earned "
						<< amount << " coins!\n";

					set_level();
				}
			}
			else if (choice == 3) {
				std::cout << "Thanks for playing!\n";
				break;
			}
			else {
				std::cout << "Invalid choice. Please select 1, 2, or 3.\n";
			}
		}

	} while (!check_defeat());
}
int Gameplay::generate_random()const {
	int size = archers.size();
	if (size == 0)
		return -1;
	static std::random_device rd;
	static std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(0, size - 1);
	return dist(gen);

}
bool Gameplay::combat() {
	do {
		for (size_t i = 0; i < monsters.size(); i++) {
			std::cout << i + 1 << ". ";
			monsters[i]->show_info();
		}

		for (const auto& archer : archers) {
			archer->show_info();
		}

		int choice = 0;

		for (const auto& archer : archers) {
			if (check_victory()) break;

			do {
				std::cout << "Choose the target:\n";
				std::cin >> choice;

				if (std::cin.fail()) {
					std::cin.clear();
					std::cin.ignore(
						std::numeric_limits<std::streamsize>::max(), '\n'
					);
					std::cout << "Please enter a number\n";
					choice = 0;
				}
				else if (choice > monsters.size() || choice < 1) {
					std::cout << "Chosen monster doesn't exist\n";
				}
				else {
					int damage = archer->attack();

					if (damage == 0)
						std::cout << "Archer missed\n";
					else
						std::cout << "You got it!\n";

					monsters[choice - 1]->take_damage(damage);
				}

			} while (std::cin.fail() ||
				choice > monsters.size() || choice < 1);

			for (auto it = monsters.begin(); it != monsters.end();) {
				if ((*it)->get_health() == 0) {
					std::cout << (*it)->get_name() << " is dead\n";
					it = monsters.erase(it);
				}
				else {
					++it;
				}
			}
		}

		if (check_victory()) break;

		bool frozen = false;

		for (const auto& archer : archers) {
			if (auto* ice = dynamic_cast<IceArcher*>(archer.get())) {
				if (ice->ice_power(round)) {
					frozen = true;
					std::cout << "All monsters are frozen!\n";
					break;
				}
			}
		}

		if (!frozen) {

			for (const auto& monster : monsters) {
				if (auto* dragon = dynamic_cast<Dragon*>(monster.get())) {
					if (dragon->fire(round)) {
						std::cout << "Dragon unleashes fire on all Archers!\n";

						for (const auto& archer : archers) {
							archer->take_damage(dragon->get_damage());
							std::cout << archer->get_name()
								<< " was hit by dragon fire!\n";
						}
					}
				}
			}

			for (auto it = archers.begin(); it != archers.end();) {
				if ((*it)->get_health() == 0) {
					std::cout << "Archer " << (*it)->get_name()
						<< " is dead\n";
					it = archers.erase(it);
				}
				else {
					++it;
				}
			}

			for (const auto& monster : monsters) {
				if (archers.empty()) break;

				int n = generate_random();
				int monster_damage = monster->get_damage();

				archers[n]->take_damage(monster_damage);

				std::cout << "Archer " << archers[n]->get_name()
					<< " got shot\n";

				
				for (auto it = archers.begin(); it != archers.end();) {
					if ((*it)->get_health() == 0) {
						std::cout << "Archer " << (*it)->get_name()
							<< " is dead\n";
						it = archers.erase(it);
					}
					else {
						++it;
					}
				}
			}
		}
		if (check_defeat()) return false;

		for (const auto& archer : archers) {
			if (dynamic_cast<HealerArcher*>(archer.get())) {
				for (const auto& teammate : archers) {
					teammate->heal(10);
				}
			}
		}

		
		set_round();
		system("cls");

	} while (!check_defeat() && !check_victory());

	return true;
}