#include "parser.h"

static
void	extract_link(char *buffer, const char *location, t_params *params, t_hash *hash_table[HASH_SIZE])
{
	char	*buff	= buffer;
	char	*find	= strstr(buff, location);

	char *begin, *end, c;
	while (find != NULL)
	{
		if (!(begin = strchr(find, '"') + 1))
			return ;

		if (!(end = strchr(begin, '"')))
			return ;

		c = begin[end - begin];
		begin[end - begin] = '\0';
		if (is_same_domain(params -> url, begin))
		{
			if (!search_by_value(begin, search(begin, hash_table)))
			{
				insert(begin, begin, hash_table);

				if (strcmp(location, IMG_LOCATION) == 0)
					params -> total_images++;
				else
					params -> total_links++;
			}
		}

		begin[end - begin] = c;
		buff = end + 1;
		find = strstr(buff, location);
	}
}

static
void	find(char *buffer, enum Id id, t_params *params, t_hash *hash_table[HASH_SIZE])
{
	static const char *const Identifier[4] = {
		LINK_TAG, LINK_LOCATION, IMG_TAG, IMG_LOCATION,
	};
	char	*res;
	int		begin = 0;

	for (int i = 0; buffer[i] != '\0'; i++)
	{
		if (buffer[i] == '\n')
		{
			buffer[i] = '\0';
			res = strstr(buffer + begin, Identifier[id]);
			if (res)
				extract_link(res, Identifier[id + 1], params, hash_table);

			buffer[i] = '\n';
			begin = i + 1;
		}
	}
}

void	find_links(char *buffer, t_params *params, t_hash *links_table[HASH_SIZE])
{
	find(buffer, Link, params, links_table);
}

void	find_images(char *buffer, t_params *params, t_hash *images_table[HASH_SIZE])
{
	find(buffer, Image, params, images_table);
}

bool	is_same_domain(const char *base, const char *url)
{
	if (*url == '#' || strcmp(url, "/") == 0)
		return false;

	int	jump = 0;
	if (strncmp(url, "http://", 7) == 0)
		jump = 7;
	else if (strncmp(url, "https://", 8) == 0)
		jump = 8;

	if (jump > 0)
	{
		char *begin = (char *)url + jump;
		if (strncmp(begin, "www.", 4) == 0)
			begin += 4;
		char *end = strchr(begin, '/');
		if (strncmp(base, begin, end - begin) != 0)
			return false;
	}

	if (*url == '/' || strstr(url, base) != NULL)
		return true;

	return true;
}

bool	get_domain_name(char *domain, char **dst)
{
	*dst = domain;
	/*int jump = 8;
	if (strncmp(domain, "https://", 8) != 0) {
		fprintf(stderr, "Invalid website name\n");
		return false;
	}
	if (strncmp(domain, "https://www.", 12) == 0)
		jump = 12;

	*dst = domain + jump;

	char *end_domain = strchr(*dst, '.');
	if (end_domain == NULL)
		return false;

	while (isalpha(*++end_domain))
		;
	
	*end_domain = '\0';*/
	return true;
}