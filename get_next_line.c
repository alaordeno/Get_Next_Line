/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaorden <alaorden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:41:33 by alaorden          #+#    #+#             */
/*   Updated: 2026/01/28 18:16:57 by alaorden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

/*
 * Cleans up the static variable 'safe' for the next call.
 * 1. SEARCH: Find the '\n' that separates the line we extracted from the rest.
 * 2. DUPLICATE LEFTOVERS: If '\n' is found, duplicate everything AFTER it 
 * (tmp + 1) into a new string 'update'.
 * 3. EOF CASE: If no '\n', it means we processed the whole file 
 * -> leftovers are NULL.
 * 4. IMPORTANT: Free the OLD 'safe' string to prevent leaks.
 * 5. Return the new 'update' string (which becomes the new 'safe').
 */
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
/*
 * Reads from file and appends data to 'safe' until a newline is found.
 * 1. Init read_bytes to 1 to force entry into the loop.
 * 2. LOOP: Continue while no '\n' is in 'safe' AND we haven't reached EOF.
 * 3. Read into buffer and check for errors (-1).
 * 4. IMPORTANT: Add '\0' at the end of buffer to make it a valid string.
 * 5. JOIN & FREE: Use 'temp' to hold the old 'safe' address,
 *  join it with buffer,
 * then free 'temp' to avoid memory leaks.
 */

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
/*
 * Prepares the static variable 'safe' for reading.
 * 1. INITIALIZATION: If 'safe' is NULL (first call), 
 * allocate 1 byte for '\0' to create a valid empty string.
 * 2. READ & JOIN: Call the function that reads from fd and 
 * appends data to 'safe'.
 */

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

/*
 * Extracts the line (up to '\n') from 'safe' to return it to the user.
 * 1. ERROR CHECK: If 'safe' is empty, return NULL.
 * 2. SEARCH: Look for newline character '\n' using ft_strchr.
 * 3. IF FOUND: Calculate length using pointer arithmetic (ptr - ptr) + 1 
 * to include the '\n'. Copy that segment into 'line' using ft_substr.
 * 4. IF NOT FOUND (EOF): Copy the entire remaining string into 'line'.
 * 5. Return the extracted line.
 */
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
		if (!line)
			free(line);
	}
	else
	{
		len = ft_strlen(safe) + 1;
		line = ft_substr(safe, 0, len);
		if (!line)
			free(line);
	}
	if (!line)
		return (NULL);
	return (line);
}

/*
 * Main function using a STATIC variable ('safe') to store leftovers 
 * between calls.
 * 1. Error checks and Malloc temporary buffer (+1 for null terminator).
 * 2. READ PHASE: Accumulate data from file into 'safe' until a '\n' is found.
 * 3. Free the temporary buffer immediately to avoid leaks.
 * 4. EXTRACT: Copy the specific line to return from 'safe'.
 * 5. UPDATE: Remove the returned line from 'safe', keeping only the
 *  remaining chars.
 */
char	*get_next_line(int fd)
{
	static char	*safe;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	safe = read_fill_buffer(fd, safe, buffer);
	free(buffer);
	if (!safe)
		return (NULL);
	line = extract_line(safe);
	safe = updte_safe(safe);
	return (line);
}

/*
 * Open the file in read-only mode.
 * MAIN LOOP: While GNL returns a non-NULL value (lines exist):
 * 1. Print the retrieved line.
 * 2. IMPORTANT: Free the allocated memory for that line to avoid leaks.
 * Upon completion (GNL returns NULL), close the file.
 */

/*   int	main(void)
{
	int		fd;
	char	*line;

	fd = open("hola.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("Error opening file");
		return (1);
	}
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}   */
