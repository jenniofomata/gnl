/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jenofoma <jenofoma@student.42prague.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:54:29 by jenofoma          #+#    #+#             */
/*   Updated: 2026/12/19 15:08:45 by jenofoma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, char c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == c)
			return ((char *)s);
		s++;
	}
	return (NULL);
}

char	*ft_strjoin(char *holding_area, const char *temp_hold)
{
	char	*new_holding_area;
	size_t	i;
	size_t	j;

	new_holding_area = malloc(ft_strlen(holding_area) + ft_strlen(temp_hold) + 1);
	if (!new_holding_area)
	{
		free(holding_area);
		return (NULL);
	}
	i = 0;
	while (holding_area && holding_area[i])
	{
		new_holding_area[i] = holding_area[i];
		i++;
	}
	j = 0;
	while (temp_hold[j])
		new_holding_area[i++] = temp_hold[j++];
	new_holding_area[i] = '\0';
	free(holding_area);
	return (new_holding_area);
}

char	*ft_substr(const char *s, size_t start, size_t len)
{
	char	*sub;
	size_t	i;

	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
