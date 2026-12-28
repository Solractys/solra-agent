NAME = solra-agent

CPP = c++
CPP_FLAGS = -Wall -Wextra -Werror
DEPS_FLAGS = -MP -MMD

SRC_DIR = src
SRC = $(SRC_DIR)/*.cpp

OBJ_DIR = obj
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CPP) $(CPP_FLAGS) $(DEPS_FLAGS) $(OBJ) -o $(NAME)

$(OBJ): $(SRC)
	$(CPP) $(CPP_FLAGS) $(DEPS_FLAGS) -c $(SRC) -o $(OBJ)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(NAME)

re: clean all

.PHONY: all clean fclean re
