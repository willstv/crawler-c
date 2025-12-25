#ifndef __PARAMS_H__
# define __PARAMS_H__

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

# define	MAX_PARAMS		256
# define	DEFAULT_LEVEL	5

typedef struct s_params
{
	char	*url;
	char	*path;
	bool	recursive;
	int		level;

	int		total_links;
	int		total_images;
} t_params;

t_params	init_params();
void		set_path(t_params *params, const char *p);
void		set_recursive_download(t_params *params, bool r);
void		set_level_recursive_download(t_params *params, int l);
void		print_params(const t_params params);
void		delete_params(t_params params);

typedef void	(* ptr_params)(t_params *params, const void *data);

#endif