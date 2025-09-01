/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafferre <mafferre@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/25 19:36:36 by mafferre          #+#    #+#             */
/*   Updated: 2024/10/27 23:19:37 by mafferre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

char	**ft_split_export(char *str, char delimiter)
{
	int		i;
	char	**arr;
	int		j;
	int		k;

	i = 0;
	arr = (char **)malloc(2 * sizeof(char *));
	while (str[i] && str[i] != delimiter)
		i++;
	arr[0] = (char *)malloc((i + 1) * sizeof(char));
	arr[1] = (char *)malloc((ft_strlen(str) - i) * sizeof(char));
	j = -1;
	while (++j < i)
		arr[0][j] = str[j];
	arr[0][j] = '\0';
	k = 0;
	while (str[i + 1 + k])
	{
		arr[1][k] = str[i + 1 + k];
		k++;
	}
	arr[1][k] = '\0';
	return (arr);
}
