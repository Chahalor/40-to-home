// Header

/* ----| Headers    |----- */
	/* Standard */
		//...

	/* Internal */
#include "scorpion.h"

	/* External */
		//...

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */
	//...

/* ----| Public     |----- */

// TODO: extraction (voir docs/formats.md). Return 0 on success, an errno otherwise.
int	exif_view(
	const t_cli *const	cli,
	const char *const	file
)
{
	if (cli->verbose)
		fprintf(stderr, "scorpion: view %s\n", file);
	printf("%s\n", file);
	return (0);
}

int	exif_edit(
	const t_cli *const	cli,
	const char *const	file
)
{
	fprintf(stderr, "scorpion: %s: edit %s=%s: not implemented yet\n",
		file, cli->name, cli->value);
	return (ENOSYS);
}

int	exif_delete(
	const t_cli *const	cli,
	const char *const	file
)
{
	fprintf(stderr, "scorpion: %s: delete %s: not implemented yet\n",
		file, cli->name);
	return (ENOSYS);
}
