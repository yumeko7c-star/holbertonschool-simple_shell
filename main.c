#include "shell.h"

/**
 * trim - removes leading and trailing whitespace from a string
 * @str: string to trim
 *
 * Return: pointer to the trimmed string
 */
static char *trim(char *str)
{
	char *end;

	while (*str == ' ' || *str == '\t' || *str == '\n')
		str++;
	if (*str == '\0')
		return (str);
	end = str + _strlen(str) - 1;
	while (end > str && (*end == ' ' || *end == '\t' || *end == '\n'))
		end--;
	*(end + 1) = '\0';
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
 * handle_exit - handles the exit built-in with an optional status argument
 * @cmd: full command string
 * @name: shell program name (argv[0])
 * @count: current command line count
 * @status: pointer to the current exit status
 *
 * Return: 1 to exit, 0 to continue (illegal number), -1 if not exit command
 */
static int handle_exit(char *cmd, char *name, unsigned int count, int *status)
{
	char *arg;
	int i = 0, val = 0;

	if (_strcmp(cmd, "exit") == 0)
		return (1);
	if (cmd[0] != 'e' || cmd[1] != 'x' || cmd[2] != 'i' || cmd[3] != 't' ||
	    (cmd[4] != ' ' && cmd[4] != '\t'))
		return (-1);
	arg = trim(cmd + 4);
	if (*arg == '\0')
		return (1);
	while (arg[i] != '\0')
	{
		if (arg[i] < '0' || arg[i] > '9')
		{
			fprintf(stderr, "%s: %u: exit: Illegal number: %s\n",
				name, count, arg);
			*status = 2;
			return (0);
		}
		val = val * 10 + (arg[i] - '0');
		i++;
	}
	*status = val % 256;
	return (1);
}

/**
 * main - entry point for the simple shell
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: exit status of the last executed command
 */
int main(int argc, char **argv)
{
	char *line = NULL, *command;
	size_t size = 0;
	unsigned int count = 0;
	int status = 0, exit_res;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		if (_getline(&line, &size) == -1)
			break;
		count++;
		command = trim(line);
		exit_res = handle_exit(command, argv[0], count, &status);
		if (exit_res == 1)
			break;
		else if (exit_res == 0)
			continue;
		else if (_strcmp(command, "env") == 0)
			status = print_env();
		else if (handle_env_cmd(command) == 0)
			status = 0;
		else if (handle_cd(command, argv[0], count, &status) == 0)
			continue;
		else if (*command != '\0')
			status = execute(command, argv[0], count);
	}
	if (isatty(STDIN_FILENO))
		printf("\n");
	free(line);
	free_env_mem();
	return (status);
}
