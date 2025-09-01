/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_handle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 20:26:36 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/28 01:49:46 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

extern int	g_sig_num;

void	if_exit_exit_free(t_minishell *mini)
{
	int	j;

	if (mini->too_many_args)
		mini->exit = 0;
	if (mini->exit)
	{
		free_everything(mini);
		free_node(mini);
		free_cmd_arg(mini);
		j = 0;
		free_pipes_pids(mini);
		if (mini->flag_pipes)
		{
			while (j < mini->num_pipes)
			{
				close(mini->pipes[j++][0]);
				j++;
			}
		}
		exit(mini->m_g_sig_num + 128);
	}
}

void	change_exit_exit(t_minishell *mini, int num_pipes, int status)
{
	mini->m_g_sig_num = WEXITSTATUS(status) - 128;
	if (num_pipes == 0)
		if_exit_exit_free(mini);
	mini->exit = 0;
}

void	close_p(int i, int **pipes, t_minishell *mini)
{
	if (i > 0)
	{
		close(pipes[i - 1][0]);
		close(pipes[i - 1][1]);
	}
	if (mini->has_heredoc)
		close(mini->heredoc_fd);
}

int	check_if_heredoc_after(t_token *redirection, t_minishell *mini)
{
	t_token	*tmp;

	tmp = redirection;
	if (mini->has_heredoc)
	{
		while (tmp->next != NULL)
		{
			if (tmp->next->subtype == RLESS)
				return (0);
			tmp = tmp->next;
		}
	}
	return (1);
}

void	handle_red(t_token *redirection, t_token *redirection_f,
		t_minishell *mini, t_tree *current_node)
{
	int	here_flag;

	redirection = current_node->red->red_op;
	redirection_f = current_node->red->red_file;
	while (redirection != NULL)
	{
		here_flag = check_if_heredoc_after(redirection, mini);
		if (redirection->subtype == LESS)
		{
			red_in(redirection, redirection_f, mini, here_flag);
		}
		else if (redirection->subtype == GREAT
			|| redirection->subtype == RGREAT)
		{
			red_out(redirection, redirection_f, mini);
		}
		redirection = redirection->next;
		redirection_f = redirection_f->next;
	}
}
