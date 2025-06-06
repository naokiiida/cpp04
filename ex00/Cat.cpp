#include "Cat.hpp"
#include <iostream>

Cat::Cat(void) : Animal("Cat", "Meow")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
}
