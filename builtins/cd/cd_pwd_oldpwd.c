/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_pwd_oldpwd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafferre <mafferre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/25 15:42:07 by mafferre          #+#    #+#             */
/*   Updated: 2024/10/19 15:33:07 by mafferre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

char	*var_plus_value(char *var, char *value)
{
	char	*result;
	int		i;
	int		j;

	i = 0;
	j = 0;
	result = (char *)malloc(ft_strlen(var) + ft_strlen(value) + 2);
	if (!result)
		return (NULL);
	while (var[i])
	{
		result[i] = var[i];
		i++;
	}
	result[i++] = '=';
	while (value[j])
		result[i++] = value[j++];
	result[i] = '\0';
	return (result);
}

int	replace_env_var(char **env_copy, char *var, char *new_var)
{
	int	i;
	int	j;

	i = 0;
	while (env_copy[i])
	{
		j = 0;
		while (env_copy[i][j] == var[j] && var[j] != '\0'
			&& env_copy[i][j] != '=')
			j++;
		if (var[j] == '\0' && env_copy[i][j] == '=')
		{
			free(env_copy[i]);
			env_copy[i] = new_var;
			return (0);
		}
		i++;
	}
	return (-1);
}

int	update_env_var(char ***env_copy, char *var, char *value)
{
	char	*new_var;
	int		result;

	new_var = var_plus_value(var, value);
	if (!new_var)
		return (-1);
	result = replace_env_var(*env_copy, var, new_var);
	if (result == -1)
	{
		free(new_var);
		return (-1);
	}
	return (0);
}

void	update_pwd(char ***env_copy)
{
	char	cwd[4096];
	char	*old_pwd;

	old_pwd = get_env_var(*env_copy, "PWD");
	if (old_pwd)
	{
		update_env_var(env_copy, "OLDPWD", old_pwd);
	}
	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		update_env_var(env_copy, "PWD", cwd);
	}
}
