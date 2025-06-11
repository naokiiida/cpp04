#include "Dog.hpp"
#include <iostream>
Dog::Dog(void) : Animal("Dog", "Bark")
{
	std::cout << getType() << " constructed in derived class\n";
}
Dog::Dog(const Dog &other) : Animal(other)
{
	std::cout << getType() << " copied in derived class\n";
}
Dog &
Dog::operator=(const Dog &other)
{
	if (this != &other)
	{
		Animal::operator=(other);
	}
	std::cout << getType() << " assigned in derived class\n";
	return *this;
}
Dog::~Dog(void)
{
	std::cout << getType() << " destructed in derived class\n";
}
void
Dog::makeSound(void) const
{
	std::cout << getSound() << '\n';
}
