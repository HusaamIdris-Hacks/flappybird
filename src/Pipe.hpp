#pragma once

#include "raylib.h"

#include <random>

class Bird;

// One pipe pair. Owns its gap, scroll position, and whether it has been scored.
class Pipe {
public:
    Pipe(float x, float gapY, float screenHeight);

    void update(float dt);
    [[nodiscard]] bool isOffScreen() const;
    [[nodiscard]] bool collidesWith(const Bird& bird) const;
    // Returns true only on the frame the bird first clears this pipe.
    bool markCleared(const Bird& bird);
    void draw() const;

    static float randomGapY(std::mt19937& rng, float screenHeight);

private:
    [[nodiscard]] Rectangle topRect() const;
    [[nodiscard]] Rectangle bottomRect() const;

    static constexpr float kWidth = 65.0f;
    static constexpr float kGap = 160.0f;
    static constexpr float kSpeed = 225.0f;
    static constexpr float kGapMargin = 50.0f;

    float x_;
    float gapY_;
    float screenHeight_;
    bool passed_ = false;
};
