#include "win32.h"
#include <stdio.h>
#include <string.h>
#include "globals.h"
#include "demo.h"
#include "timer_platform.h"
#include "gl_bindings.h"

int running = 0;
Timer* timer;
LRESULT CALLBACK MainWindowCallback(HWND hWnd, UINT msg, WPARAM wParam,
        LPARAM lParam);
int CALLBACK WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
        LPSTR lpCmdLine, int nCmdShow);

LRESULT CALLBACK MainWindowCallback(HWND hWnd, UINT msg, WPARAM wParam,
        LPARAM lParam) {
    LRESULT ret = 0;
    switch (msg) {
    case WM_KEYDOWN: {
        if (wParam < 256) g_keys[wParam] = 1;
    } break;
    case WM_KEYUP: {
        if (wParam < 256) g_keys[wParam] = 0;
    } break;
    case WM_DESTROY: {
        running = 0;
    } break;
    case WM_CLOSE: {
        running = 0;
    } break;
    default: {
        ret = DefWindowProc(hWnd, msg, wParam, lParam);
    } break;
    }
    return ret;
}

int CALLBACK WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
        LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASS windowClass;
    RECT windowRect;
    DWORD windowStyle;
    int windowWidth, windowHeight, pixelFormat;
    HWND windowHandle; 
    HDC hdc;
    HGLRC glrc;
    PIXELFORMATDESCRIPTOR pfd;
    MSG msg;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = MainWindowCallback;
    windowClass.hInstance = hInstance;
    windowClass.lpszClassName = "RasterBlasterWndClass";
    if (!RegisterClass(&windowClass)) {
        return 1;
    }

    windowRect.left = 0;
    windowRect.top = 0;
    windowRect.right = WINDOW_WIDTH;
    windowRect.bottom = WINDOW_HEIGHT;
    windowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU
        | WS_MINIMIZEBOX | WS_VISIBLE;
    AdjustWindowRect(&windowRect, windowStyle, FALSE);
    windowWidth = windowRect.right - windowRect.left;
    windowHeight = windowRect.bottom - windowRect.top;

    windowHandle = CreateWindowExA(0, windowClass.lpszClassName
        , WINDOW_TITLE, windowStyle, CW_USEDEFAULT, CW_USEDEFAULT
        , windowWidth, windowHeight, 0, 0, hInstance, 0);

    if (!windowHandle) {
        return 1;
    }

    if (!(hdc = GetDC(windowHandle))) {
        return 1;
    }

    memset(&pfd, 0, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;
    pixelFormat = ChoosePixelFormat(hdc, &pfd);
    if (!pixelFormat) {
        return 1;
    }
    if (!SetPixelFormat(hdc, pixelFormat, &pfd)) {
        return 1;
    }

    glrc = wglCreateContext(hdc);
    if (!glrc) {
        return 1;
    }
    if (!wglMakeCurrent(hdc, glrc)) {
        return 1;
    }
    if (!LoadGLFunctions()) {
        fprintf(stderr, "Failed to load GL Functions!\n");
        return 1;
    }

    printf("OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
    printf("OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    ShowWindow(windowHandle, nCmdShow);
    UpdateWindow(windowHandle);

    g_windowWidth = WINDOW_WIDTH;
    g_windowHeight = WINDOW_HEIGHT;

    if (!(timer = TimerCreate())) return 1;

    running = 1;

    Init();

    while (running) {
        while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        TimerUpdate(timer);
        g_dt = TimerDt(timer);
        Update();
        Render();

        SwapBuffers(hdc);
    }

    Shutdown();
    TimerDestroy(timer);

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(glrc);
    ReleaseDC(windowHandle, hdc);

    return 0;
}
