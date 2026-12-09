// Header

#ifndef SCORPION_H
# define SCORPION_H

/* ************************************************************************** */
/*                                 Headers                                    */
/* ************************************************************************** */

/* -----| Systems   |----- */
# include <stdio.h>
# include <errno.h>
# include <string.h>

/* -----| Globals   |----- */
# include <genesis/types.h>
# include <genesis/memory.h>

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
	//...

/* -----| Enums     |----- */
	//...

/* -----| Unions    |----- */
	//...

/* -----| Structs   |----- */

typedef struct s_cli	t_cli;

/* ************************************************************************** */
/*                                 Enums                                      */
/* ************************************************************************** */

enum e_action
{
	VIEW,
	EDIT,
	DELETE,
	UNKNOW,
};

/* ************************************************************************** */
/*                                 Unions                                     */
/* ************************************************************************** */
	//...

/* ************************************************************************** */
/*                                 Structs                                    */
/* ************************************************************************** */

struct s_cli
{
	enum e_action		action;
	unsigned char		verbose;
	Array(char *)		target;	// files, owned (mem_free)
	char				*name;	// edit/delete: tag name or opcode
	char				*value;	// edit: new value
};

/* ************************************************************************** */
/*                                 Prototypes                                 */
/* ************************************************************************** */

int	parse_cli(
	t_cli *const	cli,
	const int		ac,
	const char		**av
);

void	cli_free(
	t_cli *const	cli
);

int	exif_view(
	const t_cli *const	cli,
	const char *const	file
);

int	exif_edit(
	const t_cli *const	cli,
	const char *const	file
);

int	exif_delete(
	const t_cli *const	cli,
	const char *const	file
);

int	array_add(
	void	*ptr,
	void	*elt
);

int	array_safe_add(
	void	*ptr,
	void	*elt,
	int		(*cmp)(const void *, const void *)
);

int	array_rm(
	void			*ptr,
	const size_t	idx
);

void	array_free(
	void	*ptr
);

#endif //!SCORPION_H