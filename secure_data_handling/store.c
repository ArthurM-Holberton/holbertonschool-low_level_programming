#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}

/*
 * store_add - insert a session into the store.
 *
 * Ownership rule: calling store_add() hands s over to the store, whatever
 * the result. On success the store keeps it; on failure (invalid input,
 * duplicate id, node allocation failure) it is destroyed here. The caller
 * must never use or free s after this call (main.c relies on this).
 *
 * Return: 1 if s was stored, 0 otherwise.
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return 0;

	if (!st || !s->id) {
		session_destroy(s);
		return 0;
	}

	cur = st->head;
	while (cur) {
		/* Same object already stored: the store owns it, keep it alive. */
		if (cur->sess == s)
			return 0;
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0) {
			session_destroy(s); /* duplicate id: rejected, not leaked */
			return 0;
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n) {
		session_destroy(s); /* not tracked by the store: release it */
		return 0;
	}

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
		cur = cur->next;
	}
	return NULL;
}

/*
 * store_delete - remove the session whose id matches from the store.
 *
 * Two styles, never both:
 * - out == NULL: delete-and-destroy, the store frees the session (CLI).
 * - out != NULL: delete-and-return, *out receives the session and the
 *   caller becomes its owner (it must call session_destroy() later).
 * *out is set to NULL when nothing is removed, so it is never stale.
 *
 * Return: 1 if a session was removed, 0 if not found.
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (out)
		*out = NULL;

	if (!st || !id)
		return 0;

	prev = NULL;
	cur = st->head;

	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			/* Unlink the node: head or middle/tail. */
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess; /* ownership moves to the caller */
			else
				session_destroy(cur->sess);

			cur->sess = NULL;
			cur->next = NULL;
			free(cur);
			return 1;
		}
		prev = cur;
		cur = cur->next;
	}

	return 0;
}

/*
 * store_destroy - free every node and every session of the store.
 * The store is left empty (head == NULL): it can be reused right away
 * and calling store_destroy() again is a harmless no-op.
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	/* Detach the list first: the store is empty and valid from here on. */
	cur = st->head;
	st->head = NULL;

	while (cur) {
		next = cur->next;

		session_destroy(cur->sess); /* NULL-safe for partial nodes */
		cur->sess = NULL;
		cur->next = NULL;
		free(cur);

		cur = next;
	}
}
