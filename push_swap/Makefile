CC ?= cc
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS ?=
RM ?= rm -f

SRCS_SORTER = srcs/sorter/main.c \
	srcs/sorter/short_suites/short_suites.c \
	srcs/sorter/long_suites/step1_target_index.c \
	srcs/sorter/long_suites/step2_keep_push.c \
	srcs/sorter/long_suites/step3_find_shortest_action.c \
	srcs/sorter/long_suites/step4_sort.c
SRCS_COMMON = srcs/common/stack/stack_utils0.c \
	srcs/common/stack/stack_utils1.c \
	srcs/common/stack/stack_utils2.c \
	srcs/common/stack/stack_utils3.c \
	srcs/common/utils/utils0.c \
	srcs/common/actions/push_stack.c \
	srcs/common/actions/reverse_rotate_stack.c \
	srcs/common/actions/rotate_stack.c \
	srcs/common/actions/swap_stack.c \
	srcs/common/parsing/parsing_utils.c \
	srcs/common/exit/exit.c
SRCS_CHECKER = srcs/checker_bonus/get_next_line.c \
	srcs/checker_bonus/get_next_line_utils.c \
	srcs/checker_bonus/main.c
OBJS_SORTER = $(SRCS_SORTER:.c=.o)
OBJS_COMMON = $(SRCS_COMMON:.c=.o)
OBJS_CHECKER = $(SRCS_CHECKER:.c=.o)
OBJS = $(OBJS_COMMON) $(OBJS_SORTER) $(OBJS_CHECKER)
INCLUDE = srcs/include
NAME = push_swap
NAME_CHECKER = checker

all: $(NAME)

$(NAME): $(OBJS_COMMON) $(OBJS_SORTER)
	$(CC) $(CPPFLAGS) $(CFLAGS) -I$(INCLUDE) -o $@ $^

$(NAME_CHECKER): $(OBJS_COMMON) $(OBJS_CHECKER)
	$(CC) $(CPPFLAGS) $(CFLAGS) -I$(INCLUDE) -o $@ $^

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -I$(INCLUDE) -c $< -o $@

bonus: $(NAME_CHECKER)

test: all $(NAME_CHECKER)
	python3 tests/test_push_swap.py

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME) $(NAME_CHECKER)

re: fclean all

.PHONY: all bonus test clean fclean re
