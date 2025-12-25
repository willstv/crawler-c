#include "params.h"

t_params	init_params()
{
	return ((struct s_params) {
		.url = NULL, // pointer to av[i]
		.path = strdup("./imgs/"),
		.recursive = false,
		.level = DEFAULT_LEVEL,
		.total_links = 0,
		.total_images = 0
	});
}

void	set_path(t_params *params, const char *path)
{
	free(params -> path);
	params -> path = strdup(path);
}

void	set_recursive_download(t_params *params, bool r)
{
	params -> recursive = r;
}

void	set_level_recursive_download(t_params *params, int level)
{
	params -> level = level;
}

void	print_params(const t_params params)
{
	printf("URL: [%s]\n", params.url);
	printf("Path saved: [%s]\n", params.path);
	printf("Recursive download:\n");
	printf("\tActivated: [%s]\n", params.level > 0 ? "on" : "off");
	printf("\tDepth level: [%d]\n", params.level);
}

void	delete_params(t_params params)
{
	free(params.path);
}