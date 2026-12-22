#include "shell.h"

/**
 * main - display a prompt and read lines until end of file
 *
 * Return: Always 0.
 */
int main(void)
{
	char *line = NULL;
	size_t size = 0;

	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		if (getline(&line, &size, stdin) == -1)
			break;
	}
	free(line);
	return (0);
}
