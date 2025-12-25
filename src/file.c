#include "file.h"

bool	directory_exist(const char *path)
{
	struct stat st;

    return stat(path, & st) != -1;
}

bool	create_directory(const char *path)
{
	if (directory_exist(path))
		return true;

	return mkdir(path, 0755) != -1;
}

static
char	*set_filename(const char *begin, const char *end)
{
	size_t	len = end - begin;
	char	*res = malloc(len + 1);

	int i = 0;
	for (; begin + i < end; i++)
		res[i] = begin[i];

	res[i] = '\0';
	return res;
}

char	*get_filename(const char *link)
{
	static const char *const extensions[LEN_EXTENSIONS] = {
		".jpg", ".jpeg", ".png", ".gif", ".bmp"
	};

	char *p;
	for (int i = 0; i < LEN_EXTENSIONS; i++)
	{
		if ((p = strstr(link, extensions[i])) != NULL)
		{
			char *end = p + strlen(extensions[i]);
			while (--p >= link && *p != '/')
				;
			return set_filename(*p ? p + 1 : p, end);
		}
	}
	return NULL;
}