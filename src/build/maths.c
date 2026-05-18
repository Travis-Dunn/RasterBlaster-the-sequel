#include <stdio.h>
#include <math.h>
#include <string.h>
#include "maths.h"

/*********************************    Vec2    *********************************/

Vec2 Vec2Make(float s, float t) {
    Vec2 v;
    v.s = s;
    v.t = t;
    return v;
}

/*********************************    Vec3    *********************************/

Vec3 Vec3Make(float x, float y, float z) {
    Vec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

Vec3 Vec3Add(Vec3 a, Vec3 b) {
    return Vec3Make(a.x + b.x, a.y + b.y, a.z + b.z);
}

Vec3 Vec3Sub(Vec3 a, Vec3 b) {
    return Vec3Make(a.x - b.x, a.y - b.y, a.z - b.z);
}

Vec3 Vec3Scale(Vec3 v, float s) {
    return Vec3Make(v.x * s, v.y * s, v.z * s);
}

float Vec3Dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 Vec3Cross(Vec3 a, Vec3 b) {
    return Vec3Make(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

float Vec3Len(Vec3 v) {
    return sqrtf(Vec3Dot(v, v));
}

Vec3 Vec3Norm(Vec3 v) {
    float l = Vec3Len(v);
    return l ? Vec3Scale(v, 1.0f / l) : v;
}

/*********************************    Vec4    *********************************/

Vec4 Vec4Make(float x, float y, float z, float w) {
    Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

Vec4 Vec4Add(Vec4 a, Vec4 b) {
    return Vec4Make(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

Vec4 Vec4Sub(Vec4 a, Vec4 b) {
    return Vec4Make(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

Vec4 Vec4Scale(Vec4 v, float s) {
    return Vec4Make(v.x * s, v.y * s, v.z * s, v.w * s);
}

Vec4 Vec4Lerp(Vec4 a, Vec4 b, float t) {
    return Vec4Make(
        a.x + t * (b.x - a.x),
        a.y + t * (b.y - a.y),
        a.z + t * (b.z - a.z),
        a.w + t * (b.w - a.w)
    );
}

/********************************    Mat4     *********************************/

void Mat4Identity(Mat4* out) {
    memset(out->m, 0, sizeof(out->m));
    out->m[M(0,0)] = 1.0f;
    out->m[M(1,1)] = 1.0f;
    out->m[M(2,2)] = 1.0f;
    out->m[M(3,3)] = 1.0f;
}

void Mat4Mul(Mat4* out, Mat4* a, Mat4* b) {
    Mat4 tmp;
    int c, r, k;

    for (c = 0; c < 4; c++) {
        for (r = 0; r < 4; r++) {
            tmp.m[M(c,r)] = 0.0f;
            for (k = 0; k < 4; k++) {
                tmp.m[M(c,r)] += a->m[M(k,r)] * b->m[M(c,k)];
            }
        }
    }
    *out = tmp;
}

Vec4 Mat4MulVec4(Mat4* mat, Vec4 v) {
    Vec4 result;
    result.x = mat->m[M(0,0)] * v.x + mat->m[M(1,0)] * v.y
             + mat->m[M(2,0)] * v.z + mat->m[M(3,0)] * v.w;
    result.y = mat->m[M(0,1)] * v.x + mat->m[M(1,1)] * v.y
             + mat->m[M(2,1)] * v.z + mat->m[M(3,1)] * v.w;
    result.z = mat->m[M(0,2)] * v.x + mat->m[M(1,2)] * v.y
             + mat->m[M(2,2)] * v.z + mat->m[M(3,2)] * v.w;
    result.w = mat->m[M(0,3)] * v.x + mat->m[M(1,3)] * v.y
             + mat->m[M(2,3)] * v.z + mat->m[M(3,3)] * v.w;
    return result;
}

void Mat4Trans(Mat4* out, float tx, float ty, float tz) {
    Mat4Identity(out);
    out->m[M(3,0)] = tx;
    out->m[M(3,1)] = ty;
    out->m[M(3,2)] = tz;
}

void Mat4Scale(Mat4* out, float sx, float sy, float sz) {
    Mat4Identity(out);
    out->m[M(0,0)] = sx;
    out->m[M(1,1)] = sy;
    out->m[M(2,2)] = sz;
}

void Mat4RotX(Mat4* out, float rads) {
    float c = cosf(rads);
    float s = sinf(rads);
    Mat4Identity(out);
    out->m[M(1,1)] =  c;
    out->m[M(1,2)] =  s;
    out->m[M(2,1)] = -s;
    out->m[M(2,2)] =  c;
}

void Mat4RotY(Mat4* out, float rads) {
    float c = cosf(rads);
    float s = sinf(rads);
    Mat4Identity(out);
    out->m[M(0,0)] =  c;
    out->m[M(0,2)] = -s;
    out->m[M(2,0)] =  s;
    out->m[M(2,2)] =  c;
}

void Mat4RotZ(Mat4* out, float rads) {
    float c = cosf(rads);
    float s = sinf(rads);
    Mat4Identity(out);
    out->m[M(0,0)] =  c;
    out->m[M(0,1)] =  s;
    out->m[M(1,0)] = -s;
    out->m[M(1,1)] =  c;
}

void Mat4Perspective(Mat4* out, float fov, float aspect, float zNear,
        float zFar) {
    float f = 1.0f / tanf(fov / 2.0f);
    float nf = zNear - zFar;

    memset(out->m, 0, sizeof(out->m));
    out->m[M(0,0)] = f / aspect;
    out->m[M(1,1)] = f;
    out->m[M(2,2)] = (zFar + zNear) / nf;
    out->m[M(2,3)] = -1.0f;
    out->m[M(3,2)] = (2.0f * zNear * zFar) / nf;
}

void Mat4LookAt(Mat4* out, Vec3 eye, Vec3 centre, Vec3 up) {
    Vec3 f, s, u;

    f = Vec3Norm(Vec3Sub(centre, eye));
    s = Vec3Norm(Vec3Cross(f, up));
    u = Vec3Cross(s, f);

    Mat4Identity(out);
    out->m[M(0,0)] =  s.x;
    out->m[M(1,0)] =  s.y;
    out->m[M(2,0)] =  s.z;

    out->m[M(0,1)] =  u.x;
    out->m[M(1,1)] =  u.y;
    out->m[M(2,1)] =  u.z;

    out->m[M(0,2)] = -f.x;
    out->m[M(1,2)] = -f.y;
    out->m[M(2,2)] = -f.z;

    out->m[M(3,0)] = -Vec3Dot(s, eye);
    out->m[M(3,1)] = -Vec3Dot(u, eye);
    out->m[M(3,2)] =  Vec3Dot(f, eye);
}

void Mat4Printf(Mat4* m, char* label) {
    int r;
    if (label) {
        printf("%s:\n", label);
    }
    for (r = 0; r < 4; r++) {
        printf("| %8.5f %8.5f %8.5f %8.5f |\n",
            m->m[M(0,r)], m->m[M(1,r)], m->m[M(2,r)], m->m[M(3,r)]);
    }
    printf("\n");
}

/*********************************    Quat   * ********************************/

Quat QuatMake(float w, float x, float y, float z) {
    Quat q;
    q.w = w;
    q.x = x;
    q.y = y;
    q.z = z;
    return q;
}

Quat QuatFromAxisAngle(Vec3 axis, float rads) {
    float h = rads * 0.5f;
    float s = sinf(h);
    return QuatMake(cosf(h), axis.x * s, axis.y * s, axis.z * s);
}

Quat QuatMul(Quat a, Quat b) {
    return QuatMake(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

Quat QuatConj(Quat q) {
    return QuatMake(q.w, -q.x, -q.y, -q.z);
}

Quat QuatNorm(Quat q) {
    float m = sqrtf(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    return m ? QuatMake(q.w / m, q.x / m, q.y / m, q.z / m) : q;
}

Vec3 QuatRotateVec3(Quat q, Vec3 v) {
    Quat p, r;
    p = QuatMake(0.0f, v.x, v.y, v.z);
    r = QuatMul(QuatMul(q, p), QuatConj(q));
    return Vec3Make(r.x, r.y, r.z);
}

void Mat4FromQuat(Mat4* out, Quat q) {
    float xx, yy, zz, xy, xz, yz, wx, wy, wz;

    q = QuatNorm(q);
    xx = q.x * q.x;  yy = q.y * q.y;  zz = q.z * q.z;
    xy = q.x * q.y;  xz = q.x * q.z;  yz = q.y * q.z;
    wx = q.w * q.x;  wy = q.w * q.y;  wz = q.w * q.z;

    Mat4Identity(out);
    out->m[M(0,0)] = 1.0f - 2.0f * (yy + zz);
    out->m[M(0,1)] =        2.0f * (xy + wz);
    out->m[M(0,2)] =        2.0f * (xz - wy);

    out->m[M(1,0)] =        2.0f * (xy - wz);
    out->m[M(1,1)] = 1.0f - 2.0f * (xx + zz);
    out->m[M(1,2)] =        2.0f * (yz + wx);

    out->m[M(2,0)] =        2.0f * (xz + wy);
    out->m[M(2,1)] =        2.0f * (yz - wx);
    out->m[M(2,2)] = 1.0f - 2.0f * (xx + yy);
}
