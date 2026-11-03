/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 11:00:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/03 23:07:49 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "get_next_line_bonus.h"

char	*del_save(char *save)
{
	char	*rest;
	size_t	i;
	size_t	j;

	if (!save)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
		i++;
	if (!save[i] || !save[i + 1])
		return (free(save), NULL);
	i++;
	rest = malloc(ft_strlen(save + i) + 1);
	if (!rest)
	{
		free(save);
		return (NULL);
	}
	j = 0;
	while (save[i])
		rest[j++] = save[i++];
	rest[j] = '\0';
	free(save);
	return (rest);
}

char	*extract_line(char *save)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!save)
		return (NULL);
	len = 0;
	while (save[len] && save[len] != '\n')
		len++;
	if (save[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = save[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_to_save(int fd, char *save)
{
	char	*buf;
	ssize_t	n;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
	{
		free(save);
		return (NULL);
	}
	n = 1;
	while (n > 0 && !ft_strchr(save, '\n'))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
		{
			free(buf);
			free(save);
			return (NULL);
		}
		buf[n] = '\0';
		save = ft_strjoin_free(save, buf);
		if (!save)
		{
			free(buf);
			return (NULL);
		}
	}
	free(buf);
	return (save);
}

char	*get_next_line(int fd)
{
	static char	*save[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save[fd] = read_to_save(fd, save[fd]);
	if (!save[fd])
		return (NULL);
	if (save[fd][0] == '\0')
	{
		free(save[fd]);
		save[fd] = NULL;
		return (save[fd]);
	}
	line = extract_line(save[fd]);
	if (!line)
	{
		free(save[fd]);
		save[fd] = NULL;
		return (NULL);
	}
	save[fd] = del_save(save[fd]);
	return (line);
}

//int	main(void)
//{
//	int		fd;
//	char	*line;
//
//	fd = open("giant_line.txt", O_RDONLY);
//	if (fd < 0)
//	{
//		printf("Error fd");
//		return (1);
//	}
//	line = get_next_line(fd);
//	if (!line)
//		return (0);
//	while (line)
//	{
//		printf("%s", line);
//		free(line);
//		line = get_next_line(fd);
//	}
//	free (line);
//	if ((line = get_next_line(fd)) != NULL)
//		printf("CA RETOURNE PAS NULL C PAS BIEN :(\n");		
//	close (fd);
//	return (0);
//}
