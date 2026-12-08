/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flahchil <flahchil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:56:51 by flahchil          #+#    #+#             */
/*   Updated: 2026/12/08 16:53:40 by flahchil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*new_cpy(char *new, char *s1, size_t start, size_t end)
{
	size_t	i;

	i = 0;
	while (end > start)
	{
		new[i] = s1[start];
		i++;
		start++;
	}
	new[i] = '\0';
	return (new);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	char	*new;

	start = 0;
	end = ft_strlen((char *)s1);
	while (s1[start] && ft_strrchr(set, s1[start]))
	{
		start++;
	}
	while (end > start && ft_strrchr(set, s1[end - 1]))
	{
		end--;
	}
	new = malloc(end - start + 1);
	if (!new)
		return (NULL);
	return (new_cpy(new, (char *)s1, start, end));
}
