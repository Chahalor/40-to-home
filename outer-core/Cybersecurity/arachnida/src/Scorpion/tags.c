/* ANSI-C code produced by gperf version 3.1 */
/* Command-line: gperf --output-file=src/Scorpion/tags.c src/Scorpion/tags.gperf  */
/* Computed positions: -k'4,6,9' */

#if !((' ' == 32) && ('!' == 33) && ('"' == 34) && ('#' == 35) \
      && ('%' == 37) && ('&' == 38) && ('\'' == 39) && ('(' == 40) \
      && (')' == 41) && ('*' == 42) && ('+' == 43) && (',' == 44) \
      && ('-' == 45) && ('.' == 46) && ('/' == 47) && ('0' == 48) \
      && ('1' == 49) && ('2' == 50) && ('3' == 51) && ('4' == 52) \
      && ('5' == 53) && ('6' == 54) && ('7' == 55) && ('8' == 56) \
      && ('9' == 57) && (':' == 58) && (';' == 59) && ('<' == 60) \
      && ('=' == 61) && ('>' == 62) && ('?' == 63) && ('A' == 65) \
      && ('B' == 66) && ('C' == 67) && ('D' == 68) && ('E' == 69) \
      && ('F' == 70) && ('G' == 71) && ('H' == 72) && ('I' == 73) \
      && ('J' == 74) && ('K' == 75) && ('L' == 76) && ('M' == 77) \
      && ('N' == 78) && ('O' == 79) && ('P' == 80) && ('Q' == 81) \
      && ('R' == 82) && ('S' == 83) && ('T' == 84) && ('U' == 85) \
      && ('V' == 86) && ('W' == 87) && ('X' == 88) && ('Y' == 89) \
      && ('Z' == 90) && ('[' == 91) && ('\\' == 92) && (']' == 93) \
      && ('^' == 94) && ('_' == 95) && ('a' == 97) && ('b' == 98) \
      && ('c' == 99) && ('d' == 100) && ('e' == 101) && ('f' == 102) \
      && ('g' == 103) && ('h' == 104) && ('i' == 105) && ('j' == 106) \
      && ('k' == 107) && ('l' == 108) && ('m' == 109) && ('n' == 110) \
      && ('o' == 111) && ('p' == 112) && ('q' == 113) && ('r' == 114) \
      && ('s' == 115) && ('t' == 116) && ('u' == 117) && ('v' == 118) \
      && ('w' == 119) && ('x' == 120) && ('y' == 121) && ('z' == 122) \
      && ('{' == 123) && ('|' == 124) && ('}' == 125) && ('~' == 126))
/* The character set is not based on ISO-646.  */
#error "gperf generated tables don't work with this execution character set. Please report a bug to <bug-gperf@gnu.org>."
#endif

#line 1 "src/Scorpion/tags.gperf"

// Tags supported by scorpion: name -> (tag, IFD, how it is stored in t_exif),
// with a perfect hash.
// tags.c is GENERATED from this file and committed: after adding a tag here
// (and its case in exif.c), run `make` with gperf installed and commit tags.c.
#include "scorpion.h"

#define TOTAL_KEYWORDS 30
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 18
#define MIN_HASH_VALUE 3
#define MAX_HASH_VALUE 49
/* maximum key range = 47, duplicates = 0 */

#ifndef GPERF_DOWNCASE
#define GPERF_DOWNCASE 1
static unsigned char gperf_downcase[256] =
  {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,
     15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,
     30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,
     45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,
     60,  61,  62,  63,  64,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106,
    107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121,
    122,  91,  92,  93,  94,  95,  96,  97,  98,  99, 100, 101, 102, 103, 104,
    105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119,
    120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134,
    135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149,
    150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164,
    165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179,
    180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194,
    195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209,
    210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224,
    225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
    240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254,
    255
  };
#endif

#ifndef GPERF_CASE_STRNCMP
#define GPERF_CASE_STRNCMP 1
static int
gperf_case_strncmp (register const char *s1, register const char *s2, register size_t n)
{
  for (; n > 0;)
    {
      unsigned char c1 = gperf_downcase[(unsigned char)*s1++];
      unsigned char c2 = gperf_downcase[(unsigned char)*s2++];
      if (c1 != 0 && c1 == c2)
        {
          n--;
          continue;
        }
      return (int)c1 - (int)c2;
    }
  return 0;
}
#endif

#ifdef __GNUC__
__inline
#else
#ifdef __cplusplus
inline
#endif
#endif
static unsigned int
exif_tag_hash (register const char *str, register size_t len)
{
  static const unsigned char asso_values[] =
    {
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 20, 15,  0, 25, 10,
      50,  0, 50,  0, 50, 50,  5,  0, 15,  0,
      15, 50, 50,  5,  0, 15, 50, 50,  5,  0,
      50, 50, 50, 50, 50, 50, 50, 20, 15,  0,
      25, 10, 50,  0, 50,  0, 50, 50,  5,  0,
      15,  0, 15, 50, 50,  5,  0, 15, 50, 50,
       5,  0, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
      50, 50, 50, 50, 50, 50
    };
  register unsigned int hval = len;

  switch (hval)
    {
      default:
        hval += asso_values[(unsigned char)str[8]];
      /*FALLTHROUGH*/
      case 8:
      case 7:
      case 6:
        hval += asso_values[(unsigned char)str[5]];
      /*FALLTHROUGH*/
      case 5:
      case 4:
        hval += asso_values[(unsigned char)str[3]];
      /*FALLTHROUGH*/
      case 3:
        break;
    }
  return hval;
}

static const struct s_tag_def wordlist[] =
  {
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 31 "src/Scorpion/tags.gperf"
    {"ISO",				0x8827,	IFD_EXIF,	K_U16,			offsetof(t_exif, iso),					EXIF_HAS_ISO},
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
#line 26 "src/Scorpion/tags.gperf"
    {"Artist",				0x013B,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, artist),				0},
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
#line 27 "src/Scorpion/tags.gperf"
    {"Copyright",			0x8298,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, copyright),			0},
#line 36 "src/Scorpion/tags.gperf"
    {"Flash",				0x9209,	IFD_EXIF,	K_U16,			offsetof(t_exif, flash),				EXIF_HAS_FLASH},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 48 "src/Scorpion/tags.gperf"
    {"GPSTimeStamp",		0x0007,	IFD_GPS,	K_GPS_TIME,		offsetof(t_exif, gps_time),				EXIF_HAS_GPS_TIME},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 21 "src/Scorpion/tags.gperf"
    {"Make",				0x010F,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, make),					0},
#line 22 "src/Scorpion/tags.gperf"
    {"Model",				0x0110,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, model),				0},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 29 "src/Scorpion/tags.gperf"
    {"FNumber",			0x829D,	IFD_EXIF,	K_RATIONAL,		offsetof(t_exif, fnumber),				EXIF_HAS_FNUMBER},
#line 25 "src/Scorpion/tags.gperf"
    {"DateTime",			0x0132,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, datetime),				0},
#line 41 "src/Scorpion/tags.gperf"
    {"LensModel",			0xA434,	IFD_EXIF,	K_ASCII,		offsetof(t_exif, lens_model),			0},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 23 "src/Scorpion/tags.gperf"
    {"Orientation",		0x0112,	IFD_MAIN,	K_U16,			offsetof(t_exif, orientation),			EXIF_HAS_ORIENTATION},
#line 35 "src/Scorpion/tags.gperf"
    {"MeteringMode",		0x9207,	IFD_EXIF,	K_U16,			offsetof(t_exif, metering_mode),		EXIF_HAS_METERING_MODE},
#line 33 "src/Scorpion/tags.gperf"
    {"OffsetTimeOriginal",	0x9011,	IFD_EXIF,	K_ASCII,		offsetof(t_exif, offset_time_original),	0},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 39 "src/Scorpion/tags.gperf"
    {"PixelYDimension",	0xA003,	IFD_EXIF,	K_U32,			offsetof(t_exif, pixel_y_dim),			EXIF_HAS_PIXEL_Y_DIM},
#line 32 "src/Scorpion/tags.gperf"
    {"DateTimeOriginal",	0x9003,	IFD_EXIF,	K_ASCII,		offsetof(t_exif, date_time_original),	0},
#line 28 "src/Scorpion/tags.gperf"
    {"ExposureTime",		0x829A,	IFD_EXIF,	K_RATIONAL,		offsetof(t_exif, exposure_time),		EXIF_HAS_EXPOSURE_TIME},
#line 24 "src/Scorpion/tags.gperf"
    {"Software",			0x0131,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, software),				0},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 38 "src/Scorpion/tags.gperf"
    {"PixelXDimension",	0xA002,	IFD_EXIF,	K_U32,			offsetof(t_exif, pixel_x_dim),			EXIF_HAS_PIXEL_X_DIM},
#line 43 "src/Scorpion/tags.gperf"
    {"GPSLatitude",		0x0002,	IFD_GPS,	K_GPS_COORD,	offsetof(t_exif, latitude),				EXIF_HAS_LATITUDE},
#line 45 "src/Scorpion/tags.gperf"
    {"GPSLongitude",		0x0004,	IFD_GPS,	K_GPS_COORD,	offsetof(t_exif, longitude),			EXIF_HAS_LONGITUDE},
    {"",0,IFD_MAIN,K_ASCII,0,0},
#line 42 "src/Scorpion/tags.gperf"
    {"GPSLatitudeRef",		0x0001,	IFD_GPS,	K_GPS_REF,		offsetof(t_exif, latitude),				EXIF_HAS_LATITUDE_REF},
#line 44 "src/Scorpion/tags.gperf"
    {"GPSLongitudeRef",	0x0003,	IFD_GPS,	K_GPS_REF,		offsetof(t_exif, longitude),			EXIF_HAS_LONGITUDE_REF},
#line 37 "src/Scorpion/tags.gperf"
    {"FocalLength",		0x920A,	IFD_EXIF,	K_RATIONAL,		offsetof(t_exif, focal_length),			EXIF_HAS_FOCAL_LENGTH},
#line 49 "src/Scorpion/tags.gperf"
    {"GPSDateStamp",		0x001D,	IFD_GPS,	K_ASCII,		offsetof(t_exif, gps_date),				0},
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
#line 40 "src/Scorpion/tags.gperf"
    {"FocalLength35mm",	0xA405,	IFD_EXIF,	K_U16,			offsetof(t_exif, focal_length_35mm),	EXIF_HAS_FOCAL_LENGTH_35MM},
#line 20 "src/Scorpion/tags.gperf"
    {"ImageDescription",	0x010E,	IFD_MAIN,	K_ASCII,		offsetof(t_exif, description),			0},
#line 34 "src/Scorpion/tags.gperf"
    {"ExposureBias",		0x9204,	IFD_EXIF,	K_SRATIONAL,	offsetof(t_exif, exposure_bias),		EXIF_HAS_EXPOSURE_BIAS},
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
#line 30 "src/Scorpion/tags.gperf"
    {"ExposureProgram",	0x8822,	IFD_EXIF,	K_U16,			offsetof(t_exif, exposure_program),		EXIF_HAS_EXPOSURE_PROGRAM},
#line 47 "src/Scorpion/tags.gperf"
    {"GPSAltitude",		0x0006,	IFD_GPS,	K_RATIONAL,		offsetof(t_exif, altitude),				EXIF_HAS_ALTITUDE},
    {"",0,IFD_MAIN,K_ASCII,0,0}, {"",0,IFD_MAIN,K_ASCII,0,0},
#line 46 "src/Scorpion/tags.gperf"
    {"GPSAltitudeRef",		0x0005,	IFD_GPS,	K_U8,			offsetof(t_exif, altitude_ref),			EXIF_HAS_ALTITUDE_REF}
  };

const struct s_tag_def *
exif_tag_lookup (register const char *str, register size_t len)
{
  if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
    {
      register unsigned int key = exif_tag_hash (str, len);

      if (key <= MAX_HASH_VALUE)
        {
          register const char *s = wordlist[key].name;

          if ((((unsigned char)*str ^ (unsigned char)*s) & ~32) == 0 && !gperf_case_strncmp (str, s, len) && s[len] == '\0')
            return &wordlist[key];
        }
    }
  return 0;
}
#line 50 "src/Scorpion/tags.gperf"

// supported tag of a tag number (opcode given on the command line), or NULL
const t_tag_def	*exif_tag_by_id(
	const uint16_t	tag
)
{
	for (size_t i = 0; i < sizeof(wordlist) / sizeof(*wordlist); i++)
		if (wordlist[i].name[0] && wordlist[i].tag == tag)
			return (&wordlist[i]);
	return (NULL);
}

// the whole table, to walk it (slots with an empty name are holes of the hash)
const t_tag_def	*exif_tags(
	size_t	*count
)
{
	*count = sizeof(wordlist) / sizeof(*wordlist);
	return (wordlist);
}
