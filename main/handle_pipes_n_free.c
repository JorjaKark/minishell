/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_pipes_n_free.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 20:26:03 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/28 00:46:09 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	init_pipes(t_minishell *mini, int num_pipes)
{
	int	i;

	init_pipes_pids(mini);
	ft_memset(mini->pids, 0, sizeof(pid_t) * (mini->num_pipes + 1));
	i = 0;
	mini->heredoc_fd = -1;
	mini->has_heredoc = 0;
	while (i < num_pipes)
	{
		if (pipe(mini->pipes[i]) == -1)
		{
			perror("pipe");
			exit(EXIT_FAILURE);
		}
		i++;
	}
	mini->is_here = 0;
	mini->current_node = mini->tree;
}

void	trim_str(char **str, int start)
{
	char	*new;
	int		i;

	i = 0;
	new = ft_strdup("");
	while ((*str)[start + i])
	{
		new = ft_strjoin_char(new, (*str)[start + i]);
		i++;
	}
	free(*str);
	*str = new;
}

char	*get_file_after_redirections(char **line)
{
	char	*file;
	int		i;

	file = ft_strdup("");
	i = 0;
	while ((*line)[i] != '\0' && (*line)[i] != '>' && (*line)[i] != '<'
		&& (*line)[i] != '|')
		i++;
	while ((*line)[i] != '\0' && ((*line)[i] == '>' || (*line)[i] == '<'
			|| (*line)[i] == '|'))
		i++;
	while ((*line)[i] && (*line)[i] == ' ')
		i++;
	if ((*line)[i] != '\0' && ((*line)[i] == '\'' || (*line)[i] == '\"'))
		i++;
	while ((*line)[i] && (*line)[i] != ' ' && (*line)[i] != '\0'
		&& (*line)[i] != '|' && (*line)[i] != '<' && (*line)[i] != '>'
		&& (*line)[i] != '\'' && (*line)[i] != '\"')
		file = ft_strjoin_char(file, (*line)[i++]);
	trim_str(line, i);
	return (file);
}

int	check_here(t_minishell *mini, t_tree *current_node)
{
	init_check(mini, current_node);
	while (mini->redirection != NULL)
	{
		if (mini->redirection->subtype == RLESS)
		{
			if (mini->heredoc_fd != -1)
				close(mini->heredoc_fd);
			mini->heredoc_fd = handle_heredoc(mini->redirection,
					mini->redirection_f, mini);
			if (mini->heredoc_fd == -1)
				return (free_line_and_file(mini), -1);
			mini->has_heredoc = 1;
		}
		else if (mini->redirection->subtype == RLESS
			&& mini->redirection->ambiguous)
			write(2, "ambiguous redirect\n", 20);
		mini->redirection = mini->redirection->next;
		mini->redirection_f = mini->redirection_f->next;
	}
	free_line_and_file(mini);
	return (0);
}

void	n_built(t_minishell *mini, int i, int **pipes, pid_t *pids)
{
	pids[i] = fork();
	if (pids[i] < 0)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	else if (pids[i] == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		pipe_red(mini, i, mini->num_pipes, pipes);
		handle_red(mini->redirection, mini->redirection_f, mini,
			mini->current_node);
		exec_n_built(mini->current_node, mini->env_copy, mini);
	}
}
