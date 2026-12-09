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
# include <string.h> 

/* -----| Globals   |----- */
# include <curl/curl.h>
# include <genesis/standards/lib_standards.h>
# include <genesis/memory.h>
# include <genesis/types.h>
#include <genesis/standards/formating.h>

/* -----| Internals |----- */
	//...

/* -----| Modules   |----- */
	//...

/* ************************************************************************** */
/*                                 Macros                                     */
/* ************************************************************************** */

# define	likely(cond)	__builtin_expect (!!(cond), 1)
# define	unlikely(cond)	__builtin_expect (!!(cond), 0)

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
typedef struct s_page	t_page;
typedef struct s_spider	t_spider;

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

struct s_page
{
	char	*url;
	char	*content;
	uint	depth;
};

struct s_spider
{
	t_cli			config;
	CURL			*curl;
	Array(t_page)	pages;		// all pages and the depth
	Array(char *)	imgs;		// all urls to the images
	Array(char *)	targets;	//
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

t_buffer	*fetch_image(
	CURL		*curl,
	const char	*url,
	char		**final_url
);

int	array_add(
	void	*array,
	void	*elt
);

// returns -1 if elt is already in the array (elt is then not stored)
int	array_safe_add(
	void	*ptr,
	void	*elt,
	int		(*cmp)(const void *, const void *)
);

int	array_rm(
	void			*array,
	const size_t	idx
);

void	array_free(
	void	*ptr
);

int	writes_images(
	t_spider	*spider
);

t_spider	*get_spider(void);

t_spider	*set_spider(
	t_spider	*spider
);

int	html_parse(
	t_page		*const	page,
	t_spider	*const	spider,
	const bool			get_recursive
);

#endif //!SPIDER_H