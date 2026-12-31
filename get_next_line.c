/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shoubakiii <shoubakiii@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:53:05 by shoubakiii        #+#    #+#             */
/*   Updated: 2026/12/31 02:53:08 by shoubakiii       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	reserve_buffer(t_gnl_buffer *buf)
{
	char	*temp;
	size_t	capacity;
	size_t	i;

	if (buf->capacity - buf->len > (size_t)BUFFER_SIZE)
		return (1);
	capacity = buf->capacity * 2;
	if (capacity < buf->len + (size_t)BUFFER_SIZE + 1)
		capacity = buf->len + (size_t)BUFFER_SIZE + 1;
	temp = malloc(capacity);
	if (!temp)
		return (0);
	i = 0;
	while (i < buf->len)
	{
		temp[i] = buf->data[i];
		i++;
	}
	temp[i] = '\0';
	free(buf->data);
	buf->data = temp;
	buf->capacity = capacity;
	return (1);
}

static char	*read_to_stash(int fd, char *stash)
{
	t_gnl_buffer	buf;
	ssize_t			byte_r;
	size_t			start;

	buf.data = stash;
	buf.len = ft_strlen(stash);
	buf.capacity = buf.len + 1;
	start = 0;
	while (!buf.data || !ft_strchr(buf.data + start, '\n'))
	{
		if (!reserve_buffer(&buf))
			return (free(buf.data), NULL);
		start = buf.len;
		byte_r = read(fd, buf.data + buf.len, BUFFER_SIZE);
		if (byte_r < 0)
			return (free(buf.data), NULL);
		if (byte_r == 0)
			break ;
		buf.len += byte_r;
		buf.data[buf.len] = '\0';
	}
	if (!buf.len)
		return (free(buf.data), NULL);
	return (buf.data);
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
