NAME:=polymorph
CXX:=c++
SAN := -fsanitize=address -g
CFLAGS := -Wall -Wextra -Werror -Wshadow -Wno-shadow -std=c++98
ODIR=obj/
SRCS:=main.cpp Animal.cpp Dog.cpp Cat.cpp WrongAnimal.cpp WrongCat.cpp Brain.cpp
OBJS= $(SRCS:%.cpp=$(ODIR)%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CFLAGS) -o $(NAME) $^

$(ODIR)%.o: %.cpp | $(ODIR)
	$(CXX) $(CFLAGS) -o $@ -c $<

$(ODIR):
	mkdir $@
clean:
	rm -rf $(ODIR)

fclean: clean
	rm -rf $(NAME)

re: fclean
	@make all

leak: $(OBJS)
	$(CXX) $(CFLAGS) $(SAN) -o $(NAME) $^
	ASAN_OPTIONS=detect_leaks=1 ./$(NAME)

run: $(NAME)
	./$< main.cpp

.PHONY: all clean fclean re
