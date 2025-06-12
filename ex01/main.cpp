#include <iostream>
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongCat.hpp"
#include "Brain.hpp"
int main(void)
{
	std::cout << "=== Testing Polymorphism ===\n";
	const Animal *meta = new Animal();
	const Animal *j = new Dog();
	const Animal *i = new Cat();
	std::cout << j->getType() << "\n";
	std::cout << i->getType() << "\n";
	i->makeSound(); // will output the cat sound!
	j->makeSound();
	meta->makeSound();
	delete i;
	delete j;
	delete meta;
	std::cout << "\n=== Testing Non-Polymorphism ===\n";
	const WrongAnimal *wrongMeta = new WrongAnimal();
	const WrongAnimal *wrongCat =
		new WrongCat();    //default base constructor should be called
	wrongCat->makeSound(); // Should call WrongAnimal::makeSound()
	delete wrongMeta;
	delete wrongCat; //should destruct base class and derived class
	std::cout << "\n=== Testing Copy Constructor ===\n";
	const Cat *cat = new Cat();
	const Cat *catCopy = new Cat(*cat);
	catCopy->makeSound();
	delete cat;
	delete catCopy;
	return (0);
}
