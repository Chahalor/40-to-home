// Header

/* ----| Headers    |----- */
	/* Standard */
#include <sys/stat.h>
#include <string.h>

	/* Internal */
#include "spider.h"

	/* External */
#include <curl/curl.h>
#include <libxml/parser.h>

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static int	setup_output_(
	const char	*const	path
)
{
	int	err = mkdir(path, 0700);
	if (unlikely(err && errno != EEXIST))
	{
		fprintf(stderr, "Error: could not create dir '%s': %s\n", path, strerror(errno));
		return (err);
	}

	return (0);
}

static int	full_fetch(
	t_spider	*const	spider
)
{
	const uint	limit = spider->config.recursive ? (uint)spider->config.limit : 0;
	xmlChar		*root = xmlStrdup(BAD_CAST spider->config.url);
	size_t		start = 0;

	if (unlikely(!root || array_add((void *)&spider->targets, root)))
		return (xmlFree(root), 2);

	for (uint depth = 0; depth <= limit && start < spider->targets.length; depth++)
	{
		const size_t	end = spider->targets.length;

		for (size_t i = start; i < end; i++)
		{
			char	*final = NULL;
			char	*s = fetch_page(spider->curl, spider->targets.data[i], &final);
			t_page	this;

			if (unlikely(!s))
			{
				if (i == 0)
					return (fprintf(stderr, "spider: %s: could not get the page\n",
						spider->config.url), 1);
				continue;
			}
			this = (t_page){.content = s, .depth = depth, .url = final};
			html_parse(&this, spider, depth < limit);

			writes_images(spider);
			for (size_t i = 0; i < spider->imgs.length; i++)
			{
				xmlFree(spider->imgs.data[i]);
				spider->imgs.data[i] = NULL;
			}
			spider->imgs.length = 0;

			mem_free(s);
			mem_free(final);
		}
		start = end;
	}

	return (0);
}

/* ----| Public     |----- */

/**
 * output:
 * - 0 success
 * - 1 user/web issue
 * - 2 system/curl
*/
int main(int argc, char const *argv[])
{
	t_spider	spider = {0};
	int			err = 0;
	CURL		*curl = NULL;

	set_spider(&spider);
	err = parse_cli(&spider.config, argc, argv);
	if (unlikely(err))
		return (err);

	if (unlikely(setup_output_(spider.config.dir_output)))
		return (2);

	curl = curl_setup();
	if (unlikely(!curl))
		return (2);
	else
		spider.curl = curl;

	err = full_fetch(&spider);
	if (unlikely(err))
		goto end;


	// err = writes_images(&spider);

end:
	for (size_t i = 0; i < spider.targets.length; i++)
		xmlFree(spider.targets.data[i]);
	array_free(&spider.targets);
	array_free(&spider.imgs);
	curl_easy_cleanup(curl);
	curl_global_cleanup();
	xmlCleanupParser();
	return err;
}
