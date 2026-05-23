#ifndef GL_BINDINGS_H
#define GL_BINDINGS_H

#include <GL/gl.h>
#include <stddef.h>

#ifndef APIENTRY
#define APIENTRY
#endif

/*
 * gl_bindings.h - manual GL function loader
 *
 * Replaces GLEW. Declares function pointer globals for every
 * OpenGL 1.2+ function the engine uses. Each platform layer
 * provides LoadGLFunctions(), which fills these pointers using
 * the platform's extension loading mechanism (wglGetProcAddress,
 * glXGetProcAddressARB, etc).
 *
 * Call LoadGLFunctions() once, after creating a valid GL context
 * but before any rendering code runs.
 *
 * Requires GL 2.1
 */

/* GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, etc.
 * are not in gl.h (they're 1.5+), so define them here.
 */
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER                 0x8892
#endif
#ifndef GL_ELEMENT_ARRAY_BUFFER
#define GL_ELEMENT_ARRAY_BUFFER         0x8893
#endif
#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW                  0x88E4
#endif

/* Textures */
#ifndef GL_TEXTURE0
#define GL_TEXTURE0                     0x84C0
#endif

/* Shader types */
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER              0x8B30
#endif
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER                0x8B31
#endif

/* Shader status queries */
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS               0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS                  0x8B82
#endif

/* Type aliases not in gl.h */
typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;

/***************************    Buffer objects    *****************************/

typedef void (APIENTRY *PFNGLGENBUFFERSPROC)(GLsizei n, GLuint *buffers);
typedef void (APIENTRY *PFNGLDELETEBUFFERSPROC)(GLsizei n,
        const GLuint *buffers);
typedef void (APIENTRY *PFNGLBINDBUFFERPROC)(GLenum target, GLuint buffer);
typedef void (APIENTRY *PFNGLBUFFERDATAPROC)(GLenum target, GLsizeiptr size,
        const void *data, GLenum usage);

extern PFNGLGENBUFFERSPROC          glGenBuffers;
extern PFNGLDELETEBUFFERSPROC       glDeleteBuffers;
extern PFNGLBINDBUFFERPROC          glBindBuffer;
extern PFNGLBUFFERDATAPROC          glBufferData;

/*****************************   Textures     *********************************/

typedef void (APIENTRY *PFNGLACTIVETEXTUREPROC)(GLenum texture);
typedef void (APIENTRY *PFNGLUNIFORM1IPROC)(GLint location, GLint v0);

extern PFNGLACTIVETEXTUREPROC       glActiveTexture;
extern PFNGLUNIFORM1IPROC           glUniform1i;

/*****************************    Shaders    **********************************/

typedef GLuint (APIENTRY *PFNGLCREATESHADERPROC)(GLenum type);
typedef void   (APIENTRY *PFNGLSHADERSOURCEPROC)(GLuint shader, GLsizei count,
        const GLchar *const *string, const GLint *length);
typedef void   (APIENTRY *PFNGLCOMPILESHADERPROC)(GLuint shader);
typedef void   (APIENTRY *PFNGLGETSHADERIVPROC)(GLuint shader, GLenum pname,
        GLint *params);
typedef void   (APIENTRY *PFNGLGETSHADERINFOLOGPROC)(GLuint shader,
        GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void   (APIENTRY *PFNGLDELETESHADERPROC)(GLuint shader);

extern PFNGLCREATESHADERPROC        glCreateShader;
extern PFNGLSHADERSOURCEPROC        glShaderSource;
extern PFNGLCOMPILESHADERPROC       glCompileShader;
extern PFNGLGETSHADERIVPROC         glGetShaderiv;
extern PFNGLGETSHADERINFOLOGPROC    glGetShaderInfoLog;
extern PFNGLDELETESHADERPROC        glDeleteShader;

/****************************    Programs    **********************************/

typedef GLuint (APIENTRY *PFNGLCREATEPROGRAMPROC)(void);
typedef void   (APIENTRY *PFNGLATTACHSHADERPROC)(GLuint program,
        GLuint shader);
typedef void   (APIENTRY *PFNGLLINKPROGRAMPROC)(GLuint program);
typedef void   (APIENTRY *PFNGLGETPROGRAMIVPROC)(GLuint program, GLenum pname,
        GLint *params);
typedef void   (APIENTRY *PFNGLGETPROGRAMINFOLOGPROC)(GLuint program,
        GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void   (APIENTRY *PFNGLDETACHSHADERPROC)(GLuint program,
        GLuint shader);
typedef void   (APIENTRY *PFNGLDELETEPROGRAMPROC)(GLuint program);
typedef void   (APIENTRY *PFNGLUSEPROGRAMPROC)(GLuint program);

extern PFNGLCREATEPROGRAMPROC       glCreateProgram;
extern PFNGLATTACHSHADERPROC        glAttachShader;
extern PFNGLLINKPROGRAMPROC         glLinkProgram;
extern PFNGLGETPROGRAMIVPROC        glGetProgramiv;
extern PFNGLGETPROGRAMINFOLOGPROC   glGetProgramInfoLog;
extern PFNGLDETACHSHADERPROC        glDetachShader;
extern PFNGLDELETEPROGRAMPROC       glDeleteProgram;
extern PFNGLUSEPROGRAMPROC          glUseProgram;

/**********************    Attributes and uniforms    *************************/

typedef GLint  (APIENTRY *PFNGLGETATTRIBLOCATIONPROC)(GLuint program,
        const GLchar *name);
typedef void   (APIENTRY *PFNGLENABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void   (APIENTRY *PFNGLDISABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void   (APIENTRY *PFNGLVERTEXATTRIBPOINTERPROC)(GLuint index,
        GLint size, GLenum type, GLboolean normalized, GLsizei stride,
        const void *pointer);
typedef GLint  (APIENTRY *PFNGLGETUNIFORMLOCATIONPROC)(GLuint program,
        const GLchar *name);
typedef void   (APIENTRY *PFNGLUNIFORM1FPROC)(GLint location, GLfloat v0);
typedef void   (APIENTRY *PFNGLUNIFORM3FPROC)(GLint location, GLfloat v0,
        GLfloat v1, GLfloat v2);
typedef void   (APIENTRY *PFNGLUNIFORMMATRIX4FVPROC)(GLint location,
        GLsizei count, GLboolean transpose, const GLfloat *value);

extern PFNGLGETATTRIBLOCATIONPROC           glGetAttribLocation;
extern PFNGLENABLEVERTEXATTRIBARRAYPROC     glEnableVertexAttribArray;
extern PFNGLDISABLEVERTEXATTRIBARRAYPROC    glDisableVertexAttribArray;
extern PFNGLVERTEXATTRIBPOINTERPROC         glVertexAttribPointer;
extern PFNGLGETUNIFORMLOCATIONPROC          glGetUniformLocation;
extern PFNGLUNIFORM1FPROC                   glUniform1f;
extern PFNGLUNIFORM3FPROC                   glUniform3f;
extern PFNGLUNIFORMMATRIX4FVPROC            glUniformMatrix4fv;

/*****************************    Loader    ***********************************/

/*
 * Load all GL function pointers. Must be called after the GL
 * context is current. Returns 1 on success, 0 if any function
 * could not be loaded.
 */
int LoadGLFunctions(void);

#endif /* GL_BINDINGS_H */
