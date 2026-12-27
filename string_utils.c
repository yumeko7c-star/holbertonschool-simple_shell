#include "shell.h"

/**
 * _strlen - returns the length of a string
 * @s: string to measure
 *
 * Return: length of the string
 */
size_t _strlen(const char *s)
{
	size_t len = 0;

	if (s == NULL)
		return (0);
	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * _strcmp - compares two strings
 * @s1: first string
 * @s2: second string
 *
 * Return: 0 if equal, negative or positive difference otherwise
 */
int _strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return (*(const unsigned char *)s1 - *(const unsigned char *)s2);
}

/**
 * _strchr - locates a character in a string
 * @s: string to search
 * @c: character to find
 *
 * Return: pointer to first occurrence of c, or NULL if not found
 */
char *_strchr(const char *s, int c)
{
	while (*s != '\0')
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

/**
 * _strdup - duplicates a string using malloc
 * @s: string to duplicate
 *
 * Return: pointer to duplicated string, or NULL on failure
 */
char *_strdup(const char *s)
{
	char *dup;
	size_t len, i;

	if (s == NULL)
		return (NULL);
	len = _strlen(s);
	dup = malloc(len + 1);
	if (dup == NULL)
		return (NULL);
	for (i = 0; i <= len; i++)
		dup[i] = s[i];
	return (dup);
}
