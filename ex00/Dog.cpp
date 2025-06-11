#include "Dog.hpp"
#include <iostream>
Dog::Dog(void) : Animal("Dog", "Bark")
{
	std::cout << _type << " constructed in derived class\n";
}
Dog::Dog(const Dog &other) : Animal(other)
{
	std::cout << _type << " copied in derived class\n";
}
Dog &
Dog::operator=(const Dog &other)
{
	if (this != &other)
	{
		Animal::operator=(other);
	}
	std::cout << _type << " assigned in derived class\n";
	return *this;
}
Dog::~Dog(void)
{
	std::cout << _type << " destructed in derived class\n";
}
void
Dog::makeSound(void) const
{
	std::cout << _sound << '\n';
}
