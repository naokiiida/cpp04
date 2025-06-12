#include <iostream>
#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

// Note to user:
// For the deep copy tests involving Brain ideas to be fully verifiable through output,
// the Cat and Dog classes (and optionally WrongCat) need public methods to set and get ideas
// from their Brains. You would need to add something like:
//
// In Cat.hpp / Dog.hpp (and optionally WrongCat.hpp):
// public:
//     void setIdea(unsigned int index, const std::string& idea);
//     std::string getIdea(unsigned int index) const;
//
// In Cat.cpp / Dog.cpp (and optionally WrongCat.cpp):
// void ClassName::setIdea(unsigned int index, const std::string& idea) {
//     if (this->_brain && index < 100 /* Brain::COUNT_IDEAS */) { // Check bounds
//         this->_brain->setIdea(index, idea);
//     }
// }
// std::string ClassName::getIdea(unsigned int index) const {
//     if (this->_brain && index < 100 /* Brain::COUNT_IDEAS */) { // Check bounds
//         return this->_brain->getIdea(index);
//     }
//     return ""; // Or throw an exception, or return a specific "no idea" string
// }
//
// The tests below are structured to work even without these, focusing on constructor/destructor calls
// and preventing crashes from shallow copies. Uncomment the .setIdea/.getIdea lines if you add these methods.

int main(void)
{
	std::cout << "=== Original Tests: Testing Polymorphism ===\n";
	const Animal *j = new Dog(); // Dog constructor
	const Animal *i = new Cat(); // Cat constructor
	std::cout << "j type: " << j->getType() << "\n"; // Expected: Dog
	std::cout << "i type: " << i->getType() << "\n"; // Expected: Cat
	i->makeSound(); // Expected: Meow
	j->makeSound(); // Expected: Bark
	delete i; // Cat destructor, then Animal destructor
	delete j; // Dog destructor, then Animal destructor

	std::cout << "\n=== Original Tests: Testing Non-Polymorphism ===\n";
	const WrongAnimal *wrongMeta = new WrongAnimal();
	const WrongAnimal *wrongCatPtr = new WrongCat(); // WrongAnimal constructor, then WrongCat constructor
	std::cout << "WrongCat type (via WrongAnimal*): " << wrongCatPtr->getType() << "\n"; // Expected: WrongCat (WrongAnimal's getType will be called, but type is set by WrongCat constructor)
	wrongCatPtr->makeSound(); // Expected: WrongAnimal says <SILENCE> (WrongAnimal::makeSound() is called)

    std::cout << "\n--- Testing WrongCat directly ---\n";
    WrongCat directWrongCat; // WrongAnimal constructor, then WrongCat constructor
    std::cout << "Direct WrongCat type: " << directWrongCat.getType() << "\n"; // Expected: WrongCat
    std::cout << "Direct WrongCat making sound (will call base): ";
    directWrongCat.makeSound(); // Calls WrongAnimal::makeSound() as WrongCat does not override it.


	delete wrongMeta; // WrongAnimal destructor
	delete wrongCatPtr; // WrongCat destructor, then WrongAnimal destructor.
                        // Potential leak if WrongCat destructor doesn't delete _brain.

	std::cout << "\n=== Original Tests: Testing Basic Copy Constructor (Cat) ===\n";
	Cat *catOriginalForIdea = new Cat(); // Non-const to allow setting idea if method exists
    // ((Cat*)catOriginalForIdea)->setIdea(0, "Original Cat Idea for basic test"); // Uncomment if Cat has setIdea
	const Cat *catOriginal = catOriginalForIdea;

	const Cat *catCopy = new Cat(*catOriginal); // Cat copy constructor. Should deep copy brain.
    std::cout << "Original Cat sound: ";
	catOriginal->makeSound();
    std::cout << "Copied Cat sound: ";
	catCopy->makeSound();
    // std::cout << "Original Cat idea 0: " << ((Cat*)catOriginal)->getIdea(0) << std::endl; // Uncomment if Cat has getIdea
    // std::cout << "Copied Cat idea 0: " << catCopy->getIdea(0) << std::endl; // Should be "Original Cat Idea"

	delete catOriginal;
	delete catCopy;

    std::cout << "\n\n========= NEW DETAILED TESTS =========\n";
    std::cout << "NOTE: For full idea testing, uncomment .setIdea/.getIdea lines after adding those methods to Cat/Dog.\n";

    std::cout << "\n=== Testing Deep Copy for Cat (Copy Constructor) ===\n";
    {
        std::cout << "--- Creating cat1 ---" << std::endl;
        Cat cat1;
        cat1.setIdea(0, "Cat1 initial idea");
        if (cat1.getIdea(0) != "") std::cout << "Cat1 idea before copy: " << cat1.getIdea(0) << std::endl;

        std::cout << "--- Copy constructing cat2 from cat1 ---" << std::endl;
        Cat cat2 = cat1; // Cat copy constructor
        if (cat1.getIdea(0) != "") std::cout << "Cat1 idea after cat2 construction: " << cat1.getIdea(0) << std::endl;
        if (cat2.getIdea(0) != "") std::cout << "Cat2 idea (should be same as Cat1): " << cat2.getIdea(0) << std::endl;

        cat1.setIdea(0, "Cat1 modified idea");
        if (cat1.getIdea(0) != "") {
            std::cout << "--- After modifying original cat1's idea ---" << std::endl;
            std::cout << "Cat1 idea: " << cat1.getIdea(0) << std::endl;
            std::cout << "Cat2 idea (should be unchanged if deep copy): " << cat2.getIdea(0) << std::endl;
        }

        std::cout << "Cat1 makeSound: "; cat1.makeSound();
        std::cout << "Cat2 makeSound: "; cat2.makeSound();
        std::cout << "--- cat1 and cat2 going out of scope ---" << std::endl;
    } // cat1 and cat2 destructors called

    std::cout << "\n=== Testing Deep Copy for Cat (Assignment Operator) ===\n";
    // This test will fail (semantically, or crash) if Cat::operator= is not correctly implemented for deep copy.
    {
        std::cout << "--- Creating cat3 and cat4 ---" << std::endl;
        Cat cat3;
        cat3.setIdea(0, "Cat3 initial idea");
        cat3.setIdea(1, "Cat3 another idea");
        Cat cat4;
        cat4.setIdea(0, "Cat4 initial idea");

        if (cat3.getIdea(0) != "") std::cout << "Cat3 idea 0 (before assignment): " << cat3.getIdea(0) << std::endl;
        if (cat4.getIdea(0) != "") std::cout << "Cat4 idea 0 (before assignment): " << cat4.getIdea(0) << std::endl;

        std::cout << "--- Assigning cat3 to cat4 (cat4 = cat3) ---" << std::endl;
        cat4 = cat3; // Cat assignment operator
        if (cat3.getIdea(0) != "") std::cout << "Cat3 idea 0 (after assignment): " << cat3.getIdea(0) << std::endl;
        if (cat4.getIdea(0) != "") std::cout << "Cat4 idea 0 (should be same as Cat3): " << cat4.getIdea(0) << std::endl;
        if (cat3.getIdea(1) != "") std::cout << "Cat3 idea 1 (after assignment): " << cat3.getIdea(1) << std::endl;
        if (cat4.getIdea(1) != "") std::cout << "Cat4 idea 1 (should be same as Cat3): " << cat4.getIdea(1) << std::endl;

        cat3.setIdea(0, "Cat3 modified idea");
        if (cat3.getIdea(0) != "") {
            std::cout << "--- After modifying original cat3's idea ---" << std::endl;
            std::cout << "Cat3 idea 0: " << cat3.getIdea(0) << std::endl;
            std::cout << "Cat4 idea 0 (should be unchanged if deep copy): " << cat4.getIdea(0) << std::endl;
        }

        std::cout << "Cat3 makeSound: "; cat3.makeSound();
        std::cout << "Cat4 makeSound: "; cat4.makeSound();
        std::cout << "--- cat3 and cat4 going out of scope ---" << std::endl;
    } // cat3 and cat4 destructors called

    std::cout << "\n=== Testing Deep Copy for Dog (Copy Constructor) ===\n";
    // This test will show issues as Dog's copy constructor currently creates a new default Brain.
    {
        std::cout << "--- Creating dog1 ---" << std::endl;
        Dog dog1;
        // dog1.setIdea(0, "Dog1 initial idea");
        // if (dog1.getIdea(0) != "") std::cout << "Dog1 idea before copy: " << dog1.getIdea(0) << std::endl;

        std::cout << "--- Copy constructing dog2 from dog1 ---" << std::endl;
        Dog dog2 = dog1; // Dog copy constructor
        if (dog1.getIdea(0) != "") std::cout << "Dog1 idea after dog2 construction: " << dog1.getIdea(0) << std::endl;
        if (dog2.getIdea(0) != "") std::cout << "Dog2 idea (should be same as Dog1 if deep copy): " << dog2.getIdea(0) << std::endl;
        else std::cout << "Dog2 idea is empty/default (indicates Dog copy constructor issue if dog1 had idea)." << std::endl;


        dog1.setIdea(0, "Dog1 modified idea");
        if (dog1.getIdea(0) != "") {
            std::cout << "--- After modifying original dog1's idea ---" << std::endl;
            std::cout << "Dog1 idea: " << dog1.getIdea(0) << std::endl;
            std::cout << "Dog2 idea (should be unchanged if deep copy, or default if not copied): " << dog2.getIdea(0) << std::endl;
        }

        std::cout << "Dog1 makeSound: "; dog1.makeSound();
        std::cout << "Dog2 makeSound: "; dog2.makeSound();
        std::cout << "--- dog1 and dog2 going out of scope ---" << std::endl;
    } // dog1 and dog2 destructors called

    std::cout << "\n=== Testing Deep Copy for Dog (Assignment Operator) ===\n";
    // This test will fail (semantically, or crash) if Dog::operator= is not correctly implemented.
    {
        std::cout << "--- Creating dog3 and dog4 ---" << std::endl;
        Dog dog3;
        dog3.setIdea(0, "Dog3 initial idea");
        Dog dog4;
        dog4.setIdea(0, "Dog4 initial idea");

        if (dog3.getIdea(0) != "") std::cout << "Dog3 idea 0 (before assignment): " << dog3.getIdea(0) << std::endl;
        if (dog4.getIdea(0) != "") std::cout << "Dog4 idea 0 (before assignment): " << dog4.getIdea(0) << std::endl;

        std::cout << "--- Assigning dog3 to dog4 (dog4 = dog3) ---" << std::endl;
        dog4 = dog3; // Dog assignment operator
        if (dog3.getIdea(0) != "") std::cout << "Dog3 idea 0 (after assignment): " << dog3.getIdea(0) << std::endl;
        if (dog4.getIdea(0) != "") std::cout << "Dog4 idea 0 (should be same as Dog3 if deep copy): " << dog4.getIdea(0) << std::endl;

        dog3.setIdea(0, "Dog3 modified idea");
        if (dog3.getIdea(0) != "") {
            std::cout << "--- After modifying original dog3's idea ---" << std::endl;
            std::cout << "Dog3 idea 0: " << dog3.getIdea(0) << std::endl;
            std::cout << "Dog4 idea 0 (should be unchanged if deep copy): " << dog4.getIdea(0) << std::endl;
        }

        std::cout << "Dog3 makeSound: "; dog3.makeSound();
        std::cout << "Dog4 makeSound: "; dog4.makeSound();
        std::cout << "--- dog3 and dog4 going out of scope ---" << std::endl;
    } // dog3 and dog4 destructors called

	std::cout << "\n=== Testing Array of Animals (Polymorphism and Virtual Destructors) ===\n";
	const int numAnimals = 10; // As per subject ex01
	Animal* animals[numAnimals];

    std::cout << "--- Creating " << numAnimals << " animals (half Dogs, half Cats) ---" << std::endl;
	for (int k = 0; k < numAnimals / 2; ++k) {
        std::cout << "Creating Dog " << k << std::endl;
		animals[k] = new Dog();
	}
	for (int k = numAnimals / 2; k < numAnimals; ++k) {
        std::cout << "Creating Cat " << k << std::endl;
		animals[k] = new Cat();
	}

    std::cout << "\n--- Making sounds ---" << std::endl;
	for (int k = 0; k < numAnimals; ++k) {
        std::cout << "Animal " << k << " (" << animals[k]->getType() << ") says: ";
		animals[k]->makeSound();
	}

    std::cout << "\n--- Deleting animals (tests virtual destructors) ---" << std::endl;
	for (int k = 0; k < numAnimals; ++k) {
        std::cout << "Deleting animal " << k << " (" << animals[k]->getType() << ")" << std::endl;
		delete animals[k];
        animals[k] = NULL; // Good practice to avoid dangling pointers
	}

    std::cout << "\n=== Specific Subject Test: Dog basic; { Dog tmp = basic; } ===\n";
    // This test is crucial for checking deep copy on copy construction for Dog
    // and proper destruction. If Dog's copy constructor is shallow (as it is currently),
    // 'basic's brain might be double-deleted or 'basic' will have a dangling pointer
    // after 'tmp' is destroyed, leading to a crash or undefined behavior.
    {
        std::cout << "--- Creating Dog basic ---" << std::endl;
        Dog basic;
        // basic.setIdea(0, "Basic dog's original idea");
        // if (basic.getIdea(0) != "") std::cout << "Basic Dog idea before tmp scope: " << basic.getIdea(0) << std::endl;
        basic.makeSound();

        {
            std::cout << "--- Entering tmp Dog scope, creating tmp = basic ---" << std::endl;
            Dog tmp = basic; // Dog copy constructor. Currently problematic.
            std::cout << "tmp Dog (copy of basic) created." << std::endl;
            if (tmp.getIdea(0) != "") std::cout << "tmp Dog idea: " << tmp.getIdea(0) << std::endl;
            else std::cout << "tmp Dog idea is empty/default (Dog copy constructor issue)." << std::endl;
            tmp.makeSound();
            tmp.setIdea(0, "Tmp dog's idea, should not affect basic");
            if (tmp.getIdea(0) != "") std::cout << "tmp Dog idea after modification: " << tmp.getIdea(0) << std::endl;
            if (basic.getIdea(0) != "") std::cout << "Basic Dog idea (should be unchanged): " << basic.getIdea(0) << std::endl;
            std::cout << "--- Exiting tmp Dog scope, tmp destructor called ---" << std::endl;
        } // tmp is destroyed. If shallow copy, basic._brain might be deleted here.

        std::cout << "--- After tmp Dog scope ---" << std::endl;
        if (basic.getIdea(0) != "") std::cout << "Basic Dog idea after tmp scope (should be original if deep copy): " << basic.getIdea(0) << std::endl;
        else std::cout << "Basic Dog idea after tmp scope is empty/default (may indicate issue or original was empty)." << std::endl;

        // The following line would likely crash or show garbage if shallow copy led to basic._brain deletion.
        std::cout << "Basic Dog makeSound (after tmp destroyed): "; basic.makeSound();
        std::cout << "--- Dog basic going out of scope, basic destructor called ---" << std::endl;
    } // basic is destroyed.

    std::cout << "\n=== Testing WrongCat Deep Copy and Destructor (Illustrative) ===\n";
    // This will highlight the memory leak in WrongCat if its destructor doesn't delete _brain
    // and if its assignment operator/copy constructor don't handle _brain correctly.
    {
        std::cout << "--- Creating wc1 (WrongCat) ---" << std::endl;
        WrongCat wc1;
        // wc1.setIdea(0, "WrongCat1 idea"); // Assuming WrongCat gets setIdea/getIdea methods

        std::cout << "--- Creating wc2 (WrongCat) ---" << std::endl;
        WrongCat wc2;
        std::cout << "--- Assigning wc1 to wc2 (wc2 = wc1) ---" << std::endl;
        wc2 = wc1; // WrongCat assignment. Problematic if not deep and no old brain deletion.

        std::cout << "--- Copy constructing wc3 from wc1 ---" << std::endl;
        WrongCat wc3(wc1); // WrongCat copy constructor. (Currently deep copies brain)

        // if (wc1.getIdea(0) != "") std::cout << "wc1 idea: " << wc1.getIdea(0) << std::endl;
        // if (wc2.getIdea(0) != "") std::cout << "wc2 idea: " << wc2.getIdea(0) << std::endl;
        // if (wc3.getIdea(0) != "") std::cout << "wc3 idea: " << wc3.getIdea(0) << std::endl;

        // wc1.setIdea(0, "WrongCat1 modified idea");
        // if (wc1.getIdea(0) != "") {
        //     std::cout << "--- wc1 idea modified ---" << std::endl;
        //     std::cout << "wc1 idea: " << wc1.getIdea(0) << std::endl;
        //     std::cout << "wc2 idea (should be old if deep): " << wc2.getIdea(0) << std::endl;
        //     std::cout << "wc3 idea (should be old if deep): " << wc3.getIdea(0) << std::endl;
        // }
        std::cout << "--- wc1, wc2, wc3 going out of scope ---" << std::endl;
    } // wc1, wc2, wc3 destructors called.
      // If WrongCat destructor is missing `delete _brain;`, leaks will occur.
      // If assignment operator doesn't delete old brain, leak will occur.

    std::cout << "\n=== All tests finished ===\n";
    std::cout << "Reminder: Check for memory leaks using valgrind or similar tools (e.g., make leak)." << std::endl;
    std::cout << "Fix identified issues in Cat.cpp, Dog.cpp, and WrongCat.cpp for tests to pass as expected and without errors." << std::endl;
    std::cout << "The main issues to address are deep copying in assignment operators and Dog's copy constructor," << std::endl;
    std::cout << "and ensuring WrongCat's destructor frees its Brain." << std::endl;
	return (0);
}

/*
Quick summary of issues in other files (based on provided code) that these tests will help identify:

1.  `Cat::operator=(const Cat& other)`:
    *   Missing self-assignment check.
    *   Missing `delete _brain;` before reassigning (potential leak).
    *   Missing deep copy of `_brain` (currently only `Animal::operator=(other);`).

2.  `Dog::Dog(const Dog& other)` (Copy Constructor):
    *   Currently `_brain(new Brain())` which is a new default brain, not a copy of `other._brain`.
    *   Should be `_brain(new Brain(*other._brain));`.

3.  `Dog::operator=(const Dog& other)`:
    *   Missing self-assignment check.
    *   Missing `delete _brain;` (potential leak).
    *   Missing deep copy of `_brain`.

4.  `WrongCat::~WrongCat()`:
    *   Missing `delete _brain;` (definite memory leak).

5.  `WrongCat::operator=(const WrongCat& other)`:
    *   Missing self-assignment check.
    *   Missing `delete _brain;` (potential leak).
    *   Missing deep copy of `_brain`.
*/
