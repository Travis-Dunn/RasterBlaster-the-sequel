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

#define LOAD(name)                                                      \
    name = (typeof(name))wglGetProcAddress(#name);                      \
    if (!name) {                                                        \
        fprintf(stderr, "Failed to load GL function: %s\n", #name);    	\
        ok = 0;                                                         \
    }

int LoadGLFunctions(void) {
    int ok = 1;

    LOAD(glGenBuffers);
    LOAD(glDeleteBuffers);
    LOAD(glBindBuffer);
    LOAD(glBufferData);

    LOAD(glActiveTexture);
    LOAD(glUniform1i);

    LOAD(glCreateShader);
    LOAD(glShaderSource);
    LOAD(glCompileShader);
    LOAD(glGetShaderiv);
    LOAD(glGetShaderInfoLog);
    LOAD(glDeleteShader);

    LOAD(glCreateProgram);
    LOAD(glAttachShader);
    LOAD(glLinkProgram);
    LOAD(glGetProgramiv);
    LOAD(glGetProgramInfoLog);
    LOAD(glDetachShader);
    LOAD(glDeleteProgram);
    LOAD(glUseProgram);

    LOAD(glGetAttribLocation);
    LOAD(glEnableVertexAttribArray);
    LOAD(glDisableVertexAttribArray);
    LOAD(glVertexAttribPointer);
    LOAD(glGetUniformLocation);
    LOAD(glUniform1f);
    LOAD(glUniform3f);
    LOAD(glUniformMatrix4fv);

    return ok;
}
