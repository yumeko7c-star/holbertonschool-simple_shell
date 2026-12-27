#include "shell.h"

static char *env_allocs[1024];
static int env_alloc_count;
static char **custom_environ;

/**
 * free_env_mem - frees all memory allocated by _setenv
 */
void free_env_mem(void)
{
	int i;

	for (i = 0; i < env_alloc_count; i++)
		free(env_allocs[i]);
	env_alloc_count = 0;
	if (custom_environ != NULL)
	{
		free(custom_environ);
		custom_environ = NULL;
	}
}

/**
 * _strncmp - compares up to n characters of two strings
 * @s1: first string
 * @s2: second string
 * @n: max number of bytes to compare
 *
 * Return: 0 if equal, difference otherwise
 */
static int _strncmp(const char *s1, const char *s2, size_t n)
{
	size_t i = 0;

	while (i < n && s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/**
 * _setenv - sets or updates an environment variable
 * @name: variable name
 * @value: variable value
 *
 * Return: 0 on success, -1 on failure
 */
int _setenv(const char *name, const char *value)
{
	size_t name_len, val_len, count = 0, i;
	char *new_var, **new_env;

	if (!name || !value || name[0] == '\0' || _strchr(name, '=') != NULL)
		return (-1);
	name_len = _strlen(name);
	val_len = _strlen(value);
	new_var = malloc(name_len + val_len + 2);
	if (!new_var)
		return (-1);
	sprintf(new_var, "%s=%s", name, value);
	if (env_alloc_count < 1024)
		env_allocs[env_alloc_count++] = new_var;
	while (environ && environ[count])
	{
		if (_strncmp(environ[count], name, name_len) == 0 &&
		    environ[count][name_len] == '=')
		{
			environ[count] = new_var;
			return (0);
		}
		count++;
	}
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return (-1);
	for (i = 0; i < count; i++)
		new_env[i] = environ[i];
	new_env[count] = new_var;
	new_env[count + 1] = NULL;
	free(custom_environ);
	custom_environ = new_env;
	environ = new_env;
	return (0);
}

/**
 * _unsetenv - removes an environment variable
 * @name: variable name to remove
 *
 * Return: 0 on success, -1 on failure
 */
int _unsetenv(const char *name)
{
	size_t name_len, i = 0, j;

	if (!name || name[0] == '\0' || _strchr(name, '=') != NULL || !environ)
		return (-1);
	name_len = _strlen(name);
	while (environ[i])
	{
		if (_strncmp(environ[i], name, name_len) == 0 &&
		    environ[i][name_len] == '=')
		{
			for (j = i; environ[j]; j++)
				environ[j] = environ[j + 1];
			return (0);
		}
		i++;
	}
	return (0);
}

/**
 * handle_env_cmd - parses and runs setenv or unsetenv built-in commands
 * @cmd: trimmed command string
 *
 * Return: 0 if handled, -1 if not a setenv/unsetenv command
 */
int handle_env_cmd(char *cmd)
{
	char *tok, *name, *val, *copy;

	if (_strncmp(cmd, "setenv", 6) == 0 &&
	    (cmd[6] == '\0' || cmd[6] == ' ' || cmd[6] == '\t'))
	{
		copy = _strdup(cmd);
		if (!copy)
			return (0);
		tok = _strtok(copy, " \t");
		name = _strtok(NULL, " \t");
		val = _strtok(NULL, " \t");
		if (tok && name && val)
			_setenv(name, val);
		else
			fprintf(stderr, "setenv: Usage: setenv VARIABLE VALUE\n");
		free(copy);
		return (0);
	}
	if (_strncmp(cmd, "unsetenv", 8) == 0 &&
	    (cmd[8] == '\0' || cmd[8] == ' ' || cmd[8] == '\t'))
	{
		copy = _strdup(cmd);
		if (!copy)
			return (0);
		tok = _strtok(copy, " \t");
		name = _strtok(NULL, " \t");
		if (tok && name)
			_unsetenv(name);
		else
			fprintf(stderr, "unsetenv: Usage: unsetenv VARIABLE\n");
		free(copy);
		return (0);
	}
	return (-1);
}
