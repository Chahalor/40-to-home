// Header

/* ----| Headers    |----- */
	/* Standard */
		//...

	/* Internal */
#include "scorpion.h"

	/* External */
		//...

/* ----| Prototypes |----- */

/* index = type, 1 à 12 */
static const size_t	g_type_size[] = {
	0, 1, 1,
	2, 4, 8,
	1, 1, 2,
	4, 8, 4,
	8
};

typedef struct s_entry
{
	uint16_t		tag;
	uint16_t		type;
	uint32_t		count;
	const uint8_t	*val;
}	t_entry;

static int	parse_ifd(
	const t_tiff	*tiff,
	t_exif			*exif,
	uint32_t		off,
	enum e_ifd		kind,
	const int		depth
);

/* ----| Internals  |----- */

static uint16_t	rd16(
	const t_tiff	*tiff,
	const uint8_t	*p
)
{
	if (tiff->little)
		return ((uint16_t)(p[0] | p[1] << 8));
	return ((uint16_t)(p[0] << 8 | p[1]));
}

static uint32_t	rd32(
	const t_tiff	*tiff,
	const uint8_t	*p
)
{
	if (tiff->little)
		return ((uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24);
	return ((uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | (uint32_t)p[3]);
}

static int	in_bounds(
	const t_tiff	*tiff,
	const size_t	off,
	const size_t	n
)
{
	return (off <= tiff->len && n <= tiff->len - off);
}

static t_tiff	*load_exif_jpeg(
	FILE	*f
)
{
	uint8_t	hdr[4];
	t_tiff	*result = NULL;

	fseek(f, 2, SEEK_SET);	// FF D8

	while (fread(hdr, 1, 4, f) == 4 && hdr[0] == 0xFF)
	{
		uint16_t	len = (uint16_t)(hdr[2] << 8 | hdr[3]);

		if (hdr[1] == 0xDA || len < 2)
			break;

		if (hdr[1] == 0xE1 && len - 2 >= 6)
		{
			result = mem_alloc(sizeof(t_tiff) + len - 2);

			if (unlikely(!result))
				return (NULL);

			result->buf = (uint8_t *)(result + 1);
			result->len = len - 2;

			if (fread((uint8_t *)result->buf, 1, len - 2, f) == (size_t)(len - 2)
					&& memcmp(result->buf, "Exif\0\0", 6) == 0)
			{
				result->buf += 6;	// the TIFF starts after "Exif\0\0"
				result->len -= 6;
				return (result);
			}

			mem_free(result);	// another APP1 (XMP...): keep looking
			result = NULL;
			continue;
		}

		fseek(f, len - 2, SEEK_CUR);
	}

	return (NULL);
}

static t_tiff	*load_exif_png(
	FILE	*f
)
{
	uint8_t	hdr[8];
	t_tiff	*result;

	if (fseek(f, 8, SEEK_SET) != 0)
		return (NULL);

	while (fread(hdr, 1, 8, f) == 8)
	{
		uint32_t	len = (uint32_t)hdr[0] << 24 | (uint32_t)hdr[1] << 16
						| (uint32_t)hdr[2] << 8 | (uint32_t)hdr[3];

		if (len > 0x7FFFFFFF || memcmp(hdr + 4, "IEND", 4) == 0)
			break;

		if (memcmp(hdr + 4, "eXIf", 4) == 0)
		{
			result = mem_alloc(sizeof(t_tiff) + len);
			if (unlikely(!result))
				return (NULL);

			result->buf = (uint8_t *)(result + 1);
			result->len = len;

			if (fread((void *)result->buf, 1, len, f) != len)
			{
				mem_free(result);
				return (NULL);
			}

			if (result->len >= 6 && memcmp(result->buf, "Exif\0\0", 6) == 0)
			{
				result->buf += 6;
				result->len -= 6;
			}
			return (result);
		}

		if (fseek(f, (long)len + 4, SEEK_CUR) != 0)
			break;
	}

	return (NULL);
}

static uint32_t	get_uint(
	const t_tiff	*tiff,
	const t_entry	*e,
	uint32_t		i
)
{
	if (e->type == 3)	// short 
		return (rd16(tiff, e->val + i * 2));
	if (e->type == 4)	// long
		return (rd32(tiff, e->val + i * 4));
	if (e->type == 1)	// raw bytes
		return (e->val[i]);

	return (0);
}

static rational	get_rational(
	const t_tiff	*tiff,
	const t_entry	*e,
	uint32_t		i
)
{
	rational	r;

	r.num = rd32(tiff, e->val + i * 8);
	r.den = rd32(tiff, e->val + i * 8 + 4);
	return (r);
}

static char	*get_ascii(
	const t_entry	*e
)
{
	char	*s;

	s = mem_alloc(e->count + 1);
	if (unlikely(!s))
		return (NULL);

	memcpy(s, e->val, e->count);
	s[e->count] = '\0';
	return (s);
}
static srational	get_srational(
	const t_tiff	*tiff,
	const t_entry	*e,
	const uint32_t	i
)
{
	srational	r;

	r.num = (int32_t)rd32(tiff, e->val + i * 8);
	r.den = (int32_t)rd32(tiff, e->val + i * 8 + 4);
	return (r);
}

static void	set_ascii(
	char			**dst,
	const t_entry	*e
)
{
	if (e->type == 2 && !*dst)
		*dst = get_ascii(e);
}

static int	is_uint(
	const t_entry	*e
)
{
	return ((e->type == 1 || e->type == 3 || e->type == 4) && e->count >= 1);
}

static int	is_rational(
	const t_entry	*e,
	const uint32_t	n
)
{
	return (e->type == 5 && e->count >= n);
}

static int	is_srational(
	const t_entry	*e,
	const uint32_t	n
)
{
	return (e->type == 10 && e->count >= n);
}

static void	set_gps_coord(
	t_gps_coord		*c,
	const t_tiff	*tiff,
	const t_entry	*e
)
{
	c->degree = get_rational(tiff, e, 0);
	c->minute = get_rational(tiff, e, 1);
	c->second = get_rational(tiff, e, 2);
}

// keep a tag scorpion does not decode, so it can be printed and written back
static void	add_unknown(
	const t_entry	*e,
	t_exif			*result,
	const enum e_ifd	kind
)
{
	const size_t	size = (size_t)e->count * g_type_size[e->type];
	t_unknow_tag	*u = mem_alloc(sizeof(*u));

	if (unlikely(!u))
		return ;
	*u = (t_unknow_tag){.ifd = kind, .tag = e->tag, .type = e->type,
		.count = e->count, .size = size};
	if (size)
		u->value = mem_dup(e->val, size);
	if (unlikely((size && !u->value) || array_add((void *)&result->unknow_tag, u)))
	{
		mem_free(u->value);
		mem_free(u);
	}
}

static void	handle_entry_main(
	const t_entry	*e,
	const t_tiff	*tiff,
	t_exif			*result,
	const int		depth
)
{
	switch (e->tag)
	{
	case 0x010E:
		set_ascii(&result->description, e);
		break ;
	case 0x010F:
		set_ascii(&result->make, e);
		break ;
	case 0x0110:
		set_ascii(&result->model, e);
		break ;
	case 0x0112:
		if (is_uint(e))
		{
			result->orientation = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_ORIENTATION;
		}
		break ;
	case 0x0131:
		set_ascii(&result->software, e);
		break ;
	case 0x0132:
		set_ascii(&result->datetime, e);
		break ;
	case 0x013B:
		set_ascii(&result->artist, e);
		break ;
	case 0x8298:
		set_ascii(&result->copyright, e);
		break ;
	case 0x8769:
		if (is_uint(e))
			parse_ifd(tiff, result, get_uint(tiff, e, 0), IFD_EXIF, depth + 1);
		break ;
	case 0x8825:
		if (is_uint(e))
			parse_ifd(tiff, result, get_uint(tiff, e, 0), IFD_GPS, depth + 1);
		break ;
	default:
		break ;
	}
}

static void	handle_entry_exif(
	const t_entry	*e,
	const t_tiff	*tiff,
	t_exif			*result,
	const int		depth
)
{
	(void)depth;
	switch (e->tag)
	{
	case 0x829A:
		if (is_rational(e, 1))
		{
			result->exposure_time = get_rational(tiff, e, 0);
			result->present |= EXIF_HAS_EXPOSURE_TIME;
		}
		break ;
	case 0x829D:
		if (is_rational(e, 1))
		{
			result->fnumber = get_rational(tiff, e, 0);
			result->present |= EXIF_HAS_FNUMBER;
		}
		break ;
	case 0x8822:
		if (is_uint(e))
		{
			result->exposure_program = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_EXPOSURE_PROGRAM;
		}
		break ;
	case 0x8827:
		if (is_uint(e))
		{
			result->iso = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_ISO;
		}
		break ;
	case 0x9003:
		set_ascii(&result->date_time_original, e);
		break ;
	case 0x9011:
		set_ascii(&result->offset_time_original, e);
		break ;
	case 0x9204:
		if (is_srational(e, 1))
		{
			result->exposure_bias = get_srational(tiff, e, 0);
			result->present |= EXIF_HAS_EXPOSURE_BIAS;
		}
		break ;
	case 0x9207:
		if (is_uint(e))
		{
			result->metering_mode = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_METERING_MODE;
		}
		break ;
	case 0x9209:
		if (is_uint(e))
		{
			result->flash = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_FLASH;
		}
		break ;
	case 0x920A:
		if (is_rational(e, 1))
		{
			result->focal_length = get_rational(tiff, e, 0);
			result->present |= EXIF_HAS_FOCAL_LENGTH;
		}
		break ;
	case 0xA002:
		if (is_uint(e))
		{
			result->pixel_x_dim = get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_PIXEL_X_DIM;
		}
		break ;
	case 0xA003:
		if (is_uint(e))
		{
			result->pixel_y_dim = get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_PIXEL_Y_DIM;
		}
		break ;
	case 0xA405:
		if (is_uint(e))
		{
			result->focal_length_35mm = (uint16_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_FOCAL_LENGTH_35MM;
		}
		break ;
	case 0xA434:
		set_ascii(&result->lens_model, e);
		break ;
	default:
		break ;
	}
}

static void	handle_entry_gps(
	const t_entry	*e,
	const t_tiff	*tiff,
	t_exif			*result,
	const int		depth
)
{
	(void)depth;
	switch (e->tag)
	{
	case 0x0001:
		if (e->type == 2 && e->count >= 1)
		{
			result->latitude.ref = (char)e->val[0];
			result->present |= EXIF_HAS_LATITUDE_REF;
		}
		break ;
	case 0x0002:
		if (is_rational(e, 3))
		{
			set_gps_coord(&result->latitude, tiff, e);
			result->present |= EXIF_HAS_LATITUDE;
		}
		break ;
	case 0x0003:
		if (e->type == 2 && e->count >= 1)
		{
			result->longitude.ref = (char)e->val[0];
			result->present |= EXIF_HAS_LONGITUDE_REF;
		}
		break ;
	case 0x0004:
		if (is_rational(e, 3))
		{
			set_gps_coord(&result->longitude, tiff, e);
			result->present |= EXIF_HAS_LONGITUDE;
		}
		break ;
	case 0x0005:
		if (is_uint(e))
		{
			result->altitude_ref = (uint8_t)get_uint(tiff, e, 0);
			result->present |= EXIF_HAS_ALTITUDE_REF;
		}
		break ;
	case 0x0006:
		if (is_rational(e, 1))
		{
			result->altitude = get_rational(tiff, e, 0);
			result->present |= EXIF_HAS_ALTITUDE;
		}
		break ;
	case 0x0007:
		if (is_rational(e, 3))
		{
			result->gps_time[0] = get_rational(tiff, e, 0);
			result->gps_time[1] = get_rational(tiff, e, 1);
			result->gps_time[2] = get_rational(tiff, e, 2);
			result->present |= EXIF_HAS_GPS_TIME;
		}
		break ;
	case 0x001D:
		set_ascii(&result->gps_date, e);
		break ;
	default:
		break ;
	}
}

static void	handle_entry(
	const t_tiff	*tiff,
	t_entry		*e,
	enum e_ifd	kind,
	t_exif		*result,
	const int	depth
)
{
	t_exif	before;

	memcpy(&before, result, sizeof(before));
	if (kind == IFD_MAIN)
		handle_entry_main(e, tiff, result, depth);
	else if (kind == IFD_EXIF)
		handle_entry_exif(e, tiff, result, depth);
	else if (kind == IFD_GPS)
		handle_entry_gps(e, tiff, result, depth);

	// nothing decoded it (unknown tag, or known tag with an unexpected type):
	// keep it raw so it is printed and written back instead of being lost
	if (memcmp(&before, result, sizeof(before)) == 0
		&& !(kind == IFD_MAIN && (e->tag == 0x8769 || e->tag == 0x8825)))
		add_unknown(e, result, kind);
}

static int	parse_ifd(
	const t_tiff	*tiff,
	t_exif			*exif,
	uint32_t		off,
	enum e_ifd		kind,
	const int		depth
)
{
	uint16_t		n;
	const uint8_t	*p;
	t_entry			e;
	size_t			size;

	if (unlikely(depth > 4 || !in_bounds(tiff, off, 2)))
		return (0);

	n = rd16(tiff, tiff->buf + off);
	if (unlikely(!in_bounds(tiff, off + 2, 	n * 12)))
		return (0);

	for (uint16_t i = 0; i < n; i++)
	{
		p = tiff->buf + off + 2 + i * 12;

		e.tag = rd16(tiff, p);
		e.type = rd16(tiff, p + 2);
		e.count = rd32(tiff, p + 4);

		if (unlikely(e.type == 0 || e.type > 12))
			continue ;

		size = (size_t)e.count * g_type_size[e.type];
		if (size <= 4)
			e.val = p + 8;
		else if (in_bounds(tiff, rd32(tiff, p + 8), size))
			e.val = tiff->buf + rd32(tiff, p + 8);
		else
			continue;

		handle_entry(tiff, &e, kind, exif, depth);
	}

	return (1);
}

static t_exif	*parse_exif(
	t_tiff	*tiff
)
{
	t_exif		*result = NULL;
	uint32_t	if0d = 0;

	if (!tiff || tiff->len < 8)
		return (NULL);

	if (tiff->buf[0] == 'I' && tiff->buf[1] == 'I')
		tiff->little = 1;
	else if (tiff->buf[0] == 'M' && tiff->buf[1] == 'M')
		tiff->little = 0;
	else
		return (NULL);

	if (rd16(tiff, tiff->buf + 2) != 42)
		return (NULL);

	if0d = rd32(tiff, tiff->buf + 4);

	result = mem_alloc(sizeof(t_exif));
	if (unlikely(!result))
		return (NULL);
	result->little = tiff->little;

	if (!parse_ifd(tiff, result, if0d, IFD_MAIN, 0))
	{
		exif_free(result);
		return (NULL);
	}

	return (result);
}

/* ----| Public     |----- */

void	exif_free(
	t_exif	*exif
)
{
	if (!exif)
		return ;
	mem_free(exif->make);
	mem_free(exif->model);
	mem_free(exif->description);
	mem_free(exif->software);
	mem_free(exif->datetime);
	mem_free(exif->artist);
	mem_free(exif->copyright);
	mem_free(exif->date_time_original);
	mem_free(exif->offset_time_original);
	mem_free(exif->lens_model);
	mem_free(exif->gps_date);
	for (size_t i = 0; i < exif->unknow_tag.length; i++)
	{
		mem_free(exif->unknow_tag.data[i]->value);
		mem_free(exif->unknow_tag.data[i]);
	}
	array_free((void *)&exif->unknow_tag);
	mem_free(exif);
}

// memcmp() == 0 when the file starts with the magic
# define MATCH(buff, magic) (memcmp(buff, magic, (sizeof(magic) - 1)) == 0)
t_exif	*load_exif(
	const char	*filename
)
{
	FILE	*f = NULL;
	t_tiff	*tiff = NULL;
	t_exif	*exif = NULL;
	uint8_t	buff[8] = {0};

	f = fopen(filename, "rb");
	if (unlikely(!f))
	{
		fprintf(stderr, "could not open %s: %s\n", filename, strerror(errno));
		return (NULL);
	}

	if (fread(buff, sizeof(uint8_t), 8, f) < 2)
		fprintf(stderr, "%s: file too short\n", filename);
	else if (MATCH(buff, JPEG_MAGIC))
		tiff = load_exif_jpeg(f);
	else if (MATCH(buff, PNG_MAGIC))
		tiff = load_exif_png(f);
	else if (MATCH(buff, GIF87_MAGIC) || MATCH(buff, GIF89_MAGIC))
		fprintf(stderr, "%s: gif files do not have any exif value to work with\n", filename);
	else if (MATCH(buff, BM_MAGIC))
		fprintf(stderr, "%s: bmp files do not have any exif value to work with\n", filename);
	else
		fprintf(stderr, "%s: unsupported file format\n", filename);

	exif = parse_exif(tiff);

	mem_free(tiff);	// the TIFF bytes live in the same block
	fclose(f);

	return (exif);
}

int	exif_view(
	const t_cli *const	cli,
	const char *const	file
)
{
	t_exif	*exif = NULL;

	if (cli->verbose)
		fprintf(stderr, "scorpion: view %s\n", file);

	exif = load_exif(file);
	if (!exif)
	{
		fprintf(stderr, "%s: no EXIF data\n", file);
		return (1);
	}

	print_exif(exif);

	exif_free(exif);
	return (0);
}

// exif_edit / exif_delete: see edit.c
