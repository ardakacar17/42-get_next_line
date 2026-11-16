/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akacar <akacar@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 16:16:19 by akacar            #+#    #+#             */
/*   Updated: 2026/11/16 18:33:47 by akacar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen_gnl(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strchr_gnl(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

char	*ft_strjoin_gnl(char *s1, const char *s2)
{
	char	*big_str;
	size_t	i;
	size_t	j;

	if (!s1 && !s2)
		return (NULL);
	big_str = malloc(sizeof(char)
			* (ft_strlen_gnl(s1) + ft_strlen_gnl(s2) + 1));
	if (!big_str)
	{
		free(s1);
		return (NULL);
	}
	i = 0;
	while (s1 && s1[i] != '\0')
	{
		big_str[i] = s1[i];
		i++;
	}
	j = -1;
	while (s2 && s2[++j] != '\0')
		big_str[i + j] = s2[j];
	big_str[i + j] = '\0';
	free(s1);
	return (big_str);
}

char	*ft_free_gnl(char *stash, char *buffer)
{
	free(stash);
	free(buffer);
	return (NULL);
}
