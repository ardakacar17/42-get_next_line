/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akacar <akacar@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 16:16:19 by akacar            #+#    #+#             */
/*   Updated: 2026/09/21 21:28:57 by akacar           ###   ########.fr       */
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
		if (s[i] == (char) c)
			return ((char *) & s[i]);
		i++;
	}
	if ((char) c == '\0')
		return ((char *) & s[i]);
	return (NULL);
}

char	*ft_strjoin_gnl(char const *s1, char const *s2)
{
	char	*big_str;
	size_t	i;
	size_t	j;

	if (!s1 && !s2)
		return (NULL);
	big_str = malloc(sizeof(char)*ft_strlen_gnl(s1) + ft_strlen_gnl(s2) + 1);
	if (!big_str)
		return (NULL);
	i = 0;
	while (s1[i] != '\0')
	{
		big_str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j] != '\0')
	{
		big_str[i + j] = s2[j];
		j++;
	}
	big_str[i + j] = '\0';
	return (big_str);
}
