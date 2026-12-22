# Simple Shell

A simple UNIX command line interpreter written in C.

## Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
($) /bin/ls
($) exit
```

Non-interactive mode:

```
$ echo "/bin/ls" | ./hsh
```

## Features

- Displays a prompt and waits for a command
- Executes commands
- Handles end of file (Ctrl+D)

## Authors

See the AUTHORS file.
