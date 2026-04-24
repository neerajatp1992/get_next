#include "get_next_line.h"

static char	*join_and_free(char *s1, char *s2)
{
	char	*res;

	res = ft_strjoin(s1, s2);
	return (res);
}

static char	*read_until_newline(int fd, char *temp_mem)
{
	char	*buffer;
	char	*tmp;
	int		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(temp_mem, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), free(temp_mem), NULL);
		buffer[bytes] = '\0';
		tmp = join_and_free(temp_mem, buffer);
		if (!tmp)
			return (free(buffer), NULL);
		temp_mem = tmp;
	}
	free(buffer);
	return (temp_mem);
}

static char	*extract_line(char *temp_mem)
{
	int		i;

	i = 0;
	if (!temp_mem || !temp_mem[0])
		return (NULL);
	while (temp_mem[i] && temp_mem[i] != '\n')
		i++;
	if (temp_mem[i] == '\n')
		return (ft_substr(temp_mem, 0, i + 1));
	return (ft_substr(temp_mem, 0, i));
}

static char	*update_temp_mem(char *temp_mem)
{
	int		i;
	char	*new;

	i = 0;
	while (temp_mem[i] && temp_mem[i] != '\n')
		i++;
	if (!temp_mem[i])
		return (free(temp_mem), NULL);
	new = ft_substr(temp_mem, i + 1, ft_strlen(temp_mem) - i - 1);
	free(temp_mem);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*temp_mem;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, 0, 0) < 0)
		return (NULL);
	temp_mem = read_until_newline(fd, temp_mem);
	if (!temp_mem)
		return (NULL);
	line = extract_line(temp_mem);
	temp_mem = update_temp_mem(temp_mem);
	return (line);
}	