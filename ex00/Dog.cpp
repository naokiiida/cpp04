#include "Dog.hpp"
#include <iostream>

Dog::Dog(void) : Animal("Dog", "Bark")
{
    std::cout << type << " constructed in derived class" << std::endl;
    return ;
}

Dog::Dog(const Dog& other) : Animal(other)
{
    std::cout << type << " copied in derived class" << std::endl;
}

Dog& Dog::operator=(const Dog& other)
{
    if (this != &other)
    {
        Animal::operator=(other);
    }
    std::cout << type << " assigned in derived class" << std::endl;
    return *this;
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
