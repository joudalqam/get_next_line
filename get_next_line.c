/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jalqam <jalqam@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 13:00:40 by jalqam            #+#    #+#             */
/*   Updated: 2024/10/03 13:15:06 by jalqam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_free(char *buf, char *save)
{
	free(save);
	free(buf);
	return (NULL);
}

static char	*ft_readbuf(char *buf, char *save, int fd)
{
	ssize_t	n;
	char	*temp;

	while (!ft_strchr(save, '\n'))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n == -1)
			return (ft_free(buf, save));
		else if (n == 0)
			break ;
		buf[n] = '\0';
		temp = ft_strjoin(save, buf);
		if (!temp)
			return (ft_free(temp, buf));
		free(save);
		save = temp;
	}
	free(buf);
	return (save);
}

static char	*ft_next_line(char *save)
{
	int		i;
	char	*line;
	int		j;

	i = 0;
	j = 0;
	if (!save || !save[i])
		return (NULL);
	while (save[i] && save[i] != '\n')
		i++;
	if (save[i] == '\n')
		line = (char *)malloc(sizeof(char) * (i + 2));
	if (save[i] == '\0')
		line = (char *)malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
		line[j++] = save[i++];
	if (save[i] == '\n')
		line[j++] = save[i];
	line[j] = '\0';
	return (line);
}

static char	*ft_save(char *save)
{
	char	*new_save;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (save[i] && save[i] != '\n')
		i++;
	if (!save[i])
	{
		free(save);
		return (NULL);
	}
	i++;
	new_save = (char *)malloc(sizeof(char) * (ft_strlen(save) - i + 1));
	if (!new_save)
		return (NULL);
	while (save[i])
		new_save[j++] = save[i++];
	new_save[j] = '\0';
	free(save);
	return (new_save);
}

char	*get_next_line(int fd)
{
	static char	*save;
	char		*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!save)
		save = ft_strdup("");
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
	{
		free(save);
		return (NULL);
	}
	save = ft_readbuf(buf, save, fd);
	if (!save)
	{
		free(save);
		return (NULL);
	}
	line = ft_next_line(save);
	save = ft_save(save);
	return (line);
}
