#ifndef BMP_H
#define BMP_H

#include "arena.h"

#define BMP_SUCCESS             0
#define BMP_ERR_FILE            1   /* couldn't open file */
#define BMP_ERR_BAD_MAGIC       2   /* not a BMP (missing 'BM') */
#define BMP_ERR_UNSUPPORTED     3   /* compressed, paletted, etc. */
#define BMP_ERR_ALLOC           4   /* arena allocation failed */

/*
 * Raw image data returned by BmpLoad.
 *
 * pixels points to width * height * 4 bytes of RGBA data,
 * stored bottom-to-top (first byte = bottom-left pixel),
 * allocated from the provided arena.
 */
typedef struct {
    unsigned char* pixels;  /* RGBA, bottom-to-top row order */
    int width;
    int height;
} BmpImage;

/*
 * Load an uncompressed 24-bit or 32-bit BMP file.
 *
 * Pixel data is allocated from 'a'. The caller controls the
 * lifetime -- the buffer is valid until ArenaClear is called.
 *
 * Returns BMP_SUCCESS on success, or one of the BMP_ERR_*
 * codes on failure.
 *
 * Supported:
 *   - BITMAPINFOHEADER (40-byte) and larger (V4, V5) headers
 *   - 24-bit BGR  (alpha filled to 255)
 *   - 32-bit BGRA
 *   - Top-down and bottom-up row order
 *
 * Not supported:
 *   - RLE or any other compression
 *   - Paletted / indexed color (1, 4, 8 bit)
 *   - OS/2 BITMAPCOREHEADER (12-byte header)
 */
int BmpLoad(const char* path, Arena* a, BmpImage* out);

#endif /* BMP_H */