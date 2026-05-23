#include <stdlib.h>
#include "texture.h"
#include "globals.h"

/* temp demo helper */
Texture TextureMakeCheckerboard(int width, int height, int checkSize,
        unsigned char c0[4], unsigned char c1[4]) {
    Texture tex;
    unsigned char* pixels;
    int x, y, idx;
    unsigned char* color;

    tex.width = width;
    tex.height = height;
    tex.handle = 0;

    pixels = (unsigned char*)ArenaAlloc(g_arena, width * height * 4);
    if (!pixels) return tex;

    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            color = ((x / checkSize) + (y / checkSize)) % 2 ? c1 : c0;
            idx = (y * width + x) * 4;
            pixels[idx + 0] = color[0];
            pixels[idx + 1] = color[1];
            pixels[idx + 2] = color[2];
            pixels[idx + 3] = color[3];
        }
    }

    glGenTextures(1, &tex.handle);
    glBindTexture(GL_TEXTURE_2D, tex.handle);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glBindTexture(GL_TEXTURE_2D, 0);

    ArenaClear(g_arena);
    return tex;
}

void TextureFromBmp(Texture* tex, BmpImage* bmp) {
    tex->width = bmp->width;
    tex->height = bmp->height;
    glGenTextures(1, &tex->handle);
    glBindTexture(GL_TEXTURE_2D, tex->handle);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, bmp->width, bmp->height, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, bmp->pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureDestroy(Texture* tex) {
    if (tex->handle) {
        glDeleteTextures(1, &tex->handle);
        tex->handle = 0;
    }
}
