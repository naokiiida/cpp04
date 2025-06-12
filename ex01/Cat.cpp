#include "Cat.hpp"
#include <iostream>
Cat::Cat(void) : Animal("Cat", "Meow"), _brain(new Brain())
{
	std::cout << getType() << " constructed in derived class\n";
}
Cat::Cat(const Cat &other) : Animal(other), _brain(new Brain(*other._brain))
{
	std::cout << getType() << " copied in derived class\n";
}
Cat &Cat::operator=(const Cat &other)
{
	if (this != &other)
	{
		Animal::operator=(other);
	}
	std::cout << getType() << " assigned in derived class\n";
	return *this;
}
Cat::~Cat(void)
{
	std::cout << getType() << " destructed in derived class\n";
	std::cout << "_brain destructed in derived class\n";
	delete _brain;
}
void Cat::makeSound(void) const
{
	std::cout << getSound() << '\n';
}
