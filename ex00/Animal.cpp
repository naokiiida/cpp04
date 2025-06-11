#include "Animal.hpp"
#include <iostream>
Animal::Animal(void) : type("Animal"), sound("<SILENCE>")
{
	std::cout << type << " constructed in base class\n";
}
Animal::Animal(const std::string &animalType, const std::string &animalSound)
	: type(animalType), sound(animalSound)
{
	std::cout << type << " constructed in base class with animalSound\n";
}
Animal::Animal(const Animal &other) : type(other.type), sound(other.sound)
{
	std::cout << type << " copied in base class\n";
}
Animal &
Animal::operator=(const Animal &other)
{
	if (this != &other)
	{
		type = other.type;
		sound = other.sound;
	}
	std::cout << type << " assigned in base class\n";
	return *this;
}
void
Animal::makeSound(void) const
{
	std::cout << type << " says " << sound << "\n";
}
std::string
Animal::getSound(void) const
{
	return sound;
}
std::string
Animal::getType(void) const
{
	return type;
}
Animal::~Animal(void)
{
	std::cout << type << " destructed in base class\n";
}
