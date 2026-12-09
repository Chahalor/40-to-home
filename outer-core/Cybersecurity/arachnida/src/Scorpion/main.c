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

/**
 * usage:
 * - file file file				-> exif exif exif
 * - view file file file		-> exif exif exif
 * - delete name/opcode file	-> None/errors
 * - edit name/opcode value file	-> None/errors
 *
 * output: 0 success, 1 usage error or a file failed, 2 system error
*/
int main(int argc, char const *argv[])
{
	t_cli	cli = {0};
	int		err = parse_cli(&cli, argc, argv);

	if (err)
		return (cli_free(&cli), err);

	for (size_t i = 0; i < cli.target.length; i++)
	{
		const char	*file = cli.target.data[i];
		int			res;

		if (cli.action == EDIT)
			res = exif_edit(&cli, file);
		else if (cli.action == DELETE)
			res = exif_delete(&cli, file);
		else
			res = exif_view(&cli, file);
		if (res)
			err = 1;	// keep going: one bad file must not hide the others
	}

	cli_free(&cli);
	return (err);
}
