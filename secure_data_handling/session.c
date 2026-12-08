#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - Creates a new session
 * @id: Session identifier
 * @uid: User ID
 * @data: Initial data
 * @data_len: Length of initial data
 * Return: Pointer to session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
					  const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (!id || (data_len > 0 && !data))
		return (NULL);

	s = malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->id = malloc(strlen(id) + 1);
		if (!s->id)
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
			if (!s->data)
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
 * session_set_data - Replaces session data
 * @s: Pointer to session
 * @data: New data
 * @data_len: Length of new data
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data,
				 size_t data_len)
{
	unsigned char *new_data;

	if (!s)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (!data)
		return (0);

	new_data = malloc(data_len);
	if (!new_data)
		return (0);

	memcpy(new_data, data, data_len);
	free(s->data);
	s->data = new_data;
	s->data_len = data_len;

		return (1);
}

/**
 * session_destroy - Frees a session
 * @s: Pointer to session
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

			free(s->id);
	free(s->data);
	free(s);
}
