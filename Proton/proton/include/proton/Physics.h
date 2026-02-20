#ifndef PROTON_PHYSICS_H
#define PROTON_PHYSICS_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "Frame.h"
#include "Sprite.h"
#include <vector>
#include <memory>

    enum class ColliderType
    {
        Box,
        Circle,
        None
    };

    class Collider
    {
    protected:
        ColliderType type;
        float x, y;

    public:
        Collider(ColliderType t) : type(t), x(0), y(0) {}
        virtual ~Collider() = default;

        ColliderType GetType() const { return type; }
        virtual void SetPosition(float newX, float newY)
        {
            x = newX;
            y = newY;
        }
        virtual float GetX() const { return x; }
        virtual float GetY() const { return y; }

        virtual bool CheckCollision(const Collider *other) const = 0;

        virtual void DebugDraw() const = 0;
    };

    class BoxCollider : public Collider
    {
    private:
        float width, height;

    public:
        BoxCollider(float w, float h) : Collider(ColliderType::Box), width(w), height(h) {}

        void SetSize(float w, float h)
        {
            width = w;
            height = h;
        }
        float GetWidth() const { return width; }
        float GetHeight() const { return height; }

        bool CheckCollision(const Collider *other) const override;
        void DebugDraw() const override;
    };

    class CircleCollider : public Collider
    {
    private:
        float radius;

    public:
        CircleCollider(float r) : Collider(ColliderType::Circle), radius(r) {}

        void SetRadius(float r) { radius = r; }
        float GetRadius() const { return radius; }

        bool CheckCollision(const Collider *other) const override;
        void DebugDraw() const override;
    };

    class Rigidbody
    {
    private:
        float mass;
        float gravityScale;
        bool useGravity;

        float velocityX, velocityY;
        float accelerationX, accelerationY;
        float forceX, forceY;

        float positionX, positionY;

        std::unique_ptr<Collider> collider;

        void *attachedElement;
        bool isKinematic;

        float friction;
        float drag;
        bool isGrounded;
        float maxJumpHeight;
        float currentJumpHeight;
        bool isJumping;
        bool jumpRequested;

    public:
        Rigidbody(float mass = 1.0f, bool useGravity = true);
        ~Rigidbody();

        void SetMass(float newMass) { mass = newMass; }
        float GetMass() const { return mass; }

        void SetUseGravity(bool enable) { useGravity = enable; }
        bool GetUseGravity() const { return useGravity; }

        void SetGravityScale(float scale) { gravityScale = scale; }
        float GetGravityScale() const { return gravityScale; }

        void SetKinematic(bool kinematic) { isKinematic = kinematic; }
        bool IsKinematic() const { return isKinematic; }

        void SetBoxCollider(float width, float height);
        void SetCircleCollider(float radius);
        Collider *GetCollider() const { return collider.get(); }

        void AttachToFrame(Frame *frame);
        void AttachToSprite(Sprite *sprite);
        void *GetAttachedElement() const { return attachedElement; }

        void SetPosition(float x, float y);
        void GetPosition(float &x, float &y) const
        {
            x = positionX;
            y = positionY;
        }

        void SetVelocity(float vx, float vy)
        {
            velocityX = vx;
            velocityY = vy;
        }
        void GetVelocity(float &vx, float &vy) const
        {
            vx = velocityX;
            vy = velocityY;
        }

        void ApplyForce(float fx, float fy);
        void ApplyImpulse(float fx, float fy);
        void ClearForces();

        void Move(float dx, float dy);

        void PhysicsUpdate(float deltaTime);

        void ResolveCollision(Rigidbody *other);

        void DebugDraw() const;

        void SetFriction(float frictionCoefficient) { friction = frictionCoefficient; }
        float GetFriction() const { return friction; }

        void SetDrag(float dragCoefficient) { drag = dragCoefficient; }
        float GetDrag() const { return drag; }

        bool IsGrounded() const { return isGrounded; }

        void CheckGround(const std::vector<Rigidbody *> &groundBodies);

        bool CheckCollision(const Rigidbody *other) const;

        void SetMaxJumpHeight(float height) { maxJumpHeight = height; }
        float GetMaxJumpHeight() const { return maxJumpHeight; }

        void RequestJump();
        void CancelJump();
        bool IsJumping() const { return isJumping; }

        void UpdateJump(float deltaTime);
    };

    class PhysicsSystem
    {
    private:
        static std::vector<Rigidbody *> rigidbodies;
        static bool debugDrawEnabled;

    public:
        static float globalGravity;

        static void SetGlobalGravity(float gravity) { globalGravity = gravity; }
        static float GetGlobalGravity() { return globalGravity; }

        static void EnableDebugDraw(bool enable) { debugDrawEnabled = enable; }
        static bool IsDebugDrawEnabled() { return debugDrawEnabled; }

        static void RegisterRigidbody(Rigidbody *rb);
        static void UnregisterRigidbody(Rigidbody *rb);

        static void UpdateAll(float deltaTime);

        static void CheckCollisions();

        static void DebugDrawAll();

        static void ClearAll();
    };


#endif