/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbouani <ilbouani@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:56:53 by ilbouani          #+#    #+#             */
/*   Updated: 2026/11/30 20:01:36 by ilbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_strchr(const char *s, int c)
{
	if (!s)
		return (0);
	while (*s)
	{
		if ((unsigned char)*s == (unsigned char)c)
			return (1);
		s++;
	}
	return (0);
}

char	*ft_strdup(const char *str)
{
	char	*s;
	size_t	i;

	if (!str || !*str)
		return (NULL);
	i = ft_strlen(str);
	s = malloc(sizeof(char) * i + 1);
	if (!s)
		return (NULL);
	i = 0;
	while (str[i])
	{
		s[i] = str[i];
		i++;
	}
	s[i] = '\0';
	return (s);
}

char	*ft_substr(char const *s, size_t start, size_t len)
{
	char	*str;
	size_t	i;
	size_t	d;

	if (!s)
		return (NULL);
	d = ft_strlen(s);
	if (start >= d)
		len = 0;
	else if (len > d - start)
		len = d - start;
	i = 0;
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	while (i < len)
	{
		str[i] = s[start + i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_strjoin(char *dest, char *src)
{
	char	*s;
	size_t	i;

	if (!dest)
		return (ft_strdup(src));
	if (!src)
		return (ft_strdup(dest));
	s = malloc((ft_strlen(src) + ft_strlen(dest) + 1));
	if (!s)
		return (NULL);
	i = 0;
	while (dest[i])
	{
		s[i] = dest[i];
		i++;
	}
	while (*src)
	{
		s[i] = *src;
		i++;
		src++;
	}
	s[i] = '\0';
	return (s);
}
