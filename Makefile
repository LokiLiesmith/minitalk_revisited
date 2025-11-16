# Paths
LIBFT_PATH    := include/libft

# Compiler + flags
CC      := cc
CFLAGS  := -Wall -Wextra -Werror -I include 

# Libraries
LIBFT_LIB := $(LIBFT_PATH)/libft.a

# Source & objects
SRC_SERVER := src/server.c #src/server_utils.c
SRC_CLIENT := src/client.c #src/client_utils.c

SERVER  := server
CLIENT  := client

OBJDIR  := obj

OBJ_SERVER := $(SRC_SERVER:src/%.c=$(OBJDIR)/%.o)
OBJ_CLIENT := $(SRC_CLIENT:src/%.c=$(OBJDIR)/%.o)

# Main target
all: $(LIBFT_LIB) $(SERVER) $(CLIENT)

# Build libft
$(LIBFT_LIB):
	@$(MAKE) -s -C $(LIBFT_PATH)

# Link server
$(SERVER): $(OBJ_SERVER) $(LIBFT_LIB)
	@$(CC) $(CFLAGS) $(OBJ_SERVER) \
	      -L$(LIBFT_PATH) -lft\
	      -o $(SERVER)

# Link client
$(CLIENT): $(OBJ_CLIENT) $(LIBFT_LIB)
	@$(CC) $(CFLAGS) $(OBJ_CLIENT) \
	      -L$(LIBFT_PATH) -lft\
	      -o $(CLIENT)

# Compile .c → .o
$(OBJDIR)/%.o: src/%.c | $(OBJDIR)
	@$(CC) $(CFLAGS) -c $< -o $@

# Ensure obj dir
$(OBJDIR):
	@mkdir -p $(OBJDIR)

VG_FLAGS  := --leak-check=full \
             --show-leak-kinds=all \
             --track-origins=yes \
             --error-exitcode=1

valgrind: all
	@$(MAKE) CFLAGS="$(CFLAGS) -g" all

# Clean rules
clean:
	-$(MAKE) -C $(LIBFT_PATH) clean
	rm -rf $(OBJDIR)

fclean: clean
	$(MAKE) -C $(LIBFT_PATH) fclean
	@rm -f $(SERVER) $(CLIENT)

re: fclean all

# san: CFLAGS += -fsanitize=address -fno-omit-frame-pointer -g
san: CFLAGS += -fsanitize=address -g -static-libsan  -Wunused
san: fclean all

.PHONY: all clean fclean re