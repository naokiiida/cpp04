#include "Cat.hpp"
#include "Brain.hpp"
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
		_brain = new Brain(*other._brain);
	}
	std::cout << getType() << " assigned in derived class\n";
	return *this;
}
void Cat::setIdea(unsigned int index, const std::string &idea)
{
	if (_brain != 0 && index < Brain::COUNT_IDEAS)
	{ // Check bounds
		_brain->setIdea(index, idea);
	}
}
std::string Cat::getIdea(unsigned int index) const
{
	if (_brain != 0 && index < Brain::COUNT_IDEAS)
	{ // Check bounds
		return _brain->getIdea(index);
	}
	return "";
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
