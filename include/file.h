#ifndef __FILE_H__
# define __FILE_H__

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <sys/types.h>

# define LEN_EXTENSIONS	5

char	*get_filename(const char *link);
bool	directory_exist(const char *path);
bool	create_directory(const char *path);
size_t	write_callback(void *contents, size_t size, size_t nmemb, void *userp);

#endif