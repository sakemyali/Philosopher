# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#              #
#    Updated: 2026/12/06 01:02:05 by mosakura         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo_bonus

SRCS = ./src/main_bonus.c ./src/parsing_bonus.c ./src/init_bonus.c \
	./src/dinner_bonus.c ./src/process_bonus.c ./src/routine_bonus.c \
	./src/monitor_bonus.c ./src/clean_bonus.c ./src/error_bonus.c \
	./utils/ft_atol_bonus.c ./utils/utils_bonus.c ./utils/sem_bonus.c \
	./utils/write_bonus.c

OBJS = $(SRCS:.c=.o)

HEADERS = ./include/philo_bonus.h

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
