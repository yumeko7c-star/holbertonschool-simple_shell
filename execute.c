#include "shell.h"

/**
 * execute - run a command in a child process
 * @command: the command line, with its arguments
 * @name: name of the shell, used in error messages
 * @count: line/command counter for error messages
 *
 * Return: exit status of the command
 */
int execute(char *command, char *name, unsigned int count)
{
	pid_t pid;
	char *args[64];
	char *full_path;
	int i = 0, status = 0;

	args[0] = _strtok(command, " \t");
	if (args[0] == NULL)
		return (0);
	while (args[i] != NULL && i < 63)
	{
		i++;
		args[i] = _strtok(NULL, " \t");
	}
	args[63] = NULL;
	full_path = find_command(args[0]);
	if (full_path == NULL)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(full_path);
		return (1);
	}
	if (pid == 0)
	{
		execve(full_path, args, environ);
		perror(name);
		free(full_path);
		_exit(127);
	}
	waitpid(pid, &status, 0);
	free(full_path);
	return (WIFEXITED(status) ? WEXITSTATUS(status) : 0);
}
