# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/02 17:32:15 by ejones            #+#    #+#              #
#    Updated: 2026/02/02 17:39:24 by ejones           ###   ########.fr        #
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

all: $(UTILS) $(EXEC_ONE) $(EXEC_TWO)

$(OBJECT_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJECT_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

$(EXEC_ONE): $(UTILS) $(SRC_DIR)/$(SRCC_SERV)
	@echo "The server has been Compiled!!!!"
	@$(CC) $(CFLAGS) -o $(EXEC_ONE) $(SRC_DIR)/$(SRCC_SERV) $(UTILS)

$(EXEC_TWO): $(UTILS) $(SRC_DIR)/$(SRCC_CLIENT)
	@echo "The Client is ready"
	@$(CC) $(CFLAGS) -o $(EXEC_TWO) $(SRC_DIR)/$(SRCC_CLIENT) $(UTILS)

$(UTILS):
	@$(MAKE) -C libft

clean:
	@rm -rf $(OBJECT_DIR)
	
fclean: clean
	@rm -f $(EXEC_ONE) $(EXEC_TWO) $(EXEC_ONE).d $(EXEC_TWO).d
	@$(MAKE) fclean -C libft

re: fclean all

.PHONY: all clean fclean re

-include $(OBJ_SERV:.o=.d)
-include $(OBJ_CLIENT:.o=.d)
