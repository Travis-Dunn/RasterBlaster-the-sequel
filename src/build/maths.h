#ifndef MATHUTIL_H
#define MATHUTIL_H

#define PI          3.14159265358979323846264
#define TWO_PI      6.28318530717958647692528
#define HALF_PI     1.57079632679489661923132
#define FRADS(D)    ((D) * PI / 180.0)
#define FDEGS(R)    ((R) * 180.0 / PI)
/*
 * Column-major index helper.
 * M(c, r) accesses column c, row r.
 */
#define M(c, r) ((c) * 4 + (r))

/*********************************    Vec2    *********************************/

typedef struct { float s, t; } Vec2;

Vec2    Vec2Make    (float s, float t);

/*********************************    Vec3    *********************************/

typedef struct { float x, y, z; } Vec3;

Vec3    Vec3Make    (float x, float y, float z);
Vec3    Vec3Add     (Vec3 a, Vec3 b);
Vec3    Vec3Sub     (Vec3 a, Vec3 b);
Vec3    Vec3Scale   (Vec3 v, float s);
float   Vec3Dot     (Vec3 a, Vec3 b);
Vec3    Vec3Cross   (Vec3 a, Vec3 b);
float   Vec3Len     (Vec3 v);
Vec3    Vec3Norm    (Vec3 v);

/*********************************    Vec4    *********************************/

typedef struct { float x, y, z, w; } Vec4;

Vec4    Vec4Make    (float x, float y, float z, float w);
Vec4    Vec4Add     (Vec4 a, Vec4 b);
Vec4    Vec4Sub     (Vec4 a, Vec4 b);
Vec4    Vec4Scale   (Vec4 v, float s);
Vec4    Vec4Lerp    (Vec4 a, Vec4 b, float t);

/********************************    Mat4     *********************************/

/*
 * 4x4 matrix stored as a flat array of 16 floats in column-major order,
 * which is what OpenGL expects.
 *
 * Column-major layout:
 *   m[0]  m[4]  m[8]   m[12]       | c0r0  c1r0  c2r0  c3r0 |
 *   m[1]  m[5]  m[9]   m[13]   =   | c0r1  c1r1  c2r1  c3r1 |
 *   m[2]  m[6]  m[10]  m[14]       | c0r2  c1r2  c2r2  c3r2 |
 *   m[3]  m[7]  m[11]  m[15]       | c0r3  c1r3  c2r3  c3r3 |
 *
 * To access element at column c, row r:  m[c * 4 + r]
 *
 * Translation lives in m[12], m[13], m[14] (column 3, rows 0-2).
 */
typedef struct { float m[16]; } Mat4;

void Mat4Identity       (Mat4* out);
void Mat4Mul            (Mat4* out, Mat4* a, Mat4* b);
Vec4 Mat4MulVec4        (Mat4* mat, Vec4 v);
void Mat4Trans          (Mat4* out, float tx, float ty, float tz);
void Mat4Scale          (Mat4* out, float sx, float sy, float sz);
void Mat4RotX           (Mat4* out, float rads);
void Mat4RotY           (Mat4* out, float rads);
void Mat4RotZ           (Mat4* out, float rads);
void Mat4Perspective    (Mat4* out, float fov, float aspect, float zNear,
        float zFar);
void Mat4LookAt         (Mat4* out, Vec3 eye, Vec3 centre, Vec3 up);
void Mat4Printf         (Mat4* m, char* label);

/*********************************    Quat    *********************************/

typedef struct { float w, x, y, z; } Quat;

Quat QuatMake           (float w, float x, float y, float z);
Quat QuatFromAxisAngle  (Vec3 axis, float rads);
Quat QuatMul            (Quat a, Quat b);
Quat QuatConj           (Quat q);
Quat QuatNorm           (Quat q);
Vec3 QuatRotateVec3     (Quat q, Vec3 v);
void Mat4FromQuat       (Mat4* out, Quat q);

#endif /* MATHUTIL_H */
