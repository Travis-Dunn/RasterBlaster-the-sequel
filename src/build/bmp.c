#include "bmp.h"

#include <stdio.h>
#include <string.h>

/*
 * bmp.c - BMP file loader
 *
 * Loads uncompressed 24-bit and 32-bit BMP files into an
 * RGBA pixel buffer allocated from an Arena.
 *
 * BMP layout (little-endian):
 *
 *   File header (14 bytes):
 *     [0..1]   'B','M' signature
 *     [2..5]   file size in bytes
 *     [6..9]   reserved (zero)
 *     [10..13] offset from file start to pixel data
 *
 *   Info header (40+ bytes, BITMAPINFOHEADER):
 *     [14..17] header size (40 for BITMAPINFOHEADER)
 *     [18..21] image width in pixels (signed)
 *     [22..25] image height in pixels (signed, negative = top-down)
 *     [26..27] color planes (must be 1)
 *     [28..29] bits per pixel (we accept 24 or 32)
 *     [30..33] compression method (we accept 0 = BI_RGB only)
 *     [34..37] image data size (can be 0 for BI_RGB)
 *     [38..45] pixels per meter (ignored)
 *     [46..49] palette size (ignored, must be 0 for our purposes)
 *     [50..53] important colors (ignored)
 *
 *   Pixel data:
 *     Rows stored bottom-to-top (unless height is negative).
 *     Each row is padded to a 4-byte boundary.
 *     24-bit: BGR byte order.
 *     32-bit: BGRA byte order.
 *
 * C89: no stdint, no // comments, declarations before statements.
 */

/*
 * Read a little-endian unsigned 16-bit value from a byte buffer.
 */
static unsigned long ReadU16(const unsigned char* p) {
    return (unsigned long)p[0]
         | ((unsigned long)p[1] << 8);
}

/*
 * Read a little-endian unsigned 32-bit value from a byte buffer.
 */
static unsigned long ReadU32(const unsigned char* p) {
    return (unsigned long)p[0]
         | ((unsigned long)p[1] << 8)
         | ((unsigned long)p[2] << 16)
         | ((unsigned long)p[3] << 24);
}

/*
 * Read a little-endian signed 32-bit value from a byte buffer.
 * BMP stores width and height as signed 32-bit integers.
 */
static long ReadS32(const unsigned char* p) {
    unsigned long u = ReadU32(p);
    /* If the high bit is set, it's negative in two's complement.
     * Cast through unsigned long to avoid UB on overflow. */
    if (u >= 2147483648UL) {
        return -((long)(4294967295UL - u + 1UL));
    }
    return (long)u;
}

int BmpLoad(const char* path, Arena* a, BmpImage* out) {
    FILE* f;
    unsigned char hdr[54];
    unsigned long headerSize, compression, bpp, pixelOffset;
    long w, h;
    int topDown, srcStride, dstStride, y;
    unsigned long pixelBufSize;
    unsigned char* pixels;
    unsigned char* row;

    out->pixels = 0;
    out->width = 0;
    out->height = 0;

    f = fopen(path, "rb");
    if (!f) {
        printf("BmpLoad: can't open '%s'\n", path);
        return BMP_ERR_FILE;
    }

    /* --- Read and validate file header + info header --- */

    if (fread(hdr, 1, 54, f) != 54) {
        printf("BmpLoad: file too small for BMP header\n");
        fclose(f);
        return BMP_ERR_BAD_MAGIC;
    }

    if (hdr[0] != 'B' || hdr[1] != 'M') {
        printf("BmpLoad: bad signature (0x%02x 0x%02x)\n",
                hdr[0], hdr[1]);
        fclose(f);
        return BMP_ERR_BAD_MAGIC;
    }

    headerSize = ReadU32(&hdr[14]);
    if (headerSize < 40) {
        printf("BmpLoad: unsupported header size %lu "
                "(OS/2 BITMAPCOREHEADER?)\n", headerSize);
        fclose(f);
        return BMP_ERR_UNSUPPORTED;
    }

    w = ReadS32(&hdr[18]);
    h = ReadS32(&hdr[22]);
    bpp = ReadU16(&hdr[28]);
    compression = ReadU32(&hdr[30]);
    pixelOffset = ReadU32(&hdr[10]);

    if (compression != 0) {
        printf("BmpLoad: compressed BMPs not supported "
                "(compression=%lu)\n", compression);
        fclose(f);
        return BMP_ERR_UNSUPPORTED;
    }

    if (bpp != 24 && bpp != 32) {
        printf("BmpLoad: only 24-bit and 32-bit supported "
                "(got %lu-bit)\n", bpp);
        fclose(f);
        return BMP_ERR_UNSUPPORTED;
    }

    if (w <= 0) {
        printf("BmpLoad: invalid width %ld\n", w);
        fclose(f);
        return BMP_ERR_UNSUPPORTED;
    }

    /* Negative height means top-down row order */
    topDown = 0;
    if (h < 0) {
        h = -h;
        topDown = 1;
    }

    if (h == 0) {
        printf("BmpLoad: invalid height 0\n");
        fclose(f);
        return BMP_ERR_UNSUPPORTED;
    }

    /* --- Allocate output pixel buffer (RGBA, bottom-to-top) --- */

    dstStride = (int)w * 4;
    pixelBufSize = (unsigned long)dstStride * (unsigned long)h;

    pixels = (unsigned char*)ArenaAlloc(a, pixelBufSize);
    if (!pixels) {
        printf("BmpLoad: arena alloc failed (%lu bytes)\n",
                pixelBufSize);
        fclose(f);
        return BMP_ERR_ALLOC;
    }

    /* --- Read pixel data row by row --- */

    /*
     * BMP rows are padded to 4-byte boundaries.
     * For 24-bit: stride = (width * 3 + 3) & ~3
     * For 32-bit: stride = width * 4 (always aligned)
     */
    srcStride = (int)(((w * (long)bpp / 8) + 3) & ~3);

    /* Temporary row buffer on the stack would be too large for
     * wide images, so we allocate from the arena and will
     * overwrite it each row. We allocate it right after the
     * pixel buffer. */
    row = (unsigned char*)ArenaAlloc(a, (unsigned long)srcStride);
    if (!row) {
        printf("BmpLoad: arena alloc failed for row buffer "
                "(%d bytes)\n", srcStride);
        fclose(f);
        return BMP_ERR_ALLOC;
    }

    /* Seek to pixel data */
    if (fseek(f, (long)pixelOffset, SEEK_SET) != 0) {
        printf("BmpLoad: failed to seek to pixel data\n");
        fclose(f);
        return BMP_ERR_FILE;
    }

    for (y = 0; y < (int)h; ++y) {
        int dstY, x;
        unsigned char* dst;

        if (fread(row, 1, (size_t)srcStride, f) != (size_t)srcStride) {
            printf("BmpLoad: unexpected end of file at row %d\n", y);
            fclose(f);
            return BMP_ERR_FILE;
        }

        /*
         * BMP default is bottom-to-top. We want bottom-to-top
         * output (matches OpenGL). If the file is top-down
         * (negative height), we need to flip.
         */
        if (topDown) {
            dstY = (int)h - 1 - y;
        } else {
            dstY = y;
        }

        dst = pixels + dstY * dstStride;

        if (bpp == 24) {
            for (x = 0; x < (int)w; ++x) {
                dst[x * 4 + 0] = row[x * 3 + 2]; /* R <- B */
                dst[x * 4 + 1] = row[x * 3 + 1]; /* G <- G */
                dst[x * 4 + 2] = row[x * 3 + 0]; /* B <- R */
                dst[x * 4 + 3] = 255;             /* A */
            }
        } else {
            /* 32-bit BGRA */
            for (x = 0; x < (int)w; ++x) {
                dst[x * 4 + 0] = row[x * 4 + 2]; /* R <- B */
                dst[x * 4 + 1] = row[x * 4 + 1]; /* G <- G */
                dst[x * 4 + 2] = row[x * 4 + 0]; /* B <- R */
                dst[x * 4 + 3] = row[x * 4 + 3]; /* A <- A */
            }
        }
    }

    fclose(f);

    out->pixels = pixels;
    out->width = (int)w;
    out->height = (int)h;

    printf("BmpLoad: '%s' - %dx%d, %lu-bit\n",
            path, (int)w, (int)h, bpp);

    return BMP_SUCCESS;
}