/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akacar <akacar@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 21:29:01 by akacar            #+#    #+#             */
/*   Updated: 2026/11/16 18:26:08 by akacar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_read_to_stash(int fd, char *stash, size_t bsize)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc(sizeof(char) * (bsize + 1));
	if (!buffer)
		return (ft_free_gnl(stash, NULL));
	bytes_read = 1;
	while (!ft_strchr_gnl(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, bsize);
		if (bytes_read == -1)
			return (ft_free_gnl(stash, buffer));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		stash = ft_strjoin_gnl(stash, buffer);
		if (!stash)
			return (ft_free_gnl(NULL, buffer));
	}
	free(buffer);
	return (stash);
}

static char	*ft_extract_line(char *stash)
{
	char	*line;
	size_t	i;

	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*ft_update_stash(char *stash)
{
	char	*new_stash;
	size_t	i;
	size_t	j;

	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
		return (ft_free_gnl(stash, NULL));
	new_stash = malloc(sizeof(char) * (ft_strlen_gnl(stash) - i));
	if (!new_stash)
		return (ft_free_gnl(stash, NULL));
	i++;
	j = 0;
	while (stash[i] != '\0')
		new_stash[j++] = stash[i++];
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			has_rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_to_stash(fd, stash, (size_t)BUFFER_SIZE);
	if (!stash)
		return (NULL);
	line = ft_extract_line(stash);
	if (!line)
	{
		stash = ft_free_gnl(stash, NULL);
		return (NULL);
	}
	has_rest = (stash[ft_strlen_gnl(line)] != '\0');
	stash = ft_update_stash(stash);
	if (has_rest && !stash)
		return (ft_free_gnl(line, NULL));
	return (line);
}
