#ifndef RIVER_H
#define RIVER_H

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++ (Windows not tested!)
 * Attention! This is a pre-alpha version
 */

#if defined(_WIN32) || defined(__CYGWIN__)
#if defined(RIVER_BUILD_DLL)
#define RV_API __declspec(dllexport)
#else
#define RV_API __declspec(dllimport)
#endif
#else
#define RV_API
#endif

#include <stdbool.h>

#include <_rv_types.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define RV_VERSION_MAJOR 0
#define RV_VERSION_MINOR 1
#define RV_VERSION_PATCH 0
#define RV_VERSION_STRING "0.1.0-prealpha"

   typedef struct rvWindow rvWindow;
   typedef struct rvRenderContext rvRenderContext;
   typedef struct rvMesh rvMesh;
   typedef struct rvObject rvObject;
   typedef struct rvFrame rvFrame;
   typedef struct rvLabel rvLabel;
   typedef struct rvRigidBody rvRigidBody;
   typedef struct rvCollider rvCollider;
   typedef struct rvPhysicsWorld rvPhysicsWorld;
   typedef rvObject rvModel;

   typedef float RVfloat;
   typedef unsigned int RVuint;

#define VEC3(x, y, z) ((Vector3){(x), (y), (z)})
#define VEC3_ZERO VEC3(0.0f, 0.0f, 0.0f)
#define VEC3_ONE VEC3(1.0f, 1.0f, 1.0f)
#define VEC3_UP VEC3(0.0f, 1.0f, 0.0f)
#define VEC3_DOWN VEC3(0.0f, -1.0f, 0.0f)
#define VEC3_LEFT VEC3(-1.0f, 0.0f, 0.0f)
#define VEC3_RIGHT VEC3(1.0f, 0.0f, 0.0f)
#define VEC3_FORWARD VEC3(0.0f, 0.0f, 1.0f)
#define VEC3_BACK VEC3(0.0f, 0.0f, -1.0f)

#define RV_WINDOW_CURSOR_DISABLED 0x00001000

   enum RV_InitFlags
   {
      RV_LOAD_DEFAULT = 0
   };

   enum RV_ClearFlags
   {
      RV_CLEAR_COLOR = 1 << 0,
      RV_CLEAR_DEPTH = 1 << 1
   };

   enum RV_KeyCode
   {
      RV_KEY_A = 65,
      RV_KEY_B = 66,
      RV_KEY_C = 67,
      RV_KEY_D = 68,
      RV_KEY_E = 69,
      RV_KEY_F = 70,
      RV_KEY_G = 71,
      RV_KEY_H = 72,
      RV_KEY_I = 73,
      RV_KEY_J = 74,
      RV_KEY_K = 75,
      RV_KEY_L = 76,
      RV_KEY_M = 77,
      RV_KEY_N = 78,
      RV_KEY_O = 79,
      RV_KEY_P = 80,
      RV_KEY_Q = 81,
      RV_KEY_R = 82,
      RV_KEY_S = 83,
      RV_KEY_T = 84,
      RV_KEY_U = 85,
      RV_KEY_V = 86,
      RV_KEY_W = 87,
      RV_KEY_X = 88,
      RV_KEY_Y = 89,
      RV_KEY_Z = 90,

      RV_KEY_0 = 48,
      RV_KEY_1 = 49,
      RV_KEY_2 = 50,
      RV_KEY_3 = 51,
      RV_KEY_4 = 52,
      RV_KEY_5 = 53,
      RV_KEY_6 = 54,
      RV_KEY_7 = 55,
      RV_KEY_8 = 56,
      RV_KEY_9 = 57,
      RV_KEY_EQUAL = 336,

      RV_KEY_F1 = 290,
      RV_KEY_F2 = 291,
      RV_KEY_F3 = 292,
      RV_KEY_F4 = 293,
      RV_KEY_F5 = 294,
      RV_KEY_F6 = 295,
      RV_KEY_F7 = 296,
      RV_KEY_F8 = 297,
      RV_KEY_F9 = 298,
      RV_KEY_F10 = 299,
      RV_KEY_F11 = 300,
      RV_KEY_F12 = 301,

      RV_KEY_SPACE = 32,
      RV_KEY_ENTER = 257,
      RV_KEY_ESCAPE = 256,
      RV_KEY_BACKSPACE = 259,
      RV_KEY_TAB = 258,
      RV_KEY_SHIFT = 340,
      RV_KEY_LEFT_SHIFT = 340,
      RV_KEY_RIGHT_SHIFT = 344,
      RV_KEY_CONTROL = 341,
      RV_KEY_LEFT_CONTROL = 341,
      RV_KEY_RIGHT_CONTROL = 345,
      RV_KEY_ALT = 342,
      RV_KEY_LEFT_ALT = 342,
      RV_KEY_RIGHT_ALT = 346,
      RV_KEY_SUPER = 343,

      RV_KEY_UP = 265,
      RV_KEY_DOWN = 264,
      RV_KEY_LEFT = 263,
      RV_KEY_RIGHT = 262,

      RV_KEY_CAPS_LOCK = 280,
      RV_KEY_NUM_LOCK = 282,
      RV_KEY_SCROLL_LOCK = 281,
      RV_KEY_INSERT = 260,
      RV_KEY_DELETE = 261,
      RV_KEY_HOME = 268,
      RV_KEY_END = 269,
      RV_KEY_PAGE_UP = 266,
      RV_KEY_PAGE_DOWN = 267,

      RV_KEY_NUMPAD_0 = 320,
      RV_KEY_NUMPAD_1 = 321,
      RV_KEY_NUMPAD_2 = 322,
      RV_KEY_NUMPAD_3 = 323,
      RV_KEY_NUMPAD_4 = 324,
      RV_KEY_NUMPAD_5 = 325,
      RV_KEY_NUMPAD_6 = 326,
      RV_KEY_NUMPAD_7 = 327,
      RV_KEY_NUMPAD_8 = 328,
      RV_KEY_NUMPAD_9 = 329,
      RV_KEY_NUMPAD_ADD = 334,
      RV_KEY_NUMPAD_SUBTRACT = 333,
      RV_KEY_NUMPAD_MULTIPLY = 332,
      RV_KEY_NUMPAD_DIVIDE = 331,
      RV_KEY_NUMPAD_DECIMAL = 330,
      RV_KEY_NUMPAD_ENTER = 335,

      RV_KEY_ESC = RV_KEY_ESCAPE,
      RV_KEY_CTRL = RV_KEY_CONTROL,
      RV_KEY_LCTRL = RV_KEY_LEFT_CONTROL,
      RV_KEY_RCTRL = RV_KEY_RIGHT_CONTROL,
      RV_KEY_LSHIFT = RV_KEY_LEFT_SHIFT,
      RV_KEY_RSHIFT = RV_KEY_RIGHT_SHIFT,
      RV_KEY_LALT = RV_KEY_LEFT_ALT,
      RV_KEY_RALT = RV_KEY_RIGHT_ALT
   };

   enum RV_KeyState
   {
      RV_KEY_RELEASED = 0,
      RV_KEY_PRESSED = 1,
      RV_KEY_REPEAT = 2
   };

   RV_API int rvInit(int flags);
   RV_API void rvTerminate(void);

   RV_API rvWindow *rvCreateWindow(int width, int height, const char *title);
   RV_API int rvWindowShouldClose(rvWindow *window);
   RV_API void rvPollEvents(rvWindow *window);
   RV_API void rvSwapBuffers(rvWindow *window);
   RV_API void rvDestroyWindow(rvWindow *window);

   enum RV_WindowFlags
   {
      RV_WINDOW_RESIZABLE = 1 << 0,
      RV_WINDOW_DECORATED = 1 << 1,
      RV_WINDOW_FLOATING = 1 << 2,
      RV_WINDOW_MAXIMIZED = 1 << 3,
      RV_WINDOW_VISIBLE = 1 << 4,
      RV_WINDOW_AUTO_ICONIFY = 1 << 5,
      RV_WINDOW_TARGET_FPS = 1 << 6,
      RV_WINDOW_VSYNC = 1 << 7,
      RV_WINDOW_FULLSCREEN_BORDERLESS = 1 << 8,
      RV_WINDOW_CENTER_CURSOR = 1 << 9,
      RV_WINDOW_FOCUS_ON_SHOW = 1 << 10
   };

   RV_API void rvSetWindowIcon(rvWindow *window, const char *iconPath);
   RV_API void rvSetWindowFlags(rvWindow *window, int flags, int value);
   RV_API void rvGetWindowFlags(rvWindow *window, int *flags);
   RV_API void rvSetWindowTitle(rvWindow *window, const char *title);
   RV_API void rvSetWindowSize(rvWindow *window, int width, int height);
   RV_API void rvSetWindowPos(rvWindow *window, int x, int y);

   RV_API void rvSetTargetFPS(rvWindow *window, int fps);
   RV_API void rvLimitFPS(rvWindow *window);
   RV_API double rvGetCurrentFPS(rvWindow *window);

   RV_API void rvSetWindowFullscreen(rvWindow *window, int fullscreen, int borderless);
   RV_API void rvGetWindowSize(rvWindow *window, int *width, int *height);
   RV_API void rvGetScreenSize(int *width, int *height);

   RV_API void *rvGetNativeWindowHandle(rvWindow *window);

   RV_API void rvExitAndClean(rvWindow *window);
   RV_API void rvUpdateWindowSize(int width, int height);
   RV_API void rvDestroyAll(rvWindow *window, rvRenderContext *context, int count, rvMesh **objects);

   RV_API rvRenderContext *rvCreateRenderContext(rvWindow *window);
   RV_API void rvDestroyRenderContext(rvRenderContext *ctx);
   RV_API void rvClearColor(rvRenderContext *ctx, Vector4f color);
   RV_API void rvClear(rvRenderContext *ctx, int flags);

   RV_API int rvKeyPressed(rvWindow *window, int key);
   RV_API int rvKeyDown(rvWindow *window, int key);
   RV_API int rvKeyReleased(rvWindow *window, int key);

   RV_API void rvGetMousePosition(rvWindow *window, float *x, float *y);
   RV_API void rvGetMouseDelta(rvWindow *window, float *dx, float *dy);

   RV_API int rvMouseButtonPressed(rvWindow *window, int button);
   RV_API int rvMouseButtonDown(rvWindow *window, int button);

   RV_API void rvSetMouseLock(rvWindow *window, int lock);
   RV_API int rvGetMouseLock(rvWindow *window);

   typedef struct
   {
      float x, y, z;
      float r, g, b;
      float nx, ny, nz;
   } rvVertex;

#define RV_VERTEX(x, y, z, r, g, b) \
   {(x), (y), (z), (r), (g), (b), 0.0f, 1.0f, 0.0f}

#define RV_VERTEX_NORMAL(x, y, z, r, g, b, nx, ny, nz) \
   {(x), (y), (z), (r), (g), (b), (nx), (ny), (nz)}

   enum RV_ObjectType
   {
      RV_OBJECT_3D = 0
   };

   enum RV_ShaderType
   {
      RV_VERTEX_SHADER,
      RV_FRAGMENT_SHADER
   };

   enum RV_ShaderColorMode
   {
      RV_SHADER_COLOR_VERTEX = 0,
      RV_SHADER_COLOR_UNIFORM = 1,
      RV_SHADER_COLOR_TEXTURE = 2
   };

   enum RV_ShaderLightMode
   {
      RV_SHADER_LIGHT_NONE = 0,
      RV_SHADER_LIGHT_SIMPLE = 1,
      RV_SHADER_LIGHT_FULL = 2
   };

   RV_API rvShader *rvCreateVertexShader();
   RV_API rvShader *rvCreateFragmentShader();
   RV_API rvShader *rvCreateShaderFromSource(int type, const char *source);

   RV_API void rvBindShaderUseModel(rvShader *shader, int use);
   RV_API void rvBindShaderUseView(rvShader *shader, int use);
   RV_API void rvBindShaderUseProjection(rvShader *shader, int use);
   RV_API void rvBindShaderColorMode(rvShader *shader, int mode);
   RV_API void rvBindShaderLighting(rvShader *shader, int mode);

   RV_API void rvLinkShaderToObject(rvObject *obj, rvShader *shader);
   RV_API void rvDestroyShader(rvShader *shader);

   RV_API rvObject *rvCreateObject(rvRenderContext *ctx);
   RV_API void rvLinkVertices(rvObject *obj, float *vertices, int vertexCount);
   RV_API void rvLinkType(rvObject *obj, int type);
   RV_API void rvBindColor(rvObject *obj, Vector4f color);
   RV_API void rvBindScale(rvObject *obj, float size);
   RV_API void rvLinkShader(rvObject *obj, int shaderType, const char *source);
   RV_API void rvFinishObject(rvObject *obj);
   RV_API void rvBindObjectPosition(rvObject *obj, Vector3 pos);
   RV_API void rvBindObjectRotation(rvObject *obj, float rot);
   RV_API void rvBindObjectTilt(rvObject *obj, float tilt);
   RV_API void rvDestroyObject(rvObject *obj);

   RV_API void rvBegin();
   RV_API void rvAdd(int type, rvObject *obj);
   RV_API void rvEnd();

   enum RV_LightType
   {
      RV_LIGHT_DIRECTIONAL = 0,
      RV_LIGHT_POINT = 1,
      RV_LIGHT_SPOT = 2,
      RV_LIGHT_NONE = 3
   };

   RV_API void rvSetupLighting(int type, float r, float g, float b, float intensity, float x, float y, float z);
   RV_API void rvBindAmbientLight(Vector3f color);
   RV_API void rvLinkMaterialShader(rvMesh *mesh, rvShader *shader);

   typedef enum
   {
      RV_ASSET_TEXTURE = 0,
      RV_ASSET_SHADER,
      RV_ASSET_MODEL,
      RV_ASSET_SOUND
   } rvAssetType;

   typedef enum
   {
      RV_FACE_FRONT = 0,
      RV_FACE_BACK,
      RV_FACE_LEFT,
      RV_FACE_RIGHT,
      RV_FACE_TOP,
      RV_FACE_BOTTOM,
      RV_FACE_ALL = 6
   } rvFace;

   typedef struct rvCamera rvCamera;

   typedef enum
   {
      RV_CAMERA_MODE_FREE_A = 0,
      RV_CAMERA_MODE_FREE_B = 1,
      RV_CAMERA_MODE_ORBIT,
      RV_CAMERA_MODE_FPS,
      RV_CAMERA_MODE_FIXED
   } rvCameraMode;

   RV_API void rvCameraSetup(rvWindow *window, rvRenderContext *ctx, rvCameraMode mode, float speedV, float speedY);
   RV_API rvCamera *rvCreateCamera(Vector3 pos, Vector3 target, Vector3 up, float fov, float aspect);
   RV_API void rvUpdateCamera(rvCamera *cam);
   RV_API Vector3 rvGetCameraPosition();
   RV_API Vector3 rvGetCameraTarget();

   extern float camera_view_matrix[16];
   extern float camera_proj_matrix[16];
   RV_API extern unsigned int shaderProgram;

   RV_API rvShader *rvLoadShader(const char *vsFileName, const char *fsFileName);
   RV_API rvShader *rvLoadShaderFromMemory(const char *vsCode, const char *fsCode);
   RV_API void rvUnloadShader(rvShader *shader);
   RV_API void rvUseShader(rvShader *shader);
   RV_API void rvSetShaderValue(rvShader *shader, int locIndex, const void *value, int uniformType);
   RV_API int rvGetShaderLocation(rvShader *shader, const char *uniformName);
   RV_API void rvSetMaterialShader(rvMesh *mesh, rvShader *shader);

   typedef enum
   {
      RV_SOUND_PLAY_ONCE = 0,
      RV_SOUND_REPEAT
   } rvSoundMode;

   RV_API int rvInitSound();
   RV_API void rvPlaySound(const char *filepath, rvSoundMode mode);
   RV_API void rvStopAllSounds();
   RV_API void rvCloseSound();

   RV_API int rvGetWindowWidth(rvWindow *window);
   RV_API int rvGetWindowHeight(rvWindow *window);

   RV_API rvFrame *rvNewFrame(float width, float height, Vector3 position, float r, float g, float b, float a);
   RV_API rvFrame *rvCreateFrame(float width, float height, float x, float y, float z,
                                 float r, float g, float b, float a);
   RV_API void rvDestroyFrame(rvFrame *frame);

   RV_API void rvFrameSetPosition(rvFrame *frame, Vector3 position);
   RV_API void rvFrameSetPositionF(rvFrame *frame, float x, float y, float z);
   RV_API void rvFrameSetSize(rvFrame *frame, float width, float height);
   RV_API void rvFrameSetColor(rvFrame *frame, float r, float g, float b, float a);
   RV_API void rvFrameSetVisible(rvFrame *frame, bool visible);
   RV_API void rvFrameSet2D(rvFrame *frame, bool is2D);
   RV_API void rvFrameSetBorder(rvFrame *frame, float thickness, float r, float g, float b, float a);
   RV_API void rvFrameSetCornerRadius(rvFrame *frame, float radius);
   RV_API void rvDrawFrame(rvRenderContext *ctx, rvFrame *frame);

   typedef enum
   {
      RV_MOUSE_RELEASED = 0,
      RV_MOUSE_PRESSED,
      RV_MOUSE_CLICKED
   } rvMouseState;

   typedef enum
   {
      RV_MOUSE_LEFT = 0,
      RV_MOUSE_RIGHT,
      RV_MOUSE_MIDDLE,
      RV_MOUSE_BUTTON_4,
      RV_MOUSE_BUTTON_5
   } rvMouseButton;

   RV_API float rvGetMouseX(rvWindow *window);
   RV_API float rvGetMouseY(rvWindow *window);
   RV_API void rvGetMousePos(rvWindow *window, float *x, float *y);

   RV_API int rvMouseDown(rvWindow *window, rvMouseButton button);
   RV_API int rvMousePressed(rvWindow *window, rvMouseButton button);
   RV_API int rvMouseReleased(rvWindow *window, rvMouseButton button);

   RV_API void rvInitMouse(rvWindow *window);
   RV_API void rvUpdateMouse();

   enum RV_ColliderType
   {
      RV_COLLIDER_NONE = 0,
      RV_COLLIDER_BOX = 1,
      RV_COLLIDER_SPHERE = 2,
      RV_COLLIDER_PLANE = 3,
      RV_COLLIDER_CAPSULE = 4
   };

   RV_API rvPhysicsWorld *rvCreatePhysicsWorld();
   RV_API void rvDestroyPhysicsWorld(rvPhysicsWorld *world);

   RV_API void rvBindPhysicsWorldGravity(rvPhysicsWorld *world, float x, float y, float z);

   RV_API void rvPhysicsStep(rvPhysicsWorld *world, float deltaTime);

   RV_API rvRigidBody *rvCreateRigidBody(rvMesh *mesh, float mass);
   RV_API void rvDestroyRigidBody(rvRigidBody *body);

   RV_API void rvLinkRigidBody(rvPhysicsWorld *world, rvRigidBody *body);
   RV_API void rvRemoveRigidBody(rvPhysicsWorld *world, rvRigidBody *body);

   RV_API void rvBindBodyPosition(rvRigidBody *body, float x, float y, float z);
   RV_API void rvLinkBodyPosition(rvRigidBody *body, float *x, float *y, float *z);

   RV_API void rvBindBodyVelocity(rvRigidBody *body, float x, float y, float z);

   RV_API void rvBodyAddForce(rvRigidBody *body, float x, float y, float z);
   RV_API void rvBodyAddImpulse(rvRigidBody *body, float x, float y, float z);

   RV_API void rvBindBodyGravity(rvRigidBody *body, int useGravity);
   RV_API void rvBindBodyRestitution(rvRigidBody *body, float restitution);
   RV_API void rvBindBodyFriction(rvRigidBody *body, float friction);

   RV_API rvObject *rvCreateModel(rvRenderContext *ctx, const char *filepath);

   RV_API rvCollider *rvCreateBoxCollider(
       rvRigidBody *body,
       float width,
       float height,
       float depth);

   RV_API rvCollider *rvCreateSphereCollider(
       rvRigidBody *body,
       float radius);

   RV_API rvCollider *rvCreatePlaneCollider(
       rvRigidBody *body,
       float nx,
       float ny,
       float nz);

   RV_API rvCollider *rvCreateCapsuleCollider(
       rvRigidBody *body,
       float radius,
       float height);

   RV_API void rvLinkCollider(rvPhysicsWorld *world, rvCollider *collider);

   RV_API int rvCheckCollision(rvCollider *a, rvCollider *b);

#define RV_GRAVITY_EARTH VEC3(0.0f, -9.81f, 0.0f)
#define RV_GRAVITY_MOON VEC3(0.0f, -1.62f, 0.0f)
#define RV_GRAVITY_NONE VEC3(0.0f, 0.0f, 0.0f)

   RV_API GLFWwindow *rvGetGLFWWindow(rvWindow *window);

   typedef struct rvFrame rvFrame;

   RV_API rvFrame *rvCreateFrame(float width, float height, float x, float y, float z,
                                 float r, float g, float b, float a);

   RV_API rvFrame *rvNewFrame(float width, float height, Vector3 position,
                              float r, float g, float b, float a);

   RV_API void rvDestroyFrame(rvFrame *frame);

   RV_API void rvBindFramePosition(rvFrame *frame, float x, float y, float z);
   RV_API void rvBindFrameSize(rvFrame *frame, float width, float height);
   RV_API void rvBindFrameColor(rvFrame *frame, float r, float g, float b, float a);
   RV_API void rvBindFrameVisible(rvFrame *frame, int visible);
   RV_API void rvBindFrame2D(rvFrame *frame, int is2D);
   RV_API void rvBindFrameBorder(rvFrame *frame, float thickness, float r, float g, float b, float a);
   RV_API void rvBindFrameCornerRadius(rvFrame *frame, float radius);

   RV_API void rvFinishFrame(rvFrame *frame);

   RV_API void rvBeginf();
   RV_API void rvAddf(rvFrame *frame);
   RV_API void rvEndf();

#define RV_OBJECT_FACE_FRONT 0
#define RV_OBJECT_FACE_BACK 1
#define RV_OBJECT_FACE_LEFT 2
#define RV_OBJECT_FACE_RIGHT 3
#define RV_OBJECT_FACE_TOP 4
#define RV_OBJECT_FACE_BOTTOM 5
#define RV_OBJECT_FACE_ALL 6

#define RV_FILTER_LINEAR 0
#define RV_FILTER_PIXEL 1

   RV_API void rvLinkObjectImage(rvObject *obj, int face, const char *imagePath);
   RV_API void rvBindImageFilter(rvObject *obj, int filter);
   RV_API unsigned int rvGetTextureShader();

   RV_API float rvLinearFloat(float current, float target, float speed);

   RV_API rvLabel *rvCreateLabel(rvRenderContext *ctx, const char *fontPath);

   RV_API void rvBindLabelText(rvLabel *label, const char *text);
   RV_API void rvBindLabelPosition(rvLabel *label, float x, float y, float z);
   RV_API void rvBindLabelColor(rvLabel *label, float r, float g, float b);
   RV_API void rvBindLabelFontSize(rvLabel *label, int fontSize);

   RV_API void rvFinishLabel(rvLabel *label);

   RV_API void rvDestroyLabel(rvLabel *label);

   RV_API void rvBeginl();
   RV_API void rvAddl(rvLabel *label);
   RV_API void rvEndl();

#ifdef __cplusplus
}
#endif

#endif