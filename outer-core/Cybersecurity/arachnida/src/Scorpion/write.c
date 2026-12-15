// Header

/* ----| Headers    |----- */
	/* Standard */
#include <sys/stat.h>
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

	/* Internal */
#include "scorpion.h"

	/* External */
		//...

/* ----| Prototypes |----- */

// APP1 length (2 bytes) covers itself and "Exif\0\0"
#define JPEG_MAX_TIFF	(65535 - 2 - 6)

/* index = TIFF type, 1 to 12 */
static const size_t	g_size[] = {0, 1, 1, 2, 4, 8, 1, 1, 2, 4, 8, 4, 8};

// one entry to write
typedef struct s_out
{
	uint16_t		tag;
	uint16_t		type;
	uint32_t		count;
	size_t			size;
	const uint8_t	*ext;		// value stored elsewhere (string, unknown raw bytes)
	uint8_t			inl[24];	// value encoded here otherwise (3 rationals max)
}	t_out;

typedef struct s_ifd_out
{
	t_out	*e;
	size_t	n;
	size_t	cap;
}	t_ifd_out;

typedef struct s_builder
{
	int			little;
	int			err;
	t_ifd_out	ifd[3];	// IFD_MAIN, IFD_EXIF, IFD_GPS
}	t_builder;

/* ----| Internals  |----- */

static void	wr16(
	uint8_t			*p,
	const uint16_t	v,
	const int		little
)
{
	p[!little] = (uint8_t)v;
	p[little] = (uint8_t)(v >> 8);
}

static void	wr32(
	uint8_t			*p,
	const uint32_t	v,
	const int		little
)
{
	for (int i = 0; i < 4; i++)
		p[little ? i : 3 - i] = (uint8_t)(v >> (8 * i));
}

static uint32_t	be32(
	const uint8_t	*p
)
{
	return ((uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]);
}

// the returned entry is only valid until the next add_()
static t_out	*add_(
	t_builder		*b,
	const enum e_ifd	kind,
	const uint16_t	tag,
	const uint16_t	type,
	const uint32_t	count
)
{
	t_ifd_out	*ifd = &b->ifd[kind];
	t_out		*o;

	if (b->err)
		return (NULL);
	if (ifd->n == ifd->cap)
	{
		o = mem_realloc(ifd->e, (ifd->cap + 32) * sizeof(t_out));
		if (unlikely(!o))
			return (b->err = ENOMEM, NULL);
		ifd->e = o;
		ifd->cap += 32;
	}
	o = &ifd->e[ifd->n++];
	*o = (t_out){.tag = tag, .type = type, .count = count,
		.size = (size_t)count * g_size[type]};
	return (o);
}

static void	add_ascii(
	t_builder *b, const enum e_ifd k, const uint16_t tag, const char *s)
{
	t_out	*o;

	if (s && (o = add_(b, k, tag, 2, (uint32_t)strlen(s) + 1)))
		o->ext = (const uint8_t *)s;	// the '\0' is written too
}

static void	add_ref(
	t_builder *b, const enum e_ifd k, const uint16_t tag, const char ref)
{
	t_out	*o = add_(b, k, tag, 2, 2);

	if (o)
		o->inl[0] = (uint8_t)ref;
}

static void	add_uint(
	t_builder *b, const enum e_ifd k, const uint16_t tag, const uint16_t type,
	const uint32_t v)
{
	t_out	*o = add_(b, k, tag, type, 1);

	if (!o)
		return ;
	if (type == 1)
		o->inl[0] = (uint8_t)v;
	else if (type == 3)
		wr16(o->inl, (uint16_t)v, b->little);
	else
		wr32(o->inl, v, b->little);
}

// n RATIONAL (type 5) or SRATIONAL (type 10, same bits once cast)
static void	add_rational(
	t_builder *b, const enum e_ifd k, const uint16_t tag, const uint16_t type,
	const rational *r, const uint32_t n)
{
	t_out	*o = add_(b, k, tag, type, n);

	for (uint32_t i = 0; o && i < n; i++)
	{
		wr32(o->inl + i * 8, r[i].num, b->little);
		wr32(o->inl + i * 8 + 4, r[i].den, b->little);
	}
}

static void	add_coord(
	t_builder *b, const uint16_t tag, const t_gps_coord *c)
{
	const rational	r[3] = {c->degree, c->minute, c->second};

	add_rational(b, IFD_GPS, tag, 5, r, 3);
}

// offsets that point inside the old TIFF: they would be wrong once rewritten
static int	is_pointer_tag(
	const uint16_t	tag
)
{
	return (tag == 0x8769 || tag == 0x8825 || tag == 0xA005 || tag == 0x014A);
}

static void	collect(
	t_builder		*b,
	const t_exif	*x
)
{
	const srational	bias = x->exposure_bias;
	const rational	ubias = {(uint32_t)bias.num, (uint32_t)bias.den};

	/* IFD0 */
	add_ascii(b, IFD_MAIN, 0x010E, x->description);
	add_ascii(b, IFD_MAIN, 0x010F, x->make);
	add_ascii(b, IFD_MAIN, 0x0110, x->model);
	if (x->present & EXIF_HAS_ORIENTATION)
		add_uint(b, IFD_MAIN, 0x0112, 3, x->orientation);
	add_ascii(b, IFD_MAIN, 0x0131, x->software);
	add_ascii(b, IFD_MAIN, 0x0132, x->datetime);
	add_ascii(b, IFD_MAIN, 0x013B, x->artist);
	add_ascii(b, IFD_MAIN, 0x8298, x->copyright);

	/* Exif IFD */
	if (x->present & EXIF_HAS_EXPOSURE_TIME)
		add_rational(b, IFD_EXIF, 0x829A, 5, &x->exposure_time, 1);
	if (x->present & EXIF_HAS_FNUMBER)
		add_rational(b, IFD_EXIF, 0x829D, 5, &x->fnumber, 1);
	if (x->present & EXIF_HAS_EXPOSURE_PROGRAM)
		add_uint(b, IFD_EXIF, 0x8822, 3, x->exposure_program);
	if (x->present & EXIF_HAS_ISO)
		add_uint(b, IFD_EXIF, 0x8827, 3, x->iso);
	add_ascii(b, IFD_EXIF, 0x9003, x->date_time_original);
	add_ascii(b, IFD_EXIF, 0x9011, x->offset_time_original);
	if (x->present & EXIF_HAS_EXPOSURE_BIAS)
		add_rational(b, IFD_EXIF, 0x9204, 10, &ubias, 1);
	if (x->present & EXIF_HAS_METERING_MODE)
		add_uint(b, IFD_EXIF, 0x9207, 3, x->metering_mode);
	if (x->present & EXIF_HAS_FLASH)
		add_uint(b, IFD_EXIF, 0x9209, 3, x->flash);
	if (x->present & EXIF_HAS_FOCAL_LENGTH)
		add_rational(b, IFD_EXIF, 0x920A, 5, &x->focal_length, 1);
	if (x->present & EXIF_HAS_PIXEL_X_DIM)
		add_uint(b, IFD_EXIF, 0xA002, 4, x->pixel_x_dim);
	if (x->present & EXIF_HAS_PIXEL_Y_DIM)
		add_uint(b, IFD_EXIF, 0xA003, 4, x->pixel_y_dim);
	if (x->present & EXIF_HAS_FOCAL_LENGTH_35MM)
		add_uint(b, IFD_EXIF, 0xA405, 3, x->focal_length_35mm);
	add_ascii(b, IFD_EXIF, 0xA434, x->lens_model);

	/* GPS IFD */
	if (x->present & EXIF_HAS_LATITUDE_REF)
		add_ref(b, IFD_GPS, 0x0001, x->latitude.ref);
	if (x->present & EXIF_HAS_LATITUDE)
		add_coord(b, 0x0002, &x->latitude);
	if (x->present & EXIF_HAS_LONGITUDE_REF)
		add_ref(b, IFD_GPS, 0x0003, x->longitude.ref);
	if (x->present & EXIF_HAS_LONGITUDE)
		add_coord(b, 0x0004, &x->longitude);
	if (x->present & EXIF_HAS_ALTITUDE_REF)
		add_uint(b, IFD_GPS, 0x0005, 1, x->altitude_ref);
	if (x->present & EXIF_HAS_ALTITUDE)
		add_rational(b, IFD_GPS, 0x0006, 5, &x->altitude, 1);
	if (x->present & EXIF_HAS_GPS_TIME)
		add_rational(b, IFD_GPS, 0x0007, 5, x->gps_time, 3);
	add_ascii(b, IFD_GPS, 0x001D, x->gps_date);

	/* tags scorpion does not decode, written back raw (same byte order) */
	for (size_t i = 0; i < x->unknow_tag.length; i++)
	{
		const t_unknow_tag	*u = x->unknow_tag.data[i];
		t_out				*o;

		if (is_pointer_tag(u->tag) || u->type == 0 || u->type > 12)
			continue ;
		o = add_(b, u->ifd, u->tag, u->type, u->count);
		if (o)
			o->ext = u->value;
	}

	/* sub-IFD pointers, their value is set once the layout is known */
	if (b->ifd[IFD_EXIF].n)
		add_uint(b, IFD_MAIN, 0x8769, 4, 0);
	if (b->ifd[IFD_GPS].n)
		add_uint(b, IFD_MAIN, 0x8825, 4, 0);
}

static int	cmp_tag(
	const void	*a,
	const void	*b
)
{
	return ((int)((const t_out *)a)->tag - (int)((const t_out *)b)->tag);
}

// entry table + next-IFD offset + values that do not fit in 4 bytes (word aligned)
static size_t	ifd_size(
	const t_ifd_out	*ifd
)
{
	size_t	size = 2 + 12 * ifd->n + 4;

	for (size_t i = 0; i < ifd->n; i++)
		if (ifd->e[i].size > 4)
			size += ifd->e[i].size + (ifd->e[i].size & 1);
	return (size);
}

static void	set_pointer(
	t_builder		*b,
	const uint16_t	tag,
	const uint32_t	off
)
{
	t_ifd_out	*ifd = &b->ifd[IFD_MAIN];

	for (size_t i = 0; i < ifd->n; i++)
		if (ifd->e[i].tag == tag)
			wr32(ifd->e[i].inl, off, b->little);
}

static void	emit_ifd(
	const t_builder	*b,
	const t_ifd_out	*ifd,
	uint8_t			*out,
	const size_t	off
)
{
	size_t	data = off + 2 + 12 * ifd->n + 4;

	wr16(out + off, (uint16_t)ifd->n, b->little);
	for (size_t i = 0; i < ifd->n; i++)
	{
		const t_out		*e = &ifd->e[i];
		const uint8_t	*src = e->ext ? e->ext : e->inl;
		uint8_t			*p = out + off + 2 + 12 * i;

		wr16(p, e->tag, b->little);
		wr16(p + 2, e->type, b->little);
		wr32(p + 4, e->count, b->little);
		if (e->size <= 4)
			memcpy(p + 8, src, e->size);	// left aligned, rest stays 0
		else
		{
			wr32(p + 8, (uint32_t)data, b->little);
			memcpy(out + data, src, e->size);
			data += e->size + (e->size & 1);
		}
	}
	// next IFD offset stays 0: IFD1 (thumbnail) is not kept
}

// t_exif -> TIFF bytes (header, IFD0, Exif IFD, GPS IFD)
static uint8_t	*build_tiff(
	const t_exif	*exif,
	size_t			*len
)
{
	t_builder	b = {.little = exif->little};
	size_t		off[3] = {8, 0, 0};
	size_t		size[3];
	uint8_t		*out = NULL;

	collect(&b, exif);
	if (b.err)
		goto end;

	for (int k = 0; k < 3; k++)
	{
		if (b.ifd[k].n)
			qsort(b.ifd[k].e, b.ifd[k].n, sizeof(t_out), cmp_tag);	// TIFF: ascending tags
		size[k] = (k == IFD_MAIN || b.ifd[k].n) ? ifd_size(&b.ifd[k]) : 0;
	}
	off[IFD_EXIF] = off[IFD_MAIN] + size[IFD_MAIN];
	off[IFD_GPS] = off[IFD_EXIF] + size[IFD_EXIF];
	*len = off[IFD_GPS] + size[IFD_GPS];
	if (*len > UINT32_MAX)
	{
		b.err = EFBIG;
		goto end;
	}
	set_pointer(&b, 0x8769, (uint32_t)off[IFD_EXIF]);
	set_pointer(&b, 0x8825, (uint32_t)off[IFD_GPS]);

	out = mem_alloc(*len);	// zeroed: padding and unused value bytes are 0
	if (unlikely(!out))
	{
		b.err = ENOMEM;
		goto end;
	}
	out[0] = out[1] = b.little ? 'I' : 'M';
	wr16(out + 2, 42, b.little);
	wr32(out + 4, 8, b.little);
	for (int k = 0; k < 3; k++)
		if (size[k])
			emit_ifd(&b, &b.ifd[k], out, off[k]);

end:
	for (int k = 0; k < 3; k++)
		mem_free(b.ifd[k].e);
	errno = b.err;
	return (out);
}

static uint32_t	crc32_update(
	uint32_t		crc,
	const uint8_t	*p,
	size_t			n
)
{
	while (n--)
	{
		crc ^= *p++;
		for (int k = 0; k < 8; k++)
			crc = (crc >> 1) ^ (0xEDB88320u & -(crc & 1));
	}
	return (crc);
}

// [start, end) = the EXIF APP1 to replace, or an empty range where to insert it
static int	find_jpeg(
	const uint8_t	*d,
	const size_t	len,
	size_t			*start,
	size_t			*end
)
{
	size_t	pos = 2;
	size_t	insert = 2;

	while (pos + 4 <= len)
	{
		const uint8_t	mk = d[pos + 1];
		size_t			seg;

		if (d[pos] != 0xFF)
			return (EINVAL);
		if (mk == 0xFF)	// fill byte
		{
			pos++;
			continue ;
		}
		if (mk == 0xDA || mk == 0xD9)	// image data / end: no more metadata
			break ;
		if (mk == 0x01 || (mk >= 0xD0 && mk <= 0xD7))	// markers without length
		{
			pos += 2;
			continue ;
		}
		seg = (size_t)d[pos + 2] << 8 | d[pos + 3];
		if (seg < 2 || seg > len - pos - 2)
			return (EINVAL);
		if (mk == 0xE1 && seg >= 8 && memcmp(d + pos + 4, "Exif\0\0", 6) == 0)
		{
			*start = pos;
			*end = pos + 2 + seg;
			return (0);
		}
		if (mk == 0xE0 && pos == insert)	// JFIF APP0 must stay first
			insert = pos + 2 + seg;
		pos += 2 + seg;
	}
	*start = insert;
	*end = insert;
	return (0);
}

// [start, end) = the eXIf chunk to replace, or an empty range before the first IDAT
static int	find_png(
	const uint8_t	*d,
	const size_t	len,
	size_t			*start,
	size_t			*end
)
{
	size_t	pos = 8;
	size_t	insert = 0;

	while (pos + 12 <= len)
	{
		const size_t	clen = be32(d + pos);
		const uint8_t	*type = d + pos + 4;

		if (clen > len - pos - 12)
			return (EINVAL);
		if (memcmp(type, "eXIf", 4) == 0)
		{
			*start = pos;
			*end = pos + 12 + clen;
			return (0);
		}
		if (!insert && (memcmp(type, "IDAT", 4) == 0 || memcmp(type, "IEND", 4) == 0))
			insert = pos;
		if (memcmp(type, "IEND", 4) == 0)
			break ;
		pos += 12 + clen;
	}
	if (!insert)
		return (EINVAL);
	*start = insert;
	*end = insert;
	return (0);
}

// new APP1 segment or eXIf chunk holding the TIFF
static uint8_t	*build_block(
	const int		png,
	const uint8_t	*tiff,
	const size_t	tlen,
	size_t			*blen
)
{
	uint8_t		*blk;
	uint32_t	crc;

	if (png ? tlen > 0x7FFFFFFF : tlen > JPEG_MAX_TIFF)
		return (errno = EFBIG, NULL);
	*blen = png ? 4 + 4 + tlen + 4 : 2 + 2 + 6 + tlen;
	blk = mem_alloc(*blen);
	if (unlikely(!blk))
		return (errno = ENOMEM, NULL);
	if (png)
	{
		wr32(blk, (uint32_t)tlen, 0);
		memcpy(blk + 4, "eXIf", 4);
		memcpy(blk + 8, tiff, tlen);
		crc = crc32_update(0xFFFFFFFFu, blk + 4, 4 + tlen) ^ 0xFFFFFFFFu;
		wr32(blk + 8 + tlen, crc, 0);
	}
	else
	{
		blk[0] = 0xFF;
		blk[1] = 0xE1;
		wr16(blk + 2, (uint16_t)(2 + 6 + tlen), 0);
		memcpy(blk + 4, "Exif\0\0", 6);
		memcpy(blk + 10, tiff, tlen);
	}
	return (blk);
}

static uint8_t	*read_file(
	const char	*path,
	size_t		*len
)
{
	FILE	*f = fopen(path, "rb");
	uint8_t	*data = NULL;
	long	size;

	if (!f)
		return (NULL);
	if (fseek(f, 0, SEEK_END) == 0 && (size = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0)
	{
		data = mem_alloc((size_t)size);
		if (data && fread(data, 1, (size_t)size, f) != (size_t)size)
		{
			mem_free(data);
			data = NULL;
			errno = EIO;
		}
		*len = (size_t)size;
	}
	else
		errno = EINVAL;
	fclose(f);
	return (data);
}

// write head + blk + tail to a temp file, then rename it over path:
// the image is never left half written
static int	replace_file(
	const char		*path,
	const uint8_t	*d,
	const size_t	len,
	const size_t	start,
	const size_t	end,
	const uint8_t	*blk,
	const size_t	blen
)
{
	char		tmp[PATH_MAX];
	struct stat	st;
	FILE		*f;
	int			ok;

	if (snprintf(tmp, sizeof(tmp), "%s.scorpion-tmp", path) >= (int)sizeof(tmp))
		return (ENAMETOOLONG);
	if (stat(path, &st) != 0)
		return (errno);
	f = fopen(tmp, "wb");
	if (!f)
		return (errno);

	ok = fwrite(d, 1, start, f) == start
		&& fwrite(blk, 1, blen, f) == blen
		&& fwrite(d + end, 1, len - end, f) == len - end;
	ok = (fclose(f) == 0) && ok;
	if (ok)
		ok = chmod(tmp, st.st_mode & 07777) == 0 && rename(tmp, path) == 0;
	if (!ok)
	{
		const int	err = errno ? errno : EIO;

		unlink(tmp);
		return (err);
	}
	return (0);
}

/* ----| Public     |----- */

/**
 * Rebuild the EXIF of `exif` (known fields + unknown tags) and write it in
 * place of the EXIF block of `filename` (JPEG APP1 / PNG eXIf), or insert one.
 * Not kept: IFD1 (thumbnail) and the Interop IFD.
 * return: 0 on success, an errno otherwise
*/
int	write_exif(
	const t_exif	*exif,
	const char		*filename
)
{
	uint8_t	*tiff = NULL;
	uint8_t	*data = NULL;
	uint8_t	*blk = NULL;
	size_t	tlen = 0;
	size_t	len = 0;
	size_t	blen = 0;
	size_t	start;
	size_t	end;
	int		png;
	int		err = 0;

	data = read_file(filename, &len);
	if (!data)
	{
		err = errno;
		goto end;
	}

	png = len >= 8 && memcmp(data, PNG_MAGIC, 8) == 0;
	if (!png && !(len >= 3 && memcmp(data, JPEG_MAGIC, 3) == 0))
	{
		err = ENOTSUP;	// only JPEG and PNG can hold EXIF
		goto end;
	}
	err = png ? find_png(data, len, &start, &end) : find_jpeg(data, len, &start, &end);
	if (err)
		goto end;

	tiff = build_tiff(exif, &tlen);
	if (tiff)
		blk = build_block(png, tiff, tlen, &blen);
	if (!blk)
	{
		err = errno ? errno : ENOMEM;
		goto end;
	}
	err = replace_file(filename, data, len, start, end, blk, blen);

end:
	if (err)
		fprintf(stderr, "scorpion: %s: could not write EXIF: %s\n", filename, strerror(err));
	mem_free(blk);
	mem_free(tiff);
	mem_free(data);
	return (err);
}
