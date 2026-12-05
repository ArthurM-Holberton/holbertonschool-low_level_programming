#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table to print
 *
 * Description: prints the key/value pairs in the order of the array,
 * then in the order of each list.
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *node;
	const char *sep = "";

	if (ht == NULL)
		return;
	printf("{");
	for (i = 0; ht->array != NULL && i < ht->size; i++)
	{
		for (node = ht->array[i]; node != NULL; node = node->next)
		{
			printf("%s'%s': '%s'", sep, node->key, node->value);
			sep = ", ";
		}
	}
	printf("}\n");
}
