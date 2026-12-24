#include "Bird.hpp"

#include <algorithm>

namespace {

// Raylib's default font is a 10px bitmap, so only multiples of 10 scale without blurring.
constexpr int kNameFontSize = 20;
constexpr float kWingSwingSpeed = 400.0f;  // Velocity at which the wing is fully up or down.

/**
 * @brief Draws a filled triangle regardless of the order the points are given in.
 *
 * Raylib only draws triangles whose points run counter-clockwise on screen. This
 * checks the winding and swaps two points when needed so callers can list them freely.
 */
void drawTriangleAnyWinding(Vector2 a, Vector2 b, Vector2 c, Color color) {
    const float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0.0f) {
        std::swap(b, c);
    }
    DrawTriangle(a, b, c, color);
}

/**
 * @brief Draws one eye: a white disc with a dark pupil nudged toward the direction of travel.
 * @param center Center of the eye.
 * @param radius Radius of the white part.
 */
void drawEye(Vector2 center, float radius) {
    DrawCircleV(center, radius, WHITE);
    DrawCircleV(Vector2{center.x + radius * 0.25f, center.y}, radius * 0.5f, BLACK);
}

}  // namespace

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
 * @brief Draws the bird from simple shapes, then its name above it.
 *
 * Every measurement is a fraction of radius_, so the same drawing code scales with
 * each character's size. The wing swings with vertical velocity to suggest flapping.
 *
 * @param scale Drawing size multiplier; the hitbox is unaffected. Used for the
 *              enlarged preview on the customize screen.
 */
void Bird::draw(float scale) const {
    const Vector2 center{x_, y_};
    const float r = radius_ * scale;

    // Shapes behind the body.
    if (character_.style == CharacterStyle::Tail) {
        drawTriangleAnyWinding(
            Vector2{x_ - r * 0.7f, y_ - r * 0.3f},
            Vector2{x_ - r * 0.7f, y_ + r * 0.3f},
            Vector2{x_ - r * 1.7f, y_ - r * 0.1f},
            character_.accent);
        drawTriangleAnyWinding(
            Vector2{x_ - r * 0.7f, y_ - r * 0.1f},
            Vector2{x_ - r * 0.7f, y_ + r * 0.5f},
            Vector2{x_ - r * 1.5f, y_ + r * 0.6f},
            character_.accent);
    }
    if (character_.style == CharacterStyle::Crest) {
        drawTriangleAnyWinding(
            Vector2{x_ - r * 0.5f, y_ - r * 0.7f},
            Vector2{x_ - r * 0.05f, y_ - r * 0.9f},
            Vector2{x_ - r * 0.45f, y_ - r * 1.6f},
            character_.accent);
        drawTriangleAnyWinding(
            Vector2{x_ - r * 0.1f, y_ - r * 0.8f},
            Vector2{x_ + r * 0.35f, y_ - r * 0.7f},
            Vector2{x_ + r * 0.15f, y_ - r * 1.45f},
            character_.accent);
    }

    DrawCircleV(center, r, character_.body);

    // Wing: swings down on a flap (negative velocity) and up while falling.
    const float swing = std::clamp(velocity_ / kWingSwingSpeed, -1.0f, 1.0f);
    DrawEllipse(
        static_cast<int>(x_ - r * 0.3f),
        static_cast<int>(y_ + r * 0.15f - swing * r * 0.4f),
        r * 0.55f,
        r * 0.35f,
        character_.accent);

    // Beak points right, the direction the bird travels.
    drawTriangleAnyWinding(
        Vector2{x_ + r * 0.7f, y_ - r * 0.1f},
        Vector2{x_ + r * 0.7f, y_ + r * 0.4f},
        Vector2{x_ + r * 1.5f, y_ + r * 0.15f},
        character_.beak);

    if (character_.style == CharacterStyle::OwlEyes) {
        drawEye(Vector2{x_ + r * 0.05f, y_ - r * 0.25f}, r * 0.38f);
        drawEye(Vector2{x_ + r * 0.6f, y_ - r * 0.25f}, r * 0.38f);
    } else {
        drawEye(Vector2{x_ + r * 0.35f, y_ - r * 0.3f}, r * 0.3f);
    }

    // Name label with a one-pixel shadow so it reads on both light and dark skies.
    const int labelWidth = MeasureText(name_.c_str(), kNameFontSize);
    const int labelX = static_cast<int>(x_) - labelWidth / 2;
    const int labelY = std::max(2, static_cast<int>(y_ - r * 1.7f) - kNameFontSize - 4);
    DrawText(name_.c_str(), labelX + 1, labelY + 1, kNameFontSize, Color{0, 0, 0, 160});
    DrawText(name_.c_str(), labelX, labelY, kNameFontSize, WHITE);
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

/**
 * @brief Switches the bird to a different character.
 * @param character Roster entry to copy; supplies colors, style, and radius.
 *
 * The radius is the hitbox, so it changes with the character too.
 */
void Bird::setCharacter(const Character& character) {
    character_ = character;
    radius_ = character.radius;
}

/**
 * @brief Sets the name drawn above the bird.
 * @param name New name; copied, so the caller's text may go away afterward.
 */
void Bird::setName(std::string_view name) {
    name_.assign(name);
}

/**
 * @brief Returns the bird's current name.
 * @return View of the stored name, valid until the next call to setName.
 */
std::string_view Bird::name() const {
    return name_;
}