#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

int execute(char *command, char *name, unsigned int count);
int handle_cd(char *cmd, char *name, unsigned int count, int *status);
char *find_command(char *cmd);
ssize_t _getline(char **lineptr, size_t *n);
size_t _strlen(const char *s);
int _strcmp(const char *s1, const char *s2);
char *_strchr(const char *s, int c);
char *_strdup(const char *s);
char *_strtok(char *str, const char *delim);
int _setenv(const char *name, const char *value);
int _unsetenv(const char *name);
int handle_env_cmd(char *cmd);
void free_env_mem(void);
char *trim(char *str);
int print_env(void);
int handle_exit(char *cmd, char *name, unsigned int count, int *status);
int run_line(char *line, char *name, unsigned int count, int *status);

/**
 * struct alias_s - linked list node for shell aliases
 * @name: alias name
 * @value: alias value
 * @next: pointer to next alias node
 */
typedef struct alias_s
{
	char *name;
	char *value;
	struct alias_s *next;
} alias_t;

void free_aliases(void);
char *get_alias(char *name);
int handle_alias(char *cmd, int *status);
char *expand_vars(char *cmd, int status);
int run_file(char *filename, char *prog_name);

#endif /* SHELL_H */
