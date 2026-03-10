NAME = ircserv

CC = c++

SRCS = main.cpp src/Server.cpp src/Client.cpp src/Channel.cpp src/commands/Join.cpp src/commands/Part.cpp src/commands/Privmsg.cpp src/commands/Kick.cpp src/commands/Invite.cpp src/commands/Mode.cpp src/commands/Quit.cpp src/commands/Topic.cpp src/commands/Notice.cpp
INCLUDES = include/Channel.hpp include/Client.hpp include/commands.hpp include/Replies.hpp include/Server.hpp
FLAGS = -Wall -Wextra -Werror -std=c++98 -g3 -fsanitize=address 
OBJ_DIR = obj/
OBJS = $(addprefix $(OBJ_DIR), $(SRCS:.cpp=.o))

INCLUDES_BONUS = $(INCLUDES) include/Bot_bonus.hpp
BONUS_SRCS = $(addprefix Bot/, main_bonus.cpp Bot_bonus.cpp)
BONUS_OBJS = $(addprefix $(OBJ_DIR), $(BONUS_SRCS:.cpp=.o))

all: $(NAME)

bonus: all $(BONUS_OBJS)
	$(CC) $(FLAGS) $(BONUS_OBJS) -o ircbot 

$(OBJ_DIR)Bot/%.o: Bot/%.cpp $(INCLUDES_BONUS)
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)%.o: %.cpp $(INCLUDES)
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) ircbot


re: fclean all