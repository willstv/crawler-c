#ifndef __REQUEST_CALLBACK_H__
# define __REQUEST_CALLBACK_H__

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

size_t	navigate_callback(void *content, size_t size, size_t nmemb, void *userp);
size_t	download_callback(void *content, size_t size, size_t nmemb, void *userp);

#endif