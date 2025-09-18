/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jalqam <jalqam@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 13:00:34 by jalqam            #+#    #+#             */
/*   Updated: 2024/09/17 14:20:42 by jalqam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(const char *s)
{
	char	*p;
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen((char *)s);
	p = malloc(sizeof(char) * (len + 1));
	if (p == NULL)
		return (NULL);
	while (s[i] != '\0')
	{
		p[i] = s[i];
		i++;
	}
	p[i] = '\0';
	return (p);
}

char	*ft_strchr(const char *s, int c)
{
	unsigned char	uc;
	char			*ss;

	ss = (char *)s;
	uc = (unsigned char)c;
	while (*ss != '\0')
	{
		if (*ss == uc)
			return (ss);
		ss++;
	}
	if (*ss == '\0' && uc != '\0')
		return (NULL);
	return (ss);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*p;
	size_t	l1;
	size_t	l2;
	int		i;
	int		point;

	l1 = ft_strlen(s1);
	l2 = ft_strlen(s2);
	i = 0;
	point = 0;
	p = malloc(sizeof(char) * (l1 + l2 + 1));
	if (p == NULL)
		return (NULL);
	while (s1[i] != '\0')
		p[point++] = s1[i++];
	i = 0;
	while (s2[i] != '\0')
		p[point++] = s2[i++];
	p[point] = '\0';
	return (p);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}
