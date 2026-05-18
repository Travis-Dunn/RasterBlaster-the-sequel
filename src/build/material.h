#ifndef MATERIAL_H
#define MATERIAL_H

#include "win32.h"
#include "maths.h"

typedef struct {
    Vec3 diffuse;
    Vec3 specular;
    float shininess;
    GLuint shaderProgramHandle;
} Material;

void MaterialMake(Material* m, Vec3 diffuse, Vec3 specular, float shininess,
        GLuint shaderProgramHandle);

#endif /* MATERIAL_H */
