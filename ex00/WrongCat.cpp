#include "WrongCat.hpp"
#include <iostream>
WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow")
{
	std::cout << getType() << " constructed in WrongCat class\n";
}
WrongCat::WrongCat(const WrongCat &other) : WrongAnimal(other)
{
	std::cout << getType() << " copied in WrongCat class\n";
}
WrongCat &
WrongCat::operator=(const WrongCat &other)
{
	if (this != &other)
	{
		WrongAnimal::operator=(other);
	}
	std::cout << getType() << " assigned in WrongCat class\n";
	return *this;
}
WrongCat::~WrongCat()
{
	std::cout << getType() << " destructed in WrongCat class\n";
}
