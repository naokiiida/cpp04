#ifndef WRONG_ANIMAL_HPP
# define WRONG_ANIMAL_HPP
# include <string>

class WrongAnimal
{
    public:
        WrongAnimal(void);
        WrongAnimal(const WrongAnimal& other);
        WrongAnimal& operator=(const WrongAnimal& other);
        void makeSound(void) const;
        std::string getSound(void) const;
        std::string getType(void) const;
        ~WrongAnimal();
    protected:
        WrongAnimal(const std::string& animalType, const std::string& animalSound);
        std::string type;
        std::string sound;
};

#endif
