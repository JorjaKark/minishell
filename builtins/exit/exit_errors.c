/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_errors.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erferrei <erferrei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/25 17:46:16 by mafferre          #+#    #+#             */
/*   Updated: 2024/10/28 01:31:54 by erferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

extern int	g_sig_num;

void	numeric_arguments_required(char **argv, t_minishell *mini)
{
	write(2, "exit: ", 6);
	write(2, argv[1], ft_strlen(argv[1]));
	write(2, ": numeric argument required\n", 29);
	mini->m_g_sig_num = 2;
	return ;
}

void	too_many_arguments(t_minishell *mini)
{
	write(2, "exit: too many arguments\n", 25);
	mini->too_many_args = 1;
	mini->m_g_sig_num = 1;
	return ;
}
