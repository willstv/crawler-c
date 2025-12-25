#include "request_error.h"

char	*request_error_to_str(t_request_error e)
{
	switch (e)
	{
		case REQUEST_OK:			return "OK";
		case REQUEST_IO:			return "I/O error";
		case REQUEST_CURL:			return "CURL error";
		case REQUEST_EMPTY:			return "Empty response";
		case REQUEST_HTTP_400:		return "HTTP 400 Bad Request";
		case REQUEST_HTTP_401:		return "HTTP 401 Unauthorized";
		case REQUEST_HTTP_403:		return "HTTP 403 Forbidden";
		case REQUEST_HTTP_404:		return "HTTP 404 Not Found";
		case REQUEST_HTTP_429:		return "HTTP 429 Too Many Requests";
		case REQUEST_HTTP_500:		return "HTTP 500 Internal Server Error";
		case REQUEST_HTTP_OTHERS:	return "HTTP error";
		default:					return "Unknown error";
	}
}

t_request_error	curl_to_request_error(CURL *curl, CURLcode code)
{
	if (code != CURLE_OK)
		return REQUEST_CURL;

	long http_code;
	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, & http_code);

	if (http_code >= 200 && http_code < 300)
		return REQUEST_OK;

	switch (http_code)
	{
		case 400:	return REQUEST_HTTP_400;
		case 401:	return REQUEST_HTTP_401;
		case 403:	return REQUEST_HTTP_403;
		case 404:	return REQUEST_HTTP_404;
		case 429:	return REQUEST_HTTP_429;
		case 500:	return REQUEST_HTTP_500;
		default:	return REQUEST_HTTP_OTHERS;
	}
}