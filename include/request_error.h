#ifndef __REQUEST_ERROR_H__
# define __REQUEST_ERROR_H__

#include <curl/curl.h>

typedef enum e_request_error
{
	REQUEST_OK = 0,

	REQUEST_IO,

	REQUEST_CURL,

	REQUEST_EMPTY,

	REQUEST_HTTP_400,
	REQUEST_HTTP_401,
	REQUEST_HTTP_403,
	REQUEST_HTTP_404,
	REQUEST_HTTP_429,
	REQUEST_HTTP_500,
	REQUEST_HTTP_OTHERS
} t_request_error;

char	*request_error_to_str(t_request_error e);
t_request_error	curl_to_request_error(CURL *curl, CURLcode code);

#endif