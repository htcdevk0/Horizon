#include "proton/Physics.h"
#include "proton/Window.h"
#include <iostream>
#include <cmath>
#include <algorithm>

std::vector<Rigidbody *> PhysicsSystem::rigidbodies;
float PhysicsSystem::globalGravity = 9.8f * 100.0f;
bool PhysicsSystem::debugDrawEnabled = false;

bool BoxCollider::CheckCollision(const Collider *other) const
{
    if (!other)
        return false;

    switch (other->GetType())
    {
    case ColliderType::Box:
    {
        const BoxCollider *box = static_cast<const BoxCollider *>(other);

        float left1 = x - width / 2;
        float right1 = x + width / 2;
        float top1 = y - height / 2;
        float bottom1 = y + height / 2;

        float left2 = box->x - box->width / 2;
        float right2 = box->x + box->width / 2;
        float top2 = box->y - box->height / 2;
        float bottom2 = box->y + box->height / 2;

        return (left1 < right2 && right1 > left2 &&
                top1 < bottom2 && bottom1 > top2);
    }
    case ColliderType::Circle:
    {

        const CircleCollider *circle = static_cast<const CircleCollider *>(other);
        float closestX = std::max(x - width / 2, std::min(circle->GetX(), x + width / 2));
        float closestY = std::max(y - height / 2, std::min(circle->GetY(), y + height / 2));
        float distanceX = circle->GetX() - closestX;
        float distanceY = circle->GetY() - closestY;
        return (distanceX * distanceX + distanceY * distanceY) <
               (circle->GetRadius() * circle->GetRadius());
    }
    default:
        return false;
    }
}

void BoxCollider::DebugDraw() const
{
}

bool CircleCollider::CheckCollision(const Collider *other) const
{
    if (!other)
        return false;

    switch (other->GetType())
    {
    case ColliderType::Box:

        return other->CheckCollision(this);
    case ColliderType::Circle:
    {
        const CircleCollider *circle = static_cast<const CircleCollider *>(other);
        float dx = x - circle->GetX();
        float dy = y - circle->GetY();
        float distance = std::sqrt(dx * dx + dy * dy);
        return distance < (radius + circle->GetRadius());
    }
    default:
        return false;
    }
}

void CircleCollider::DebugDraw() const
{
}

Rigidbody::Rigidbody(float mass, bool useGravity)
    : mass(mass), gravityScale(1.0f), useGravity(useGravity),
      velocityX(0), velocityY(0), accelerationX(0), accelerationY(0),
      forceX(0), forceY(0), positionX(0), positionY(0),
      attachedElement(nullptr), isKinematic(false),
      friction(0.2f), drag(0.1f), maxJumpHeight(150.0f),
      currentJumpHeight(0.0f),
      isJumping(false),
      jumpRequested(false)
{
    PhysicsSystem::RegisterRigidbody(this);
}

Rigidbody::~Rigidbody()
{
    PhysicsSystem::UnregisterRigidbody(this);
}

void Rigidbody::SetBoxCollider(float width, float height)
{
    collider = std::make_unique<BoxCollider>(width, height);
    collider->SetPosition(positionX, positionY);
}

void Rigidbody::SetCircleCollider(float radius)
{
    collider = std::make_unique<CircleCollider>(radius);
    collider->SetPosition(positionX, positionY);
}

void Rigidbody::AttachToFrame(Frame *frame)
{
    attachedElement = static_cast<void *>(frame);
    if (frame)
    {
        positionX = frame->GetX();
        positionY = frame->GetY();
    }
}

void Rigidbody::AttachToSprite(Sprite *sprite)
{
    attachedElement = static_cast<void *>(sprite);
    if (sprite)
    {
        positionX = sprite->GetX();
        positionY = sprite->GetY();
    }
}

void Rigidbody::SetPosition(float x, float y)
{
    positionX = x;
    positionY = y;

    if (collider)
    {
        collider->SetPosition(x, y);
    }

    if (attachedElement)
    {
        Frame *frame = static_cast<Frame *>(attachedElement);
        if (frame)
        {
            frame->SetPosition(x, y);
        }
    }
}

void Rigidbody::ApplyForce(float fx, float fy)
{
    forceX += fx;
    forceY += fy;
}

void Rigidbody::ApplyImpulse(float fx, float fy)
{

    velocityX += fx / mass;
    velocityY += fy / mass;
}

void Rigidbody::ClearForces()
{
    forceX = 0;
    forceY = 0;
    accelerationX = 0;
    accelerationY = 0;
}

bool Rigidbody::CheckCollision(const Rigidbody *other) const
{
    if (!collider || !other || !other->collider)
        return false;
    return collider->CheckCollision(other->collider.get());
}

void Rigidbody::Move(float dx, float dy)
{
    if (isKinematic)
    {
        SetPosition(positionX + dx, positionY + dy);
    }
    else
    {
        ApplyForce(dx * mass * 10.0f, dy * mass * 10.0f);
    }
}

void Rigidbody::PhysicsUpdate(float deltaTime)
{
    if (isKinematic)
        return;

    isGrounded = false;

    UpdateJump(deltaTime);

    if (useGravity)
    {
        float gravityMultiplier = isJumping ? 0.5f : 1.0f;
        forceY += mass * PhysicsSystem::GetGlobalGravity() * gravityScale * gravityMultiplier;
    }

    accelerationX = forceX / mass;
    accelerationY = forceY / mass;

    velocityX += accelerationX * deltaTime;
    velocityY += accelerationY * deltaTime;

    bool isOnGround = false;

    if (isOnGround && std::abs(velocityX) > 0.1f)
    {

        float frictionForce = mass * PhysicsSystem::GetGlobalGravity() * friction;
        if (velocityX > 0)
        {
            velocityX = std::max(0.0f, velocityX - frictionForce * deltaTime);
        }
        else
        {
            velocityX = std::min(0.0f, velocityX + frictionForce * deltaTime);
        }
    }

    velocityX *= (1.0f - drag * deltaTime);
    velocityY *= (1.0f - drag * deltaTime);

    float maxSpeed = 500.0f;
    float speed = std::sqrt(velocityX * velocityX + velocityY * velocityY);
    if (speed > maxSpeed)
    {
        velocityX = (velocityX / speed) * maxSpeed;
        velocityY = (velocityY / speed) * maxSpeed;
    }

    float newX = positionX + velocityX * deltaTime;
    float newY = positionY + velocityY * deltaTime;

    SetPosition(newX, newY);

    ClearForces();
}

void Rigidbody::ResolveCollision(Rigidbody *other)
{
    if (!collider || !other || !other->collider || isKinematic)
        return;

    if (collider->GetType() == ColliderType::Box &&
        other->collider->GetType() == ColliderType::Box)
    {
        BoxCollider *box1 = static_cast<BoxCollider *>(collider.get());
        BoxCollider *box2 = static_cast<BoxCollider *>(other->collider.get());

        float dx = box2->GetX() - box1->GetX();
        float dy = box2->GetY() - box1->GetY();

        float overlapX = (box1->GetWidth() / 2 + box2->GetWidth() / 2) - std::abs(dx);
        float overlapY = (box1->GetHeight() / 2 + box2->GetHeight() / 2) - std::abs(dy);

        if (overlapX > 0 && overlapY > 0)
        {

            if (overlapX < overlapY)
            {

                if (dx > 0)
                {

                    SetPosition(positionX - overlapX * 0.5f, positionY);
                    if (other->isKinematic)
                    {
                        SetPosition(positionX - overlapX, positionY);
                    }
                }
                else
                {

                    SetPosition(positionX + overlapX * 0.5f, positionY);
                    if (other->isKinematic)
                    {
                        SetPosition(positionX + overlapX, positionY);
                    }
                }

                velocityX *= 0.3f;
            }
            else
            {

                if (dy > 0)
                {

                    SetPosition(positionX, positionY - overlapY);
                    if (other->isKinematic)
                    {
                        SetPosition(positionX, positionY - overlapY);
                    }
                    velocityY = 0;

                    isGrounded = true;

                    if (other->isKinematic && dy > 0)
                    {
                        isGrounded = true;
                    }
                }
                else
                {

                    SetPosition(positionX, positionY + overlapY);
                    if (other->isKinematic)
                    {
                        SetPosition(positionX, positionY + overlapY);
                    }
                    velocityY = 0;
                    isGrounded = false;
                }
            }

            if (!other->isKinematic)
            {

                if (dy < 0)
                {
                    other->isGrounded = true;
                }
            }
        }
    }
}

void Rigidbody::DebugDraw() const
{
    if (collider)
    {
        collider->DebugDraw();
    }
}

void PhysicsSystem::RegisterRigidbody(Rigidbody *rb)
{
    if (rb)
    {
        rigidbodies.push_back(rb);
    }
}

void PhysicsSystem::UnregisterRigidbody(Rigidbody *rb)
{
    auto it = std::find(rigidbodies.begin(), rigidbodies.end(), rb);
    if (it != rigidbodies.end())
    {
        rigidbodies.erase(it);
    }
}

void PhysicsSystem::UpdateAll(float deltaTime)
{
    for (auto rb : rigidbodies)
    {
        rb->PhysicsUpdate(deltaTime);
    }
    CheckCollisions();
}

void PhysicsSystem::CheckCollisions()
{

    size_t maxChecks = rigidbodies.size() * 10;

    for (size_t i = 0; i < rigidbodies.size(); ++i)
    {
        for (size_t j = i + 1; j < rigidbodies.size(); ++j)
        {

            if (rigidbodies[i]->IsKinematic() && rigidbodies[j]->IsKinematic())
            {
                continue;
            }

            if (rigidbodies[i]->CheckCollision(rigidbodies[j]))
            {
                rigidbodies[i]->ResolveCollision(rigidbodies[j]);
                rigidbodies[j]->ResolveCollision(rigidbodies[i]);
            }
        }
    }
}

void PhysicsSystem::DebugDrawAll()
{
    if (!debugDrawEnabled)
        return;

    for (auto rb : rigidbodies)
    {
        rb->DebugDraw();
    }
}

void PhysicsSystem::ClearAll()
{
    rigidbodies.clear();
}

void Rigidbody::RequestJump()
{
    if (isGrounded && !isJumping)
    {
        jumpRequested = true;
    }
}

void Rigidbody::CancelJump()
{
    isJumping = false;
    jumpRequested = false;
    currentJumpHeight = 0.0f;
}

void Rigidbody::UpdateJump(float deltaTime)
{

    if (jumpRequested && isGrounded)
    {
        std::cout << "DEBUG UpdateJump: Applying jump force" << std::endl;

        jumpRequested = false;
        isJumping = true;
        currentJumpHeight = 0.0f;

        float requiredVelocity = std::sqrt(2.0f * PhysicsSystem::GetGlobalGravity() * maxJumpHeight);

        velocityY = -requiredVelocity;

        std::cout << "Jump velocity: " << requiredVelocity << std::endl;
    }

    if (isJumping)
    {
        if (velocityY < 0)
        {
            currentJumpHeight += std::abs(velocityY) * deltaTime;

            if (currentJumpHeight >= maxJumpHeight)
            {

                velocityY = 0;
                isJumping = false;
                std::cout << "Jump height limit reached: " << currentJumpHeight << std::endl;
            }
        }
        else
        {
            isJumping = false;
        }
    }
}