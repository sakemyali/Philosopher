# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/14 12:51:04 by mosakura          #+#    #+#              #
#    Updated: 2026/12/06 00:01:46 by mosakura         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

SRCS = ./src/main.c ./src/parsing.c ./src/init.c ./src/dinner.c \
	./src/routine.c ./src/monitor.c ./src/clean.c ./src/error.c \
	./src/safe_error.c ./src/set_get.c ./utils/ft_atol.c ./utils/mutex_err.c \
	./utils/mutex_err2.c ./utils/utils.c ./utils/write.c

OBJS = $(SRCS:.c=.o)

HEADERS = ./include/philo.h ./include/error_mutex.h

CC = cc
CFLAGS = -Wall -Werror -Wextra -pthread -I ./include

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
