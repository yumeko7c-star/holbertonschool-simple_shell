#include "shell.h"

/**
 * get_env_val - gets the value of an environment variable from environ
 * @name: variable name
 *
 * Return: pointer to value string, or NULL if not found
 */
static char *get_env_val(const char *name)
{
	size_t len, i = 0;

	if (!name || !environ)
		return (NULL);
	len = _strlen(name);
	while (environ[i] != NULL)
	{
		size_t j = 0;

		while (j < len && environ[i][j] == name[j])
			j++;
		if (j == len && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * num_to_str - converts a non-negative integer to a string buffer
 * @n: integer value
 * @buf: destination buffer (at least 16 bytes)
 *
 * Return: pointer to buf
 */
static char *num_to_str(int n, char *buf)
{
	char tmp[16];
	int i = 0, j = 0;

	if (n == 0)
	{
		buf[0] = '0';
		buf[1] = '\0';
		return (buf);
	}
	while (n > 0 && i < 15)
	{
		tmp[i++] = (n % 10) + '0';
		n /= 10;
	}
	while (i > 0)
		buf[j++] = tmp[--i];
	buf[j] = '\0';
	return (buf);
}

/**
 * append_str - appends a string to a dynamically allocated buffer
 * @res: existing allocated buffer (can be NULL)
 * @add: string to append
 *
 * Return: new allocated buffer, or NULL on failure
 */
static char *append_str(char *res, const char *add)
{
	size_t l1 = res ? _strlen(res) : 0, l2 = add ? _strlen(add) : 0, i;
	char *new_s = malloc(l1 + l2 + 1);

	if (!new_s)
	{
		free(res);
		return (NULL);
	}
	for (i = 0; i < l1; i++)
		new_s[i] = res[i];
	for (i = 0; i < l2; i++)
		new_s[l1 + i] = add[i];
	new_s[l1 + l2] = '\0';
	free(res);
	return (new_s);
}

/**
 * expand_vars - expands $?, $$, and $ENV_VAR inside a command string
 * @cmd: input command string
 * @status: last exit status
 *
 * Return: newly allocated expanded string (caller must free)
 */
char *expand_vars(char *cmd, int status)
{
	char *res = NULL, buf[16], name[256], ch[2] = {0, 0};
	size_t i = 0, j;

	while (cmd[i] != '\0')
	{
		if (cmd[i] == '$' && cmd[i + 1] == '?')
		{
			res = append_str(res, num_to_str(status, buf));
			i += 2;
		}
		else if (cmd[i] == '$' && cmd[i + 1] == '$')
		{
			res = append_str(res, num_to_str((int)getpid(), buf));
			i += 2;
		}
		else if (cmd[i] == '$' && ((cmd[i + 1] >= 'A' && cmd[i + 1] <= 'Z') ||
			 (cmd[i + 1] >= 'a' && cmd[i + 1] <= 'z') || cmd[i + 1] == '_'))
		{
			i++;
			j = 0;
			while (((cmd[i] >= 'A' && cmd[i] <= 'Z') ||
				(cmd[i] >= 'a' && cmd[i] <= 'z') ||
				(cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '_') && j < 255)
				name[j++] = cmd[i++];
			name[j] = '\0';
			res = append_str(res, get_env_val(name) ? get_env_val(name) : "");
		}
		else
		{
			ch[0] = cmd[i++];
			res = append_str(res, ch);
		}
	}
	return (res ? res : _strdup(""));
}
