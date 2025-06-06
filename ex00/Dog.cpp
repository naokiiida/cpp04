#include "Dog.hpp"
#include <iostream>

Dog::Dog(void) : Animal("Dog", "Bark")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
}
