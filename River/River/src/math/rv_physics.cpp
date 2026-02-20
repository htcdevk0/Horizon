#include <river.h>
#include <cmath>
#include <vector>
#include <algorithm>

#define RV_TYPES
#include <_rv_types.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

struct PhysicsWorldInternal
{
    rvPhysicsWorld *world;
    float accumulator;
};

static float vec3_length(Vector3 v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static Vector3 vec3_normalize(Vector3 v)
{
    float len = vec3_length(v);
    if (len > 0.0001f)
    {
        v.x /= len;
        v.y /= len;
        v.z /= len;
    }
    return v;
}

struct rvRigidBody
{
    float mass;
    float restitution;
    float friction;
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
    Vector3 force;
    Vector3 angularVelocity;
    Vector3 torque;
    int useGravity;
    int isStatic;
    int isSleeping;
    rvMesh *mesh;
    void *userData;
    rvCollider *collider;
    rvRigidBody *next;
};

struct rvCollider
{
    int type;
    Vector3 center;
    Vector3 size;
    float radius;
    float height;
    rvRigidBody *body;
    rvCollider *next;
};

struct rvPhysicsWorld
{
    Vector3 gravity;
    float fixedTimeStep;
    int maxIterations;
    rvRigidBody *bodies;
    rvCollider *colliders;
    int bodyCount;
    int colliderCount;
};

RV_API rvPhysicsWorld *rvCreatePhysicsWorld()
{
    rvPhysicsWorld *world = (rvPhysicsWorld *)malloc(sizeof(rvPhysicsWorld));
    if (!world)
        return nullptr;

    world->gravity = VEC3(0.0f, -9.81f, 0.0f);
    world->fixedTimeStep = 1.0f / 60.0f;
    world->maxIterations = 10;
    world->bodies = nullptr;
    world->colliders = nullptr;
    world->bodyCount = 0;
    world->colliderCount = 0;

    return world;
}

RV_API void rvDestroyPhysicsWorld(rvPhysicsWorld *world)
{
    if (!world)
        return;

    rvRigidBody *body = world->bodies;
    while (body)
    {
        rvRigidBody *next = body->next;
        free(body);
        body = next;
    }

    rvCollider *collider = world->colliders;
    while (collider)
    {
        rvCollider *next = collider->next;
        free(collider);
        collider = next;
    }

    free(world);
}

RV_API void rvBindPhysicsWorldGravity(rvPhysicsWorld *world, float x, float y, float z)
{
    if (world)
    {
        world->gravity.x = x;
        world->gravity.y = y;
        world->gravity.z = z;
    }
}

RV_API void rvPhysicsStep(rvPhysicsWorld *world, float deltaTime)
{
    if (!world)
        return;

    rvRigidBody *ground = nullptr;
    rvRigidBody *body = world->bodies;

    while (body && !ground)
    {
        if (body->isStatic || body->mass == 0.0f)
        {
            ground = body;
        }
        body = body->next;
    }

    float groundY = ground ? ground->position.y : -1.0f;

    body = world->bodies;
    while (body)
    {
        if (body->isStatic || body->mass == 0.0f)
        {
            body = body->next;
            continue;
        }

        if (body->useGravity)
        {
            body->velocity.y += world->gravity.y * deltaTime;
        }

        body->position.x += body->velocity.x * deltaTime;
        body->position.y += body->velocity.y * deltaTime;
        body->position.z += body->velocity.z * deltaTime;

        float cubeBottom = body->position.y - 0.25f;
        float groundTop = groundY + 0.25f;

        if (cubeBottom < groundTop)
        {
            body->position.y = groundTop + 0.25f;

            if (body->velocity.y < 0)
            {
                body->velocity.y = -body->velocity.y * body->restitution;

                if (fabs(body->velocity.y) < 0.1f)
                {
                    body->velocity.y = 0;
                }
            }
        }

        body->velocity.x *= 0.99f;
        body->velocity.z *= 0.99f;

        body = body->next;
    }
}

RV_API rvRigidBody *rvCreateRigidBody(rvMesh *mesh, float mass)
{
    rvRigidBody *body = (rvRigidBody *)malloc(sizeof(rvRigidBody));
    if (!body)
        return nullptr;

    body->mass = mass;
    body->restitution = 0.5f;
    body->friction = 0.3f;
    body->position = VEC3_ZERO;
    body->velocity = VEC3_ZERO;
    body->acceleration = VEC3_ZERO;
    body->force = VEC3_ZERO;
    body->angularVelocity = VEC3_ZERO;
    body->torque = VEC3_ZERO;
    body->useGravity = 1;
    body->isStatic = (mass <= 0.0f);
    body->isSleeping = 0;
    body->mesh = mesh;
    body->userData = nullptr;
    body->collider = nullptr;
    body->next = nullptr;

    return body;
}

RV_API void rvDestroyRigidBody(rvRigidBody *body)
{
    if (body)
    {
        free(body);
    }
}

RV_API void rvLinkRigidBody(rvPhysicsWorld *world, rvRigidBody *body)
{
    if (!world || !body)
        return;

    body->next = world->bodies;
    world->bodies = body;
    world->bodyCount++;
}

RV_API void rvRemoveRigidBody(rvPhysicsWorld *world, rvRigidBody *body)
{
    if (!world || !body)
        return;

    rvRigidBody *prev = nullptr;
    rvRigidBody *curr = world->bodies;

    while (curr)
    {
        if (curr == body)
        {
            if (prev)
            {
                prev->next = curr->next;
            }
            else
            {
                world->bodies = curr->next;
            }
            world->bodyCount--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

RV_API void rvBindBodyPosition(rvRigidBody *body, float x, float y, float z)
{
    if (body)
    {
        body->position.x = x;
        body->position.y = y;
        body->position.z = z;
    }
}

RV_API void rvLinkBodyPosition(rvRigidBody *body, float *x, float *y, float *z)
{
    if (body && x && y && z)
    {
        *x = body->position.x;
        *y = body->position.y;
        *z = body->position.z;
    }
}

RV_API void rvBindBodyVelocity(rvRigidBody *body, float x, float y, float z)
{
    if (body)
    {
        body->velocity.x = x;
        body->velocity.y = y;
        body->velocity.z = z;
    }
}

RV_API void rvBodyAddForce(rvRigidBody *body, float x, float y, float z)
{
    if (body)
    {
        body->force.x += x;
        body->force.y += y;
        body->force.z += z;
    }
}

RV_API void rvBodyAddImpulse(rvRigidBody *body, float x, float y, float z)
{
    if (body && body->mass > 0)
    {
        body->velocity.x += x / body->mass;
        body->velocity.y += y / body->mass;
        body->velocity.z += z / body->mass;
    }
}

RV_API void rvBindBodyGravity(rvRigidBody *body, int useGravity)
{
    if (body)
    {
        body->useGravity = useGravity ? 1 : 0;
    }
}

RV_API void rvBindBodyRestitution(rvRigidBody *body, float restitution)
{
    if (body)
    {
        body->restitution = restitution;
    }
}

RV_API void rvBindBodyFriction(rvRigidBody *body, float friction)
{
    if (body)
    {
        body->friction = friction;
    }
}

RV_API rvCollider *rvCreateBoxCollider(rvRigidBody *body, float width, float height, float depth)
{
    rvCollider *collider = (rvCollider *)malloc(sizeof(rvCollider));
    if (!collider)
        return nullptr;

    collider->type = RV_COLLIDER_BOX;
    collider->center = VEC3_ZERO;
    collider->size.x = width;
    collider->size.y = height;
    collider->size.z = depth;
    collider->radius = 0.0f;
    collider->height = 0.0f;
    collider->body = body;
    collider->next = nullptr;

    if (body)
    {
        body->collider = collider;
    }

    return collider;
}

RV_API rvCollider *rvCreateSphereCollider(rvRigidBody *body, float radius)
{
    rvCollider *collider = (rvCollider *)malloc(sizeof(rvCollider));
    if (!collider)
        return nullptr;

    collider->type = RV_COLLIDER_SPHERE;
    collider->center = VEC3_ZERO;
    collider->size = VEC3_ZERO;
    collider->radius = radius;
    collider->height = 0.0f;
    collider->body = body;
    collider->next = nullptr;

    if (body)
    {
        body->collider = collider;
    }

    return collider;
}

RV_API void rvLinkCollider(rvPhysicsWorld *world, rvCollider *collider)
{
    if (!world || !collider)
        return;

    collider->next = world->colliders;
    world->colliders = collider;
    world->colliderCount++;
}

RV_API int rvCheckCollision(rvCollider *a, rvCollider *b)
{
    if (!a || !b || !a->body || !b->body)
        return 0;

    Vector3 posA = a->body->position;
    Vector3 posB = b->body->position;

    posA.x += a->center.x;
    posA.y += a->center.y;
    posA.z += a->center.z;

    posB.x += b->center.x;
    posB.y += b->center.y;
    posB.z += b->center.z;

    if (a->type == RV_COLLIDER_BOX && b->type == RV_COLLIDER_BOX)
    {
        float halfAx = a->size.x / 2;
        float halfAy = a->size.y / 2;
        float halfAz = a->size.z / 2;

        float halfBx = b->size.x / 2;
        float halfBy = b->size.y / 2;
        float halfBz = b->size.z / 2;

        return (fabs(posA.x - posB.x) < (halfAx + halfBx)) &&
               (fabs(posA.y - posB.y) < (halfAy + halfBy)) &&
               (fabs(posA.z - posB.z) < (halfAz + halfBz));
    }

    if ((a->type == RV_COLLIDER_BOX && b->type == RV_COLLIDER_SPHERE) ||
        (a->type == RV_COLLIDER_SPHERE && b->type == RV_COLLIDER_BOX))
    {
        rvCollider *box = (a->type == RV_COLLIDER_BOX) ? a : b;
        rvCollider *sphere = (a->type == RV_COLLIDER_SPHERE) ? a : b;
        Vector3 boxPos = (box == a) ? posA : posB;
        Vector3 spherePos = (sphere == a) ? posA : posB;

        float closestX = fmax(boxPos.x - box->size.x / 2, fmin(spherePos.x, boxPos.x + box->size.x / 2));
        float closestY = fmax(boxPos.y - box->size.y / 2, fmin(spherePos.y, boxPos.y + box->size.y / 2));
        float closestZ = fmax(boxPos.z - box->size.z / 2, fmin(spherePos.z, boxPos.z + box->size.z / 2));

        float dx = spherePos.x - closestX;
        float dy = spherePos.y - closestY;
        float dz = spherePos.z - closestZ;

        return (dx * dx + dy * dy + dz * dz) <= (sphere->radius * sphere->radius);
    }

    return 0;
}