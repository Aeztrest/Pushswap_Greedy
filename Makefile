NAME	= push_swap

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
RM		= rm -f

SRCS	= main.c \
		  parse.c \
		  parse_utils.c \
		  stack.c \
		  ops.c \
		  moves.c \
		  sort_utils.c \
		  sort_simple.c \
		  sort_greedy.c \
		  sort_complex.c \
		  bench.c \
		  utils.c

OBJS	= $(SRCS:.c=.o)

TOTAL := $(words $(OBJS))
PROGRESS = .progress

all: banner $(NAME)
	@if [ -t 1 ]; then \
		printf "\033[32m\033[1m✔ push_swap sıralamaya hazır.\033[0m\n"; \
	else \
		printf "push_swap sıralamaya hazır.\n"; \
	fi
	@$(RM) $(PROGRESS)

banner:
	@if [ -t 1 ]; then printf "\033[36m\033[1m"; fi; \
	printf "┌───────────────────────────────────────────────┐\n"; \
	printf "│               P U S H _ S W A P               │\n"; \
	printf "│                                               │\n"; \
	printf "│       \"çünkü swap_push doğal gelmiyor\"        │\n"; \
	printf "│         siralama motoru derleniyor...         │\n"; \
	printf "└───────────────────────────────────────────────┘\n"; \
	if [ -t 1 ]; then printf "\033[0m"; fi; \
	printf "\n"
	@ls -1 $(OBJS) 2>/dev/null | wc -l > $(PROGRESS)

$(NAME): $(OBJS)
	@if [ -t 1 ]; then \
		printf "\033[33m\033[1mbirleştiriliyor (linking):\033[0m %s\n" "$(NAME)"; \
	else \
		printf "birleştiriliyor (linking): %s\n" "$(NAME)"; \
	fi
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o : %.c push_swap.h
	@n=$$(( $$(cat $(PROGRESS) 2>/dev/null || echo 0) + 1 )); \
	echo $$n > $(PROGRESS); \
	filled=$$(( n * 24 / $(TOTAL) )); \
	i=1; bar=""; \
	while [ $$i -le 24 ]; do \
		if [ $$i -le $$filled ]; then bar="$$bar▓"; else bar="$$bar░"; fi; \
		i=$$((i + 1)); \
	done; \
	if [ -t 1 ]; then \
		printf "\033[36m[%2d/%2d]\033[0m \033[32m%s\033[0m %s\n" $$n $(TOTAL) "$$bar" "$<"; \
	else \
		printf "[%2d/%2d] %s %s\n" $$n $(TOTAL) "$$bar" "$<"; \
	fi
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	@$(RM) $(OBJS) $(PROGRESS)
	@printf "temizlendi: .o dosyaları silindi\n"

fclean: clean
	@$(RM) $(NAME)
	@printf "temizlendi: %s silindi\n" "$(NAME)"

re: fclean all

.PHONY: all clean fclean re banner
