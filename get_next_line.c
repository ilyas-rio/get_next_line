/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbouani <ilbouani@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 20:31:59 by ilbouani          #+#    #+#             */
/*   Updated: 2026/11/30 18:58:24 by ilbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char **stash, char *buffer)
{
	free(buffer);
	if (stash)
	{
		free(*stash);
		*stash = NULL;
	}
	return (NULL);
}

char	*ft_get_next_line(char *s)
{
	char	*tmp;
	size_t	i;

	i = 0;
	if (!*s)
		return (ft_free(&s, NULL));
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	tmp = ft_substr(s, i, ft_strlen(s));
	if (!tmp)
		return (ft_free(&s, NULL));
	free(s);
	s = tmp;
	return (s);
}

char	*ft_get_line(char *s)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	s = ft_substr(s, 0, i + 1);
	return (s);
}

char	*ft_get_stash(char *s, int fd)
{
	char		*buffer;
	ssize_t		buf;
	char		*tmp;

	buf = 1;
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&s, NULL));
	while (!(ft_strchr(s, '\n')) && buf > 0)
	{
		buf = read(fd, buffer, BUFFER_SIZE);
		if (buf == -1)
			return (ft_free(&s, buffer));
		buffer[buf] = '\0';
		tmp = ft_strjoin(s, buffer);
		free(s);
		s = tmp;
		if (!s)
			return (ft_free(NULL, buffer));
	}
	free(buffer);
	return (s);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_get_stash(stash, fd);
	if (!stash)
		return (NULL);
	line = ft_get_line(stash);
	if (!line)
	{
		ft_free(&stash, NULL);
		return (NULL);
	}
	stash = ft_get_next_line(stash);
	if (!stash)
		return (ft_free(NULL, line));
	if (!*stash)
		ft_free(&stash, NULL);
	return (line);
}
