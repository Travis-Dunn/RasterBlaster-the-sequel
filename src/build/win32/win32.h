#ifndef WIN32_H
#define WIN32_H

#include <windows.h>
#include <GL/gl.h>

#define INTERNAL_WIDTH 640
#define INTERNAL_HEIGHT 480
#define PIXEL_SCALE 2

#define WINDOW_WIDTH (PIXEL_SCALE * INTERNAL_WIDTH)
#define WINDOW_HEIGHT (PIXEL_SCALE * INTERNAL_HEIGHT)
#define WINDOW_TITLE "RasterBlaster"

#endif /* WIN32_H */
