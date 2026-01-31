#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

// varie ft

int	str_len(char *s)
{
	int	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*str_dup_range(char *s, int start, int end)
{
	char	*out;
	int		i;

	if (!s || end < start)
		return (NULL);
	out = malloc((end - start) + 1);
	if (!out)
		return (NULL);
	i = 0;
	while (start + i < end)
	{
		out[i] = s[start + i];
		i++;
	}
	out[i] = '\0';
	return (out);
}

int	count_lines_in_string(char *s)
{
	int	i;
	int	n;

	if (!s || !s[0])
		return (0);
	i = 0;
	n = 1;
	while (s[i])
	{
		if (s[i] == '\n')
			n++;
		i++;
	}
	return (n);
}


// leggi file e fai stringa

char	*append_bytes(char *dst, int *dst_len, char *src, int n)
{
	char	*newbuf;
	int		i;

	newbuf = malloc((*dst_len + n) + 1);
	if (!newbuf)
		return (NULL);
	i = 0;
	while (i < *dst_len)
	{
		newbuf[i] = dst[i];
		i++;
	}
	i = 0;
	while (i < n)
	{
		newbuf[*dst_len + i] = src[i];
		i++;
	}
	newbuf[*dst_len + n] = '\0';
	free(dst);
	*dst_len = *dst_len + n;
	return (newbuf);
}

char	*file_to_string(char *path)
{
	int		fd;
	char	tmp[4096];
	char	*buf;
	int		len;
	int		r;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	buf = NULL;
	len = 0;
	r = 1;
	while (r > 0)
	{
		r = (int)read(fd, tmp, 4096);
		if (r < 0)
			return (close(fd), free(buf), NULL);
		if (r > 0)
		{
			buf = append_bytes(buf, &len, tmp, r);
			if (!buf)
				return (close(fd), NULL);
		}
	}
	close(fd);
	if (!buf)
	{
		buf = malloc(1);
		if (!buf)
			return (NULL);
		buf[0] = '\0';
	}
	return (buf);
}

// crea la matrice

void	free_lines_partial(char **lines, int k)
{
	int	i;

	i = 0;
	while (i < k)
	{
		free(lines[i]);
		i++;
	}
	free(lines);
}

char	**string_to_lines(char *s)
{
	char	**lines;
	int		i;
	int		k;
	int		start;
	int		n;

	n = count_lines_in_string(s);
	lines = (char **)malloc(sizeof(char *) * (n + 1));
	if (!lines)
		return (NULL);
	i = 0;
	k = 0;
	start = 0;
	while (s && s[i])
	{
		if (s[i] == '\n')
		{
			lines[k] = str_dup_range(s, start, i);
			if (!lines[k])
				return (free_lines_partial(lines, k), NULL);
			k++;
			start = i + 1;
		}
		i++;
	}
	lines[k] = str_dup_range(s, start, i);
	if (!lines[k])
		return (free_lines_partial(lines, k), NULL);
	lines[k + 1] = NULL;
	return (lines);
}

void	free_lines(char **lines)
{
	int	i;

	if (!lines)
		return ;
	i = 0;
	while (lines[i])
	{
		free(lines[i]);
		i++;
	}
	free(lines);
}
