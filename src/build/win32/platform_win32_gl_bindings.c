#include <stdio.h>
#include <windows.h>
#include <GL/gl.h>
#include "../gl_bindings.h"

/***************************    Buffer objects    *****************************/

PFNGLGENBUFFERSPROC             glGenBuffers            = NULL;
PFNGLDELETEBUFFERSPROC          glDeleteBuffers         = NULL;
PFNGLBINDBUFFERPROC             glBindBuffer            = NULL;
PFNGLBUFFERDATAPROC             glBufferData            = NULL;

/*****************************    Textures    *********************************/

PFNGLACTIVETEXTUREPROC          glActiveTexture         = NULL;
PFNGLUNIFORM1IPROC              glUniform1i             = NULL;

/*****************************    Shaders    **********************************/

PFNGLCREATESHADERPROC           glCreateShader          = NULL;
PFNGLSHADERSOURCEPROC           glShaderSource          = NULL;
PFNGLCOMPILESHADERPROC          glCompileShader         = NULL;
PFNGLGETSHADERIVPROC            glGetShaderiv           = NULL;
PFNGLGETSHADERINFOLOGPROC       glGetShaderInfoLog      = NULL;
PFNGLDELETESHADERPROC           glDeleteShader          = NULL;

/****************************    Programs    **********************************/

PFNGLCREATEPROGRAMPROC          glCreateProgram         = NULL;
PFNGLATTACHSHADERPROC           glAttachShader          = NULL;
PFNGLLINKPROGRAMPROC            glLinkProgram           = NULL;
PFNGLGETPROGRAMIVPROC           glGetProgramiv          = NULL;
PFNGLGETPROGRAMINFOLOGPROC      glGetProgramInfoLog     = NULL;
PFNGLDETACHSHADERPROC           glDetachShader          = NULL;
PFNGLDELETEPROGRAMPROC          glDeleteProgram         = NULL;
PFNGLUSEPROGRAMPROC             glUseProgram            = NULL;

/**********************    Attributes and uniforms    *************************/

PFNGLGETATTRIBLOCATIONPROC          glGetAttribLocation          = NULL;
PFNGLENABLEVERTEXATTRIBARRAYPROC    glEnableVertexAttribArray    = NULL;
PFNGLDISABLEVERTEXATTRIBARRAYPROC   glDisableVertexAttribArray   = NULL;
PFNGLVERTEXATTRIBPOINTERPROC        glVertexAttribPointer        = NULL;
PFNGLGETUNIFORMLOCATIONPROC         glGetUniformLocation         = NULL;
PFNGLUNIFORM1FPROC                  glUniform1f                  = NULL;
PFNGLUNIFORM3FPROC                  glUniform3f                  = NULL;
PFNGLUNIFORMMATRIX4FVPROC           glUniformMatrix4fv           = NULL;

/*****************************    Loader    ***********************************/

#define LOAD(type, name)                                                \
    name = (type)wglGetProcAddress(#name);                              \
    if (!name) {                                                        \
        fprintf(stderr, "Failed to load GL function: %s\n", #name);    \
        ok = 0;                                                         \
    }

int LoadGLFunctions(void) {
    int ok = 1;

    LOAD(PFNGLGENBUFFERSPROC,            glGenBuffers);
    LOAD(PFNGLDELETEBUFFERSPROC,         glDeleteBuffers);
    LOAD(PFNGLBINDBUFFERPROC,            glBindBuffer);
    LOAD(PFNGLBUFFERDATAPROC,            glBufferData);

    LOAD(PFNGLACTIVETEXTUREPROC,         glActiveTexture);
    LOAD(PFNGLUNIFORM1IPROC,             glUniform1i);

    LOAD(PFNGLCREATESHADERPROC,          glCreateShader);
    LOAD(PFNGLSHADERSOURCEPROC,          glShaderSource);
    LOAD(PFNGLCOMPILESHADERPROC,         glCompileShader);
    LOAD(PFNGLGETSHADERIVPROC,           glGetShaderiv);
    LOAD(PFNGLGETSHADERINFOLOGPROC,      glGetShaderInfoLog);
    LOAD(PFNGLDELETESHADERPROC,          glDeleteShader);

    LOAD(PFNGLCREATEPROGRAMPROC,         glCreateProgram);
    LOAD(PFNGLATTACHSHADERPROC,          glAttachShader);
    LOAD(PFNGLLINKPROGRAMPROC,           glLinkProgram);
    LOAD(PFNGLGETPROGRAMIVPROC,          glGetProgramiv);
    LOAD(PFNGLGETPROGRAMINFOLOGPROC,     glGetProgramInfoLog);
    LOAD(PFNGLDETACHSHADERPROC,          glDetachShader);
    LOAD(PFNGLDELETEPROGRAMPROC,         glDeleteProgram);
    LOAD(PFNGLUSEPROGRAMPROC,            glUseProgram);

    LOAD(PFNGLGETATTRIBLOCATIONPROC,         glGetAttribLocation);
    LOAD(PFNGLENABLEVERTEXATTRIBARRAYPROC,   glEnableVertexAttribArray);
    LOAD(PFNGLDISABLEVERTEXATTRIBARRAYPROC,  glDisableVertexAttribArray);
    LOAD(PFNGLVERTEXATTRIBPOINTERPROC,       glVertexAttribPointer);
    LOAD(PFNGLGETUNIFORMLOCATIONPROC,        glGetUniformLocation);
    LOAD(PFNGLUNIFORM1FPROC,                 glUniform1f);
    LOAD(PFNGLUNIFORM3FPROC,                 glUniform3f);
    LOAD(PFNGLUNIFORMMATRIX4FVPROC,          glUniformMatrix4fv);

    return ok;
}