#ifndef TEXTURE_H
#define TEXTURE_H

#include "gl_bindings.h"

typedef struct {
    GLuint handle;
    unsigned width;
    unsigned height;
    unsigned char* buf;
} Texture;

/* temp demo helper */
Texture TextureMakeCheckerboard(int width, int height, int checkSize,
        unsigned char c0[4], unsigned char c1[4]);

void TextureDestroy(Texture* tex);

#endif /* TEXTURE_H */
