#include "WrongCat.hpp"
#include <iostream>
WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow")
{
	std::cout << type << " constructed in WrongCat class\n";
}
WrongCat::WrongCat(const WrongCat &other) : WrongAnimal(other)
{
	std::cout << type << " copied in WrongCat class\n";
}
WrongCat &
WrongCat::operator=(const WrongCat &other)
{
	if (this != &other)
	{
		WrongAnimal::operator=(other);
	}
	std::cout << type << " assigned in WrongCat class\n";
	return *this;
}
WrongCat::~WrongCat()
{
	std::cout << type << " destructed in WrongCat class\n";
}
