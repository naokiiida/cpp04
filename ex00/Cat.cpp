#include "Cat.hpp"
#include <iostream>

Cat::Cat(void) : Animal("Cat", "Meow")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
}

Cat::Cat(const Cat& other) : Animal(other) {
    std::cout << type << " copied in derived class" << std::endl;
}

Cat& Cat::operator=(const Cat& other) {
    if (this != &other) {
        Animal::operator=(other);
    }
    std::cout << type << " assigned in derived class" << std::endl;
    return *this;
}

Cat::~Cat(void)
{
    std::cout << type << " destructed in derived class" << std::endl;
    return ;
}

void Cat::makeSound(void) const
{
    std::cout << sound << std::endl;
    return ;
}
