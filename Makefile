# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/02 17:32:15 by ejones            #+#    #+#              #
#    Updated: 2026/02/24 19:45:32 by ejones           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

OBJECT_DIR ?= ./object_files
SRC_DIR ?= ./src
INC_DIR ?= ./header

SRCC_SERV = server.c
SRCC_CLIENT = client.c

OBJ_SERV = $(addprefix $(OBJECT_DIR)/, $(SRCC_SERV:.c=.o))
OBJ_CLIENT = $(addprefix $(OBJECT_DIR)/, $(SRCC_CLIENT:.c=.o))

CC = cc
CFLAGS += -Wall -Wextra -Werror -g -I$(INC_DIR) -MMD -MP

UTILS = libft.a

EXEC_ONE = server
EXEC_TWO = client

OBJ_SERV_BONUS = $(SRCC_SERV_BONUS:%.c=$(OBJECT_DIR)/%.o)
OBJ_CLIENT_BONUS =$(SRCC_CLIENT_BONUS:%.c=$(OBJECT_DIR)/%.o)

SRCC_CLIENT_BONUS = client_bonus.c
SRCC_SERV_BONUS = server_bonus.c
EXEC_ONE_BONUS = server_bonus
EXEC_TWO_BONUS = client_bonus

all: $(UTILS) $(EXEC_ONE) $(EXEC_TWO)

$(OBJECT_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJECT_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

$(EXEC_ONE): $(UTILS) $(OBJ_SERV)
	@echo "The Server has been Compiled!!!!"
	@$(CC) $(CFLAGS) -o $(EXEC_ONE) -O2 $(OBJ_SERV) $(UTILS)

$(EXEC_TWO): $(UTILS) $(OBJ_CLIENT)
	@echo "The Client is ready"
	@$(CC) $(CFLAGS) -o $(EXEC_TWO) -O2 $(OBJ_CLIENT) $(UTILS)

$(UTILS):
	@$(MAKE) -C libft

bonus: $(UTILS) $(EXEC_ONE_BONUS) $(EXEC_TWO_BONUS)

$(EXEC_ONE_BONUS): $(UTILS) $(OBJ_SERV_BONUS)
	@echo "The Server_bonus has been Compiled!!!!"
	@$(CC) $(CFLAGS) -o $(EXEC_ONE_BONUS) -O2 $(OBJ_SERV_BONUS) $(UTILS)

$(EXEC_TWO_BONUS): $(UTILS) $(OBJ_CLIENT_BONUS)
	@echo "The Client_bonus is ready"
	@$(CC) $(CFLAGS) -o $(EXEC_TWO_BONUS) -O2 $(OBJ_CLIENT_BONUS) $(UTILS)

clean:
	@rm -rf $(OBJECT_DIR)

fclean: clean
	@rm -f $(EXEC_ONE) $(EXEC_TWO) $(EXEC_ONE).d $(EXEC_TWO).d
	@rm -f $(EXEC_ONE_BONUS) $(EXEC_TWO_BONUS) $(EXEC_ONE_BONUS).d $(EXEC_TWO_BONUS).d
	@$(MAKE) fclean -C libft

re: fclean all

.PHONY: all clean fclean re

-include $(OBJ_SERV:.o=.d)
-include $(OBJ_CLIENT:.o=.d)
