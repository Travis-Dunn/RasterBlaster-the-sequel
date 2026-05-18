#include "material.h"


void MaterialMake(Material* m, Vec3 diffuse, Vec3 specular, float shininess,
        GLuint shaderProgramHandle) {
    m->diffuse = diffuse;
    m->specular = specular;
    m->shininess = shininess;
    m->shaderProgramHandle = shaderProgramHandle;
}
