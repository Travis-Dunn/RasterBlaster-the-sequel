#ifndef MATERIAL_H
#define MATERIAL_H

#include "gl_bindings.h"
#include "maths.h"

typedef struct {
    Vec3 diffuse;
    Vec3 specular;
    float shininess;
    GLuint shaderProgramHandle;
    GLuint textureHandle;
} Material;

void MaterialMake(Material* m, Vec3 diffuse, Vec3 specular, float shininess,
        GLuint shaderProgramHandle, GLuint textureHandle);

#endif /* MATERIAL_H */
