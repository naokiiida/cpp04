#include "Dog.hpp"
#include <iostream>

Dog::Dog(void) : Animal("Dog", "Bark")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
}

Dog::~Dog(void)
{
    std::cout << type << " destructed in derived class" << std::endl;
    return ;
}

void Dog::makeSound(void) const
{
    std::cout << sound << std::endl;
    return ;
}
