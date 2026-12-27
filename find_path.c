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
 * is_executable - checks if a path exists, is not a directory, and is exec
 * @path: full path to check
 *
 * Return: 1 if executable, 0 otherwise
 */
static int is_executable(char *path)
{
	struct stat st;

	if (stat(path, &st) == 0 && !S_ISDIR(st.st_mode))
	{
		if (access(path, X_OK) == 0)
			return (1);
	}
	return (0);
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
	size_t len;

	dir = _strtok(path_copy, ":");
	while (dir != NULL)
	{
		len = _strlen(dir) + _strlen(cmd) + 2;
		full_path = malloc(len);
		if (full_path == NULL)
			return (NULL);
		sprintf(full_path, "%s/%s", dir, cmd);
		if (is_executable(full_path))
			return (full_path);
		free(full_path);
		dir = _strtok(NULL, ":");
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

	if (cmd == NULL || cmd[0] == '\0')
		return (NULL);
	if (_strchr(cmd, '/') != NULL)
		return (is_executable(cmd) ? _strdup(cmd) : NULL);
	path_env = get_path_env();
	if (path_env == NULL || path_env[0] == '\0')
		return (NULL);
	path_copy = _strdup(path_env);
	if (path_copy == NULL)
		return (NULL);
	result = search_in_path(path_copy, cmd);
	free(path_copy);
	return (result);
}
