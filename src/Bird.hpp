#pragma once

#include "Character.hpp"
#include "raylib.h"

#include <string>
#include <string_view>

// Player bird. Position and physics stay private; callers jump, step, and draw.
class Bird {
public:
    Bird(float x, float y);

    void jump();
    // Applies gravity and moves the bird. Returns true when it hits the floor.
    bool update(float dt, float screenHeight);
    void reset(float y);

    // scale only affects drawing, never the hitbox.
    void draw(float scale = 1.0f) const;

    // Updates gravity and flap strength; takes effect on the next update/jump.
    void setPhysics(float gravity, float jumpStrength);
    // Switches the bird's look and hitbox size to the given character.
    void setCharacter(const Character& character);
    // Sets the name drawn above the bird.
    void setName(std::string_view name);

    [[nodiscard]] float x() const;
    [[nodiscard]] std::string_view name() const;
    [[nodiscard]] bool collidesWith(Rectangle obstacle) const;

private:
    static constexpr float kGravity = 900.0f;
    static constexpr float kJumpStrength = -350.0f;

    float x_;
    float y_;
    float gravity_ = kGravity;
    float jumpStrength_ = kJumpStrength;
    float velocity_ = 0.0f;
    // Declared before radius_ so it is initialized first.
    Character character_ = characterAt(0);
    float radius_ = character_.radius;
    std::string name_ = "Flappy";
};
