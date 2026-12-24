#include "Background.hpp"

#include <cmath>
#include <numbers>
#include <random>

namespace {

// One moment in the day cycle. Every field is blended between neighbors.
struct SkyKeyframe {
    Color top;
    Color bottom;
    Color cloud;
    Color hill;
    float starAlpha;  // 0 = invisible, 1 = fully visible.
};

// Evenly spaced around the cycle: day at 0, sunset at 1/4, night at 1/2, dawn at 3/4.
constexpr std::array<SkyKeyframe, 4> kKeyframes{{
    {Color{64, 156, 232, 255}, Color{150, 215, 255, 255}, Color{255, 255, 255, 230}, Color{96, 170, 110, 255}, 0.0f},
    {Color{70, 60, 130, 255}, Color{255, 150, 90, 255}, Color{255, 190, 160, 220}, Color{80, 100, 90, 255}, 0.15f},
    {Color{8, 12, 40, 255}, Color{30, 40, 90, 255}, Color{70, 80, 120, 200}, Color{25, 50, 55, 255}, 1.0f},
    {Color{90, 90, 160, 255}, Color{255, 190, 150, 255}, Color{255, 215, 190, 220}, Color{70, 110, 95, 255}, 0.2f},
}};

constexpr float kStarSize = 2.0f;
constexpr float kCloudWidth = 120.0f;
constexpr float kBodyRadius = 28.0f;
constexpr float kBodyArcHeight = 330.0f;

constexpr int kHillCount = 4;
constexpr float kHillSpacing = 200.0f;
constexpr float kHillPeriod = kHillCount * kHillSpacing;
constexpr std::array<float, kHillCount> kHillHeights{90.0f, 130.0f, 70.0f, 110.0f};

constexpr float kStripeSpacing = 40.0f;
constexpr float kStripeWidth = 20.0f;

constexpr unsigned kLayoutSeed = 7;  // Fixed so the scenery looks the same every run.

/**
 * @brief Blends the two keyframes surrounding a point in the day cycle.
 * @param phase Position in the cycle, in [0, 1).
 * @return Interpolated sky colors and star visibility.
 */
SkyKeyframe skyAt(float phase) {
    const float scaled = phase * static_cast<float>(kKeyframes.size());
    const auto index = static_cast<std::size_t>(scaled);
    const float t = scaled - static_cast<float>(index);

    const SkyKeyframe& from = kKeyframes[index % kKeyframes.size()];
    const SkyKeyframe& to = kKeyframes[(index + 1) % kKeyframes.size()];

    return SkyKeyframe{
        .top = ColorLerp(from.top, to.top, t),
        .bottom = ColorLerp(from.bottom, to.bottom, t),
        .cloud = ColorLerp(from.cloud, to.cloud, t),
        .hill = ColorLerp(from.hill, to.hill, t),
        .starAlpha = std::lerp(from.starAlpha, to.starAlpha, t),
    };
}

/**
 * @brief Draws the sun or moon arcing across the sky while its half of the cycle is active.
 * @param phase Position in the day cycle, in [0, 1).
 * @param startPhase Cycle position where this body rises on the left horizon.
 * @param color Fill color of the body.
 * @param width Screen width in pixels.
 * @param horizonY Y coordinate of the horizon.
 *
 * A body is up for half the cycle. The sun rises at 3/4 and sets at 1/4, so it sits
 * on the horizon during sunset; the moon rises at 1/4 and sets at 3/4.
 */
void drawCelestialBody(float phase, float startPhase, Color color, float width, float horizonY) {
    const float progress = std::fmod(phase - startPhase + 1.0f, 1.0f) / 0.5f;
    if (progress >= 1.0f) {
        return;  // Below the horizon.
    }

    const float x = std::lerp(-kBodyRadius, width + kBodyRadius, progress);
    const float y = horizonY - std::sin(progress * std::numbers::pi_v<float>) * kBodyArcHeight;

    DrawCircleV(Vector2{x, y}, kBodyRadius * 1.6f, ColorAlpha(color, 0.18f));  // Soft glow.
    DrawCircleV(Vector2{x, y}, kBodyRadius, color);
}

}  // namespace

/**
 * @brief Builds the background and scatters stars and clouds.
 * @param screenWidth Width of the play area in pixels.
 * @param screenHeight Height of the play area in pixels.
 */
Background::Background(float screenWidth, float screenHeight)
    : width_(screenWidth)
    , height_(screenHeight) {
    std::mt19937 rng(kLayoutSeed);
    std::uniform_real_distribution<float> randomX(0.0f, width_);
    std::uniform_real_distribution<float> starY(0.0f, height_ * 0.55f);
    std::uniform_real_distribution<float> cloudY(40.0f, height_ * 0.4f);

    for (auto& star : starCoordinates_) {
        star = Vector2{randomX(rng), starY(rng)};
    }
    for (auto& cloud : cloudCoordinates_) {
        cloud = Vector2{randomX(rng), cloudY(rng)};
    }
}

/**
 * @brief Advances the day cycle and scrolls the cloud, hill, and ground layers.
 * @param dt Elapsed time since the previous frame, in seconds.
 * @param scrollSpeed Foreground scroll speed in pixels per second.
 */
void Background::update(float dt, float scrollSpeed) {
    elapsedTime_ = std::fmod(elapsedTime_ + dt, kCycleSeconds);

    // Far layers move slower than near ones, which sells the sense of depth.
    for (auto& cloud : cloudCoordinates_) {
        cloud.x -= scrollSpeed * kCloudParallax * dt;
        if (cloud.x < -kCloudWidth) {
            cloud.x += width_ + 2.0f * kCloudWidth;  // Re-enter from the right edge.
        }
    }

    hillOffset_ = std::fmod(hillOffset_ + scrollSpeed * kHillParallax * dt, kHillPeriod);
    groundOffset_ = std::fmod(groundOffset_ + scrollSpeed * dt, kStripeSpacing);
}

/**
 * @brief Draws the sky, stars, sun/moon, clouds, hills, and ground back to front.
 */
void Background::draw() const {
    const float phase = elapsedTime_ / kCycleSeconds;
    const SkyKeyframe sky = skyAt(phase);
    const float horizonY = height_ - kGroundHeight;

    DrawRectangleGradientV(0, 0, static_cast<int>(width_), static_cast<int>(height_), sky.top, sky.bottom);

    // Stars twinkle by giving each one its own phase offset.
    for (std::size_t i = 0; i < starCoordinates_.size(); ++i) {
        const float twinkle = 0.7f + 0.3f * std::sin(elapsedTime_ * 3.0f + static_cast<float>(i));
        DrawRectangleV(starCoordinates_[i], Vector2{kStarSize, kStarSize}, ColorAlpha(WHITE, sky.starAlpha * twinkle));
    }

    drawCelestialBody(phase, 0.75f, Color{255, 230, 120, 255}, width_, horizonY);  // Sun
    drawCelestialBody(phase, 0.25f, Color{235, 240, 255, 255}, width_, horizonY);  // Moon

    for (const Vector2& cloud : cloudCoordinates_) {
        DrawCircleV(cloud, 22.0f, sky.cloud);
        DrawCircleV(Vector2{cloud.x + 26.0f, cloud.y + 6.0f}, 26.0f, sky.cloud);
        DrawCircleV(Vector2{cloud.x + 56.0f, cloud.y + 8.0f}, 20.0f, sky.cloud);
        DrawCircleV(Vector2{cloud.x + 34.0f, cloud.y - 8.0f}, 20.0f, sky.cloud);
    }

    // The hill pattern repeats every kHillPeriod, so wrapping the offset is seamless.
    for (int i = 0; i < kHillCount * 2; ++i) {
        const float centerX = static_cast<float>(i) * kHillSpacing + kHillSpacing * 0.5f - hillOffset_;
        const float hillHeight = kHillHeights[static_cast<std::size_t>(i) % kHillHeights.size()];
        DrawEllipse(static_cast<int>(centerX), static_cast<int>(horizonY), kHillSpacing * 0.75f, hillHeight, sky.hill);
    }

    const Color groundColor = ColorBrightness(sky.hill, -0.3f);
    DrawRectangle(0, static_cast<int>(horizonY), static_cast<int>(width_), static_cast<int>(kGroundHeight), groundColor);

    const Color stripeColor = ColorBrightness(groundColor, -0.2f);
    for (float x = -groundOffset_; x < width_; x += kStripeSpacing) {
        DrawRectangle(static_cast<int>(x), static_cast<int>(horizonY), static_cast<int>(kStripeWidth), static_cast<int>(kGroundHeight), stripeColor);
    }
}

/**
 * @brief Restarts the day cycle at full daylight and rewinds the scrolling layers.
 */
void Background::reset() {
    elapsedTime_ = 0.0f;
    hillOffset_ = 0.0f;
    groundOffset_ = 0.0f;
}
