#include "WrongCat.hpp"
#include <iostream>

WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow")
{
    std::cout << type << " constructed" << std::endl;
    return ;
}
