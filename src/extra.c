#include "extra.h"

char	*strjoin(const char *s1, const char *s2)
{
	size_t	total = strlen(s1) + strlen(s2);
	char	*res = malloc(total + 1);

	if (res) {
		strcpy(res, s1);
		strcat(res, s2);
	}
	return res;
}

char	*format_url(const char *url, const char *value)
{
    if (strstr(value, "http://") || strstr(value, "https://"))
		return strdup(value);

	while (*value == '/')
		value++;

	size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '/')
        return strjoin(url, value);

    char *tmp = strjoin(url, "/");
    char *furl = strjoin(tmp, value);
    free(tmp);
    return furl;
}

char	*format_filename(const char *path, const char *name)
{
	char	*res = NULL;
	char	*filename = get_filename(name);

	if (filename) {
		if (path[strlen(path) - 1] == '/')
			res = strjoin(path, filename);
		else
		{
			char *tmp = strjoin(path, "/");
			if (tmp) {
				res = strjoin(tmp, filename);
				free(tmp);
			}
		}
		free(filename);
	}
	return res;
}