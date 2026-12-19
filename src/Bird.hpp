#pragma once

#include "raylib.h"

// Player bird. Position and physics stay private; callers jump, step, and draw.
class Bird {
public:
    Bird(float x, float y);

    void jump();
    // Applies gravity and moves the bird. Returns true when it hits the floor.
    bool update(float dt, float screenHeight);
    void reset(float y);

    void draw() const;

    // Updates gravity and flap strength; takes effect on the next update/jump.
    void setPhysics(float gravity, float jumpStrength);
    [[nodiscard]] float x() const;
    [[nodiscard]] bool collidesWith(Rectangle obstacle) const;

private:
    static constexpr float kGravity = 900.0f;
    static constexpr float kJumpStrength = -350.0f;
    static constexpr float kRadius = 10.0f;

    float x_;
    float y_;
    float gravity_ = kGravity;
    float jumpStrength_ = kJumpStrength;
    float velocity_ = 0.0f;
    float radius_ = kRadius;
};
