// Header

/* ----| Headers    |----- */
	/* Standard */
		//...

	/* Internal */
#include "scorpion.h"

	/* External */
#include <genesis/interface/args.h>

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static t_args_parser	*setup_parser_(void)
{
	t_args_parser	*parser = args_parser_new();
	t_args_parser	*view;
	t_args_parser	*edit;
	t_args_parser	*delete;

	if (unlikely(!parser))
	{
		perror("scorpion: could not setup parser");
		return (NULL);
	}

	args_parser_add_option(parser, "verbose", 'v', "display debug information",
		args_opt_spec_hinerit);
	args_add_param(parser, "files", "the files to be inspected",
		args_param_specs_nargs, param_type_file);

	view = args_parser_add_sub(parser, "view", "view the EXIF values of files");
	if (likely(view))
		args_add_param(view, "files", "the files to be inspected",
			args_param_specs_require | args_param_specs_nargs, param_type_file);

	edit = args_parser_add_sub(parser, "edit", "edit an EXIF value");
	if (likely(edit))
	{
		args_add_param(edit, "name", "the name or opcode of the EXIF to be edited",
			args_param_specs_require, param_type_str);
		args_add_param(edit, "value", "the new value",
			args_param_specs_require, param_type_str);
		args_add_param(edit, "file", "the file to be edited",
			args_param_specs_require, param_type_file);
	}

	delete = args_parser_add_sub(parser, "delete", "delete an EXIF value");
	if (likely(delete))
	{
		args_add_param(delete, "name", "the name or opcode of the EXIF to be deleted",
			args_param_specs_require, param_type_str);
		args_add_param(delete, "file", "the file to be edited",
			args_param_specs_require, param_type_file);
	}

	if (unlikely(!view || !edit || !delete))
	{
		perror("scorpion: could not setup parser");
		args_parser_free(parser);
		return (NULL);
	}

	return (parser);
}

// genesis: 1 value -> owned char *, n values -> owned char ** whose strings
// belong to the parse output, so every path is copied before it is freed
static int	take_files_(
	t_cli *const	cli,
	void			*val,
	const size_t	n
)
{
	char	**list = (n == 1) ? (char *[]){val} : val;
	int		err = 0;

	for (size_t i = 0; i < n && !err; i++)
	{
		char	*copy = mem_dup(list[i], strlen(list[i]) + 1);

		err = copy ? array_add((void *)&cli->target, copy) : ENOMEM;
		if (unlikely(err))
			mem_free(copy);
	}

	mem_free(val);
	return (err);
}

// a single owned value, or NULL
static char	*get_one_(
	t_args_output_parser *const	sub,
	const char *const			name
)
{
	size_t	n = 0;
	void	*val = args_get_param(sub, name, &n);

	if (n != 1)
		return (mem_free(val), NULL);
	return (val);
}

static int	extract_cli_(
	t_cli *const			cli,
	t_args_output *const	out
)
{
	const int				aerr = args_error(out);
	t_args_output_parser	*sub;
	size_t					n = 0;
	void					*val;

	if (unlikely(aerr))
		return (fprintf(stderr, "scorpion: %s\n", args_error_str(aerr)), 1);

	sub = args_get_sub_output(out);
	cli->verbose = args_has_option(out, "verbose") == 1
		|| (sub && args_get_option(sub, "verbose"));

	if (args_has_sub(out, "edit") == 1 || args_has_sub(out, "delete") == 1)
	{
		cli->action = (args_has_sub(out, "edit") == 1) ? EDIT : DELETE;
		cli->name = get_one_(sub, "name");
		if (cli->action == EDIT)
			cli->value = get_one_(sub, "value");
		val = args_get_param(sub, "file", &n);
		if (!cli->name || (cli->action == EDIT && !cli->value) || n != 1)
			return (mem_free(val),
				fprintf(stderr, "scorpion: usage: scorpion %s NAME%s FILE\n",
					cli->action == EDIT ? "edit" : "delete",
					cli->action == EDIT ? " VALUE" : ""), 1);
	}
	else
	{
		cli->action = VIEW;
		if (args_has_sub(out, "view") == 1)
			val = args_get_param(sub, "files", &n);
		else
			val = args_get_param(out, "files", &n);
		if (!n)
			return (mem_free(val),
				fprintf(stderr, "scorpion: usage: scorpion [-v] [view] FILE...\n"), 1);
	}

	if (unlikely(take_files_(cli, val, n)))
		return (perror("scorpion"), 2);
	return (0);
}

/* ----| Public     |----- */

/**
 * output:
 * - 0 success
 * - 1 usage error
 * - 2 system error
*/
int	parse_cli(
	t_cli *const	cli,
	const int		ac,
	const char		**av
)
{
	t_args_parser	*parser = setup_parser_();
	t_args_output	*out;
	int				err;

	if (unlikely(!parser))
		return (2);

	out = args_parse(parser, ac, av);
	if (unlikely(!out))
	{
		perror("scorpion: args parsing error");
		args_parser_free(parser);
		return (2);
	}

	err = extract_cli_(cli, out);
	args_output_free(out);
	args_parser_free(parser);
	return (err);
}

void	cli_free(
	t_cli *const	cli
)
{
	for (size_t i = 0; i < cli->target.length; i++)
		mem_free(cli->target.data[i]);
	array_free((void *)&cli->target);
	mem_free(cli->name);
	mem_free(cli->value);
	*cli = (t_cli){0};
}
