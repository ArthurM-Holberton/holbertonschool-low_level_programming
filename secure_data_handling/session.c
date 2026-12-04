#include <stdlib.h>
#include <string.h>
#include "session.h"

/*
 * session_strdup - make a heap copy of a string.
 * The caller owns the returned buffer.
 * Returns NULL if src is NULL or if the allocation fails.
 */
static char *session_strdup(const char *src)
{
	char *copy;
	size_t len;

	if (!src)
		return NULL;

	len = strlen(src) + 1; /* + 1 for the terminating '\0' */
	copy = (char *)malloc(len);
	if (!copy)
		return NULL;

	memcpy(copy, src, len);
	return copy;
}

session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;

	/* A non-empty buffer needs a valid source pointer. */
	if (data_len > 0 && !data)
		return NULL;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	/*
	 * Put every field in a known state first: if a later allocation
	 * fails, session_destroy() frees exactly what was allocated so far.
	 */
	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	/* Own a private copy of id: the caller may reuse or free its buffer. */
	if (id) {
		s->id = session_strdup(id);
		if (!s->id) {
			session_destroy(s); /* frees s only */
			return NULL;
		}
	}

	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			session_destroy(s); /* frees s->id and s */
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	/* Clear: release the buffer and reset pointer and length together. */
	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	/* A non-empty update needs a valid source pointer. */
	if (!data)
		return 0;

	/*
	 * Resize through a temporary pointer. If realloc fails it returns
	 * NULL but the old block is still allocated: the session keeps it,
	 * with its old content and old length (no partial update).
	 */
	tmp = (unsigned char *)realloc(s->data, data_len);
	if (!tmp)
		return 0;

	/* Success only: commit the new pointer, the bytes, then the length. */
	s->data = tmp;
	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	/* s->id and s->data are always owned by the session (or NULL). */
	free(s->id);
	free(s->data);
	free(s);
}
