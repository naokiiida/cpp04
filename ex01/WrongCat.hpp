#ifndef WRONG_CAT_HPP
#define WRONG_CAT_HPP
#include "Brain.hpp"
#include "WrongAnimal.hpp"
class WrongCat : public WrongAnimal
{
  public:
	WrongCat(void);
	WrongCat(const WrongCat &other);
	WrongCat &operator=(const WrongCat &other);
	~WrongCat();

  private:
	Brain *_brain;
};
#endif
