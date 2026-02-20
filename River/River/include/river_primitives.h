#ifndef RIVER_PRIMITIVES_H
#define RIVER_PRIMITIVES_H

#include <math.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#ifndef RV_PRIM_STRIDE
#define RV_PRIM_STRIDE 9
#endif

#define RV_CUBE_FACE_FRONT                   \
                                             \
    -0.5f, -0.5f, 0.5f, 1, 0, 0, 0, 0, 1,    \
        0.5f, -0.5f, 0.5f, 1, 0, 0, 0, 0, 1, \
        0.5f, 0.5f, 0.5f, 1, 0, 0, 0, 0, 1,  \
        0.5f, 0.5f, 0.5f, 1, 0, 0, 0, 0, 1,  \
        -0.5f, 0.5f, 0.5f, 1, 0, 0, 0, 0, 1, \
        -0.5f, -0.5f, 0.5f, 1, 0, 0, 0, 0, 1

#define RV_CUBE_FACE_BACK                      \
                                               \
    -0.5f, -0.5f, -0.5f, 0, 1, 0, 0, 0, -1,    \
        0.5f, -0.5f, -0.5f, 0, 1, 0, 0, 0, -1, \
        0.5f, 0.5f, -0.5f, 0, 1, 0, 0, 0, -1,  \
        0.5f, 0.5f, -0.5f, 0, 1, 0, 0, 0, -1,  \
        -0.5f, 0.5f, -0.5f, 0, 1, 0, 0, 0, -1, \
        -0.5f, -0.5f, -0.5f, 0, 1, 0, 0, 0, -1

#define RV_CUBE_FACE_LEFT                       \
                                                \
    -0.5f, 0.5f, 0.5f, 0, 0, 1, -1, 0, 0,       \
        -0.5f, 0.5f, -0.5f, 0, 0, 1, -1, 0, 0,  \
        -0.5f, -0.5f, -0.5f, 0, 0, 1, -1, 0, 0, \
        -0.5f, -0.5f, -0.5f, 0, 0, 1, -1, 0, 0, \
        -0.5f, -0.5f, 0.5f, 0, 0, 1, -1, 0, 0,  \
        -0.5f, 0.5f, 0.5f, 0, 0, 1, -1, 0, 0

#define RV_CUBE_FACE_RIGHT                    \
                                              \
    0.5f, 0.5f, 0.5f, 1, 1, 0, 1, 0, 0,       \
        0.5f, 0.5f, -0.5f, 1, 1, 0, 1, 0, 0,  \
        0.5f, -0.5f, -0.5f, 1, 1, 0, 1, 0, 0, \
        0.5f, -0.5f, -0.5f, 1, 1, 0, 1, 0, 0, \
        0.5f, -0.5f, 0.5f, 1, 1, 0, 1, 0, 0,  \
        0.5f, 0.5f, 0.5f, 1, 1, 0, 1, 0, 0

#define RV_CUBE_FACE_BOTTOM                    \
                                               \
    -0.5f, -0.5f, -0.5f, 1, 0, 1, 0, -1, 0,    \
        0.5f, -0.5f, -0.5f, 1, 0, 1, 0, -1, 0, \
        0.5f, -0.5f, 0.5f, 1, 0, 1, 0, -1, 0,  \
        0.5f, -0.5f, 0.5f, 1, 0, 1, 0, -1, 0,  \
        -0.5f, -0.5f, 0.5f, 1, 0, 1, 0, -1, 0, \
        -0.5f, -0.5f, -0.5f, 1, 0, 1, 0, -1, 0

#define RV_CUBE_FACE_TOP                     \
                                             \
    -0.5f, 0.5f, -0.5f, 0, 1, 1, 0, 1, 0,    \
        0.5f, 0.5f, -0.5f, 0, 1, 1, 0, 1, 0, \
        0.5f, 0.5f, 0.5f, 0, 1, 1, 0, 1, 0,  \
        0.5f, 0.5f, 0.5f, 0, 1, 1, 0, 1, 0,  \
        -0.5f, 0.5f, 0.5f, 0, 1, 1, 0, 1, 0, \
        -0.5f, 0.5f, -0.5f, 0, 1, 1, 0, 1, 0

#define RV_CUBE_VERT         \
    RV_CUBE_FACE_FRONT,      \
        RV_CUBE_FACE_BACK,   \
        RV_CUBE_FACE_LEFT,   \
        RV_CUBE_FACE_RIGHT,  \
        RV_CUBE_FACE_BOTTOM, \
        RV_CUBE_FACE_TOP

#define RV_CUBE_VERT_COUNT 36

#define RV_PYRAMID_FACE_BASE                               \
    -0.5f, -0.5f, -0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0,    \
        0.5f, -0.5f, -0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0, \
        0.5f, -0.5f, 0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0,  \
        0.5f, -0.5f, 0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0,  \
        -0.5f, -0.5f, 0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0, \
        -0.5f, -0.5f, -0.5f, 0.35f, 0.35f, 0.35f, 0, -1, 0

#define RV_PYRAMID_FACE_FRONT                                  \
                                                               \
    -0.5f, -0.5f, 0.5f, 1, 0.2f, 0.2f, 0, 0.7071f, 0.7071f,    \
        0.5f, -0.5f, 0.5f, 1, 0.2f, 0.2f, 0, 0.7071f, 0.7071f, \
        0.0f, 0.5f, 0.0f, 1, 0.2f, 0.2f, 0, 0.7071f, 0.7071f

#define RV_PYRAMID_FACE_BACK                                      \
                                                                  \
    0.5f, -0.5f, -0.5f, 0.2f, 1, 0.2f, 0, 0.7071f, -0.7071f,      \
        -0.5f, -0.5f, -0.5f, 0.2f, 1, 0.2f, 0, 0.7071f, -0.7071f, \
        0.0f, 0.5f, 0.0f, 0.2f, 1, 0.2f, 0, 0.7071f, -0.7071f

#define RV_PYRAMID_FACE_LEFT                                     \
                                                                 \
    -0.5f, -0.5f, -0.5f, 0.2f, 0.2f, 1, -0.7071f, 0.7071f, 0,    \
        -0.5f, -0.5f, 0.5f, 0.2f, 0.2f, 1, -0.7071f, 0.7071f, 0, \
        0.0f, 0.5f, 0.0f, 0.2f, 0.2f, 1, -0.7071f, 0.7071f, 0

#define RV_PYRAMID_FACE_RIGHT                                \
                                                             \
    0.5f, -0.5f, 0.5f, 1, 1, 0.2f, 0.7071f, 0.7071f, 0,      \
        0.5f, -0.5f, -0.5f, 1, 1, 0.2f, 0.7071f, 0.7071f, 0, \
        0.0f, 0.5f, 0.0f, 1, 1, 0.2f, 0.7071f, 0.7071f, 0

#define RV_PYRAMID_VERT        \
    RV_PYRAMID_FACE_BASE,      \
        RV_PYRAMID_FACE_FRONT, \
        RV_PYRAMID_FACE_BACK,  \
        RV_PYRAMID_FACE_LEFT,  \
        RV_PYRAMID_FACE_RIGHT

#define RV_PYRAMID_VERT_COUNT (6 + 3 + 3 + 3 + 3)

#define RV_PLANE_VERT                                 \
                                                      \
    -0.5f, 0.0f, -0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0,    \
        0.5f, 0.0f, -0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0, \
        0.5f, 0.0f, 0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0,  \
        0.5f, 0.0f, 0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0,  \
        -0.5f, 0.0f, 0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0, \
        -0.5f, 0.0f, -0.5f, 0.8f, 0.8f, 0.8f, 0, 1, 0

#define RV_PLANE_VERT_COUNT 6

#endif
