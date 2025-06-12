#include "Brain.hpp"
#include <iostream>
// Default constructor
Brain::Brain(void)
{
	std::cout << "Default constructor called\n";
}
// Copy constructor
Brain::Brain(const Brain &other)
{
	std::cout << "Copy constructor called\n";
	copyIdeas(other);
}
// Assignment operator overload
Brain &Brain::operator=(const Brain &other)
{
	if (this != &other)
	{
		std::cout << "Assignment operator called\n";
		copyIdeas(other);
	}
	(void)other;
	return (*this);
}
// Destructor
Brain::~Brain(void)
{
	std::cout << "Destructor called\n";
}
void Brain::copyIdeas(const Brain &other)
{
	std::cout << "Copy ideas called\n";
	for (size_t i = 0; i < COUNT_IDEAS; ++i)
	{
		_ideas[i] = other._ideas[i];
	}
}
std::string Brain::getIdea(unsigned int index) const
{
	if (index >= COUNT_IDEAS)
	{
		return ("");
	}
	return (_ideas[index]);
}
void Brain::setIdea(unsigned int index, const std::string &idea)
{
	if (index >= COUNT_IDEAS)
	{
		return;
	}
	_ideas[index] = idea;
}
