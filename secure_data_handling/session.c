
#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a new session
 * @id: session identifier
 * @uid: user identifier
 * @data: session data
 * @data_len: data length
 * Return: new session or NULL
 */
session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (id == NULL || (data_len > 0 && data == NULL))
		return (NULL);

	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);

	s->id = malloc(strlen(id) + 1);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	strcpy(s->id, id);

	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return (s);
}

/**
 * session_set_data - updates session data
 * @s: session
 * @data: new data
 * @data_len: new data length
 * Return: 1 if successful, 0 otherwise
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (s == NULL)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (data == NULL)
		return (0);

	tmp = malloc(data_len);
	if (tmp == NULL)
		return (0);

	memcpy(tmp, data, data_len);
	free(s->data);
	s->data = tmp;
	s->data_len = data_len;

	return (1);
}

/**
 * session_destroy - destroys a session
 * @s: session to destroy
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
