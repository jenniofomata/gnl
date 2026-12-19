/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jenofoma <jenofoma@student.42prague.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:53:20 by jenofoma          #+#    #+#             */
/*   Updated: 2026/12/19 15:49:56 by jenofoma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_until_line(int fd, char *holding_area)
{
	char	*temporary_hold;
	ssize_t	bytes;

	temporary_hold = malloc((size_t)BUFFER_SIZE + 1);
	bytes = 1;
	if (!temporary_hold)
		bytes = -1;
	while (bytes > 0 && !ft_strchr(holding_area, '\n'))
	{
		bytes = read(fd, temporary_hold, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		temporary_hold[bytes] = '\0';
		holding_area = ft_strjoin(holding_area, temporary_hold);
		if (!holding_area)
			break ;
	}
	free(temporary_hold);
	if (bytes < 0)
	{
		free(holding_area);
		return (NULL);
	}
	return (holding_area);
}

static char	*extract_line(const char *holding_area)
{
	char	*end;
	size_t	len;

	end = ft_strchr(holding_area, '\n');
	if (end)
		len = end - holding_area + 1;
	else
		len = ft_strlen(holding_area);
	return (ft_substr(holding_area, 0, len));
}

static char	*keep_rest(char *holding_area)
{
	char	*end;
	char	*rest;

	end = ft_strchr(holding_area, '\n');
	if (!end || !end[1])
	{
		free(holding_area);
		return (NULL);
	}
	rest = ft_substr(end + 1, 0, ft_strlen(end + 1));
	free(holding_area);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*holding_area;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	holding_area = read_until_line(fd, holding_area);
	if (!holding_area)
		return (NULL);
	line = extract_line(holding_area);
	if (!line)
	{
		free(holding_area);
		holding_area = NULL;
		return (NULL);
	}
	holding_area = keep_rest(holding_area);
	return (line);
}
