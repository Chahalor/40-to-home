# Où trouver les métadonnées : JPEG, PNG, GIF, BMP

Formats téléchargés par Spider : `.jpg/.jpeg`, `.png`, `.gif`, `.bmp`.
Offsets en décimal sauf `0x…`. **BE** = big-endian, **LE** = little-endian.

| Format | EXIF | Autres métadonnées utiles |
|--------|------|---------------------------|
| JPEG   | segment APP1 `Exif\0\0` → TIFF | JFIF (APP0), dimensions (SOFn), commentaire (COM), XMP (APP1) |
| PNG    | chunk `eXIf` → TIFF (rare)     | dimensions (IHDR), `tEXt`/`zTXt`/`iTXt`, date (`tIME`) |
| GIF    | **aucun**                      | dimensions, version, commentaires, XMP (extension application) |
| BMP    | **aucun**                      | dimensions, bpp, compression, résolution, profil ICC (V5) |

Dans tous les cas : `stat()` donne la taille et les dates du fichier.

> Fichier non fiable : vérifier **chaque** offset et longueur contre la taille du fichier
> avant de lire, et limiter la profondeur des IFD (un IFD peut pointer sur lui-même).

---

## JPEG

Suite de **segments**. Chaque segment = `FF` + octet de marqueur + (le plus souvent) une
longueur sur 2 octets BE qui **inclut ces 2 octets** mais pas le `FF xx`.

```
offset 0
┌──────┬──────┐
│  FF  │  D8  │  SOI : début de fichier (pas de longueur)
└──────┴──────┘
offset 2 : premier segment, puis on saute de segment en segment :

  m      m+1    m+2 m+3          m+4 ............ m+2+len-1
┌──────┬──────┬────────────┬─────────────────────────────┐
│  FF  │  xx  │ len (2 BE) │ données (len - 2 octets)    │
└──────┴──────┴────────────┴─────────────────────────────┘
segment suivant : m' = m + 2 + len
```

Marqueurs **sans** longueur : `D8` (SOI), `D9` (EOI), `D0`–`D7` (RSTn), `01`.
Des octets `FF` de remplissage peuvent précéder un marqueur : les ignorer.
**S'arrêter à `FF DA` (SOS)** : après, ce sont les données compressées de l'image.

### Segments intéressants

```
APP1 / EXIF : FF E1
  m      m+2    m+4                         m+10
┌──────┬──────┬───────────────────────────┬───────────────────────────┐
│FF E1 │ len  │ "Exif" 00 00  (6 octets)  │ TIFF (voir § TIFF)        │
└──────┴──────┴───────────────────────────┴───────────────────────────┘
                                          ▲ base de TOUS les offsets EXIF
  taille du TIFF = len - 8

APP1 / XMP : FF E1, données qui commencent par "http://ns.adobe.com/xap/1.0/\0",
  suivi de XML en texte.

APP0 / JFIF : FF E0
  m+4  "JFIF\0"   m+9  version (2 : maj, min)   m+11 unité (0 aucune, 1 dpi, 2 dpcm)
  m+12 densité X (2 BE)   m+14 densité Y (2 BE)

SOFn / dimensions : FF C0..CF sauf C4 (DHT), C8, CC (DAC)
  m+4  précision (1)   m+5  hauteur (2 BE)   m+7  largeur (2 BE)   m+9  nb composantes (1)
  C0 = baseline, C2 = progressive

COM / commentaire : FF FE   m+4 .. : texte (len - 2 octets, pas forcément terminé par \0)
```

---

## TIFF (contenu EXIF, commun à JPEG et PNG)

Tous les offsets ci-dessous sont **relatifs au début du TIFF** (`t`), pas au fichier.

```
  t      t+2    t+4
┌──────┬──────┬──────────────────┐
│ II/MM│ 002A │ offset IFD0 (4)  │   II = little-endian, MM = big-endian
└──────┴──────┴──────────────────┘   → appliquer cet endianness à TOUTES les lectures

IFD à l'offset o :
  o                o+2                                 o+2+12n
┌────────────────┬──────────────┬─────┬──────────────┬──────────────────────┐
│ n entrées (2)  │ entrée 0     │ ... │ entrée n-1   │ offset IFD suivant(4)│
└────────────────┴──────────────┴─────┴──────────────┴──────────────────────┘
                                                       0 = fin ; IFD1 = miniature

Entrée (12 octets) à e = o + 2 + 12*i :
  e        e+2      e+4          e+8
┌────────┬────────┬────────────┬──────────────────────────────┐
│ tag(2) │ type(2)│ count (4)  │ valeur OU offset (4)         │
└────────┴────────┴────────────┴──────────────────────────────┘
  taille = count × taille(type)
  taille ≤ 4 → la valeur est DANS e+8 (calée à gauche)
  taille > 4 → e+8 contient l'offset (depuis t) de la valeur
```

| type | nom       | taille | type | nom        | taille |
|------|-----------|--------|------|------------|--------|
| 1    | BYTE      | 1      | 6    | SBYTE      | 1      |
| 2    | ASCII     | 1      | 7    | UNDEFINED  | 1      |
| 3    | SHORT     | 2      | 8    | SSHORT     | 2      |
| 4    | LONG      | 4      | 9    | SLONG      | 4      |
| 5    | RATIONAL  | 8 (num/den LONG) | 10 | SRATIONAL | 8 |

Sous-IFD (la valeur de l'entrée est un offset vers un autre IFD de même structure) :

```
IFD0 ──┬── 0x8769 ExifIFD ──── 0xA005 InteropIFD
       ├── 0x8825 GPS IFD
       └── offset suivant ──── IFD1 (miniature : 0x0201 offset JPEG, 0x0202 taille)
```

### Tags courants

| IFD   | tag    | nom              | type     |
|-------|--------|------------------|----------|
| IFD0  | 0x010F | Make             | ASCII    |
| IFD0  | 0x0110 | Model            | ASCII    |
| IFD0  | 0x0112 | Orientation      | SHORT    |
| IFD0  | 0x0131 | Software         | ASCII    |
| IFD0  | 0x0132 | DateTime         | ASCII `YYYY:MM:DD HH:MM:SS` |
| IFD0  | 0x013B | Artist           | ASCII    |
| IFD0  | 0x8298 | Copyright        | ASCII    |
| Exif  | 0x829A | ExposureTime     | RATIONAL |
| Exif  | 0x829D | FNumber          | RATIONAL |
| Exif  | 0x8827 | ISO              | SHORT    |
| Exif  | 0x9003 | DateTimeOriginal | ASCII    |
| Exif  | 0x920A | FocalLength      | RATIONAL |
| Exif  | 0xA002 | PixelXDimension  | SHORT/LONG |
| Exif  | 0xA003 | PixelYDimension  | SHORT/LONG |
| GPS   | 0x0001 | LatitudeRef      | ASCII `N`/`S` |
| GPS   | 0x0002 | Latitude         | 3 × RATIONAL (deg, min, sec) |
| GPS   | 0x0003 | LongitudeRef     | ASCII `E`/`W` |
| GPS   | 0x0004 | Longitude        | 3 × RATIONAL |
| GPS   | 0x0006 | Altitude         | RATIONAL |

---

## PNG

Signature puis **chunks** jusqu'à `IEND`. Tout est BE.

```
offset 0
┌──────────────────────────────────────┐
│ 89 50 4E 47 0D 0A 1A 0A  (8 octets)  │ signature
└──────────────────────────────────────┘
offset 8 : chunks

  c          c+4        c+8                    c+8+len
┌──────────┬──────────┬──────────────────────┬──────────┐
│ len (4)  │ type (4) │ données (len octets) │ CRC (4)  │
└──────────┴──────────┴──────────────────────┴──────────┘
chunk suivant : c' = c + 12 + len        (len = données seulement)
```

IHDR est toujours le premier chunk, donc ses champs sont à des offsets fixes :

```
 8  len = 13     12 "IHDR"     16 largeur (4)     20 hauteur (4)
24  bit depth    25 color type (0 gris, 2 RGB, 3 palette, 4 gris+α, 6 RGBA)
26  compression  27 filtre     28 entrelacement   29 CRC
```

| chunk  | contenu |
|--------|---------|
| `eXIf` | **EXIF** : les données sont directement un TIFF (`II`/`MM`…). Certains outils ajoutent quand même `Exif\0\0` devant : tester les deux. |
| `tEXt` | `mot-clé \0 texte` (Latin-1, non compressé) : `Author`, `Description`, `Creation Time`, `Software`… |
| `zTXt` | `mot-clé \0 méthode(1) données-zlib` (texte compressé) |
| `iTXt` | `mot-clé \0 compressé(1) méthode(1) langue \0 mot-clé-traduit \0 texte` (UTF-8). XMP = mot-clé `XML:com.adobe.xmp` |
| `tIME` | dernière modification : année (2) mois jour heure min sec (1 chacun) |
| `pHYs` | pixels par unité X (4), Y (4), unité (1 : 1 = mètre) |

Parcourir **tous** les chunks jusqu'à `IEND` : les métadonnées peuvent être avant ou après `IDAT`.

---

## GIF

Pas d'EXIF. Tout est LE.

```
 0  "GIF87a" ou "GIF89a"  (6)
 6  largeur (2 LE)      8  hauteur (2 LE)
10  packed : bit 7 = table de couleurs globale, bits 0-2 = N
11  couleur de fond     12  aspect ratio
13  table de couleurs globale si bit 7 : 3 × 2^(N+1) octets
```

Ensuite, une suite de blocs, identifiés par leur premier octet :

```
0x21 extension : 0x21 │ label │ sous-blocs
   label 0xF9  Graphic Control (délai d'animation, transparence)
   label 0xFE  Commentaire → texte dans les sous-blocs
   label 0xFF  Application : 1er sous-bloc = 11 octets identifiant
                 "NETSCAPE2.0" → boucle d'animation
                 "XMP DataXMP" → XMP (XML jusqu'au 0x00 final)
   label 0x01  Plain Text

0x2C image : 0x2C │ gauche(2) haut(2) largeur(2) hauteur(2) │ packed(1)
             │ [table locale] │ LZW min code size(1) │ sous-blocs

0x3B fin du fichier

Sous-blocs : [taille n (1)] [n octets] … répété jusqu'à un octet 0x00
```

Nombre d'images (frames) = nombre de blocs `0x2C`.

---

## BMP

Pas d'EXIF. Tout est LE.

```
BITMAPFILEHEADER (14 octets)
 0  "BM"   2  taille du fichier (4)   6  réservé (4)   10  offset des pixels (4)

En-tête DIB à l'offset 14 : sa taille (4 octets à 14) donne la version
  12  BITMAPCOREHEADER   40  BITMAPINFOHEADER   108  V4   124  V5

BITMAPINFOHEADER / V4 / V5 (offsets dans le fichier) :
18  largeur (int32)          22  hauteur (int32, négative = image stockée de haut en bas)
26  plans (2, = 1)           28  bits par pixel (2)
30  compression (4) : 0 RGB, 1 RLE8, 2 RLE4, 3 BITFIELDS, 4 JPEG, 5 PNG
34  taille de l'image (4)    38  pixels/mètre X (4)    42  pixels/mètre Y (4)
46  couleurs utilisées (4)   50  couleurs importantes (4)

V5 uniquement :
14+108 = 122  intent (4)
14+112 = 126  offset du profil ICC (4), relatif au DÉBUT DU HEADER DIB (offset 14)
14+116 = 130  taille du profil ICC (4)

BITMAPCOREHEADER (taille 12), champs en 16 bits :
18 largeur (2)   20 hauteur (2)   22 plans (2)   24 bits par pixel (2)
```
