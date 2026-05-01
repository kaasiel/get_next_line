/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: belaindr <belaindr@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 14:42:54 by belaindr          #+#    #+#             */
/*   Updated: 2026/02/28 14:55:12 by belaindr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_the_line(char *stash)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = ft_substr(stash, 0, i);
	return (line);
}

char	*ft_strchr(const char *s, int c)
{
	char	*p;
	size_t	i;

	p = (char *)s;
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return (p + i);
		i++;
	}
	if ((char)c == '\0')
		return (p + i);
	return (NULL);
}

char	*stash_maker(char *stash, char *buffer, int fd)
{
	int		bytes_read;
	char	*temporary;

	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read != 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(stash);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temporary = ft_strjoin(stash, buffer);
		if (!temporary)
		{
			free(stash);
			return (NULL);
		}
		free(stash);
		stash = temporary;
	}
	return (stash);
}

char	*delete_used(char *stash)
{
	char	*res;
	char	*new_stash;

	res = ft_strchr(stash, '\n');
	if (!res)
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_substr(res + 1, 0, ft_strlen(res + 1));
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	char		*line;
	static char	*stash[FD_MAX];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	if (!stash[fd])
		stash[fd] = ft_strdup("");
	stash[fd] = stash_maker(stash[fd], buffer, fd);
	free(buffer);
	if (!stash[fd] || (!ft_strchr(stash[fd], '\n') && !stash[fd][0]))
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	line = get_the_line(stash[fd]);
	stash[fd] = delete_used(stash[fd]);
	return (line);
}
