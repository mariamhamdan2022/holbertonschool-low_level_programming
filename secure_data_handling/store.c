#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - Initializes a store
 * @st: Pointer to the store
 */
void store_init(store_t *st)
{
	if (st)
	st->head = NULL;
}


/**
 * store_add - Adds a session to the store
 * @st: Pointer to the store
 * @s: Session to add
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n;
	node_t *cur;

	if (!st || !s || !s->id)
	return (0);

	cur = st->head;
	while (cur)
	{
	if (cur->sess && cur->sess->id &&
		strcmp(cur->sess->id, s->id) == 0)
	{
		session_destroy(s);
		return (0);
	}
	cur = cur->next;
	}

	n = malloc(sizeof(*n));
	if (!n)
	{
	session_destroy(s);
	return (0);
	}

	n->sess = s;
	n->next = st->head;
	st->head = n;

	return (1);
}

/**
 * store_get - Retrieves a session by ID
 * @st: Pointer to the store
 * @id: Session identifier
 *
 * Return: Pointer to the session, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
	return (NULL);

	cur = st->head;
	while (cur)
	{
	if (cur->sess && cur->sess->id &&
		strcmp(cur->sess->id, id) == 0)
		return (cur->sess);
	cur = cur->next;
	}

	return (NULL);
}

/**
 * store_delete - Deletes a session by ID
 * @st: Pointer to the store
 * @id: Session identifier
 * @out: Where to return the deleted session, or NULL
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur;
	node_t *prev;

	if (out)
	*out = NULL;

	if (!st || !id)
	return (0);

	prev = NULL;
	cur = st->head;

	while (cur)
	{
	if (cur->sess && cur->sess->id &&
		strcmp(cur->sess->id, id) == 0)
	{
		if (prev)
			prev->next = cur->next;
		else
			st->head = cur->next;

		if (out)
			*out = cur->sess;
		else
			session_destroy(cur->sess);

		free(cur);
		return (1);
	}

	prev = cur;
	cur = cur->next;
	}

	return (0);
}

/**
 * store_destroy - Destroys the store and all its sessions
 * @st: Pointer to the store
 */
void store_destroy(store_t *st)
{
	node_t *cur;
	node_t *next;

	if (!st)
	return;

	cur = st->head;
	while (cur)
	{
	next = cur->next;
	session_destroy(cur->sess);
	free(cur);
	cur = next;
	}

	st->head = NULL;
}
