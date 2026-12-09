// Header

/* ----| Headers    |----- */
	/* Standard */
#include <string.h>

	/* Internal */
#include "spider.h"

	/* External */
#include <genesis/interface/args.h>
#include <genesis/memory.h>
/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static t_args_parser	*setup_cli_(void)
{
	t_args_parser	*parser_ = args_parser_new();
	t_args_option	*opt_;

	if (unlikely(!parser_))
	{
		perror("Error: could not allocate the args parser");
		return (NULL);
	}
	args_parser_add_option(parser_, "recursive", 'r',
		"recursively downloads the images in a URL received as a parameter", 0);
	opt_ = args_parser_add_option(parser_, "limit", 'l',
		"maximum depth level of the recursive download (default: 5)", 0);
	args_option_add_param(opt_, "value", "the depth",
		args_param_specs_require, param_type_int);
	opt_ = args_parser_add_option(parser_, "path", 'p',
		"path where the downloaded files will be saved (default: ./data/)", 0);
	args_option_add_param(opt_, "path", "the path",
		args_param_specs_require, param_type_str);
	args_parser_add_param(parser_, "url", "the url to crawl",
		args_param_specs_require, param_type_str);
	args_parser_add_option(parser_, "verbose", 0, "display debug information", 0);

	return (parser_);
}

static char	*get_opt_value_(
	t_args_output	*out,
	const char		*opt,
	const char		*param
)
{
	t_args_output_option	*o = args_parser_get_option(out, opt);
	size_t					n = 0;
	void					*val;
	char					*copy = NULL;

	if (unlikely(!o))
		return (NULL);

	val = args_output_option_get_param(o, param, &n);
	if (val && n == 1)
		copy = mem_dup(val, strlen(val) + 1);
	mem_free(val);
	return (copy);
}

static int	extract_cli_(
	t_args_output	*out,
	t_cli			*cli
)
{
	const int	err = args_error(out);
	size_t		n = 0;
	void		*val;
	char		*s;
	char		*end;
	long		lim;

	if (unlikely(err))
		return (fprintf(stderr, "Error: %s\n", args_error_str(err)), EINVAL);

	cli->recursive = args_has_option(out, "recursive") == 1;

	cli->limit = 5;
	if (args_has_option(out, "limit") == 1)
	{
		s = get_opt_value_(out, "limit", "value");
		if (unlikely(!s))
			return (fprintf(stderr, "Error: -l/--limit takes one value\n"), EINVAL);

		errno = 0;
		lim = strtol(s, &end, 10);
		if (errno || *end || end == s || lim < 0 || lim > 1000)
			return (mem_free(s), fprintf(stderr, "Error: -l/--limit: invalid number\n"), EINVAL);

		cli->limit = (int)lim;
		mem_free(s);
	}

	if (args_has_option(out, "path") == 1)
		cli->dir_output = get_opt_value_(out, "path", "path");
	else
		cli->dir_output = mem_dup("./data/", sizeof("./data/"));

	if (unlikely(!cli->dir_output))
		return (fprintf(stderr, "Error: -p/--path takes one valid path\n"), EINVAL);

	val = args_parser_get_param(out, "url", &n);
	if (!val || n != 1)
		return (mem_free(val), fprintf(stderr, "Error: there must be exactly one url\n"), EINVAL);

	cli->verbose = args_has_option(out, "verbose");

	cli->url = val;
	// cli->url = mem_dup(val, strlen(val) + 1);
	// mem_free(val);
	if (!cli->url)
		return (perror("Error"), ENOMEM);
	return (0);
}

/* ----| Public     |----- */

int	parse_cli(
	t_cli *const cli,
	const int ac,
	const char **av
)
{
	t_args_parser	*parser_ = setup_cli_();
	t_args_output	*result_;
	int				err;

	if (unlikely(!parser_))
		return (ENOMEM);

	result_ = args_parse(parser_, ac, av);
	if (unlikely(!result_))
	{
		perror("Error: args parsing error");
		args_parser_free(parser_);
		return (errno ? errno : EINVAL);
	}

	err = extract_cli_(result_, cli);
	args_output_free(result_);
	args_parser_free(parser_);
	return (err);
}