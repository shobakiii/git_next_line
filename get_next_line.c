
#include "get_next_line.h"

static char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	char	*temp;
	ssize_t	byte_r;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stash), NULL);
	if (!stash)
	{
		stash = ft_strdup("");
		if (!stash)
			return (free(buffer), NULL);
	}
	byte_r = 1;
	while (!ft_strchr(stash, '\n') && byte_r > 0)
	{
		byte_r = read(fd, buffer, BUFFER_SIZE);
		if (byte_r < 0)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		buffer[byte_r] = '\0';
		if (byte_r > 0)
		{
			temp = ft_strjoin(stash, buffer);
			if (!temp)
			{
				free(buffer);
				free(stash);
				return (NULL);
			}
			free(stash);
			stash = temp;
		}
	}
	free(buffer);
	if (!stash[0])
		return (free(stash), NULL);
	return (stash);
}

static char	*get_line(char *stash)
{
	char	*line;
	size_t	len;

	if (!stash || !stash[0])
		return (NULL);
	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = ft_substr(stash, 0, len);
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*new_stash;
	size_t	start;

	start = 0;
	while (stash[start] && stash[start] != '\n')
		start++;
	if (!stash[start])
		return (free(stash), NULL);
	new_stash = ft_substr(stash, start + 1,
			ft_strlen(stash) - start - 1);
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = get_line(stash);
	if (!line)
		return (free(stash), stash = NULL, NULL);
	stash = update_stash(stash);
	return (line);
}
