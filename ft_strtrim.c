/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flahchil <flahchil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:56:51 by mac               #+#    #+#             */
/*   Updated: 2026/12/01 17:10:12 by flahchil         ###   ########.fr       */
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
	end = ft_strlen((char *)s1) - 1;
	while (ft_strrchr(set, s1[start]))
	{
		start++;
	}

	while (ft_strrchr(set, s1[end - 1]))
	{
		end--;
	}

	new = malloc(end - start + 1);
	if (!new)
		return (NULL);
	while (start > end)
	{
		new[i] = s1[start];
		start++;
	}
	return (new);

}
