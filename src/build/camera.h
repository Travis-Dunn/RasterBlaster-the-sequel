#ifndef CAMERA_H
#define CAMERA_H

#include "maths.h"

typedef struct {
/**************************    Internal parameters    *************************/
    float ar;                   /* aspect ratio (width / height) */
    float fov;                  /* vertical field of view, radians */
    float fovMin, fovMax;       /* fov clamp range, radians */
    float nearClip, farClip;    /* near and far clipping planes */
    Vec3 gRight, gUp, gForward; /* global reference frame axes */
    Vec3 pos;                   /* world-space position */
    Vec3 right, up, forward;    /* local reference frame axes (derived from rot) */
    Quat rot;                   /* orientation quaternion */
    Vec3 dPosGlobal, dPosLocal; /* queued translation deltas */
    Vec3 dRotGlobal, dRotLocal; /* queued rotation deltas, radians */
    float dFov;                 /* queued fov change, radians */
    int viewDirty, projDirty;   /* flags indicating matrices need rebuild */
    Mat4 view, proj;            /* cached view and projection matrices */
/*********************    Derived, read only parameters    ********************/
    float pitch, yaw, roll;     /* orientation as euler angles, degrees */
    float fovDegrees;           /* current fov in degrees */
/***************************    Tuning parameters    **************************/
    float sensitivity;          /* mouse input scalar */
    float translateFactor;      /* movement speed scalar */
    float rotateFactor;         /* keyboard rotation speed scalar */
    float zoomFactor;           /* fov zoom speed scalar */
/*********    Miscellaneous cached values used by other components    *********/
    /* world-space frustum corners: ntl, ntr, nbl, nbr, ftl, ftr, fbl, fbr */
    Vec3 frustum[8];
} Camera;

/*
 * Initialize a right-handed perspective camera.
 * fovDeg is the initial vertical FOV in degrees.
 * All tuning parameters are set to defaults defined in camera.c.
 */
void CameraInit(Camera* cam, float ar, float fovDeg);

/*
 * Set the camera position directly (e.g. for spawning or teleporting).
 */
void CameraSetPosition(Camera* cam, float x, float y, float z);

/*
 * Set the camera orientation directly using euler angles in degrees.
 * Useful for initializing a specific view direction.
 */
void CameraSetOrientation(Camera* cam, float pitchDeg, float yawDeg,
        float rollDeg);

/*
 * Queue a translation in the camera's local coordinate frame.
 * x = right, y = up, z = forward.
 * Scaled by translateFactor internally.
 */
void CameraMoveLocal(Camera* cam, float x, float y, float z, float dt);

/*
 * Queue a translation in the global coordinate frame.
 * Scaled by translateFactor internally.
 */
void CameraMoveGlobal(Camera* cam, float x, float y, float z, float dt);

/*
 * Queue a rotation in the camera's local coordinate frame.
 * x = pitch, y = yaw, z = roll, in radians.
 * Scaled by rotateFactor internally.
 */
void CameraRotateLocal(Camera* cam, float x, float y, float z, float dt);

/*
 * Queue a rotation in the global coordinate frame.
 * x = pitch, y = yaw, z = roll, in radians.
 * Scaled by rotateFactor internally.
 */
void CameraRotateGlobal(Camera* cam, float x, float y, float z, float dt);

/*
 * Queue a rotation from mouse input. dx and dy are raw mouse deltas.
 * Applies pitch locally and yaw globally (standard FPS convention).
 * Scaled by sensitivity and rotateFactor internally.
 */
void CameraRotateMouse(Camera* cam, float dx, float dy, float dt);

/*
 * Queue a FOV change in degrees. Positive zooms out, negative zooms in.
 * Scaled by zoomFactor internally.
 */
void CameraZoom(Camera* cam, float degrees);

/*
 * Apply all queued changes, rebuild view and projection matrices
 * as needed, and update frustum corners. Call once per frame.
 */
void CameraUpdate(Camera* cam);

/*
 * Build and return the combined view-projection matrix.
 */
Mat4 CameraGetVP(Camera* cam);

/*
 * Print camera state for debugging.
 */
void CameraPrint(Camera* cam);

#endif /* CAMERA_H */
