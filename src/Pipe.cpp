#include "Pipe.hpp"

#include "Bird.hpp"

/**
 * @brief Constructs a pipe pair at the given horizontal position and gap center.
 * @param x Left edge of the pipe pair.
 * @param gapY Vertical center of the opening between the top and bottom pipes.
 * @param screenHeight Height of the play area, used when building collision boxes.
 * @param speed Horizontal scroll speed in pixels per second, fixed for this pipe's lifetime.
 * @param gap Height of the opening in pixels, fixed for this pipe's lifetime.
 */
Pipe::Pipe(float x, float gapY, float screenHeight, float speed, float gap)
    : x_(x)
    , gapY_(gapY)
    , screenHeight_(screenHeight)
    , speed_(speed)
    , gap_(gap) {}

/**
 * @brief Scrolls the pipe leftward by one frame of motion.
 * @param dt Elapsed time since the previous frame, in seconds.
 */
void Pipe::update(float dt) {
    x_ -= speed_ * dt;
}

/**
 * @brief Reports whether the pipe has fully left the left side of the screen.
 * @return True if the pipe is completely off-screen; otherwise false.
 */
bool Pipe::isOffScreen() const {
    return x_ + kWidth < 0.0f;
}

/**
 * @brief Tests whether the bird overlaps either the top or bottom pipe.
 * @param bird Bird whose circle is checked against both pipe rectangles.
 * @return True if either pipe segment collides with the bird; otherwise false.
 */
bool Pipe::collidesWith(const Bird& bird) const {
    return bird.collidesWith(topRect()) || bird.collidesWith(bottomRect());
}

/**
 * @brief Marks the pipe as scored the first time the bird clears it.
 * @param bird Bird used to decide whether the pipe's right edge has been passed.
 * @return True only on the frame the bird first clears this pipe; otherwise false.
 */
bool Pipe::markCleared(const Bird& bird) {
    if (!passed_ && x_ + kWidth < bird.x()) {
        passed_ = true;
        return true;
    }
    return false;
}

/**
 * @brief Draws the top and bottom green pipe rectangles.
 */
void Pipe::draw() const {
    DrawRectangle(
        static_cast<int>(x_),
        0,
        static_cast<int>(kWidth),
        static_cast<int>(gapY_ - gap_ / 2.0f),
        GREEN);
    DrawRectangle(
        static_cast<int>(x_),
        static_cast<int>(gapY_ + gap_ / 2.0f),
        static_cast<int>(kWidth),
        static_cast<int>(screenHeight_ - gapY_ - gap_ / 2.0f),
        GREEN);
}

/**
 * @brief Picks a random gap center that keeps both pipe ends on-screen.
 * @param rng Random engine used to sample the gap position.
 * @param screenHeight Height of the play area that bounds the sample range.
 * @param gap Height of the opening the pipe will be built with.
 * @return A vertical gap-center coordinate within the safe margin.
 */
float Pipe::randomGapY(std::mt19937& rng, float screenHeight, float gap) {
    std::uniform_real_distribution<float> dist(
        gap * 0.5f + kGapMargin,
        screenHeight - gap * 0.5f - kGapMargin);
    return dist(rng);
}

/**
 * @brief Builds the axis-aligned rectangle for the upper pipe segment.
 * @return Rectangle covering the top pipe from the ceiling down to the gap.
 */
Rectangle Pipe::topRect() const {
    return Rectangle{
        x_,
        0.0f,
        kWidth,
        gapY_ - gap_ * 0.5f,
    };
}

/**
 * @brief Builds the axis-aligned rectangle for the lower pipe segment.
 * @return Rectangle covering the bottom pipe from the gap down to the floor.
 */
Rectangle Pipe::bottomRect() const {
    return Rectangle{
        x_,
        gapY_ + gap_ * 0.5f,
        kWidth,
        screenHeight_ - (gapY_ + gap_ * 0.5f),
    };
}
