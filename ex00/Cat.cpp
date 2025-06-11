#include "Cat.hpp"
#include <iostream>
Cat::Cat(void) : Animal("Cat", "Meow")
{
	std::cout << getType() << " constructed in derived class\n";
}
Cat::Cat(const Cat &other) : Animal(other)
{
	std::cout << getType() << " copied in derived class\n";
}
Cat &
Cat::operator=(const Cat &other)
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
}
void
Cat::makeSound(void) const
{
	std::cout << getSound() << '\n';
}
