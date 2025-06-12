#ifndef ANIMAL_HPP
#define ANIMAL_HPP
#include <string>
class Animal
{
  public:
	Animal(void);
	Animal(const Animal &other);
	Animal &operator=(const Animal &other);
	virtual void makeSound(void) const = 0;
	std::string getSound(void) const;
	std::string getType(void) const;
	virtual void setIdea(unsigned int index, const std::string& idea) = 0;
	virtual std::string getIdea(unsigned int index) const = 0;
	virtual ~Animal();


  protected:
	Animal(const std::string &animalType, const std::string &animalSound);

  private:
	std::string _type;
	std::string _sound;
};
#endif
