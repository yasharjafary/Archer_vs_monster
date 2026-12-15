#pragma once
#include <iostream>
#include <string>
class Character
{
	std::string name;
public:
	Character(std::string);
	virtual void show_info()=0;
	const std::string& get_name()const ;
	virtual ~Character() = default;
};

