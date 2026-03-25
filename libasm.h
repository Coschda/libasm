#ifndef	LIBASM_H
# define LIBASM_H

#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

size_t  ft_strlen(const char *str);
int     ft_strcmp(const char *s1, const char *s2);
char    *ft_strcpy(char *dest, const char *src);
ssize_t	ft_write(int fd, const void *buf, size_t size);
ssize_t	ft_read(int fd, void *buf, size_t size);
char	*ft_strdup(const char *str);

#endif