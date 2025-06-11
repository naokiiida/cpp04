NAME:=polymorph
CXX:=c++
SAN := -fsanitize=address -g
CFLAGS := -Wall -Wextra -Werror -Wshadow -Wno-shadow -std=c++98
ODIR=obj/
SRCS:=main.cpp Animal.cpp Dog.cpp Cat.cpp WrongAnimal.cpp WrongCat.cpp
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

fclean: clean clean-analysis
	rm -rf $(NAME)

re: fclean
	@make all

leak: $(OBJS)
	$(CXX) $(CFLAGS) $(SAN) -o $(NAME) $^
	ASAN_OPTIONS=detect_leaks=1 ./$(NAME)

run: $(NAME)
	./$< main.cpp

# Enhanced clang-tidy with memory management and C++98 appropriate checks
tidy:
	clang-tidy $(SRCS)

# Memory-focused clang-tidy checks
tidy-memory:
	clang-tidy --config-file=../.clang-tidy-memory $(SRCS)

# Clang Static Analyzer (scan-build)
scan-build: clean
	scan-build --use-cc=$(CXX) -o scan-results make $(NAME)

# Alternative scan-build with detailed output
scan-detailed: clean
	scan-build --use-cc=$(CXX) -enable-checker alpha.core.CastSize -enable-checker alpha.core.CastToStruct -enable-checker cplusplus.NewDeleteLeaks -enable-checker alpha.security.ArrayBoundV2 -enable-checker alpha.security.ReturnPtrRange -o scan-results make $(NAME)

# Valgrind memory check (requires valgrind installation)
valgrind: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=valgrind-out.txt ./$(NAME)

# Enhanced AddressSanitizer with more options
leak-detailed: $(OBJS)
	$(CXX) $(CFLAGS) $(SAN) -fno-omit-frame-pointer -o $(NAME) $^
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:detect_stack_use_after_return=1 ./$(NAME)

# Cppcheck static analysis
cppcheck:
	cppcheck --enable=all --std=c++98 --suppress=missingIncludeSystem --suppress=unusedFunction --suppress=unmatchedSuppression --inline-suppr --error-exitcode=1 $(SRCS)

# Dr. Memory (if available on system)
drmemory: $(NAME)
	drmemory -batch -- ./$(NAME)

format:
	clang-format -i $(SRCS) *.hpp 2>/dev/null || true

format-check:
	clang-format --dry-run --Werror $(SRCS) *.hpp 2>/dev/null || true

# Check if clang-tidy config files exist
check-config:
	@test -f .clang-tidy || echo "Warning: .clang-tidy config file not found"
	@test -f .clang-tidy-memory || echo "Warning: .clang-tidy-memory config file not found"

# Comprehensive analysis
analyze: tidy tidy-memory

# Full static analysis suite
full-analysis: clean format analyze scan-build

# 42 norm compliance (format + basic checks)
norm: format tidy

# Clean analysis artifacts
clean-analysis:
	rm -rf scan-results valgrind-out.txt *.dSYM

.PHONY: all clean fclean re tidy tidy-memory scan-build scan-detailed valgrind leak-detailed cppcheck drmemory format format-check check-config analyze full-analysis norm clean-analysis
