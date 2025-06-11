#include "Animal.hpp"
#include <iostream>
Animal::Animal(void) : _type("Animal"), _sound("<SILENCE>")
{
	std::cout << _type << " constructed in base class\n";
}
Animal::Animal(const std::string &animalType, const std::string &animalSound)
	: _type(animalType), _sound(animalSound)
{
	std::cout << _type << " constructed in base class with animalSound\n";
}
Animal::Animal(const Animal &other) : _type(other._type), _sound(other._sound)
{
	std::cout << _type << " copied in base class\n";
}
Animal &
Animal::operator=(const Animal &other)
{
	if (this != &other)
	{
		_type = other._type;
		_sound = other._sound;
	}
	std::cout << _type << " assigned in base class\n";
	return *this;
}
void
Animal::makeSound(void) const
{
	std::cout << _type << " says " << _sound << "\n";
}
std::string
Animal::getSound(void) const
{
	return _sound;
}
std::string
Animal::getType(void) const
{
	return _type;
}
Animal::~Animal(void)
{
	std::cout << _type << " destructed in base class\n";
}
