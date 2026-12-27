#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

int execute(char *command, char *name, unsigned int count);
char *find_command(char *cmd);
ssize_t _getline(char **lineptr, size_t *n);

#endif /* SHELL_H */
