/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mac <mac@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:56:51 by mac               #+#    #+#             */
/*   Updated: 2026/12/01 17:26:37 by mac              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	i;
	char	*new;

	start = 0;
	i = 0;
	end = ft_strlen((char *)s1);
	while (s1[start] && ft_strrchr(set, s1[start]))
	{
		start++;
	}
	while (end > 0 && ft_strrchr(set, s1[end - 1]))
	{
		end--;
	}
	new = malloc(end - start + 1);
	if (!new)
		return (NULL);
	while (end > start)
	{
		new[i] = s1[start];
		i++;
		start++;
	}
	new[i] = '\0';
	return (new);
}
