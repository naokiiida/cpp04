#ifndef BRAIN_HPP
#define BRAIN_HPP
#include <string>
class Brain
{
  public:
	Brain(void);
	Brain(const Brain &other);
	Brain &operator=(const Brain &other);
	~Brain();
	std::string getIdea(unsigned int index) const;
	void setIdea(unsigned int index, const std::string &idea);
  private:
	static const unsigned int COUNT_IDEAS = 100;
	std::string _ideas[COUNT_IDEAS];
	void copyIdeas(const Brain &other);
};
#endif
