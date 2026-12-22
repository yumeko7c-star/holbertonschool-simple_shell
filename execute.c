#include "shell.h"

/**
 * execute - run a command in a child process
 * @command: full path of the program
 * @name: name of the shell, used in error messages
 */
void execute(char *command, char *name)
{
	pid_t pid;
	char *args[2];

	args[0] = command;
	args[1] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return;
	}
	if (pid == 0)
	{
		execve(command, args, environ);
		perror(name);
		_exit(127);
	}
	if (waitpid(pid, NULL, 0) == -1)
		perror(name);
}
