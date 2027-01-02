#include "shell.h"

/**
 * read_fd_line - reads a single line from a file descriptor
 * @fd: file descriptor to read from
 * @line: pointer to buffer holding the line
 * @size: pointer to buffer capacity
 *
 * Return: number of characters read, or -1 on EOF/error
 */
static ssize_t read_fd_line(int fd, char **line, size_t *size)
{
	size_t len = 0;
	ssize_t n;
	char c, *tmp;

	if (*line == NULL || *size == 0)
	{
		*size = 128;
		*line = malloc(*size);
		if (*line == NULL)
			return (-1);
	}
	while ((n = read(fd, &c, 1)) > 0)
	{
		if (len + 1 >= *size)
		{
			*size *= 2;
			tmp = realloc(*line, *size);
			if (tmp == NULL)
				return (-1);
			*line = tmp;
		}
		(*line)[len++] = c;
		if (c == '\n')
			break;
	}
	if (len == 0 && n <= 0)
		return (-1);
	(*line)[len] = '\0';
	return ((ssize_t)len);
}

/**
 * run_file - executes commands from a file, one line at a time
 * @filename: path to the command file
 * @prog_name: shell program name (argv[0])
 *
 * Return: exit status of last command, or 127 if file cannot be opened
 */
int run_file(char *filename, char *prog_name)
{
	int fd, status = 0;
	char *line = NULL;
	size_t size = 0;
	unsigned int count = 0;

	fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		fprintf(stderr, "%s: 0: Can't open %s\n", prog_name, filename);
		return (127);
	}
	while (read_fd_line(fd, &line, &size) != -1)
	{
		count++;
		if (run_line(line, prog_name, count, &status) == 1)
			break;
	}
	close(fd);
	free(line);
	return (status);
}
