# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mkaoukin <mkaoukin@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/02/15 16:50:44 by mkaoukin          #+#    #+#              #
#    Updated: 2024/06/12 12:47:15 by mkaoukin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex

NAMEB = pipex_bonus

CC = CC

FLAGS = -Wall -Wextra -Werror

SRC =	ft_split.c\
		parsing.c\
		ft_strjoin.c\
		ft_strcmp.c\
		ft_strncmp.c\
		ft_strdup.c\
		ft_substr.c\
		pipex.c

SRCB =	ft_split_bonus.c\
		parsing_bonus.c\
		ft_strjoin_bonus.c\
		ft_strcmp_bonus.c\
		ft_strncmp_bonus.c\
		ft_strdup_bonus.c\
		ft_substr_bonus.c\
		get_next_line_utils_bonus.c\
		get_next_line_bonus.c\
		pipex_bonus.c\
		function_bonus.c

OBJ = $(SRC:.c=.o)

OBJB = $(SRCB:.c=.o)

INCLUDE = pipex.h

INCLUDEB = pipex_bonus.h


$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)
	
$(NAMEB): $(OBJB)
	$(CC) $(OBJB) -o $(NAMEB)

%_bonus.o : %_bonus.c $(INCLUDEB)
	$(CC) $(FLAGS) -c $< -o $@

%.o : %.c $(INCLUDE)
	$(CC) $(FLAGS) -c $< -o $@


all : $(NAME)

bonus : $(NAMEB)

clean :
	rm -rf $(OBJ) $(OBJB)

fclean : clean
	rm -rf $(NAME) $(NAMEB)

re : fclean all

.PHONY : clean