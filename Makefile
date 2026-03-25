SRCS	=	ft_strlen.s \
			ft_strcmp.s \
			ft_strcpy.s \
			ft_write.s \
			ft_read.s \
			ft_strdup.s \

OBJS	= $(SRCS:.s=.o)

NAME	= libasm.a

CC		= gcc
CFLAGS	= -Wall -Werror -Wextra

NASM	= nasm
NFLAGS	= -f elf64




all:	$(NAME)

$(NAME):	$(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.s
	$(NASM) $(NFLAGS) $< -o $(<:.s=.o)

test: main.c
	$(CC) main.c $(CFLAGS) -o test -L. -lasm

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)
	rm -rf test

re: fclean all