#include <iostream>
#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"
int main(void)
{
	{
		std::cout << "=== Original Tests: Testing Polymorphism ===\n";
		const Animal *j = new Dog();
		const Animal *i = new Cat();
		std::cout << "j type: " << j->getType() << "\n";
		std::cout << "i type: " << i->getType() << "\n";
		i->makeSound();
		j->makeSound();
		delete i;
		delete j;
		std::cout << "\n=== Original Tests: Testing Non-Polymorphism ===\n";
		const WrongAnimal *wrongMeta = new WrongAnimal();
		const WrongAnimal *wrongCatPtr = new WrongCat();
		std::cout << "WrongCat type (via WrongAnimal*): " << wrongCatPtr->getType() << "\n";
		wrongCatPtr->makeSound();
		std::cout << "\n--- Testing WrongCat directly ---\n";
		WrongCat directWrongCat;
		std::cout << "Direct WrongCat type: " << directWrongCat.getType() << "\n";
		std::cout << "Direct WrongCat making sound (will call base): ";
		directWrongCat.makeSound();
		delete wrongMeta;
		delete wrongCatPtr;
		std::cout << "\n=== Original Tests: Testing Basic Copy Constructor (Cat) ===\n";
		Cat *catOriginalForIdea = new Cat();
		((Cat *)catOriginalForIdea)->setIdea(0, "Original Cat Idea for basic test");
		const Cat *catOriginal = catOriginalForIdea;
		const Cat *catCopy = new Cat(*catOriginal);
		std::cout << "Original Cat sound: ";
		catOriginal->makeSound();
		std::cout << "Copied Cat sound: ";
		catCopy->makeSound();
		std::cout << "Original Cat idea 0: " << ((Cat *)catOriginal)->getIdea(0) << std::endl;
		std::cout << "Copied Cat idea 0: " << catCopy->getIdea(0) << std::endl;
		delete catOriginal;
		delete catCopy;
	}
	std::cout << "\n\n========= NEW DETAILED TESTS =========\n";
	std::cout << "\n=== Testing Deep Copy for Cat (Copy Constructor) ===\n";
	{
		std::cout << "--- Creating cat1 ---\n";
		Cat cat1;
		cat1.setIdea(0, "Cat1 initial idea");
		if (cat1.getIdea(0) != "")
			std::cout << "Cat1 idea before copy: " << cat1.getIdea(0) << "\n";
		std::cout << "--- Copy constructing cat2 from cat1 ---\n";
		Cat cat2 = cat1; // Cat copy constructor
		if (cat1.getIdea(0) != "")
			std::cout << "Cat1 idea after cat2 construction: " << cat1.getIdea(0) << "\n";
		if (cat2.getIdea(0) != "")
			std::cout << "Cat2 idea (should be same as Cat1): " << cat2.getIdea(0) << "\n";
		cat1.setIdea(0, "Cat1 modified idea");
		if (cat1.getIdea(0) != "")
		{
			std::cout << "--- After modifying original cat1's idea ---\n";
			std::cout << "Cat1 idea: " << cat1.getIdea(0) << "\n";
			std::cout << "Cat2 idea (should be unchanged if deep copy): " << cat2.getIdea(0) << "\n";
		}
		std::cout << "Cat1 makeSound: ";
		cat1.makeSound();
		std::cout << "Cat2 makeSound: ";
		cat2.makeSound();
		std::cout << "--- cat1 and cat2 going out of scope ---\n";
	} // cat1 and cat2 destructors called
	std::cout << "\n=== Testing Deep Copy for Cat (Assignment Operator) ===\n";
	// This test will fail (semantically, or crash) if Cat::operator= is not correctly implemented for deep copy.
	{
		std::cout << "--- Creating cat3 and cat4 ---\n";
		Cat cat3;
		cat3.setIdea(0, "Cat3 initial idea");
		cat3.setIdea(1, "Cat3 another idea");
		Cat cat4;
		cat4.setIdea(0, "Cat4 initial idea");
		if (cat3.getIdea(0) != "")
			std::cout << "Cat3 idea 0 (before assignment): " << cat3.getIdea(0) << "\n";
		if (cat4.getIdea(0) != "")
			std::cout << "Cat4 idea 0 (before assignment): " << cat4.getIdea(0) << "\n";
		std::cout << "--- Assigning cat3 to cat4 (cat4 = cat3) ---\n";
		cat4 = cat3; // Cat assignment operator
		if (cat3.getIdea(0) != "")
			std::cout << "Cat3 idea 0 (after assignment): " << cat3.getIdea(0) << "\n";
		if (cat4.getIdea(0) != "")
			std::cout << "Cat4 idea 0 (should be same as Cat3): " << cat4.getIdea(0) << "\n";
		if (cat3.getIdea(1) != "")
			std::cout << "Cat3 idea 1 (after assignment): " << cat3.getIdea(1) << "\n";
		if (cat4.getIdea(1) != "")
			std::cout << "Cat4 idea 1 (should be same as Cat3): " << cat4.getIdea(1) << "\n";
		cat3.setIdea(0, "Cat3 modified idea");
		if (cat3.getIdea(0) != "")
		{
			std::cout << "--- After modifying original cat3's idea ---\n";
			std::cout << "Cat3 idea 0: " << cat3.getIdea(0) << "\n";
			std::cout << "Cat4 idea 0 (should be unchanged if deep copy): " << cat4.getIdea(0) << "\n";
		}
		std::cout << "Cat3 makeSound: ";
		cat3.makeSound();
		std::cout << "Cat4 makeSound: ";
		cat4.makeSound();
		std::cout << "--- cat3 and cat4 going out of scope ---\n";
	} // cat3 and cat4 destructors called
	std::cout << "\n=== Testing Deep Copy for Dog (Copy Constructor) ===\n";
	// This test will show issues as Dog's copy constructor currently creates a new default Brain.
	{
		std::cout << "--- Creating dog1 ---\n";
		Dog dog1;
		// dog1.setIdea(0, "Dog1 initial idea");
		// if (dog1.getIdea(0) != "") std::cout << "Dog1 idea before copy: " << dog1.getIdea(0) << "\n";
		std::cout << "--- Copy constructing dog2 from dog1 ---\n";
		Dog dog2 = dog1; // Dog copy constructor
		if (dog1.getIdea(0) != "")
			std::cout << "Dog1 idea after dog2 construction: " << dog1.getIdea(0) << "\n";
		if (dog2.getIdea(0) != "")
			std::cout << "Dog2 idea (should be same as Dog1 if deep copy): " << dog2.getIdea(0) << "\n";
		else
			std::cout << "Dog2 idea is empty/default (indicates Dog copy constructor issue if dog1 had idea).\n";
		dog1.setIdea(0, "Dog1 modified idea");
		if (dog1.getIdea(0) != "")
		{
			std::cout << "--- After modifying original dog1's idea ---\n";
			std::cout << "Dog1 idea: " << dog1.getIdea(0) << "\n";
			std::cout << "Dog2 idea (unchanged if deep copy, or default if not copied): " << dog2.getIdea(0) << "\n";
		}
		std::cout << "Dog1 makeSound: ";
		dog1.makeSound();
		std::cout << "Dog2 makeSound: ";
		dog2.makeSound();
		std::cout << "--- dog1 and dog2 going out of scope ---\n";
	} // dog1 and dog2 destructors called
	std::cout << "\n=== Testing Deep Copy for Dog (Assignment Operator) ===\n";
	// This test will fail (semantically, or crash) if Dog::operator= is not correctly implemented.
	{
		std::cout << "--- Creating dog3 and dog4 ---\n";
		Dog dog3;
		dog3.setIdea(0, "Dog3 initial idea");
		Dog dog4;
		dog4.setIdea(0, "Dog4 initial idea");
		if (dog3.getIdea(0) != "")
			std::cout << "Dog3 idea 0 (before assignment): " << dog3.getIdea(0) << "\n";
		if (dog4.getIdea(0) != "")
			std::cout << "Dog4 idea 0 (before assignment): " << dog4.getIdea(0) << "\n";
		std::cout << "--- Assigning dog3 to dog4 (dog4 = dog3) ---\n";
		dog4 = dog3; // Dog assignment operator
		if (dog3.getIdea(0) != "")
			std::cout << "Dog3 idea 0 (after assignment): " << dog3.getIdea(0) << "\n";
		if (dog4.getIdea(0) != "")
			std::cout << "Dog4 idea 0 (should be same as Dog3 if deep copy): " << dog4.getIdea(0) << "\n";
		dog3.setIdea(0, "Dog3 modified idea");
		if (dog3.getIdea(0) != "")
		{
			std::cout << "--- After modifying original dog3's idea ---\n";
			std::cout << "Dog3 idea 0: " << dog3.getIdea(0) << "\n";
			std::cout << "Dog4 idea 0 (should be unchanged if deep copy): " << dog4.getIdea(0) << "\n";
		}
		std::cout << "Dog3 makeSound: ";
		dog3.makeSound();
		std::cout << "Dog4 makeSound: ";
		dog4.makeSound();
		std::cout << "--- dog3 and dog4 going out of scope ---\n";
	} // dog3 and dog4 destructors called
	std::cout << "\n=== Testing Array of Animals (Polymorphism and Virtual Destructors) ===\n";
	const int numAnimals = 10; // As per subject ex01
	Animal *animals[numAnimals];
	std::cout << "--- Creating " << numAnimals << " animals (half Dogs, half Cats) ---\n";
	for (int k = 0; k < numAnimals / 2; ++k)
	{
		std::cout << "Creating Dog " << k << "\n";
		animals[k] = new Dog();
	}
	for (int k = numAnimals / 2; k < numAnimals; ++k)
	{
		std::cout << "Creating Cat " << k << "\n";
		animals[k] = new Cat();
	}
	std::cout << "\n--- Making sounds ---\n";
	for (int k = 0; k < numAnimals; ++k)
	{
		std::cout << "Animal " << k << " (" << animals[k]->getType() << ") says: ";
		animals[k]->makeSound();
	}
	std::cout << "\n--- Deleting animals (tests virtual destructors) ---\n";
	for (int k = 0; k < numAnimals; ++k)
	{
		std::cout << "Deleting animal " << k << " (" << animals[k]->getType() << ")\n";
		delete animals[k];
		animals[k] = NULL; // Good practice to avoid dangling pointers
	}
	std::cout << "\n=== Specific Subject Test: Dog basic; { Dog tmp = basic; } ===\n";
	// This test is crucial for checking deep copy on copy construction for Dog
	// and proper destruction. If Dog's copy constructor is shallow (as it is currently),
	// 'basic's brain might be double-deleted or 'basic' will have a dangling pointer
	// after 'tmp' is destroyed, leading to a crash or undefined behavior.
	{
		std::cout << "--- Creating Dog basic ---\n";
		Dog basic;
		// basic.setIdea(0, "Basic dog's original idea");
		// if (basic.getIdea(0) != "") std::cout << "Basic Dog idea before tmp scope: " << basic.getIdea(0) << "\n";
		basic.makeSound();
		{
			std::cout << "--- Entering tmp Dog scope, creating tmp = basic ---\n";
			Dog tmp = basic; // Dog copy constructor. Currently problematic.
			std::cout << "tmp Dog (copy of basic) created.\n";
			if (tmp.getIdea(0) != "")
				std::cout << "tmp Dog idea: " << tmp.getIdea(0) << "\n";
			else
				std::cout << "tmp Dog idea is empty/default (Dog copy constructor issue).\n";
			tmp.makeSound();
			tmp.setIdea(0, "Tmp dog's idea, should not affect basic");
			if (tmp.getIdea(0) != "")
				std::cout << "tmp Dog idea after modification: " << tmp.getIdea(0) << "\n";
			if (basic.getIdea(0) != "")
				std::cout << "Basic Dog idea (should be unchanged): " << basic.getIdea(0) << "\n";
			std::cout << "--- Exiting tmp Dog scope, tmp destructor called ---\n";
		} // tmp is destroyed. If shallow copy, basic._brain might be deleted here.
		std::cout << "--- After tmp Dog scope ---\n";
		if (basic.getIdea(0) != "")
			std::cout << "Basic Dog idea after tmp scope (should be original if deep copy): " << basic.getIdea(0) << "\n";
		else
			std::cout << "Basic Dog idea after tmp scope is empty/default.\n";
		// The following line would likely crash or show garbage if shallow copy led to basic._brain deletion.
		std::cout << "Basic Dog makeSound (after tmp destroyed): ";
		basic.makeSound();
		std::cout << "--- Dog basic going out of scope, basic destructor called ---\n";
	} // basic is destroyed.
	std::cout << "\n=== All tests finished ===\n";
	return (0);
}
