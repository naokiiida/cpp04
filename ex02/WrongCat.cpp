#include "WrongCat.hpp"
#include <iostream>
WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow"), _brain(new Brain())
{
	std::cout << getType() << " constructed in WrongCat class\n";
}
WrongCat::WrongCat(const WrongCat &other)
	: WrongAnimal(other), _brain(new Brain(*other._brain))
{
	std::cout << getType() << " copied in WrongCat class\n";
}
WrongCat &WrongCat::operator=(const WrongCat &other)
{
	if (this != &other)
	{
		delete _brain;
		_brain = new Brain(*other._brain);
		WrongAnimal::operator=(other);
	}
	std::cout << getType() << " assigned in WrongCat class\n";
	return *this;
}
WrongCat::~WrongCat()
{
	std::cout << getType() << " destructed in WrongCat class\n";
	delete _brain;
}
