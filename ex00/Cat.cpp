#include "Cat.hpp"
#include <iostream>

Cat::Cat(void) : Animal("Cat", "Meow")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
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
