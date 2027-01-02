#include "shell.h"

/**
 * find_next_op - finds the next ;, &&, or || operator in a string
 * @str: string to search
 * @op: pointer to store the operator type (1=';', 2='&&', 3='||', 0=none)
 *
 * Return: pointer to the operator, or NULL if none found
 */
static char *find_next_op(char *str, int *op)
{
	while (*str != '\0')
	{
		if (*str == ';')
		{
			*op = 1;
			return (str);
		}
		if (*str == '&' && *(str + 1) == '&')
		{
			*op = 2;
			return (str);
		}
		if (*str == '|' && *(str + 1) == '|')
		{
			*op = 3;
			return (str);
		}
		str++;
	}
	*op = 0;
	return (NULL);
}

/**
 * run_single_cmd - runs one trimmed command (built-in or external)
 * @cmd: trimmed command string
 * @name: shell program name (argv[0])
 * @count: command line count
 * @status: pointer to current exit status
 *
 * Return: 1 if shell should exit, 0 otherwise
 */
static int run_single_cmd(char *cmd, char *name, unsigned int count,
			  int *status)
{
	int exit_res, limit = 0, ret = 0;
	char *exp = expand_vars(cmd, *status);

	if (exp != NULL)
		cmd = exp;
	exit_res = handle_exit(cmd, name, count, status);
	if (exit_res == 1)
		ret = 1;
	else if (exit_res != 0)
	{
		if (_strcmp(cmd, "env") == 0)
			*status = print_env();
		else if (handle_env_cmd(cmd) == 0)
			*status = 0;
		else if (handle_cd(cmd, name, count, status) == 0)
			;
		else if (handle_alias(cmd, status) == 0)
			;
		else if (*cmd != '\0')
		{
			while (get_alias(cmd) != NULL && limit < 20)
			{
				cmd = get_alias(cmd);
				limit++;
			}
			*status = execute(cmd, name, count);
		}
	}
	free(exp);
	return (ret);
}

/**
 * strip_comments - truncates a line at the start of a shell comment (#)
 * @line: input line to process
 */
static void strip_comments(char *line)
{
	int i = 0;

	if (line == NULL)
		return;
	while (line[i] != '\0')
	{
		if (line[i] == '#' &&
		    (i == 0 || line[i - 1] == ' ' || line[i - 1] == '\t'))
		{
			line[i] = '\0';
			break;
		}
		i++;
	}
}

/**
 * run_line - splits a line by ;, &&, || and executes commands logically
 * @line: full input line
 * @name: shell program name (argv[0])
 * @count: command line count
 * @status: pointer to current exit status
 *
 * Return: 1 if shell should exit, 0 otherwise
 */
int run_line(char *line, char *name, unsigned int count, int *status)
{
	char *cur = line, *pos, *cmd;
	int op = 0, prev_op = 0;
	strip_comments(line);

	while (cur != NULL)
	{
		pos = find_next_op(cur, &op);
		if (pos != NULL)
		{
			*pos = '\0';
			pos += (op == 1) ? 1 : 2;
		}
		if (prev_op == 0 || prev_op == 1 ||
		    (prev_op == 2 && *status == 0) ||
		    (prev_op == 3 && *status != 0))
		{
			cmd = trim(cur);
			if (run_single_cmd(cmd, name, count, status) == 1)
				return (1);
		}
		prev_op = op;
		cur = pos;
	}
	return (0);
}
