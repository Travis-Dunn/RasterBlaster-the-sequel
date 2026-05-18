#include "object.h"

void ObjectMake(Object* o, Mesh* m, Material material) {
    o->pos.x = 0.0f, o->pos.y = 0.0f, o->pos.z = 0.0f;
    o->rot.x = 0.0f, o->rot.y = 0.0f, o->rot.z = 0.0f;
    o->scale.x = 1.0f, o->scale.y = 1.0f, o->scale.z = 1.0f;
    o->mesh = m;
    Mat4Identity(&o->matModel);
    o->dirty = 1;
    o->material = material;
}

void ObjectRebuildMatModel(Object* o) {
    Mat4 scale, pitch, yaw, roll, rot, m, trans;
    Mat4Scale(&scale, o->scale.x, o->scale.y, o->scale.z);
    Mat4RotX(&pitch, o->rot.x);
    Mat4RotY(&yaw, o->rot.y);
    Mat4RotZ(&roll, o->rot.z);
    Mat4Mul(&rot, &roll, &pitch);
    Mat4Mul(&rot, &yaw, &rot);
    Mat4Mul(&m, &rot, &scale);
    Mat4Trans(&trans, o->pos.x, o->pos.y, o->pos.z);
    Mat4Mul(&o->matModel, &trans, &m);
}
