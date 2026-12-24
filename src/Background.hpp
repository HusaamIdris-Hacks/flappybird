#pragma once

#include "raylib.h"

#include <array>

// Procedural parallax scenery with a day -> sunset -> night -> dawn sky cycle.
// Only advances when update() is called, so the owner decides when time passes.
class Background {
public:
    Background(float screenWidth, float screenHeight);

    // Advances the sky clock and scrolls each layer at its own parallax speed.
    // scrollSpeed is the foreground speed in pixels per second (e.g. pipe speed).
    void update(float dt, float scrollSpeed);
    void draw() const;
    // Returns to full daylight with every layer at its starting offset.
    void reset();

private:
    static constexpr float kCycleSeconds = 45.0f;
    static constexpr float kCloudParallax = 0.15f;
    static constexpr float kHillParallax = 0.35f;
    static constexpr float kGroundHeight = 24.0f;

    float width_;
    float height_;
    float elapsedTime_ = 0.0f;
    float hillOffset_ = 0.0f;
    float groundOffset_ = 0.0f;
    std::array<Vector2, 24> starCoordinates_{};
    std::array<Vector2, 6> cloudCoordinates_{};
};
