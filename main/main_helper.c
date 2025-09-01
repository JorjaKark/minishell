/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helper.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 20:26:22 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/28 01:32:32 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

extern int	g_sig_num;

void	find_sh_variable(char **env)
{
	int		i;
	char	*temp;
	char	*temp1;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "SHLVL=", 6) == 0)
		{
			temp = get_env_value("SHLVL", env);
			temp1 = ft_itoa(ft_atoi(temp) + 1);
			free(temp);
			temp = ft_strjoin("SHLVL=", temp1);
			free(temp1);
			free(env[i]);
			env[i] = ft_strdup(temp);
			free(temp);
			break ;
		}
		i++;
	}
}

void	init_var_main(t_minishell *mini, char **env, int ac, char **av)
{
	(void)ac;
	(void)av;
	mini->tree = NULL;
	mini->node = init();
	insert_at_end_tree(&mini->tree, mini->node);
	mini->env_copy = ft_strdupdup(env);
	find_sh_variable(mini->env_copy);
	mini->cmd_arg = NULL;
	mini->m_g_sig_num = 0;
	g_sig_num = 0;
	mini->flag_pipes = 0;
	mini->exit = 0;
	mini->too_many_args = 0;
}

int	fake_check_syntax(t_token *token)
{
	t_token	*tmp;

	tmp = token;
	while (tmp)
	{
		if (fake_check_op_pipe(tmp))
		{
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

void	fake_free_tokens(t_token *token)
{
	t_token	*tmp;

	while (token)
	{
		tmp = token;
		token = token->next;
		if (tmp->old_expd)
			free(tmp->old_expd);
		free(tmp->value);
		free(tmp);
	}
}

void	fakes_free_tokens(t_token *token)
{
	t_token	*tmp;

	while (token)
	{
		tmp = token;
		token = token->next;
		if (tmp->old_expd)
			free(tmp->old_expd);
	}
}
