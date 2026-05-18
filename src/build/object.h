#ifndef OBJECT_H
#define OBJECT_H

#include "mesh.h"
#include "maths.h"
#include "material.h"

typedef struct {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mat4 matModel;
    Mesh* mesh;
    int dirty;
    Material material;
} Object;

void ObjectMake(Object* o, Mesh* m, Material material);
void ObjectRebuildMatModel(Object* o);

#endif /* OBJECT_H */
