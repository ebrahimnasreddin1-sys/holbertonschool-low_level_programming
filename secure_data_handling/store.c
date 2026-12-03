
#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes a store
 * @st: store to initialize
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * node_create - creates a new node
 * @s: session to store
 * Return: new node or NULL
 */
static node_t *node_create(session_t *s)
{
	node_t *n = malloc(sizeof(*n));

	if (!n)
		return (NULL);

	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - adds a session to the store
 * @st: store
 * @s: session to add
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return (0);

	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}

	cur = st->head;
	while (cur)
	{
		if (cur->sess == s)
			return (0);

		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - retrieves a session by ID
 * @st: store
 * @id: session identifier
 * Return: session or NULL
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
 * store_delete - deletes a session from the store
 * @st: store
 * @id: session identifier
 * @out: optional pointer to receive the deleted session
 * Return: 1 if deleted, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;
	session_t *s;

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

			s = cur->sess;
			free(cur);

			if (out)
				*out = s;
			else
				session_destroy(s);

			return (1);
		}

		prev = cur;
		cur = cur->next;
	}

	return (0);
}

/**
 * store_destroy - destroys all sessions in the store
 * @st: store to destroy
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;
	session_t *s;

	if (!st)
		return;

	cur = st->head;
	st->head = NULL;

	while (cur)
	{
		next = cur->next;
		s = cur->sess;

		cur->sess = NULL;
		cur->next = NULL;

		if (s)
			session_destroy(s);

		free(cur);
		cur = next;
	}
}
