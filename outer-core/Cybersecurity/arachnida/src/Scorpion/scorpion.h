// Header

#ifndef SCORPION_H
# define SCORPION_H

/* ************************************************************************** */
/*                                 Headers                                    */
/* ************************************************************************** */

/* -----| Systems   |----- */
# include <stdio.h>
# include <stddef.h>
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

# define	JPEG_MAGIC	"\xFF\xD8\xFF"
# define	PNG_MAGIC	"\x89PNG\r\n\x1a\n"
# define	GIF87_MAGIC	"GIF87a"
# define	GIF89_MAGIC	"GIF89a"
# define	BM_MAGIC	"BM"

/* IFD0 */
# define EXIF_HAS_ORIENTATION		(1u << 0)

/* Exif IFD */
# define EXIF_HAS_EXPOSURE_TIME		(1u << 1)
# define EXIF_HAS_FNUMBER			(1u << 2)
# define EXIF_HAS_EXPOSURE_BIAS		(1u << 3)
# define EXIF_HAS_ISO				(1u << 4)
# define EXIF_HAS_EXPOSURE_PROGRAM	(1u << 5)
# define EXIF_HAS_METERING_MODE		(1u << 6)
# define EXIF_HAS_FLASH				(1u << 7)
# define EXIF_HAS_FOCAL_LENGTH		(1u << 8)
# define EXIF_HAS_FOCAL_LENGTH_35MM	(1u << 9)
# define EXIF_HAS_PIXEL_X_DIM		(1u << 10)
# define EXIF_HAS_PIXEL_Y_DIM		(1u << 11)

/* GPS IFD */
# define EXIF_HAS_LATITUDE_REF		(1u << 12)
# define EXIF_HAS_LATITUDE			(1u << 13)
# define EXIF_HAS_LONGITUDE_REF		(1u << 14)
# define EXIF_HAS_LONGITUDE			(1u << 15)
# define EXIF_HAS_ALTITUDE_REF		(1u << 16)
# define EXIF_HAS_ALTITUDE			(1u << 17)
# define EXIF_HAS_GPS_TIME			(1u << 18)

# define EXIF_GPS_COMPLETE	(EXIF_HAS_LATITUDE_REF | EXIF_HAS_LATITUDE \
							| EXIF_HAS_LONGITUDE_REF | EXIF_HAS_LONGITUDE)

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

typedef struct s_cli		t_cli;
typedef struct s_tiff		t_tiff;
typedef struct s_rational	rational;
typedef struct s_srational	srational;
typedef struct s_unknow_tag	t_unknow_tag;
typedef struct s_tag_def	t_tag_def;
typedef struct s_gps_coord	t_gps_coord;
typedef struct s_latitude	t_latitute;
typedef struct s_exif		t_exif;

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

enum e_ifd
{
	IFD_MAIN,
	IFD_EXIF,
	IFD_GPS,
};

// how a supported tag is stored in t_exif (see tags.gperf)
enum e_kind
{
	K_ASCII,		// char *, NULL = absent
	K_U8,			// uint8_t
	K_U16,			// uint16_t
	K_U32,			// uint32_t
	K_RATIONAL,		// rational, "num/den"
	K_SRATIONAL,	// srational, "-num/den"
	K_GPS_REF,		// char in a t_gps_coord: N/S or E/W
	K_GPS_COORD,	// t_gps_coord, "deg/1 min/1 sec/100"
	K_GPS_TIME,		// rational[3], "h/1 m/1 s/1"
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

struct s_tiff
{
	const uint8_t	*buf;
	size_t			len;
	int				little;
};

struct s_rational
{
	uint32_t	num;
	uint32_t	den;
};

struct s_srational
{
	int32_t	num;
	int32_t	den;
};

struct s_gps_coord
{
	char		ref;
	rational	degree;
	rational	minute;
	rational	second;
};

// a tag supported by scorpion, see tags.gperf (name must stay the first field)
struct s_tag_def
{
	const char	*name;
	uint16_t	tag;
	enum e_ifd	ifd;
	enum e_kind	kind;
	size_t		offset;	// offsetof(t_exif, field)
	uint32_t	flag;	// EXIF_HAS_*, 0 for strings (NULL = absent)
};

// tag not decoded by scorpion, kept raw so it can be written back as is
struct s_unknow_tag
{
	enum e_ifd	ifd;	// IFD it was read from
	uint16_t	tag;
	uint16_t	type;	// TIFF type (1..12)
	uint32_t	count;
	uint8_t		*value;	// raw bytes, in the byte order of t_exif.little
	size_t		size;	// count * size of type
};

typedef struct s_exif
{
	uint32_t	present;
	/* IFD0 */
	char		*make;
	char		*model;
	char		*description;
	char		*software;
	char		*datetime;
	char		*artist;
	char		*copyright;
	uint16_t	orientation;
	/* Exif IFD */
	char		*date_time_original;
	char		*offset_time_original;
	rational	exposure_time;
	rational	fnumber;
	srational	exposure_bias;
	uint16_t	iso;
	uint16_t	exposure_program;
	uint16_t	metering_mode;
	uint16_t	flash;
	rational	focal_length;
	uint16_t	focal_length_35mm;
	char		*lens_model;
	uint32_t	pixel_x_dim;
	uint32_t	pixel_y_dim;
	/* GPS IFD */
	t_gps_coord	latitude;
	t_gps_coord	longitude;
	uint8_t		altitude_ref;
	rational	altitude;
	char		*gps_date;
	rational	gps_time[3];

	int						little;		// byte order of the source TIFF
	Array(t_unknow_tag *)	unknow_tag;	// owned (mem_free)
}	t_exif;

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

t_exif	*load_exif(
	const char	*filename
);

void	exif_free(
	t_exif	*exif
);

void	print_exif(
	const t_exif	*exif
);

int	write_exif(
	const t_exif	*exif,
	const char		*filename
);

// tags.c (generated by gperf from tags.gperf): tag of a name, case insensitive
const t_tag_def	*exif_tag_lookup(
	const char	*str,
	size_t		len
);

// tags.c: supported tag of a tag number, NULL if scorpion does not decode it
const t_tag_def	*exif_tag_by_id(
	const uint16_t	tag
);

// tags.c: the whole table (entries with name[0] == '\0' are empty slots)
const t_tag_def	*exif_tags(
	size_t	*count
);

#endif //!SCORPION_H