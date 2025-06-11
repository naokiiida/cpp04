#include "WrongCat.hpp"
#include <iostream>
WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow")
{
	std::cout << _type << " constructed in WrongCat class\n";
}
WrongCat::WrongCat(const WrongCat &other) : WrongAnimal(other)
{
	std::cout << _type << " copied in WrongCat class\n";
}
WrongCat &
WrongCat::operator=(const WrongCat &other)
{
	if (this != &other)
	{
		WrongAnimal::operator=(other);
	}
	std::cout << _type << " assigned in WrongCat class\n";
	return *this;
}
WrongCat::~WrongCat()
{
	std::cout << _type << " destructed in WrongCat class\n";
}
