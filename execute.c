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
	int i = 0;

	args[0] = strtok(command, " \t");
	while (args[i] != NULL && i < 63)
	{
		i++;
		args[i] = strtok(NULL, " \t");
	}
	args[63] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return;
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		perror(name);
		_exit(127);
	}
	if (waitpid(pid, NULL, 0) == -1)
		perror(name);
}
