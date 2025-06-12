#include "Dog.hpp"
#include <iostream>
Dog::Dog(void) : Animal("Dog", "Bark"), _brain(new Brain())
{
	std::cout << getType() << " constructed in derived class\n";
}
Dog::Dog(const Dog &other) : Animal(other), _brain(new Brain())
{
	std::cout << getType() << " copied in derived class\n";
}
Dog &Dog::operator=(const Dog &other)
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
	std::cout << "_brain destructed in derived class\n";
	delete _brain;
}
void Dog::makeSound(void) const
{
	std::cout << getSound() << '\n';
}
