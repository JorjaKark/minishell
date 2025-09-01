CC = cc
CFLAGS = -Wall -Werror -Wextra -g
RM = rm -rf
NAME = minishell
NAME2 = sigint_sender
OBJ_DIR = .objects

MAIN_DIR = main
BUILTINS_DIR = builtins
CD_DIR = cd
ECHO_DIR = echo
ENV_DIR = env
EXIT_DIR = exit
EXPORT_DIR = export
PWD_DIR = pwd
UNSET_DIR = unset

SRCS = $(MAIN_DIR)/main.c $(MAIN_DIR)/errors.c $(MAIN_DIR)/ft_split_quote.c $(MAIN_DIR)/pipex.c $(MAIN_DIR)/execute.c $(MAIN_DIR)/built_helper.c\
	$(MAIN_DIR)/utils.c $(MAIN_DIR)/token.c $(MAIN_DIR)/check.c $(MAIN_DIR)/lib_ft_more.c $(MAIN_DIR)/f_lexing.c \
	$(MAIN_DIR)/token_helper.c $(MAIN_DIR)/lib_functions.c $(MAIN_DIR)/token_add.c $(MAIN_DIR)/free_t.c $(MAIN_DIR)/parse.c \
	$(MAIN_DIR)/var_check.c $(MAIN_DIR)/expand.c $(MAIN_DIR)/built.c $(MAIN_DIR)/free_handle_pipes.c \
	$(MAIN_DIR)/quote_help.c $(MAIN_DIR)/remove_quote.c $(MAIN_DIR)/sig_n_free.c $(MAIN_DIR)/here_hand.c \
	$(MAIN_DIR)/pipex_handle.c $(MAIN_DIR)/check_built_init.c $(MAIN_DIR)/red_in_red_out.c $(MAIN_DIR)/red_exec_init.c \
	$(MAIN_DIR)/handle_pipes_n_free.c $(MAIN_DIR)/main_helper.c $(MAIN_DIR)/lexing_pipex_main.c $(MAIN_DIR)/main_more.c \
	$(MAIN_DIR)/built_main_lib.c $(MAIN_DIR)/remove_not_exist.c $(MAIN_DIR)/check_paths.c $(MAIN_DIR)/execute_helpers.c \
	$(MAIN_DIR)/exec_opts.c $(MAIN_DIR)/prepare_arg.c $(MAIN_DIR)/pipex_errors.c $(MAIN_DIR)/alloc_helper.c \
	$(MAIN_DIR)/write_words.c $(MAIN_DIR)/errors_helper.c $(MAIN_DIR)/checks.c \
	$(BUILTINS_DIR)/$(CD_DIR)/ft_cd.c $(BUILTINS_DIR)/$(CD_DIR)/cd_pwd_oldpwd.c \
	$(BUILTINS_DIR)/$(CD_DIR)/cd_free.c $(BUILTINS_DIR)/$(CD_DIR)/cd_errors.c $(BUILTINS_DIR)/$(CD_DIR)/cd_utils.c \
	$(BUILTINS_DIR)/$(ECHO_DIR)/ft_echo.c $(BUILTINS_DIR)/$(ENV_DIR)/ft_env.c $(BUILTINS_DIR)/$(ENV_DIR)/env_errors.c \
	$(BUILTINS_DIR)/$(EXIT_DIR)/ft_exit.c $(BUILTINS_DIR)/$(EXIT_DIR)/exit_errors.c \
	$(BUILTINS_DIR)/$(EXPORT_DIR)/ft_export.c $(BUILTINS_DIR)/$(EXPORT_DIR)/export_utils.c $(BUILTINS_DIR)/$(EXPORT_DIR)/ft_split_export.c\
	$(BUILTINS_DIR)/$(EXPORT_DIR)/export_no=.c $(BUILTINS_DIR)/$(EXPORT_DIR)/export+=.c \
	$(BUILTINS_DIR)/$(EXPORT_DIR)/export_errors.c $(BUILTINS_DIR)/$(EXPORT_DIR)/checking_export.c \
	$(BUILTINS_DIR)/$(EXPORT_DIR)/print_export.c $(BUILTINS_DIR)/$(EXPORT_DIR)/export_var_cases.c \
	$(BUILTINS_DIR)/$(EXPORT_DIR)/export_expand.c $(BUILTINS_DIR)/$(PWD_DIR)/ft_pwd.c $(BUILTINS_DIR)/$(PWD_DIR)/pwd_errors.c \
	$(BUILTINS_DIR)/$(UNSET_DIR)/ft_unset.c $(BUILTINS_DIR)/$(UNSET_DIR)/unset_errors.c

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

LIBFT_DIR = libft
INCLUDES = -I$(LIBFT_DIR) -I$(BUILTINS_DIR) -I$(MAIN_DIR)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(MAKE) -j -C $(LIBFT_DIR)
	cp $(LIBFT_DIR)/libft.a .
	$(CC) $(CFLAGS) $(OBJS) -lreadline libft.a -o $(NAME)
	$(CC) $(CFLAGS) $(MAIN_DIR)/sigint_sender.c -o $(OBJ_DIR)/$(NAME2)
	$(RM) libft.a


$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) $(OBJ_DIR)

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)

re: fclean all
