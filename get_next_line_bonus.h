/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilbouani <ilbouani@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:55:22 by ilbouani          #+#    #+#             */
/*   Updated: 2026/11/30 20:09:50 by ilbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <unistd.h>
# include <stdlib.h>

char	*ft_get_stash(char *s, int fd);
char	*ft_get_line(char *s);
char	*ft_get_next_line(char *s);
char	*ft_free(char **stash, char *s);
char	*ft_substr(char const *s, size_t start, size_t len);
size_t	ft_strlen(const char *s);
int		ft_strchr(const char *s, int c);
char	*ft_strdup(const char *str);
char	*ft_strjoin(char *dest, char *src);
char	*get_next_line(int fd);

#endif
