#include "WrongAnimal.hpp"
#include <iostream>
WrongAnimal::WrongAnimal(void) : _type("WrongAnimal"), _sound("<SILENCE>")
{
	std::cout << _type << " constructed in base class\n";
}
WrongAnimal::WrongAnimal(const std::string &animalType,
							const std::string &animalSound)
	: _type(animalType), _sound(animalSound)
{
	std::cout << _type << " constructed in base class with animalSound\n";
}
WrongAnimal::WrongAnimal(const WrongAnimal &other)
	: _type(other._type), _sound(other._sound)
{
	std::cout << _type << " copied in base class\n";
}
WrongAnimal &
WrongAnimal::operator=(const WrongAnimal &other)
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
WrongAnimal::makeSound(void) const
{
	std::cout << _type << " says " << _sound << "\n";
}
std::string
WrongAnimal::getSound(void) const
{
	return _sound;
}
std::string
WrongAnimal::getType(void) const
{
	return _type;
}
WrongAnimal::~WrongAnimal(void)
{
	std::cout << _type << " destructed in base class\n";
}
