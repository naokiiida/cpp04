#include "Cat.hpp"
#include <iostream>
Cat::Cat(void) : Animal("Cat", "Meow")
{
	std::cout << _type << " constructed in derived class\n";
}
Cat::Cat(const Cat &other) : Animal(other)
{
	std::cout << _type << " copied in derived class\n";
}
Cat &
Cat::operator=(const Cat &other)
{
	if (this != &other)
	{
		Animal::operator=(other);
	}
	std::cout << _type << " assigned in derived class\n";
	return *this;
}
Cat::~Cat(void)
{
	std::cout << _type << " destructed in derived class\n";
}
void
Cat::makeSound(void) const
{
	std::cout << _sound << '\n';
}
