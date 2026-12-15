// Header

/* ----| Headers    |----- */
	/* Standard */
#include <string.h>

	/* Internal */
#include "scorpion.h"

	/* External */
		//...

/* ----| Prototypes |----- */

typedef Array(void *)	t_temp;

/* ----| Internals  |----- */

	//...

/* ----| Public     |----- */

int	array_add(
	void	*ptr,
	void	*elt
)
{
	t_temp	*array = (t_temp *)ptr;

	if (array->length + 1 >= array->capacity)
	{
		void	**new;

		new = mem_realloc(array->data, (array->capacity + 64) * sizeof(void *));
		if (unlikely(!new))
		{
			const int	 err = errno;

			fprintf(stderr, "%s:%d: could not realloc array: %s\n", __func__, __LINE__, strerror(err));
			return (err);
		}

		array->data = new;
		array->capacity += 64;
	}

	array->data[array->length++] = elt;
	return (0);
}

int	array_safe_add(
	void	*ptr,
	void	*elt,
	int		(*cmp)(const void *, const void *)
)
{
	t_temp	*array = (t_temp *)ptr;
	
	for (size_t i = 0; i < array->length; i++)
	{
		if (!cmp(array->data[i], elt))
			return (-1);
	}

	return (array_add(ptr, elt));
}

int	array_rm(
	void			*ptr,
	const size_t	idx
)
{
	t_temp	*array = (t_temp *)ptr;

	if (idx >= array->length)
		return (0);

	// the element itself is not freed: the caller owns it
	memmove(&array->data[idx], &array->data[idx + 1],
		(array->length - idx - 1) * sizeof(void *));
	array->length--;
	return (0);
}

void	array_free(
	void	*ptr
)
{
	t_temp	*array = (t_temp *)ptr;

	mem_free(array->data);
}
