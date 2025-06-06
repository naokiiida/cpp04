#ifndef ANIMAL_HPP
# define ANIMAL_HPP
# include <string>

class Animal
{
    public:
        Animal(void);
        Animal(const Animal& other);
        Animal& operator=(const Animal& other);
        virtual void makeSound(void) const;
        std::string getSound(void) const;
        std::string getType(void) const;
        virtual ~Animal();
    protected:
        Animal(const std::string& animalType, const std::string& animalSound);
        std::string type;
        std::string sound;
};

#endif
