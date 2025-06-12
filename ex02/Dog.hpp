#ifndef DOG_HPP
#define DOG_HPP
#include "Animal.hpp"
#include "Brain.hpp"
class Dog : public Animal
{
  public:
	Dog(void);
	Dog(const Dog &other);
	Dog &operator=(const Dog &other);
	~Dog(void);
	void makeSound(void) const; //override
	void setIdea(unsigned int index, const std::string &idea);
	std::string getIdea(unsigned int index) const;

  private:
	Brain *_brain;
};
#endif
