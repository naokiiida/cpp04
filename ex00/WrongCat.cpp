#include "WrongCat.hpp"
#include <iostream>

WrongCat::WrongCat(void) : WrongAnimal("WrongCat", "Meow")
{
    std::cout << type << " constructed in WrongCat class" << std::endl;
    return ;
}
