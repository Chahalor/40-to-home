// Header

#ifndef SPIDER_H
# define SPIDER_H

/* ************************************************************************** */
/*                                 Headers                                    */
/* ************************************************************************** */

/* -----| Systems   |----- */
# include <stdio.h>
# include <errno.h>
# include <stdlib.h>

/* -----| Globals   |----- */
# include <curl/curl.h>
# include <genesis/standards/lib_standards.h>
# include <genesis/memory.h>

/* -----| Internals |----- */
	//...

/* -----| Modules   |----- */
	//...

/* ************************************************************************** */
/*                                 Macros                                     */
/* ************************************************************************** */

# define	likely(cond)	__builtin_expect ((cond), 1)
# define	unlikely(cond)	__builtin_expect ((cond), 0)

/* ************************************************************************** */
/*                                 Typedefs                                   */
/* ************************************************************************** */
/* -----| Typename  |----- */
typedef unsigned char	t_uchar;

/* -----| Enums     |----- */
	//...

/* -----| Unions    |----- */
	//...

/* -----| Structs   |----- */
typedef struct s_cli	t_cli;
typedef struct s_buffer	t_buffer;

/* ************************************************************************** */
/*                                 Enums                                      */
/* ************************************************************************** */
	//...

/* ************************************************************************** */
/*                                 Unions                                     */
/* ************************************************************************** */
	//...

/* ************************************************************************** */
/*                                 Structs                                    */
/* ************************************************************************** */

struct s_cli
{
	char	*dir_output;	// default: ./data/
	char	*url;
	int		limit;			// default: 5
	t_uchar	recursive;
	t_uchar	verbose;
};

struct s_buffer
{
	char	*data;
	size_t	len;
};

/* ************************************************************************** */
/*                                 Prototypes                                 */
/* ************************************************************************** */

int	parse_cli(
	t_cli	*const	cli,
	const int		ac,
	const char		**av
);

CURL	*curl_setup();

char	*fetch_page(
	CURL		*curl,
	const char	*url,
	char		**final_url
);

#endif //!SPIDER_H