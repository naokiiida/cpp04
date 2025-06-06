#include "WrongAnimal.hpp"
#include <iostream>

WrongAnimal::WrongAnimal(void) : type(""), sound("")
{
    std::cout << type << " constructed" << std::endl;
    return ;
}

WrongAnimal::WrongAnimal(const std::string& animalType, const std::string& animalSound) : type(animalType), sound(animalSound)
{
    std::cout << type << " constructed" << std::endl;
    return ;
}

void WrongAnimal::makeSound(void) const
{
    std::cout << sound << "\n";
}

std::string WrongAnimal::getSound(void) const
{
    return sound;
}

std::string WrongAnimal::getType(void) const
{
    return type;
}

WrongAnimal::~WrongAnimal(void)
{
    std::cout << type << "destructed" << std::endl;
    return ;
}
