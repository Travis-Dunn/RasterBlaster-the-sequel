#ifndef SHADER_H
#define SHADER_H

#include "gl_bindings.h"

GLuint ShaderCompile(const char* src, GLenum type);

GLuint ShaderLink(GLuint vert, GLuint frag);

GLuint ShaderCreateProgram(char* vertSrc, char* fragSrc);

#endif /* SHADER_H */
