#ifndef WIN32_H
#define WIN32_H

#include <stdio.h>

/*
#define GLEW_STATIC
#include <GL/glew.h>
#include <GL/wglew.h>
*/
#include <GL/gl.h>

#include <windows.h>

#define INTERNAL_WIDTH 640
#define INTERNAL_HEIGHT 480
#define PIXEL_SCALE 2

#define WINDOW_WIDTH (PIXEL_SCALE * INTERNAL_WIDTH)
#define WINDOW_HEIGHT (PIXEL_SCALE * INTERNAL_HEIGHT)
#define WINDOW_TITLE "RasterBlaster"

LRESULT CALLBACK MainWindowCallback(HWND hWnd, UINT msg, WPARAM wParam,
        LPARAM lParam);
int CALLBACK WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
        LPSTR lpCmdLine, int nCmdShow);

/* temp */
extern unsigned char keys[256];

#endif /* WIN32_H */
