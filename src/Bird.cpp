#include "Bird.hpp"

Bird::Bird(float x, float y)
    : x_(x)
    , y_(y) {}

void Bird::jump() {
    velocity_ = kJumpStrength;
}

bool Bird::update(float dt, float screenHeight) {
    velocity_ += kGravity * dt;
    y_ += velocity_ * dt;

    // Ceiling clamp
    if (y_ < radius_) {
        y_ = radius_;
        velocity_ = 0.0f;
    }

    // Floor collision
    const float floorY = screenHeight - radius_;
    if (y_ >= floorY) {
        y_ = floorY;
        velocity_ = 0.0f;
        return true;
    }

    return false;
}

void Bird::reset(float y) {
    y_ = y;
    velocity_ = 0.0f;
}

void Bird::draw() const {
    DrawCircle(static_cast<int>(x_), static_cast<int>(y_), radius_, YELLOW);
}

float Bird::x() const {
    return x_;
}

bool Bird::collidesWith(Rectangle obstacle) const {
    return CheckCollisionCircleRec(Vector2{x_, y_}, radius_, obstacle);
}
