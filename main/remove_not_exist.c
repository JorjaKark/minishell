/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_not_exist.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/12 17:04:32 by erferrei          #+#    #+#             */
/*   Updated: 2024/10/27 23:45:28 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	v_exist(const char *name, char **env)
{
	int	i;

	i = 0;
	while (env[i] != NULL)
	{
		if (ft_strncmp(env[i], name, ft_strlen(name)) == 0
			&& env[i][ft_strlen(name)] == '=')
			return (1);
		i++;
	}
	return (0);
}

void	re_loop(char **str, t_minishell *mini, int (*i)[2], char **result)
{
	char	*name;

	auto int start = (*i)[0] + 1;
	auto int end = start;
	if (!ft_isalnum((*str)[start]) && (*str)[start] != '_')
	{
		(*result)[(*i)[1]++] = (*str)[(*i)[0]++];
		(*result)[(*i)[1]++] = (*str)[(*i)[0]++];
	}
	else
	{
		while ((*str)[end] && (ft_isalnum((*str)[end])
				|| (*str)[end] == '_'))
			end++;
		if ((*str)[start] >= 48 && (*str)[start] <= 57)
			end = start + 1;
		name = ft_strndup(&(*str)[start], end - start);
		if (v_exist(name, mini->env_copy))
			while ((*i)[0] < end)
				(*result)[(*i)[1]++] = (*str)[(*i)[0]++];
		else
			mini->m_g_sig_num = 0;
		free(name);
		(*i)[0] = end;
	}
}

char	*r_nexist_var(char *str, char **env, t_minishell *mini)
{
	char	*result;
	int		i[2];
	int		str_len;

	(void)env;
	str_len = ft_strlen(str);
	result = malloc(str_len + 1);
	if (!result)
		return (NULL);
	i[0] = 0;
	i[1] = 0;
	while (str[i[0]])
	{
		if (str[i[0]] == '$')
			re_loop(&str, mini, &i, &result);
		else
			result[i[1]++] = str[i[0]++];
		if (str[i[0] - 1] == '\0')
			break ;
	}
	if (i[1] == 0 || result[i[1] - 1] != '\0')
		result[i[1]] = '\0';
	free(str);
	return (result);
}
