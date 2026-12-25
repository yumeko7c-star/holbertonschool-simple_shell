#include "shell.h"

/**
 * get_path_env - finds the value of PATH in environ
 *
 * Return: pointer to PATH value string, or NULL if not found
 */
static char *get_path_env(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
		i++;
	}
	return (NULL);
}

/**
 * search_in_path - searches for a command inside PATH directories
 * @path_copy: duplicated PATH string
 * @cmd: the command name
 *
 * Return: full path string if found, or NULL otherwise
 */
static char *search_in_path(char *path_copy, char *cmd)
{
	char *dir, *full_path;
	struct stat st;
	size_t len;

	dir = strtok(path_copy, ":");
	while (dir != NULL)
	{
		len = strlen(dir) + strlen(cmd) + 2;
		full_path = malloc(len);
		if (full_path == NULL)
			return (NULL);
		sprintf(full_path, "%s/%s", dir, cmd);
		if (stat(full_path, &st) == 0)
			return (full_path);
		free(full_path);
		dir = strtok(NULL, ":");
	}
	return (NULL);
}

/**
 * find_command - resolves the full path of a command using PATH
 * @cmd: the command name (e.g., "ls" or "/bin/ls")
 *
 * Return: dynamically allocated full path string, or NULL if not found
 */
char *find_command(char *cmd)
{
	char *path_env, *path_copy, *result;
	struct stat st;

	if (cmd == NULL || cmd[0] == '\0')
		return (NULL);
	if (strchr(cmd, '/') != NULL)
		return (stat(cmd, &st) == 0 ? strdup(cmd) : NULL);
	path_env = get_path_env();
	if (path_env == NULL || path_env[0] == '\0')
		return (NULL);
	path_copy = strdup(path_env);
	if (path_copy == NULL)
		return (NULL);
	result = search_in_path(path_copy, cmd);
	free(path_copy);
	return (result);
}
