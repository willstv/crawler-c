#ifndef __REQUEST_H__
# define __REQUEST_H__

#include <fcntl.h>
#include <unistd.h>

#include "request_callback.h"
#include "request_error.h"
#include "params.h"
#include "hash.h"
#include "parser.h"
#include "extra.h"
#include "curl/curl.h"

# define PATH_CERT	"./Certificat/cacert.pem"
# define USER_AGENT	"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36)"

typedef enum {
	OPT_STRING,
	OPT_LONG,
	OPT_GENERIC
} opt_type;

struct curl_opt {
	int			option;
	opt_type	type;
	union {
		char	*s;
		long 	l;
		void	*p;
	} value;
};

CURLcode	init(CURL **curl, t_params params);

t_request_error	navigate(CURL *curl, const char *url, char **response);
t_request_error	get_all_tags(CURL *curl, t_params *params, const char *base, const char *url, int depth, t_hashtable *hashtable);
t_request_error	download_images(CURL *curl, t_params params, t_hash *images_table[HASH_SIZE]);

#endif