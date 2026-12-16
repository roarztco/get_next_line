/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rghomari <rghomari@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:04:40 by rghomari          #+#    #+#             */
/*   Updated: 2026/12/16 11:14:36 by rghomari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	calculate_line(char *stash)
{
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	return (i);
}

char	*ft_extract_line(char *stash)
{
	size_t	j;
	size_t	i;
	char	*line;

	if (!stash || !stash[0])
		return (NULL);
	i = calculate_line(stash);
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

char	*ft_clean_stash(char *stash)
{
	size_t	i;
	size_t	j;
	char	*new_stash;

	if (!stash)
		return (NULL);
	i = calculate_line(stash);
	new_stash = NULL;
	if (stash[i])
		new_stash = malloc(ft_strlen(stash) - i + 1);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	j = 0;
	while (stash[i + j])
	{
		new_stash[j] = stash[i + j];
		j++;
	}
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

static char	*ft_read_stash(int fd, char *stash, char *buff)
{
	char	*tmp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (stash && bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == -1)
			return (handle_failure(buff, stash));
		if (bytes_read == 0)
			break ;
		buff[bytes_read] = '\0';
		tmp = ft_strjoin(stash, buff);
		if (!tmp)
			return (handle_failure(buff, stash));
		free(stash);
		stash = tmp;
	}
	free(buff);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buff;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!stash)
		stash = ft_strdup("");
	if (!buff || !stash)
	{
		free(buff);
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_read_stash(fd, stash, buff);
	if (!stash)
		return (NULL);
	line = ft_extract_line(stash);
	stash = ft_clean_stash(stash);
	return (line);
}
