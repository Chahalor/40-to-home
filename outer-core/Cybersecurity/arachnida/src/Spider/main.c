// Header

/* ----| Headers    |----- */
	/* Standard */
#include <sys/stat.h>
#include <string.h>

	/* Internal */
#include "spider.h"

	/* External */
#include <curl/curl.h>

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static int	setup_output_(
	const char	*const	path
)
{
	int	err = mkdir(path, 0700);
	if (unlikely(err))
	{
		fprintf(stderr, "Error: could not create dir '%s': %s\n", path, strerror(errno));
		return (err);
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
	t_cli	cli = {0};
	int		err = 0;
	CURL	*curl = NULL;
	char	*final = NULL;

	err = parse_cli(&cli, argc, argv);
	if (unlikely(err))
		return (err);

	if (unlikely(setup_output_(cli.dir_output)))
		return (2);

	curl = curl_setup();
	if (unlikely(!curl))
		return (2);

	char	*page = fetch_page(curl, cli.url, &final);
	if (unlikely(!page))
	{
		err = 1;
		goto end;
	}

	printf("%s\n", page);

	mem_free(page);

end:
	curl_global_cleanup();
	return err;
}
