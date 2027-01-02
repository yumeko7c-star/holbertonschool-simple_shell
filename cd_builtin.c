#include "shell.h"

/**
 * _getenv - gets the value of an environment variable from environ
 * @name: variable name
 *
 * Return: pointer to the value string, or NULL if not found
 */
static char *_getenv(const char *name)
{
	size_t len, i = 0;

	if (!name || !environ)
		return (NULL);
	len = _strlen(name);
	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * change_dir - changes directory and updates OLDPWD and PWD
 * @target: target directory path
 * @name: shell program name (argv[0])
 * @count: current command line count
 * @print_path: 1 if new path should be printed (for cd -), 0 otherwise
 *
 * Return: 0 on success, 2 on error
 */
static int change_dir(char *target, char *name, unsigned int count,
		      int print_path)
{
	char old_pwd[1024], new_pwd[1024];

	if (getcwd(old_pwd, sizeof(old_pwd)) == NULL)
		old_pwd[0] = '\0';
	if (chdir(target) != 0)
	{
		fprintf(stderr, "%s: %u: cd: can't cd to %s\n",
			name, count, target);
		return (2);
	}
	if (getcwd(new_pwd, sizeof(new_pwd)) != NULL)
	{
		if (old_pwd[0] != '\0')
			_setenv("OLDPWD", old_pwd);
		_setenv("PWD", new_pwd);
		if (print_path)
			printf("%s\n", new_pwd);
	}
	return (0);
}

/**
 * handle_cd - handles the cd built-in command
 * @cmd: trimmed command string
 * @name: shell program name (argv[0])
 * @count: current command line count
 * @status: pointer to current exit status
 *
 * Return: 0 if handled as a cd command, -1 otherwise
 */
int handle_cd(char *cmd, char *name, unsigned int count, int *status)
{
	char *arg, *target;
	int print_path = 0;

	if (cmd[0] != 'c' || cmd[1] != 'd' ||
	    (cmd[2] != '\0' && cmd[2] != ' ' && cmd[2] != '\t'))
		return (-1);
	arg = cmd + 2;
	while (*arg == ' ' || *arg == '\t')
		arg++;
	if (*arg == '\0')
	{
		target = _getenv("HOME");
		if (!target)
		{
			*status = 0;
			return (0);
		}
	}
	else if (_strcmp(arg, "-") == 0)
	{
		target = _getenv("OLDPWD");
		if (!target)
		{
			target = _getenv("PWD");
			if (!target)
				return (0);
		}
		print_path = 1;
	}
	else
	{
		target = arg;
	}
	*status = change_dir(target, name, count, print_path);
	return (0);
}
