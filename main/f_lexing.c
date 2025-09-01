/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f_lexing.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 00:21:35 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/28 00:34:41 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**fake_remove_loop(t_counter *cnt, char **split, char **env,
		t_minishell *mini)
{
	(void)env;
	while (split[cnt->c][cnt->j])
	{
		if (is_quote(split[cnt->c][cnt->j]))
			remove_q(split, cnt, &cnt->flag, mini);
		else
		{
			cnt->new[cnt->i] = ft_strjoin_char(cnt->new[cnt->i],
					split[cnt->c][cnt->j]);
			cnt->j++;
		}
	}
	return (cnt->new);
}

t_counter	*fake_remove_quotes(char **split, char **env, t_minishell *mini)
{
	t_counter	*cnt;

	cnt = (t_counter *)malloc(sizeof(t_counter));
	if (!cnt)
		return (NULL);
	cnt->c = 0;
	cnt->i = 0;
	cnt->j = 0;
	cnt->new = (char **)malloc(sizeof(char *) * (ft_strstrlen(split) + 1));
	if (!cnt->new)
		return (NULL);
	while (split[cnt->c])
	{
		cnt->j = 0;
		cnt->flag = 0;
		cnt->new[cnt->i] = NULL;
		fake_remove_loop(cnt, split, env, mini);
		cnt->i++;
		cnt->c++;
	}
	cnt->new[cnt->i] = NULL;
	return (cnt);
}

t_token	*fake_lexing(char *line, char **env, t_minishell *mini)
{
	char		**temp;
	char		*op_spaces;
	int			i[2];
	t_token		*token;

	(void)mini;
	(void)env;
	i[0] = 0;
	token = NULL;
	op_spaces = NULL;
	op_spaces = add_space_op(line);
	temp = ft_split_m(op_spaces, ' ');
	free(op_spaces);
	i[1] = ft_strstrlen(temp);
	tokener(i, temp, &token, temp);
	free_s(temp);
	return (token);
}

int	fake_check_op_pipe(t_token *tmp)
{
	if (tmp->type == OP)
	{
		if ((tmp->next == NULL || tmp->next->type == OP)
			&& tmp->subtype != RLESS)
		{
			write(2, "ambiguous redirect\n", 20);
			return (1);
		}
	}
	if (tmp->subtype == PIPE)
	{
		if (tmp->next == NULL || tmp->next->subtype == PIPE
			|| tmp->prev == NULL)
		{
			write(STDERR_FILENO, "syntax error near ", 18);
			return (printf("unexpected token `%s'\n", tmp->next->value), 1);
		}
	}
	return (0);
}

int	fake_check_less(t_token *tmp)
{
	if (tmp->subtype == LESS)
	{
		if (tmp->next == NULL || tmp->next->subtype == PIPE
			|| tmp->next->subtype == GREAT || tmp->next->subtype == RLESS
			|| tmp->next->subtype == RGREAT)
		{
			write(STDERR_FILENO, "syntax error near ", 18);
			return (printf("unexpected token `%s'\n", tmp->next->value), 1);
		}
	}
	if (tmp->subtype == RLESS)
	{
		if (tmp->next)
		{
			if (tmp->next->subtype == PIPE || tmp->next->subtype == GREAT
				|| tmp->next->subtype == RLESS || tmp->next->subtype == RGREAT
				|| tmp->next->subtype == LESS)
			{
				write(STDERR_FILENO, "syntax error near ", 18);
				return (printf("unexpected token `%s'\n", tmp->next->value), 1);
			}
		}
	}
	return (0);
}
