#include "request.h"

static
CURLcode	exec_opt(CURL *curl, struct curl_opt copt[], int length)
{
	CURLcode res = CURLE_OK;
	for (int i = 0; i < length; i++)
	{
		switch (copt[i].type)
		{
			case OPT_STRING:
				res = curl_easy_setopt(curl, copt[i].option, copt[i].value.s);
			break ;
			case OPT_LONG:
				res = curl_easy_setopt(curl, copt[i].option, copt[i].value.l);
			break;
			case OPT_GENERIC:
				res = curl_easy_setopt(curl, copt[i].option, copt[i].value.p);
			break;
		}
		if (res != CURLE_OK)
			break ;
	}
	return res;
}

CURLcode	init(CURL **curl, t_params params)
{
	CURLcode code = curl_global_init(CURL_GLOBAL_DEFAULT);
	if (code != CURLE_OK)
		return code;

	if (!(*curl = curl_easy_init()))
		return CURLE_FAILED_INIT;

	int length = 5;
	struct curl_opt copt[] = {
		{ CURLOPT_URL,				OPT_STRING,	.value.s = params.url },
		{ CURLOPT_CAINFO,			OPT_STRING,	.value.s = PATH_CERT },
		{ CURLOPT_USERAGENT,		OPT_STRING,	.value.s = USER_AGENT },
		{ CURLOPT_FOLLOWLOCATION,	OPT_LONG,	.value.l = 1L },
		{ CURLOPT_MAXREDIRS,		OPT_LONG,	.value.l = 10L },
	};
	
	return exec_opt(*curl, copt, length);
}

t_request_error	navigate(CURL *curl, const char *url, char **response)
{
	int length = 3;
	struct curl_opt copt[] = {
		{ .option = CURLOPT_WRITEFUNCTION,	.type = OPT_GENERIC,	.value.p = navigate_callback },
		{ .option = CURLOPT_WRITEDATA,		.type = OPT_GENERIC,	.value.p = response },
		{ .option = CURLOPT_URL,			.type = OPT_STRING,		.value.s = (char *)url },
	};

	CURLcode code = exec_opt(curl, copt, length);
	if (code != CURLE_OK)
		return REQUEST_CURL;

	code = curl_easy_perform(curl);
	return curl_to_request_error(curl, code);
}

t_request_error get_all_tags(CURL *curl, t_params *params, const char *base, const char *url, int depth, t_hashtable *hashtable)
{
	if (depth > params -> level)
		return REQUEST_OK;

	int h = hash(url);
	if (search_by_value(url, hashtable -> visited[h]))
		return REQUEST_OK;
	
	insert(url, url, hashtable -> visited);
	
	printf("[%s]\n", url);

	char *response = NULL;
	t_request_error err = navigate(curl, url, & response);
	if (err != REQUEST_OK)
		return err;
	if (!response)
		return REQUEST_EMPTY;

	t_hash *current_page[HASH_SIZE] = { 0 };

	find_links(response, params, current_page);
	find_images(response, params, hashtable -> images);
	free(response);
	for (int i = 0; i < HASH_SIZE; i++)
	{
		for (t_hash *cur = current_page[i]; cur; cur = cur -> next)
		{
			//printf("-> [%s]\n", cur -> value);
			char *next_url = format_url(base, cur -> value);
			if (!next_url)
				continue ;
			
			t_request_error err = get_all_tags(curl, params, base, next_url, depth + 1, hashtable);
			//printf("%s|%s\n", request_error_to_str(err), next_url);
			free(next_url);
		}
	}
	delete_hash_table(current_page);
	return REQUEST_OK;
}

static
int	create_file(const char *path, const char *value)
{
	char *filename;

	if (!(filename = format_filename(path, value)))
		return -1;

	int fd;
	if ((fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644)) == -1)
		fprintf(stderr, "Can't open file: [%s]\n", filename);

	free(filename);
	return fd;
}

static
t_request_error	download(CURL *curl, const char *url, int fd)
{
	int length = 3;
	struct curl_opt copt[] = {
		{ .option = CURLOPT_WRITEFUNCTION,	.type = OPT_GENERIC,	.value.p = download_callback },
		{ .option = CURLOPT_WRITEDATA,		.type = OPT_GENERIC,	.value.p = & fd },
		{ .option = CURLOPT_URL,			.type = OPT_STRING,		.value.s = (char *)url },
	};

	CURLcode code = exec_opt(curl, copt, length);
	if (code == CURLE_OK)
		code = curl_easy_perform(curl);

	return curl_to_request_error(curl, code);
}

t_request_error	download_images(CURL *curl, t_params params, t_hash *images_table[HASH_SIZE])
{
	char	*url;
	int		fd;

	if (!create_directory(params.path))
		return REQUEST_IO;

	for (int i = 0; i < HASH_SIZE; i++)
	{
		for (t_hash *current = images_table[i]; current != NULL; current = current -> next)
		{
			if ((fd = create_file(params.path, current -> value)) == -1)
				continue ;

			if (!(url = format_url(params.url, current -> value))) {
				close(fd);
				continue ;
			}

			t_request_error res = download(curl, url, fd);

			free(url);
			close(fd);
			if (res != REQUEST_OK)
				return res;
		}
	}
	return REQUEST_OK;
}