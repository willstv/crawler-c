#include "hash.h"

int	hash(const char *name)
{
	int h = 0;
	for (int i = 0; name[i] != '\0'; i++) {
		h = h + name[i] * 37;
	}

	return h % HASH_SIZE;
}

void	insert(const char *name, const char *value, t_hash *hash_table[HASH_SIZE])
{
	int h = hash(name);

	t_hash *thash = calloc(1, sizeof(t_hash));
	if (thash != NULL && h < HASH_SIZE) {
		thash -> name = strdup(name);
		thash -> value = strdup(value);
		thash -> next = hash_table[h];

		hash_table[h] = thash;
	}
}

t_hash	*search(const char *name, t_hash *hash_table[HASH_SIZE])
{
	return hash_table[hash(name)];
}

t_hash	**search_ptr(const char *name, t_hash *hash_table[HASH_SIZE])
{
	return & hash_table[hash(name)];
}

bool	search_by_value(const char *value, t_hash *hash)
{
	for (t_hash *tmp = hash; tmp != NULL; tmp = tmp -> next) {
		if (strcmp(value, tmp -> value) == 0)
			return true;
	}
	return false;
}

t_hash	*get_hash_by_value(const char *value, t_hash *hash)
{
	for (t_hash *tmp = hash; tmp != NULL; tmp = tmp -> next) {
		if (strcmp(tmp -> value, value) == 0)
			return tmp;
	}
	return NULL;
}

void	delete_by_value(const char *value, t_hash **ptr)
{
	t_hash **current = ptr;
	t_hash *prev = NULL;
	while (current)
	{
		if (strcmp((*current) -> value, value) == 0) {
			
			if (prev == NULL)
				*ptr = (*current) -> next;
			else
				prev -> next = (*current) -> next;
		
			free((*current) -> name);
			free((*current) -> value);
			free(*current);
			*current = NULL;
			return ;
		}
		prev = *current;
		current = & (*current) -> next;
	}
}

void	delete_by_name(const char *name, t_hash *hash_table[HASH_SIZE])
{
	t_hash *todel = search(name, hash_table);
	t_hash *tmp;

	while (todel)
	{
		free(todel -> name);
		free(todel -> value);
		tmp = todel -> next;
		free(todel);
		todel = tmp;
	}
}

void	delete(const char *name, const char *value, t_hash *hash_table[HASH_SIZE])
{
	delete_by_value(value, search_ptr(name, hash_table));
}

void	delete_hash_table(t_hash *hash_table[HASH_SIZE])
{
	for (int i = 0; i < HASH_SIZE; i++)
	{
		if (hash_table[i]) {
			delete_by_name(hash_table[i] -> name, hash_table);
			hash_table[i] = NULL;
		}
	}
}

void	print_hash(t_hash *p)
{
	if (p) {
		printf("%d|%s\n", hash(p -> name), p -> name);
		for (t_hash *tmp = p; tmp != NULL; tmp = tmp -> next)
			printf("\t%s\n", tmp -> value);
	}
}

void	print_hash_table(t_hash *hash_table[HASH_SIZE])
{
	for (int i = 0; i < HASH_SIZE; i++)
		print_hash(hash_table[i]);
}