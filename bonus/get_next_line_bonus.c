/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaorden <alaorden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 17:56:16 by alaorden          #+#    #+#             */
/*   Updated: 2026/01/28 18:16:51 by alaorden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*updte_safe(char *safe)
{
	char	*tmp;
	char	*update;

	if (!safe)
		return (NULL);
	tmp = ft_strchr(safe, '\n');
	if (tmp)
	{
		update = ft_strdup(tmp + 1);
		if (!update)
		{
			free(update);
			return (NULL);
		}
	}
	else
		update = NULL;
	free(safe);
	return (update);
}

static char	*read_and_join(int fd, char *safe, char *buffer)
{
	ssize_t	read_bytes;
	char	*temp;

	read_bytes = 1;
	while (!ft_strchr(safe, '\n') && read_bytes != 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			free(safe);
			return (NULL);
		}
		buffer[read_bytes] = '\0';
		temp = safe;
		safe = ft_strjoin(temp, buffer);
		free (temp);
		if (!safe)
			return (NULL);
	}
	return (safe);
}

static char	*read_fill_buffer(int fd, char *safe, char *buffer)
{
	if (!safe)
	{
		safe = (char *)malloc(1);
		safe[0] = '\0';
		if (!safe)
			return (NULL);
	}
	safe = read_and_join(fd, safe, buffer);
	return (safe);
}

static char	*extract_line(char *safe)
{
	char	*line;
	char	*new_pos;
	size_t	len;

	if (!safe || *safe == '\0')
		return (NULL);
	new_pos = ft_strchr(safe, '\n');
	if (new_pos)
	{
		len = (size_t)(new_pos - safe) + 1;
		line = ft_substr(safe, 0, len);
	}
	else
	{
		len = ft_strlen(safe) + 1;
		line = ft_substr(safe, 0, len);
	}
	if (!line)
		return (NULL);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*safe[MAX_FD];
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	safe[fd] = read_fill_buffer(fd, safe[fd], buffer);
	free(buffer);
	if (!safe[fd])
		return (free(safe[fd]), NULL);
	line = extract_line(safe[fd]);
	safe[fd] = updte_safe(safe[fd]);
	return (line);
}

/*  int main() 
{
	int fd1 = open("hola1.txt", O_RDONLY);
	int fd2 = open("hola2.txt", O_RDONLY); 

	if (fd1 < 0 || fd2 < 0) 
	{
		perror("Error opening files");
		return (1);
    }
	int	i = 5;
	while (i > 0) 
	{
		char *line1 = get_next_line(fd1);
		char *line2 = get_next_line(fd2);
		if (line1)
		{
			printf("FD1: %s", line1);
			free(line1);
		}
		if (line2)
		{
			printf("FD2: %s", line2);
			free(line2);
		}
		if (!line1 && !line2)
		{
			free(line1);
			free(line2);
		}
		i--;
	}
	close(fd1);
	close(fd2);
	return (0);
}
  */