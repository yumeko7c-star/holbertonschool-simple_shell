#include "shell.h"

#define READ_BUF_SIZE 1024

/**
 * append_char - appends a character to the dynamically allocated line buffer
 * @lineptr: pointer to the line buffer
 * @n: pointer to the allocated size of the buffer
 * @len: current length of the line
 * @c: character to append
 *
 * Return: 0 on success, -1 on allocation failure
 */
static int append_char(char **lineptr, size_t *n, size_t len, char c)
{
	char *new_buf;
	size_t new_size, i;

	if (*lineptr == NULL || len + 1 >= *n)
	{
		new_size = (*n == 0) ? 128 : (*n * 2);
		new_buf = malloc(new_size);
		if (new_buf == NULL)
			return (-1);
		for (i = 0; i < len; i++)
			new_buf[i] = (*lineptr)[i];
		free(*lineptr);
		*lineptr = new_buf;
		*n = new_size;
	}
	(*lineptr)[len] = c;
	return (0);
}

/**
 * _getline - reads an entire line from stdin using a static buffer
 * @lineptr: pointer to buffer storing the read line
 * @n: pointer to size of the allocated buffer
 *
 * Return: number of characters read, or -1 on EOF or error
 */
ssize_t _getline(char **lineptr, size_t *n)
{
	static char buf[READ_BUF_SIZE];
	static ssize_t buf_pos, buf_size;
	size_t len = 0;
	char c;

	if (lineptr == NULL || n == NULL)
		return (-1);
	while (1)
	{
		if (buf_pos >= buf_size)
		{
			buf_size = read(STDIN_FILENO, buf, READ_BUF_SIZE);
			buf_pos = 0;
			if (buf_size <= 0)
				break;
		}
		c = buf[buf_pos++];
		if (append_char(lineptr, n, len, c) == -1)
			return (-1);
		len++;
		if (c == '\n')
			break;
	}
	if (len == 0)
		return (-1);
	(*lineptr)[len] = '\0';
	return ((ssize_t)len);
}
