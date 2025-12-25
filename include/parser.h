#ifndef __PARSER_H__
# define __PARSER_H__

#include <string.h>
#include <ctype.h>
#include "hash.h"
#include "params.h"
#include "file.h"

# define IMG_TAG		"<img "
# define IMG_LOCATION	"src=\""

# define LINK_TAG		"<a "
# define LINK_LOCATION	"href=\""

enum Id {
    Link = 0,
    Image = 2
};

bool	is_same_domain(const char *domain, const char *websitename);
bool	get_domain_name(char *domain, char **dst);
void	find_links(char *buffer, t_params *params, t_hash *links_table[HASH_SIZE]);
void	find_images(char *buffer, t_params *params, t_hash *images_table[HASH_SIZE]);

#endif