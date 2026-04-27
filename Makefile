SRCS = main.cpp \
		Client.cpp Server.cpp Channel.cpp \
		reply.cpp error.cpp \
		cmd/commands.cpp \
		cmd/mode.cpp \
		cmd/invite.cpp \
		cmd/join.cpp \
		cmd/kick.cpp \
		cmd/nick.cpp \
		cmd/pass.cpp \
		cmd/privmsg.cpp \
		cmd/topic.cpp \
		cmd/user.cpp \
		cmd/ping.cpp \
		cmd/pong.cpp \
		cmd/cap.cpp \
		utils.cpp
BOT_SRCS = Bot.cpp
SRCS_PATH = ./srcs/

OBJS = ${patsubst %.cpp, ${OBJS_PATH}/%.o, ${SRCS}}
BOT_OBJS = ${patsubst %.cpp, ${OBJS_PATH}/%.o, ${BOT_SRCS}}
OBJS_PATH = ./objs/

CC = c++
INC = -I includes/
CFLAGS = -Wall -Wextra -Werror -std=c++98 -g3

vpath %.cpp ${SRCS_PATH}

NAME = ircserv
BOT_NAME = ircbot

all: ${NAME} $(BOT_NAME)

$(BOT_OBJS): ${OBJS_PATH}/%.o: %.cpp
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(BOT_NAME): $(BOT_OBJS)
	@$(CC) $(CFLAGS) -o $(BOT_NAME) $(BOT_OBJS)
	@echo "=== \033[0;32m$(BOT_NAME) compiled successfully\033[0m ==="

${OBJS}: ${OBJS_PATH}/%.o: %.cpp Makefile
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@ $(INC)

${NAME}: ${OBJS}
	@$(CC) $(CFLAGS) -o ${NAME} ${OBJS} $(INC)
	@echo "=== \033[0;32m${NAME} compiled successfully\033[0m ==="

clean:
	@rm -rf ${OBJS_PATH} ${BOT_OBJS}

fclean: clean
	@rm -f ${NAME} $(BOT_NAME)

re: fclean all

.PHONY: all clean fclean re
