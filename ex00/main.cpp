#include <iostream>
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongCat.hpp"
int
main(void)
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
	const WrongAnimal *wrongCat = new WrongCat();
	wrongCat->makeSound(); // Should call WrongAnimal::makeSound()
	delete wrongMeta;
	delete wrongCat; //should destruct base class and derived class
	return (0);
}
