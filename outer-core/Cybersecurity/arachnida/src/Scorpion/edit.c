// Header

/* ----| Headers    |----- */
	/* Standard */
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

	/* Internal */
#include "scorpion.h"

	/* External */
		//...

/* ----| Prototypes |----- */

/* index = enum e_kind: expected format, shown when a value is invalid */
static const char	*g_format[] = {
	"text", "0..255", "0..65535", "0..4294967295", "num/den", "[-]num/den",
	"N|S or E|W", "deg/1 min/1 sec/100", "h/1 m/1 s/1"
};

/* ----| Internals  |----- */

// decimal uint32 at *s, *s is moved past it
static int	parse_u32(
	const char	**s,
	uint32_t	*out
)
{
	char			*end;
	unsigned long	v;

	if (**s < '0' || **s > '9')	// strtoul would also take spaces and '-'
		return (0);
	errno = 0;
	v = strtoul(*s, &end, 10);
	if (errno || v > UINT32_MAX)
		return (0);
	*out = (uint32_t)v;
	*s = end;
	return (1);
}

// "num" or "num/den" (den != 0)
static int	parse_rat(
	const char	**s,
	rational	*r
)
{
	if (!parse_u32(s, &r->num))
		return (0);
	r->den = 1;
	if (**s == '/')
	{
		(*s)++;
		if (!parse_u32(s, &r->den) || !r->den)
			return (0);
	}
	return (1);
}

// n rationals separated by spaces and/or commas, nothing after
static int	parse_rats(
	const char		*s,
	rational		*r,
	const size_t	n
)
{
	for (size_t i = 0; i < n; i++)
	{
		if (i)
		{
			if (*s != ' ' && *s != ',')
				return (0);
			while (*s == ' ' || *s == ',')
				s++;
		}
		if (!parse_rat(&s, &r[i]))
			return (0);
	}
	return (*s == '\0');
}

static int	parse_srat(
	const char	*s,
	srational	*out
)
{
	const int	neg = (*s == '-');
	rational	r;

	if (!parse_rats(s + neg, &r, 1)
		|| r.num > (uint32_t)INT32_MAX || r.den > (uint32_t)INT32_MAX)
		return (0);
	out->num = neg ? -(int32_t)r.num : (int32_t)r.num;
	out->den = (int32_t)r.den;
	return (1);
}

static int	parse_uint(
	const char		*s,
	const uint32_t	max,
	uint32_t		*out
)
{
	return (parse_u32(&s, out) && *s == '\0' && *out <= max);
}

// remove the raw copies of a tag (ifd < 0: from any IFD), return how many
static size_t	drop_unknown(
	t_exif			*x,
	const uint16_t	tag,
	const int		ifd
)
{
	size_t	n = 0;

	for (size_t i = x->unknow_tag.length; i-- > 0;)	// backward: array_rm shifts
	{
		t_unknow_tag	*u = x->unknow_tag.data[i];

		if (u->tag != tag || (ifd >= 0 && (int)u->ifd != ifd))
			continue ;
		mem_free(u->value);
		mem_free(u);
		array_rm((void *)&x->unknow_tag, i);
		n++;
	}
	return (n);
}

// parse `value` as d->kind and store it in its field of t_exif
static int	exif_set(
	t_exif				*x,
	const t_tag_def		*d,
	const char			*value
)
{
	void		*slot = (char *)x + d->offset;
	uint32_t	v;

	switch (d->kind)
	{
	case K_ASCII:
	{
		char	*s = mem_dup(value, strlen(value) + 1);

		if (unlikely(!s))
			return (ENOMEM);
		mem_free(*(char **)slot);
		*(char **)slot = s;
		break ;
	}
	case K_U8:
		if (!parse_uint(value, UINT8_MAX, &v))
			return (EINVAL);
		*(uint8_t *)slot = (uint8_t)v;
		break ;
	case K_U16:
		if (!parse_uint(value, UINT16_MAX, &v))
			return (EINVAL);
		*(uint16_t *)slot = (uint16_t)v;
		break ;
	case K_U32:
		if (!parse_uint(value, UINT32_MAX, &v))
			return (EINVAL);
		*(uint32_t *)slot = v;
		break ;
	case K_RATIONAL:
	{
		rational	r;

		if (!parse_rats(value, &r, 1))
			return (EINVAL);
		*(rational *)slot = r;
		break ;
	}
	case K_SRATIONAL:
	{
		srational	r;

		if (!parse_srat(value, &r))
			return (EINVAL);
		*(srational *)slot = r;
		break ;
	}
	case K_GPS_REF:
	{
		const char	*allowed = (d->tag == 0x0001) ? "NS" : "EW";
		const char	c = (char)toupper((unsigned char)value[0]);

		if (!value[0] || value[1] || !strchr(allowed, c))
			return (EINVAL);
		((t_gps_coord *)slot)->ref = c;
		break ;
	}
	case K_GPS_COORD:
	{
		rational	r[3];

		if (!parse_rats(value, r, 3))
			return (EINVAL);
		((t_gps_coord *)slot)->degree = r[0];
		((t_gps_coord *)slot)->minute = r[1];
		((t_gps_coord *)slot)->second = r[2];
		break ;
	}
	case K_GPS_TIME:
	{
		rational	r[3];

		if (!parse_rats(value, r, 3))
			return (EINVAL);
		memcpy(slot, r, sizeof(r));
		break ;
	}
	}

	x->present |= d->flag;
	// a raw copy (tag stored with an unexpected type) would be written twice
	drop_unknown(x, d->tag, (int)d->ifd);
	return (0);
}

// clear the field of d, return 1 if it was set
static int	exif_unset(
	t_exif			*x,
	const t_tag_def	*d
)
{
	int	found;

	if (d->kind == K_ASCII)
	{
		char	**slot = (char **)((char *)x + d->offset);

		found = (*slot != NULL);
		mem_free(*slot);
		*slot = NULL;
	}
	else
	{
		found = (x->present & d->flag) != 0;
		x->present &= ~d->flag;
	}
	return (drop_unknown(x, d->tag, (int)d->ifd) > 0 || found);
}

// tag name (case insensitive) or opcode ("0x010F", "271");
// *def is NULL for an opcode scorpion does not decode
static int	resolve_tag(
	const char		*name,
	const t_tag_def	**def,
	uint16_t		*tag
)
{
	char			*end;
	unsigned long	v;

	*def = exif_tag_lookup(name, strlen(name));
	if (*def)
		return (*tag = (*def)->tag, 1);
	if (name[0] < '0' || name[0] > '9')
		return (0);
	errno = 0;
	v = strtoul(name, &end, 0);
	if (errno || *end || v > UINT16_MAX)
		return (0);
	*tag = (uint16_t)v;
	*def = exif_tag_by_id(*tag);
	return (1);
}

/* ----| Public     |----- */

// set a supported tag, then rewrite the file (only if the value is valid)
int	exif_edit(
	const t_cli *const	cli,
	const char *const	file
)
{
	const t_tag_def	*d;
	uint16_t		tag;
	t_exif			*x;
	int				err;

	if (!resolve_tag(cli->name, &d, &tag))
		return (fprintf(stderr, "scorpion: %s: unknown tag name\n", cli->name), EINVAL);
	if (!d)
		return (fprintf(stderr, "scorpion: 0x%04X: not decoded by scorpion, "
				"it can only be deleted\n", tag), EINVAL);
	if (cli->verbose)
		fprintf(stderr, "scorpion: %s: edit %s (0x%04X) = '%s'\n", file, d->name, d->tag, cli->value);

	x = load_exif(file);
	if (!x)
		x = mem_alloc(sizeof(*x));	// no EXIF yet: write_exif will add one
	if (unlikely(!x))
		return (ENOMEM);

	err = exif_set(x, d, cli->value);
	if (err == EINVAL)
		fprintf(stderr, "scorpion: %s: invalid value '%s' for %s (expected %s)\n",
			file, cli->value, d->name, g_format[d->kind]);
	else if (!err)
		err = write_exif(x, file);
	exif_free(x);
	return (err);
}

// remove a tag (supported, or unknown given by opcode), then rewrite the file
int	exif_delete(
	const t_cli *const	cli,
	const char *const	file
)
{
	const t_tag_def	*d;
	uint16_t		tag;
	t_exif			*x;
	int				found;
	int				err = 0;

	if (!resolve_tag(cli->name, &d, &tag))
		return (fprintf(stderr, "scorpion: %s: unknown tag name\n", cli->name), EINVAL);
	if (cli->verbose)
		fprintf(stderr, "scorpion: %s: delete 0x%04X\n", file, tag);

	x = load_exif(file);
	if (!x)
		return (fprintf(stderr, "scorpion: %s: no EXIF data\n", file), 1);

	found = d ? exif_unset(x, d) : drop_unknown(x, tag, -1) > 0;
	if (!found)
	{
		fprintf(stderr, "scorpion: %s: %s is not present\n", file, cli->name);
		err = 1;
	}
	else
		err = write_exif(x, file);
	exif_free(x);
	return (err);
}
