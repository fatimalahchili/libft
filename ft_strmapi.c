/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flahchil <flahchil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:05:10 by flahchil          #+#    #+#             */
/*   Updated: 2026/12/08 16:53:40 by flahchil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	i;
	char			*mem;

	mem = malloc(ft_strlen((char *)s) + 1);
	if (!mem)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		mem[i] = f(i, (char)s[i]);
		i++;
	}
	mem[i] = '\0';
	return (mem);
}
