#ifndef RV_TYPES_H
#define RV_TYPES_H

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#define RV_TYPES
#ifdef RV_TYPES

typedef struct Vector3 {
    float x, y, z;
} Vector3;

typedef struct Vector3f {
    float r, g, b;
} Vector3f;

typedef struct Vector4f {
    float r, g, b, a;
} Vector4f;

typedef struct rvShader rvShader;

typedef struct rvCamera rvCamera;

typedef struct rvWindow rvWindow;

typedef struct rvObject rvObject;

#endif

#endif
