#include <river.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

float camera_view_matrix[16] = {0};
float camera_proj_matrix[16] = {0};
int camera_active = 0;

Vector3 currentCameraPosition = {0, 2, 8};
Vector3 currentCameraTarget = {0, 0, -1};

typedef struct rvCamera
{
    Vector3 position;
    Vector3 target;
    Vector3 up;

    float fov;
    float aspect;

    float view[16];
    float projection[16];
} rvCamera;

static struct
{
    float orbitDistance = 5.0f;
    float orbitYaw = 0.0f;
    float orbitPitch = 30.0f;
    Vector3 orbitTarget = {0, 0, 0};
    int orbitDragging = 0;
} orbitState;

static struct
{
    float fpsHeight = 1.8f;
    Vector3 fpsVelocity = {0, 0, 0};
    float fpsGravity = -9.8f;
    int fpsGrounded = 1;
} fpsState;

static Vector3 fixedCameraPos = {0, 10, 15};
static Vector3 fixedCameraTarget = {0, 0, 0};

static void lookAt(float *m, Vector3 eye, Vector3 target, Vector3 up)
{
    Vector3 f = {target.x - eye.x, target.y - eye.y, target.z - eye.z};
    float len = sqrtf(f.x * f.x + f.y * f.y + f.z * f.z);
    if (len > 0.0001f)
    {
        f.x /= len;
        f.y /= len;
        f.z /= len;
    }
    else
    {

        f.x = 0;
        f.y = 0;
        f.z = -1;
    }

    Vector3 up_corrected = up;
    if (fabsf(up.x) < 0.0001f && fabsf(up.y) < 0.0001f && fabsf(up.z) < 0.0001f)
    {
        up_corrected.x = 0;
        up_corrected.y = 1;
        up_corrected.z = 0;
    }

    Vector3 r = {up_corrected.y * f.z - up_corrected.z * f.y,
                 up_corrected.z * f.x - up_corrected.x * f.z,
                 up_corrected.x * f.y - up_corrected.y * f.x};
    len = sqrtf(r.x * r.x + r.y * r.y + r.z * r.z);
    if (len > 0.0001f)
    {
        r.x /= len;
        r.y /= len;
        r.z /= len;
    }
    else
    {

        r.x = 1;
        r.y = 0;
        r.z = 0;
    }

    Vector3 u = {f.y * r.z - f.z * r.y, f.z * r.x - f.x * r.z, f.x * r.y - f.y * r.x};

    m[0] = r.x;
    m[4] = r.y;
    m[8] = r.z;
    m[12] = -(r.x * eye.x + r.y * eye.y + r.z * eye.z);
    m[1] = u.x;
    m[5] = u.y;
    m[9] = u.z;
    m[13] = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
    m[2] = -f.x;
    m[6] = -f.y;
    m[10] = -f.z;
    m[14] = (f.x * eye.x + f.y * eye.y + f.z * eye.z);
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    m[15] = 1;
}

static void perspective(float *m, float fov, float aspect, float near, float far)
{
    float f = 1.0f / tanf(fov * 0.5f * 3.14159f / 180.0f);
    memset(m, 0, sizeof(float) * 16);
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (far + near) / (near - far);
    m[11] = -1.0f;
    m[14] = (2.0f * far * near) / (near - far);
}

RV_API rvCamera *rvCreateCamera(Vector3 pos, Vector3 target, Vector3 up, float fov, float aspect)
{
    rvCamera *cam = (rvCamera *)malloc(sizeof(rvCamera));
    cam->position = pos;
    cam->target = target;
    cam->up = up;
    cam->fov = fov;
    cam->aspect = aspect;
    return cam;
}

RV_API void rvUpdateCamera(rvCamera *cam)
{
    if (!cam)
        return;

    lookAt(camera_view_matrix, cam->position, cam->target, cam->up);
    perspective(camera_proj_matrix, cam->fov, cam->aspect, 0.1f, 1000.0f);
    camera_active = 1;
}

static struct
{
    rvCamera *cam;
    rvCameraMode mode;
    float speed;
    float sensitivity;
    float yaw, pitch;
    Vector3 position;
    Vector3 front, up, right;
    int firstMouse;
    float lastX, lastY;
} cameraSystem = {0};

static Vector3 cross(Vector3 a, Vector3 b)
{
    return Vector3{
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x};
}

static Vector3 normalize(Vector3 v)
{
    float len = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0)
    {
        v.x /= len;
        v.y /= len;
        v.z /= len;
    }
    return v;
}

static void updateCameraVectors()
{
    cameraSystem.front.x = cos(cameraSystem.yaw * 3.14159f / 180.0f) * cos(cameraSystem.pitch * 3.14159f / 180.0f);
    cameraSystem.front.y = sin(cameraSystem.pitch * 3.14159f / 180.0f);
    cameraSystem.front.z = sin(cameraSystem.yaw * 3.14159f / 180.0f) * cos(cameraSystem.pitch * 3.14159f / 180.0f);

    float len = sqrt(cameraSystem.front.x * cameraSystem.front.x +
                     cameraSystem.front.y * cameraSystem.front.y +
                     cameraSystem.front.z * cameraSystem.front.z);
    if (len > 0)
    {
        cameraSystem.front.x /= len;
        cameraSystem.front.y /= len;
        cameraSystem.front.z /= len;
    }
    cameraSystem.right = normalize(cross(cameraSystem.front, Vector3{0, 1, 0}));
    cameraSystem.up = normalize(cross(cameraSystem.right, cameraSystem.front));
}

static float mouseDeltaX = 0, mouseDeltaY = 0;
static int mouseEnabled = 0;

static void mouseCallback(GLFWwindow *glfwWindow, double xpos, double ypos)
{
    static double lastX = 0, lastY = 0;
    static int firstMouse = 1;

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = 0;
    }

    mouseDeltaX = (float)(lastX - xpos);
    mouseDeltaY = (float)(lastY - ypos);
    lastX = xpos;
    lastY = ypos;
}

static void processOrbitCamera(rvWindow *window, Vector3 *camPos, float *camYaw, float *camPitch,
                               Vector3 *target, float speedY)
{
    if (mouseEnabled)
    {
        orbitState.orbitYaw += mouseDeltaX * speedY * 0.1f;
        orbitState.orbitPitch += mouseDeltaY * speedY * 0.1f;
        mouseDeltaX = mouseDeltaY = 0;
    }
    else
    {
        if (rvKeyDown(window, RV_KEY_LEFT))
            orbitState.orbitYaw += speedY;
        if (rvKeyDown(window, RV_KEY_RIGHT))
            orbitState.orbitYaw -= speedY;
        if (rvKeyDown(window, RV_KEY_UP))
            orbitState.orbitPitch += speedY;
        if (rvKeyDown(window, RV_KEY_DOWN))
            orbitState.orbitPitch -= speedY;
    }

    if (orbitState.orbitPitch > 89.0f)
        orbitState.orbitPitch = 89.0f;
    if (orbitState.orbitPitch < -89.0f)
        orbitState.orbitPitch = -89.0f;

    if (rvKeyDown(window, RV_KEY_Q))
        orbitState.orbitDistance += 0.1f;
    if (rvKeyDown(window, RV_KEY_E))
        orbitState.orbitDistance -= 0.1f;
    if (orbitState.orbitDistance < 1.0f)
        orbitState.orbitDistance = 1.0f;

    float radYaw = orbitState.orbitYaw * 3.14159f / 180.0f;
    float radPitch = orbitState.orbitPitch * 3.14159f / 180.0f;

    camPos->x = orbitState.orbitTarget.x + orbitState.orbitDistance *
                                               cos(radPitch) * sin(radYaw);
    camPos->y = orbitState.orbitTarget.y + orbitState.orbitDistance *
                                               sin(radPitch);
    camPos->z = orbitState.orbitTarget.z + orbitState.orbitDistance *
                                               cos(radPitch) * cos(radYaw);

    *target = orbitState.orbitTarget;

    *camYaw = orbitState.orbitYaw;
    *camPitch = orbitState.orbitPitch;
}

static void processFPSCamera(rvWindow *window, Vector3 *camPos, float *camYaw, float *camPitch,
                             Vector3 *target, float speedZ, float speedY)
{
    if (mouseEnabled)
    {
        *camYaw += mouseDeltaX * speedY * 0.1f;
        *camPitch += mouseDeltaY * speedY * 0.1f;
        mouseDeltaX = mouseDeltaY = 0;
    }
    else
    {
        float rotateSpeed = speedY;
        if (rvKeyDown(window, RV_KEY_LEFT))
            *camYaw += rotateSpeed;
        if (rvKeyDown(window, RV_KEY_RIGHT))
            *camYaw -= rotateSpeed;
        if (rvKeyDown(window, RV_KEY_UP))
            *camPitch += rotateSpeed;
        if (rvKeyDown(window, RV_KEY_DOWN))
            *camPitch -= rotateSpeed;
    }

    if (*camPitch > 89.0f)
        *camPitch = 89.0f;
    if (*camPitch < -89.0f)
        *camPitch = -89.0f;

    float frontX = cos(*camYaw * 3.14159f / 180.0f) * cos(*camPitch * 3.14159f / 180.0f);
    float frontY = sin(*camPitch * 3.14159f / 180.0f);
    float frontZ = sin(*camYaw * 3.14159f / 180.0f) * cos(*camPitch * 3.14159f / 180.0f);

    float moveX = cos(*camYaw * 3.14159f / 180.0f);
    float moveZ = sin(*camYaw * 3.14159f / 180.0f);

    if (rvKeyDown(window, RV_KEY_W))
    {
        camPos->x += moveX * speedZ;
        camPos->z += moveZ * speedZ;
    }
    if (rvKeyDown(window, RV_KEY_S))
    {
        camPos->x -= moveX * speedZ;
        camPos->z -= moveZ * speedZ;
    }

    float rightX = -moveZ;
    float rightZ = moveX;
    if (rvKeyDown(window, RV_KEY_A))
    {
        camPos->x += rightX * speedZ;
        camPos->z += rightZ * speedZ;
    }
    if (rvKeyDown(window, RV_KEY_D))
    {
        camPos->x -= rightX * speedZ;
        camPos->z -= rightZ * speedZ;
    }

    if (rvKeyPressed(window, RV_KEY_SPACE) && fpsState.fpsGrounded)
    {
        fpsState.fpsVelocity.y = 5.0f;
        fpsState.fpsGrounded = 0;
    }

    if (!fpsState.fpsGrounded)
    {
        fpsState.fpsVelocity.y += fpsState.fpsGravity * 0.016f;
        camPos->y += fpsState.fpsVelocity.y * 0.016f;

        if (camPos->y <= fpsState.fpsHeight)
        {
            camPos->y = fpsState.fpsHeight;
            fpsState.fpsVelocity.y = 0;
            fpsState.fpsGrounded = 1;
        }
    }
    else
    {
        camPos->y = fpsState.fpsHeight;
    }

    target->x = camPos->x + frontX;
    target->y = camPos->y + frontY;
    target->z = camPos->z + frontZ;
}

static void processFixedCamera(Vector3 *camPos, Vector3 *target)
{
    *camPos = fixedCameraPos;
    *target = fixedCameraTarget;
}

RV_API void rvCameraSetup(rvWindow *window, rvRenderContext *ctx, rvCameraMode mode, float speedZ, float speedY)
{
    (void)ctx;

    static int initialized = 0;
    static rvCamera *cam = NULL;
    static Vector3 camPos = {0, 2, 8};
    static float camYaw = -90.0f, camPitch = 0.0f;

    if (!initialized)
    {
        cam = rvCreateCamera(camPos, Vector3{camPos.x, camPos.y, camPos.z - 1},
                             Vector3{0, 1, 0}, 60.0f, 800.0f / 600.0f);

        GLFWwindow *glfwWin = glfwGetCurrentContext();
        if (glfwWin)
        {
            glfwSetCursorPosCallback(glfwWin, mouseCallback);
            glfwSetInputMode(glfwWin, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            mouseEnabled = 1;
        }

        orbitState.orbitTarget = camPos;
        fpsState.fpsHeight = 1.8f;
        fixedCameraPos = Vector3{0, 10, 15};
        fixedCameraTarget = Vector3{0, 0, 0};

        initialized = 1;
    }

    Vector3 target;

    switch (mode)
    {
    case RV_CAMERA_MODE_FREE_A:
    case RV_CAMERA_MODE_FREE_B:
    {
        if (mouseEnabled && mode == RV_CAMERA_MODE_FREE_B)
        {
            float sensitivity = speedY * 0.1f;
            camYaw += mouseDeltaX * sensitivity;
            camPitch += mouseDeltaY * sensitivity;
            mouseDeltaX = mouseDeltaY = 0;
        }
        else
        {
            float rotateSpeed = speedY;
            if (rvKeyDown(window, RV_KEY_LEFT))
                camYaw += rotateSpeed;
            if (rvKeyDown(window, RV_KEY_RIGHT))
                camYaw -= rotateSpeed;
            if (rvKeyDown(window, RV_KEY_UP))
                camPitch += rotateSpeed;
            if (rvKeyDown(window, RV_KEY_DOWN))
                camPitch -= rotateSpeed;
        }

        if (camPitch > 89.0f)
            camPitch = 89.0f;
        if (camPitch < -89.0f)
            camPitch = -89.0f;

        float frontX = cos(camYaw * 3.14159f / 180.0f) * cos(camPitch * 3.14159f / 180.0f);
        float frontY = sin(camPitch * 3.14159f / 180.0f);
        float frontZ = sin(camYaw * 3.14159f / 180.0f) * cos(camPitch * 3.14159f / 180.0f);

        float rightX = -frontZ;
        float rightZ = frontX;

        float speed = speedZ;
        if (rvKeyDown(window, RV_KEY_W))
        {
            camPos.x += frontX * speed;
            camPos.y += frontY * speed;
            camPos.z += frontZ * speed;
        }
        if (rvKeyDown(window, RV_KEY_S))
        {
            camPos.x -= frontX * speed;
            camPos.y -= frontY * speed;
            camPos.z -= frontZ * speed;
        }

        if (rvKeyDown(window, RV_KEY_A))
        {
            camPos.x += rightX * speed;
            camPos.z += rightZ * speed;
        }
        if (rvKeyDown(window, RV_KEY_D))
        {
            camPos.x -= rightX * speed;
            camPos.z -= rightZ * speed;
        }

        if (rvKeyDown(window, RV_KEY_SPACE))
            camPos.y += speed;
        if (rvKeyDown(window, RV_KEY_LEFT_SHIFT))
            camPos.y -= speed;

        target.x = camPos.x + frontX;
        target.y = camPos.y + frontY;
        target.z = camPos.z + frontZ;
        break;
    }

    case RV_CAMERA_MODE_ORBIT:
    {
        processOrbitCamera(window, &camPos, &camYaw, &camPitch, &target, speedY);
        break;
    }

    case RV_CAMERA_MODE_FPS:
    {
        processFPSCamera(window, &camPos, &camYaw, &camPitch, &target, speedZ, speedY);
        break;
    }

    case RV_CAMERA_MODE_FIXED:
    {
        processFixedCamera(&camPos, &target);
        break;
    }
    }

    cam->position = camPos;
    cam->target = target;
    currentCameraPosition = camPos;
    currentCameraTarget = target;

    rvUpdateCamera(cam);
}

RV_API Vector3 rvGetCameraPosition()
{
    return currentCameraPosition;
}

RV_API Vector3 rvGetCameraTarget()
{
    return currentCameraTarget;
}