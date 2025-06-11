#include "Dog.hpp"
#include <iostream>
Dog::Dog(void) : Animal("Dog", "Bark")
{
	std::cout << type << " constructed in derived class\n";
}
Dog::Dog(const Dog &other) : Animal(other)
{
	std::cout << type << " copied in derived class\n";
}
Dog &
Dog::operator=(const Dog &other)
{
	if (this != &other)
	{
		Animal::operator=(other);
	}
	std::cout << type << " assigned in derived class\n";
	return *this;
}
Dog::~Dog(void)
{
	std::cout << type << " destructed in derived class\n";
}
void
Dog::makeSound(void) const
{
	std::cout << sound << '\n';
}
