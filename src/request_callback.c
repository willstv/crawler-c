#include "request_callback.h"

size_t	navigate_callback(void *content, size_t size, size_t nmemb, void *userp)
{
	const size_t total = size * nmemb;
    char **buffer = (char **)userp;

    size_t old_len = *buffer ? strlen(*buffer) : 0;

    char *new_buf = realloc(*buffer, old_len + total + 1);
    if (!new_buf)
        return 0;

    *buffer = new_buf;
    memcpy(*buffer + old_len, content, total);
    (*buffer)[old_len + total] = '\0';

    return total;
}

size_t download_callback(void *content, size_t size, size_t nmemb, void *userp)
{
	size_t	written = 0;
	size_t	total = size * nmemb;
	ssize_t	tmp = 0;

	while (written < total) {
		tmp = write(*(int *)userp, (char *)content + written, total - written);
		if (tmp <= 0)
			return 0;

		written += tmp;
	}
	return written;
}