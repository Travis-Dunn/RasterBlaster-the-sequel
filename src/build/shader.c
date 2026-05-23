#include <stdio.h>
#include "shader.h"
#include "gl_bindings.h"

GLuint ShaderCompile(const char* src, GLenum type) {
    GLuint shader;
    GLint success;
    GLchar log[512];

    if (!(shader = glCreateShader(type))) {
        fprintf(stderr, "glCreateShader failed.\n");
        return 0;
    }

    /* 
     *  1 - handle to already created shader
     *  2 - arg 3 count
     *  3 - array of char*
     *  4 - array of lengths for arg 3, or NULL to assume \0
     *
     *  These allow you to easily build shaders dynamically.
     */
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
	fprintf(stderr, "%s\n", log);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint ShaderLink(GLuint vert, GLuint frag) {
    GLuint program;
    GLint success;
    GLchar log[512];
    
    if (!(program = glCreateProgram())) {
        fprintf(stderr, "glCreateProgram failed.\n");
        return 0;
    }

    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
	fprintf(stderr, "%s\n", log);
        glDeleteProgram(program);
        return 0;
    }

    /* Once linked, these are vestigial, and don't get gc'd automatically. */
    glDetachShader(program, vert);
    glDetachShader(program, frag);
    glDeleteShader(vert);
    glDeleteShader(frag);

    return program;
}

GLuint ShaderCreateProgram(char* vertSrc, char* fragSrc) {
    GLuint vert, frag;

    if (!(vert = ShaderCompile(vertSrc, GL_VERTEX_SHADER))) {
        return 0;
    }

    if (!(frag = ShaderCompile(fragSrc, GL_FRAGMENT_SHADER))) {
        glDeleteShader(vert);
        return 0;
    }

    return ShaderLink(vert, frag);
}
