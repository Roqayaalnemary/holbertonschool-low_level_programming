
#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes the session store
 * @st: pointer to the store
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * store_add - adds a session to the store
 * @st: pointer to the store
 * @s: session to add
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!st || !s || !s->id)
	{
		session_destroy(s);
		return (0);
	}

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
 * store_get - retrieves a session by its ID
 * @st: pointer to the store
 * @id: session ID
 *
 * Return: session pointer if found, NULL otherwise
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
 * store_delete - deletes a session by its ID
 * @st: pointer to the store
 * @id: session ID
 * @out: optional pointer to receive the deleted session
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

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
 * store_destroy - destroys the entire store
 * @st: pointer to the store
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	st->head = NULL;

	while (cur)
	{
		next = cur->next;

		if (cur->sess)
			session_destroy(cur->sess);

		cur->sess = NULL;
		cur->next = NULL;
		free(cur);

		cur = next;
	}
}

