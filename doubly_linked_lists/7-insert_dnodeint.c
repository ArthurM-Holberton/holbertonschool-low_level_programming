#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: pointer to the pointer to the first node of the list
 * @idx: index of the list where the new node should be added, from 0
 * @n: integer to store in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *before, *new;
	unsigned int i;

	if (h == NULL)
		return (NULL);
	if (idx == 0)
		return (add_dnodeint(h, n));
	before = *h;
	for (i = 1; before != NULL && i < idx; i++)
		before = before->next;
	if (before == NULL)
		return (NULL);
	if (before->next == NULL)
		return (add_dnodeint_end(h, n));
	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);
	new->n = n;
	new->prev = before;
	new->next = before->next;
	before->next->prev = new;
	before->next = new;
	return (new);
}
