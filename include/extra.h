#ifndef __EXTRA_H__
# define __EXTRA_H__

#include <stdlib.h>
#include <string.h>
#include "file.h"

char	*strjoin(const char *s1, const char *s2);
char	*format_url(const char *url, const char *value);
char	*format_filename(const char *path, const char *name);

#endif