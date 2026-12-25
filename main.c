#include "shell.h"

/**
 * trim - remove spaces around a command
 * @str: the line to clean
 *
 * Return: pointer to the first character of the command.
 */
static char *trim(char *str)
{
	char *end;

	while (*str == ' ' || *str == '\t')
		str++;
	end = str + strlen(str);
	while (end > str && strchr(" \t\n", end[-1]))
		end--;
	*end = '\0';
	return (str);
}

/**
 * print_env - prints the current environment variables
 *
 * Return: Always 0.
 */
static int print_env(void)
{
	int i = 0;

	if (environ == NULL)
		return (0);
	while (environ[i] != NULL)
	{
		printf("%s\n", environ[i]);
		i++;
	}
	return (0);
}

/**
 * main - run a simple shell
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: Always 0.
 */
int main(int argc, char **argv)
{
	char *line = NULL, *command;
	size_t size = 0;
	unsigned int count = 0;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		if (getline(&line, &size, stdin) == -1)
			break;
		count++;
		command = trim(line);
		if (strcmp(command, "exit") == 0)
			break;
		else if (strcmp(command, "env") == 0)
			status = print_env();
		else if (*command != '\0')
			status = execute(command, argv[0], count);
	}
	if (isatty(STDIN_FILENO))
		printf("\n");
	free(line);
	return (status);
}
