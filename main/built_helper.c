/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 17:11:57 by mafferre          #+#    #+#             */
/*   Updated: 2024/10/28 01:45:48 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_close_exit_built_b(t_minishell *mini)
{
	int	j;

	free_error2(mini);
	j = 0;
	if (mini->line)
		free(mini->line);
	if (mini->token)
		free_tokens(mini->token);
	free_s(mini->env_copy);
	free_pipes_pids(mini);
	if (mini->flag_pipes)
	{
		while (j < mini->num_pipes)
		{
			close(mini->pipes[j++][0]);
			j++;
		}
	}
}

void	close_and_print_exit(t_minishell *mini, int *j, int **pipes)
{
	if (!ft_strncmp(mini->cmd_arg[0], "exit", 5))
	{
		close(mini->saved_stdin);
		close(mini->saved_stdout);
	}
	built_exec(mini, *j, mini->num_pipes, pipes);
}

int	is_built_first(t_minishell *mini, int *i, int **pipes)
{
	if ((!ft_strncmp(mini->tree->cmd->name->value, "exit", 5)))
	{
		if (*i == 0)
			printf("exit\n");
	}
	if (*i == 0)
	{
		built_first(mini, i, pipes);
		return (1);
	}
	return (0);
}
