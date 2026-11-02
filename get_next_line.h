#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
//# define BUFFER_SIZE 1
//# define BUFFER_SIZE 10
//# define BUFFER_SIZE 1000000

# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <unistd.h>

char    *get_next_line(int fd);
char    *ft_strchr(const char *s, int c);
char    *ft_strjoin_free(char *stash, char *buf);
size_t    ft_strlen(const char *s);
char    *extract_line(char *stash);
char    *del_save(char *stash);

#endif