NAME := cub3d
CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iincludes -Iminilibx-linux

SRC := src/main.c
OBJ := $(SRC:.c=.o)

MLX_DIR := minilibx-linux
MLX_LIB := $(MLX_DIR)/libmlx_Linux.a
LDFLAGS := -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -lz

all: $(NAME)

$(MLX_LIB):
	chmod +x $(MLX_DIR)/configure || true
	$(MAKE) -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(MLX_LIB) $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)
	$(MAKE) -C $(MLX_DIR) clean || true

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(MLX_DIR) fclean || true

re: fclean all

.PHONY: all clean fclean re

run: $(NAME)
	@if command -v xvfb-run >/dev/null 2>&1; then \
		xvfb-run -a ./$(NAME); \
	else \
		./$(NAME); \
	fi

.PHONY: run

run-headless: $(NAME)
	@if ! command -v xvfb-run >/dev/null 2>&1; then \
		echo "[run-headless] xvfb-run no está instalado. Instálalo con: sudo apt-get install -y xvfb"; \
		exit 1; \
	fi
	@echo "[run-headless] ejecutando con Xvfb por 2 segundos...";
	xvfb-run -a timeout 2s ./$(NAME) || true

.PHONY: run-headless
