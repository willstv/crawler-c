#include "main.h"

static
bool	extract_infos(int ac, char **av, t_params *params)
{
	int r = 0, l = 0, p = 0, u = 0;

	for (int i = 1; i < ac; i++)
	{
		if (av[i][0] == '-')
		{
			if (strlen(av[i]) != 2)
				return false;
			
			switch (av[i][1])
			{
				case 'r':
					set_recursive_download(params, true);
					r++;
				break;
				
				case 'l':
					if (i + 1 < ac && isdigit(av[i + 1][0]))
						set_level_recursive_download(params, atoi(av[i++ + 1]));
					l++;
				break;
				
				case 'p':
					if (i + 1 < ac && av[i + 1][0] != '-')
						set_path(params, av[i++ + 1]);
					else
						return false;
					p++;
				break;
				default:
					return false;
			}
		} else {
			if (!get_domain_name(av[i], & params -> url))
				return false;
			u++;
		}
	}
	if ((r > 1 || l > 1 || p > 1 || u > 1) ||
		(r == 0 && l == 1))
		return false;

	return u == 1;
}

static
void	usage()
{
	printf(
		"./spider [-rlp] URL\n\n"
		"Option -r : recursively downloads the images in a URL received as a parameter.\n"
		"Option -r -l [N] : indicates the maximum depth level of the recursive download.\n"
		"\tIf not indicated, it will be 5.\n"
		"Option -p [PATH] : indicates the path where the downloaded files will be saved.\n"
		"\tIf not specified, ./data/ will be used.\n"
	);
}

int	main(int ac, char **av)
{
	t_params params = init_params();

	if (ac < 2 || !extract_infos(ac, av, & params)) {
		usage();
		delete_params(params);
		return 1;
	}

	print_params(params);

	
	CURL *curl		= NULL;
	CURLcode code	= init(& curl, params);
	if (code != CURLE_OK) {
		fprintf(stderr, "%s\n", curl_easy_strerror(code));
		delete_params(params);
		return 1;
	}
	
	t_hashtable hashtable = { .visited = { 0 }, .images = { 0 } };
	
	t_request_error err	= get_all_tags(curl, & params, params.url,params.url, 0, & hashtable);
	if (err == REQUEST_OK)
	{
		download_images(curl, params, hashtable.images);
		delete_hash_table(hashtable.visited);
		delete_hash_table(hashtable.images);
	}
	else
		fprintf(stderr, "%s\n", request_error_to_str(err));
	curl_easy_cleanup(curl);
	curl_global_cleanup();
	delete_params(params);
	return 0;
}