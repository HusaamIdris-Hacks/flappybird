#include "Pipe.hpp"

#include "Bird.hpp"

Pipe::Pipe(float x, float gapY, float screenHeight)
    : x_(x)
    , gapY_(gapY)
    , screenHeight_(screenHeight) {}

void Pipe::update(float dt) {
    x_ -= kSpeed * dt;
}

bool Pipe::isOffScreen() const {
    return x_ + kWidth < 0.0f;
}

bool Pipe::collidesWith(const Bird& bird) const {
    return bird.collidesWith(topRect()) || bird.collidesWith(bottomRect());
}

bool Pipe::markCleared(const Bird& bird) {
    if (!passed_ && x_ + kWidth < bird.x()) {
        passed_ = true;
        return true;
    }
    return false;
}

void Pipe::draw() const {
    DrawRectangle(
        static_cast<int>(x_),
        0,
        static_cast<int>(kWidth),
        static_cast<int>(gapY_ - kGap / 2.0f),
        GREEN);
    DrawRectangle(
        static_cast<int>(x_),
        static_cast<int>(gapY_ + kGap / 2.0f),
        static_cast<int>(kWidth),
        static_cast<int>(screenHeight_ - gapY_ - kGap / 2.0f),
        GREEN);
}

float Pipe::randomGapY(std::mt19937& rng, float screenHeight) {
    std::uniform_real_distribution<float> dist(
        kGap * 0.5f + kGapMargin,
        screenHeight - kGap * 0.5f - kGapMargin);
    return dist(rng);
}

Rectangle Pipe::topRect() const {
    return Rectangle{
        x_,
        0.0f,
        kWidth,
        gapY_ - kGap * 0.5f,
    };
}

Rectangle Pipe::bottomRect() const {
    return Rectangle{
        x_,
        gapY_ + kGap * 0.5f,
        kWidth,
        screenHeight_ - (gapY_ + kGap * 0.5f),
    };
}
