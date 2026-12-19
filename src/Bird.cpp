#include "Bird.hpp"

/**
 * @brief Constructs a bird at the given screen position.
 * @param x Horizontal position of the bird's center.
 * @param y Vertical position of the bird's center.
 */
Bird::Bird(float x, float y)
    : x_(x)
    , y_(y) {}

/**
 * @brief Applies an upward impulse so the bird flaps.
 */
void Bird::jump() {
    velocity_ = jumpStrength_;
}

/**
 * @brief Integrates gravity and position for one frame.
 * @param dt Elapsed time since the previous frame, in seconds.
 * @param screenHeight Height of the play area, used for floor collision.
 * @return True if the bird hit the floor this frame; otherwise false.
 */
bool Bird::update(float dt, float screenHeight) {
    velocity_ += gravity_ * dt;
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

/**
 * @brief Restores the bird to a resting pose at the given height.
 * @param y Vertical position to place the bird after a restart.
 */
void Bird::reset(float y) {
    y_ = y;
    velocity_ = 0.0f;
}

/**
 * @brief Draws the bird as a yellow circle.
 */
void Bird::draw() const {
    DrawCircle(static_cast<int>(x_), static_cast<int>(y_), radius_, YELLOW);
}

/**
 * @brief Returns the bird's horizontal center position.
 * @return The bird's x coordinate.
 */
float Bird::x() const {
    return x_;
}

/**
 * @brief Tests whether the bird overlaps the given rectangle.
 * @param obstacle Axis-aligned rectangle to test against the bird's circle.
 * @return True if the circle and rectangle intersect; otherwise false.
 */
bool Bird::collidesWith(Rectangle obstacle) const {
    return CheckCollisionCircleRec(Vector2{x_, y_}, radius_, obstacle);
}

/**
 * @brief Sets the bird's physics parameters.
 * @param gravity Downward acceleration applied to the bird.
 * @param jumpStrength Upward velocity set on a flap (negative = up).
 */
void Bird::setPhysics(float gravity, float jumpStrength) {
    gravity_ = gravity;
    jumpStrength_ = jumpStrength;
}