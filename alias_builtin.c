#include "shell.h"

static alias_t *aliases;

/**
 * free_aliases - frees all allocated aliases on exit
 */
void free_aliases(void)
{
	alias_t *tmp;

	while (aliases != NULL)
	{
		tmp = aliases->next;
		free(aliases->name);
		free(aliases->value);
		free(aliases);
		aliases = tmp;
	}
}

/**
 * set_alias - adds or updates an alias entry
 * @name: alias name
 * @value: alias value
 */
static void set_alias(char *name, char *value)
{
	alias_t *cur = aliases, *new_node;
	size_t len = _strlen(value);
	char *val_copy;

	if (len >= 2 && ((value[0] == '\'' && value[len - 1] == '\'') ||
			 (value[0] == '"' && value[len - 1] == '"')))
	{
		value[len - 1] = '\0';
		value++;
	}
	val_copy = _strdup(value);
	if (!val_copy)
		return;
	while (cur != NULL)
	{
		if (_strcmp(cur->name, name) == 0)
		{
			free(cur->value);
			cur->value = val_copy;
			return;
		}
		if (cur->next == NULL)
			break;
		cur = cur->next;
	}
	new_node = malloc(sizeof(alias_t));
	if (!new_node)
	{
		free(val_copy);
		return;
	}
	new_node->name = _strdup(name);
	new_node->value = val_copy;
	new_node->next = NULL;
	if (cur == NULL)
		aliases = new_node;
	else
		cur->next = new_node;
}

/**
 * print_alias - prints a specific alias or all aliases if name is NULL
 * @name: alias name to print, or NULL for all
 *
 * Return: 0 on success, 1 if named alias not found
 */
static int print_alias(char *name)
{
	alias_t *cur = aliases;

	if (name == NULL)
	{
		while (cur != NULL)
		{
			printf("%s='%s'\n", cur->name, cur->value);
			cur = cur->next;
		}
		return (0);
	}
	while (cur != NULL)
	{
		if (_strcmp(cur->name, name) == 0)
		{
			printf("%s='%s'\n", cur->name, cur->value);
			return (0);
		}
		cur = cur->next;
	}
	fprintf(stderr, "alias: %s: not found\n", name);
	return (1);
}

/**
 * get_alias - returns the value of an alias if it exists
 * @name: alias name to look up
 *
 * Return: alias value string, or NULL if not found
 */
char *get_alias(char *name)
{
	alias_t *cur = aliases;

	while (cur != NULL)
	{
		if (_strcmp(cur->name, name) == 0)
			return (cur->value);
		cur = cur->next;
	}
	return (NULL);
}

/**
 * handle_alias - parses and runs the alias built-in command
 * @cmd: trimmed command string
 * @status: pointer to current exit status
 *
 * Return: 0 if handled as an alias command, -1 otherwise
 */
int handle_alias(char *cmd, int *status)
{
	char *copy, *tok, *eq;

	if (cmd[0] != 'a' || cmd[1] != 'l' || cmd[2] != 'i' ||
	    cmd[3] != 'a' || cmd[4] != 's' ||
	    (cmd[5] != '\0' && cmd[5] != ' ' && cmd[5] != '\t'))
		return (-1);
	copy = _strdup(cmd);
	if (!copy)
		return (0);
	tok = _strtok(copy, " \t");
	tok = _strtok(NULL, " \t");
	*status = 0;
	if (tok == NULL)
	{
		print_alias(NULL);
		free(copy);
		return (0);
	}
	while (tok != NULL)
	{
		eq = _strchr(tok, '=');
		if (eq != NULL)
		{
			*eq = '\0';
			set_alias(tok, eq + 1);
		}
		else if (print_alias(tok) != 0)
			*status = 1;
		tok = _strtok(NULL, " \t");
	}
	free(copy);
	return (0);
}
