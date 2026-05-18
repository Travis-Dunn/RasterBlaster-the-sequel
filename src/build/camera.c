#include <stdio.h>
#include <math.h>
#include "camera.h"

#define DEFAULT_FOV_MIN_DEG     15.0f
#define DEFAULT_FOV_MAX_DEG     175.0f
#define DEFAULT_NEARCLIP        0.1f
#define DEFAULT_FARCLIP         100.0f
#define DEFAULT_SENSITIVITY     0.04f
#define DEFAULT_TRANSLATEFACTOR 1.5f
#define DEFAULT_ROTATEFACTOR    3.0f
#define DEFAULT_ZOOMFACTOR      0.04f

static void RebuildFrustumCorners(Camera* cam) {
    float tanHalfFov = tanf(cam->fov * 0.5f);
    float hN = tanHalfFov * cam->nearClip;
    float wN = hN * cam->ar;
    float hF = tanHalfFov * cam->farClip;
    float wF = hF * cam->ar;
    Vec3 nCenter, fCenter;

    nCenter = Vec3Add(cam->pos, Vec3Scale(cam->forward, cam->nearClip));
    fCenter = Vec3Add(cam->pos, Vec3Scale(cam->forward, cam->farClip));

    /* near: top-left, top-right, bottom-left, bottom-right */
    cam->frustum[0] = Vec3Add(Vec3Add(nCenter, Vec3Scale(cam->up, hN)),
            Vec3Scale(cam->right, -wN));
    cam->frustum[1] = Vec3Add(Vec3Add(nCenter, Vec3Scale(cam->up, hN)),
            Vec3Scale(cam->right, wN));
    cam->frustum[2] = Vec3Add(Vec3Add(nCenter, Vec3Scale(cam->up, -hN)),
            Vec3Scale(cam->right, -wN));
    cam->frustum[3] = Vec3Add(Vec3Add(nCenter, Vec3Scale(cam->up, -hN)),
            Vec3Scale(cam->right, wN));

    /* far: top-left, top-right, bottom-left, bottom-right */
    cam->frustum[4] = Vec3Add(Vec3Add(fCenter, Vec3Scale(cam->up, hF)),
            Vec3Scale(cam->right, -wF));
    cam->frustum[5] = Vec3Add(Vec3Add(fCenter, Vec3Scale(cam->up, hF)),
            Vec3Scale(cam->right, wF));
    cam->frustum[6] = Vec3Add(Vec3Add(fCenter, Vec3Scale(cam->up, -hF)),
            Vec3Scale(cam->right, -wF));
    cam->frustum[7] = Vec3Add(Vec3Add(fCenter, Vec3Scale(cam->up, -hF)),
            Vec3Scale(cam->right, wF));
}

/*
 * Build view matrix directly from quaternion and position.
 * This avoids the redundant normalize and cross product that
 * Mat4LookAt would compute — we already have orthonormal
 * right/up/forward vectors derived from the quaternion.
 *
 * The view matrix is the inverse of the camera's model matrix.
 * For an orthonormal rotation R and translation T:
 *   View = [R^T | -R^T * T]
 *
 * In column-major layout, R^T means the basis vectors go across
 * the rows (which is down the columns in memory when transposed).
 */
static void RebuildViewMatrix(Camera* cam) {
    Mat4Identity(&cam->view);

    cam->view.m[M(0,0)] =  cam->right.x;
    cam->view.m[M(1,0)] =  cam->right.y;
    cam->view.m[M(2,0)] =  cam->right.z;

    cam->view.m[M(0,1)] =  cam->up.x;
    cam->view.m[M(1,1)] =  cam->up.y;
    cam->view.m[M(2,1)] =  cam->up.z;

    cam->view.m[M(0,2)] = -cam->forward.x;
    cam->view.m[M(1,2)] = -cam->forward.y;
    cam->view.m[M(2,2)] = -cam->forward.z;

    cam->view.m[M(3,0)] = -Vec3Dot(cam->right, cam->pos);
    cam->view.m[M(3,1)] = -Vec3Dot(cam->up, cam->pos);
    cam->view.m[M(3,2)] =  Vec3Dot(cam->forward, cam->pos);
}

void CameraInit(Camera* cam, float ar, float fovDeg) {
    cam->ar = ar;
    cam->fov = (float)FRADS(fovDeg);
    cam->fovMin = (float)FRADS(DEFAULT_FOV_MIN_DEG);
    cam->fovMax = (float)FRADS(DEFAULT_FOV_MAX_DEG);
    cam->nearClip = DEFAULT_NEARCLIP;
    cam->farClip = DEFAULT_FARCLIP;

    cam->gRight = Vec3Make(1.0f, 0.0f, 0.0f);
    cam->gUp = Vec3Make(0.0f, 1.0f, 0.0f);
    cam->gForward = Vec3Make(0.0f, 0.0f, -1.0f);

    cam->pos = Vec3Make(0.0f, 0.0f, 0.0f);
    cam->right = cam->gRight;
    cam->up = cam->gUp;
    cam->forward = cam->gForward;
    cam->rot = QuatMake(1.0f, 0.0f, 0.0f, 0.0f);

    cam->dPosGlobal = Vec3Make(0.0f, 0.0f, 0.0f);
    cam->dPosLocal = Vec3Make(0.0f, 0.0f, 0.0f);
    cam->dRotGlobal = Vec3Make(0.0f, 0.0f, 0.0f);
    cam->dRotLocal = Vec3Make(0.0f, 0.0f, 0.0f);
    cam->dFov = 0.0f;

    cam->viewDirty = 1;
    cam->projDirty = 1;

    cam->pitch = 0.0f;
    cam->yaw = 0.0f;
    cam->roll = 0.0f;
    cam->fovDegrees = fovDeg;

    cam->sensitivity = DEFAULT_SENSITIVITY;
    cam->translateFactor = DEFAULT_TRANSLATEFACTOR;
    cam->rotateFactor = DEFAULT_ROTATEFACTOR;
    cam->zoomFactor = DEFAULT_ZOOMFACTOR;

    Mat4Identity(&cam->view);
    Mat4Identity(&cam->proj);
}

void CameraSetPosition(Camera* cam, float x, float y, float z) {
    cam->pos = Vec3Make(x, y, z);
    cam->viewDirty = 1;
}

void CameraSetOrientation(Camera* cam, float pitchDeg, float yawDeg,
        float rollDeg) {
    Quat qPitch, qYaw, qRoll;

    qYaw = QuatFromAxisAngle(cam->gUp, (float)FRADS(yawDeg));
    qPitch = QuatFromAxisAngle(cam->gRight, (float)FRADS(pitchDeg));
    qRoll = QuatFromAxisAngle(cam->gForward, (float)FRADS(rollDeg));

    cam->rot = QuatMul(qYaw, QuatMul(qPitch, qRoll));
    cam->forward = QuatRotateVec3(cam->rot, cam->gForward);
    cam->up = QuatRotateVec3(cam->rot, cam->gUp);
    cam->right = QuatRotateVec3(cam->rot, cam->gRight);

    cam->pitch = pitchDeg;
    cam->yaw = yawDeg;
    cam->roll = rollDeg;

    cam->viewDirty = 1;
}

void CameraMoveLocal(Camera* cam, float x, float y, float z, float dt) {
    cam->dPosLocal.x += cam->translateFactor * x * dt;
    cam->dPosLocal.y += cam->translateFactor * y * dt;
    cam->dPosLocal.z += cam->translateFactor * z * dt;
    cam->viewDirty = 1;
}

void CameraMoveGlobal(Camera* cam, float x, float y, float z, float dt) {
    cam->dPosGlobal.x += cam->translateFactor * x * dt;
    cam->dPosGlobal.y += cam->translateFactor * y * dt;
    cam->dPosGlobal.z += cam->translateFactor * z * dt;
    cam->viewDirty = 1;
}

void CameraRotateLocal(Camera* cam, float x, float y, float z, float dt) {
    cam->dRotLocal.x += cam->rotateFactor * x * dt;
    cam->dRotLocal.y += cam->rotateFactor * y * dt;
    cam->dRotLocal.z += cam->rotateFactor * z * dt;
    cam->viewDirty = 1;
}

void CameraRotateGlobal(Camera* cam, float x, float y, float z, float dt) {
    cam->dRotGlobal.x += cam->rotateFactor * x * dt;
    cam->dRotGlobal.y += cam->rotateFactor * y * dt;
    cam->dRotGlobal.z += cam->rotateFactor * z * dt;
    cam->viewDirty = 1;
}

void CameraRotateMouse(Camera* cam, float dx, float dy, float dt) {
    float scale = cam->sensitivity * cam->rotateFactor * dt;
    cam->dRotLocal.x += -dy * scale;
    cam->dRotGlobal.y += -dx * scale;
    cam->viewDirty = 1;
}

void CameraZoom(Camera* cam, float degrees) {
    cam->dFov += (float)FRADS(degrees) * cam->zoomFactor;
    cam->projDirty = 1;
}

void CameraUpdate(Camera* cam) {
    int frustumDirty;
    Vec3 dx, dy, dz;
    Quat gPitch, gYaw, gRoll, gQ;
    Quat lPitch, lYaw, lRoll, lQ;
    float newFov;

    frustumDirty = cam->viewDirty || cam->projDirty;

    if (cam->viewDirty) {
        if (1) {
        /* Apply local-space translation */
        dx = Vec3Scale(cam->right, cam->dPosLocal.x);
        dy = Vec3Scale(cam->up, cam->dPosLocal.y);
        dz = Vec3Scale(cam->forward, -cam->dPosLocal.z);
        cam->pos = Vec3Add(cam->pos,
                Vec3Add(dx, Vec3Add(dy, Vec3Add(dz, cam->dPosGlobal))));

        /* Build global rotation quaternion */
        gPitch = QuatFromAxisAngle(cam->gRight, cam->dRotGlobal.x);
        gYaw = QuatFromAxisAngle(cam->gUp, cam->dRotGlobal.y);
        gRoll = QuatFromAxisAngle(cam->gForward, cam->dRotGlobal.z);
        gQ = QuatMul(gYaw, QuatMul(gPitch, gRoll));

        /* Build local rotation quaternion */
        lPitch = QuatFromAxisAngle(cam->right, cam->dRotLocal.x);
        lYaw = QuatFromAxisAngle(cam->up, cam->dRotLocal.y);
        lRoll = QuatFromAxisAngle(cam->forward, cam->dRotLocal.z);
        lQ = QuatMul(lYaw, QuatMul(lPitch, lRoll));

        /*
         * Compose: global pre-multiplies, local post-multiplies.
         *   rot' = gQ * rot * lQ
         * This ensures global rotations happen in world space
         * and local rotations happen in the camera's own frame.
         */
        cam->rot = QuatMul(gQ, QuatMul(cam->rot, lQ));

        /* Derive basis vectors from orientation */
        cam->forward = QuatRotateVec3(cam->rot, cam->gForward);
        cam->up = QuatRotateVec3(cam->rot, cam->gUp);
        cam->right = QuatRotateVec3(cam->rot, cam->gRight);

        /* Build view matrix directly from basis + position */
        RebuildViewMatrix(cam);

        /* Reset queued deltas */
        cam->dPosGlobal = Vec3Make(0.0f, 0.0f, 0.0f);
        cam->dPosLocal = Vec3Make(0.0f, 0.0f, 0.0f);
        cam->dRotGlobal = Vec3Make(0.0f, 0.0f, 0.0f);
        cam->dRotLocal = Vec3Make(0.0f, 0.0f, 0.0f);

        cam->viewDirty = 0;
        }
    }

    if (cam->projDirty) {
        if (1) {
        /* Apply and clamp FOV change */
        newFov = cam->fov + cam->dFov;
        if (newFov > cam->fovMax) newFov = cam->fovMax;
        if (newFov < cam->fovMin) newFov = cam->fovMin;
        cam->fov = newFov;

        /* Rebuild projection matrix */
        Mat4Perspective(&cam->proj, cam->fov, cam->ar, cam->nearClip,
                cam->farClip);

        /* Reset delta and update readable value */
        cam->dFov = 0.0f;
        cam->fovDegrees = (float)FDEGS(cam->fov);

        cam->projDirty = 0;
        }
    }

    if (frustumDirty) {
        RebuildFrustumCorners(cam);
    }
}

Mat4 CameraGetVP(Camera* cam) {
    Mat4 vp;
    Mat4Mul(&vp, &cam->proj, &cam->view);
    return vp;
}

void CameraPrint(Camera* cam) {
    printf("===================================\n");
    printf("pos:     (%7.2f, %7.2f, %7.2f)\n",
            cam->pos.x, cam->pos.y, cam->pos.z);
    printf("right:   (%7.2f, %7.2f, %7.2f)\n",
            cam->right.x, cam->right.y, cam->right.z);
    printf("up:      (%7.2f, %7.2f, %7.2f)\n",
            cam->up.x, cam->up.y, cam->up.z);
    printf("forward: (%7.2f, %7.2f, %7.2f)\n",
            cam->forward.x, cam->forward.y, cam->forward.z);
    printf("fov:     %.1f deg\n", cam->fovDegrees);
    printf("===================================\n");
}
