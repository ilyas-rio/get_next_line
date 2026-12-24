/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbouani <ilbouani@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:54:46 by ilbouani          #+#    #+#             */
/*   Updated: 2026/11/30 20:07:03 by ilbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*stash[1048576];
	char		*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0 || fd > 1048576)
		return (NULL);
	stash[fd] = ft_get_stash(stash[fd], fd);
	if (!stash[fd])
		return (NULL);
	line = ft_get_line(stash[fd]);
	if (!line)
	{
		ft_free(&stash[fd], NULL);
		return (NULL);
	}
	stash[fd] = ft_get_next_line(stash[fd]);
	if (!stash[fd])
		return (ft_free(NULL, line));
	if (!*stash[fd])
		ft_free(&stash[fd], NULL);
	return (line);
}
