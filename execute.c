#include "shell.h"

/**
 * execute - run a command in a child process
 * @command: the command line, with its arguments
 * @name: name of the shell, used in error messages
 */
void execute(char *command, char *name)
{
	pid_t pid;
	char *args[64];
	char *full_path;
	int i = 0;

	args[0] = strtok(command, " \t");
	if (args[0] == NULL)
		return;
	while (args[i] != NULL && i < 63)
	{
		i++;
		args[i] = strtok(NULL, " \t");
	}
	args[63] = NULL;

	full_path = find_command(args[0]);
	if (full_path == NULL)
	{
		fprintf(stderr, "%s: 1: %s: not found\n", name, args[0]);
		return;
	}

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(full_path);
		return;
	}
	if (pid == 0)
	{
		execve(full_path, args, environ);
		perror(name);
		free(full_path);
		_exit(127);
	}
	if (waitpid(pid, NULL, 0) == -1)
		perror(name);
	free(full_path);
}
