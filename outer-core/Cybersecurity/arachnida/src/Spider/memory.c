// Header

/* ----| Headers    |----- */
	/* Standard */
#include <string.h>
#include <limits.h>

	/* Internal */
#include "spider.h"

	/* External */
#include "libxml/uri.h"

/* ----| Prototypes |----- */

typedef Array(void *)	t_temp;

/* ----| Internals  |----- */

static int	write_image(
	const t_buffer	*data,
	const char		*path
)
{
	FILE	*f = NULL;
	int		err = 0;

	f = fopen(path, "w");
	if (unlikely(!f))
	{
		err = errno;

		fprintf(stderr, "%s:%d: could not open '%s': %s\n", __func__, __LINE__, path, strerror(err));
		return (err);
	}

	err = fwrite(data->data, data->len, 1, f);

	fclose(f);
	return (err);
}

static int	image_path_(
	char		*out,
	const char	*dir,
	const char	*url
)
{
	const size_t	len = strcspn(url, "?#");
	const char		*name = url;
	const size_t	dlen = strlen(dir);
	int				n;

	for (size_t i = 0; i < len; i++)
		if (url[i] == '/')
			name = url + i + 1;
	if (name == url + len)
		return (0);

	n = snprintf(out, PATH_MAX, "%s%s%.*s", dir,
		(dlen && dir[dlen - 1] == '/') ? "" : "/", (int)(url + len - name), name);
	return (n > 0 && n < PATH_MAX);
}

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

	if (idx > array->length)
		return (0);
	else if (idx > array->capacity)
		return (EOVERFLOW);

	if (array->length - idx > 0)
		memmove(&array->data[idx], &array->data[idx + 1], array->length - idx * sizeof(void *));
	return (0);
}

void	array_free(
	void	*ptr
)
{
	t_temp	*array = (t_temp *)ptr;

	mem_free(array->data);
}

int	writes_images(
	t_spider	*spider
)
{
	char	path[PATH_MAX];

	for (size_t i = 0; i < spider->imgs.length; i++)
	{
		const char	*img = spider->imgs.data[i];
		t_buffer	*buf = NULL;
		char		*end = NULL;

		if (!image_path_(path, spider->config.dir_output, img))
			continue;
		buf = fetch_image(spider->curl, img, &end);
		if (unlikely(!buf))
			continue;

		if (spider->config.verbose)
			printf(" - WRITE %zuo -> " GENESIS_BLUE "%s" GENESIS_RESET "\n", buf->len, path);

		write_image(buf, path);
		mem_free(buf->data);
		mem_free(buf);
		mem_free(end);
	}
	return (0);
}
