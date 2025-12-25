#ifndef __HASH_H__
# define __HASH_H__

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

# define HASH_SIZE	100

typedef struct s_hash
{
	char			*name;
	char			*value;
	struct s_hash	*next;
} t_hash;

typedef struct s_hashtable
{
	t_hash *visited[HASH_SIZE];
	t_hash *images[HASH_SIZE];
} t_hashtable;

int		hash(const char *name);

t_hash	*search(const char *name, t_hash *hash_table[HASH_SIZE]);
t_hash	**search_ptr(const char *name, t_hash *hash_table[HASH_SIZE]);
bool	search_by_value(const char *value, t_hash *hash);
void	insert(const char *name, const char *value, t_hash *hash_table[HASH_SIZE]);
void	delete_by_value(const char *value, t_hash **ptr);
void	delete_by_name(const char *name, t_hash *hash_table[HASH_SIZE]);
void	delete(const char *name, const char *value, t_hash *hash_table[HASH_SIZE]);
void	delete_hash_table(t_hash *hash_table[HASH_SIZE]);
void	print_hash(t_hash *p);
void	print_hash_table(t_hash *hash_table[HASH_SIZE]);

#endif