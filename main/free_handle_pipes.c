/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_handle_pipes.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 00:15:44 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/28 00:44:38 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_pipes_pids(t_minishell *mini)
{
	int	i;

	i = 0;
	if (mini->flag_pipes)
	{
		while (i < mini->num_pipes)
		{
			if (mini->pipes[i])
			{
				close(mini->pipes[i][0]);
				close(mini->pipes[i][1]);
				free(mini->pipes[i]);
			}
			mini->pipes[i] = NULL;
			i++;
		}
		free(mini->pipes);
		free(mini->pids);
	}
	mini->flag_pipes = 0;
}

void	free_line_and_file(t_minishell *mini)
{
	if (mini->line)
	{
		free(mini->lineb);
		if (mini->file)
			free(mini->file);
	}
}

void	init_check(t_minishell *mini, t_tree *current_node)
{
	mini->lineb = NULL;
	if (mini->line)
		mini->lineb = ft_strdup(mini->line);
	mini->heredoc_fd = -1;
	mini->has_heredoc = 0;
	mini->redirection = current_node->red->red_op;
	mini->redirection_f = current_node->red->red_file;
	mini->file = get_file_after_redirections(&mini->lineb);
}

void	write_free_line(char *line, int *heredoc_pipe)
{
	write(heredoc_pipe[1], line, ft_strlen(line));
	write(heredoc_pipe[1], "\n", 1);
	free(line);
}

void	free_if_b(t_minishell *mini)
{
	free(mini->line);
	free_tokens(mini->token);
}
