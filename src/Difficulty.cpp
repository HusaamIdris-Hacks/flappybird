#include "Difficulty.hpp"

#include <algorithm>
#include <cmath>

namespace {

// Score at which difficulty stops increasing.
constexpr float kMaxScore = 40.0f;

// Starting (easy) values. These match the original hardcoded constants.
constexpr Difficulty kEasy{
    .pipeSpeed = 225.0f,
    .pipeGap = 160.0f,
    .spawnInterval = 1.5f,
    .gravity = 900.0f,
    .jumpStrength = -350.0f,
};

// Values reached at kMaxScore and beyond.
constexpr Difficulty kHard{
    .pipeSpeed = 340.0f,
    .pipeGap = 105.0f,
    .spawnInterval = 0.9f,
    .gravity = 1150.0f,
    .jumpStrength = -390.0f,
};

}  // namespace

/**
 * @brief Builds difficulty parameters for a score, ramping from easy to hard.
 * @param score Current number of pipes cleared; negative values are treated as 0.
 * @return Interpolated parameters, capped once the score reaches kMaxScore.
 */
Difficulty Difficulty::scaledForScore(int score) {
    const float t = std::clamp(static_cast<float>(score) / kMaxScore, 0.0f, 1.0f);

    return Difficulty{
        .pipeSpeed = std::lerp(kEasy.pipeSpeed, kHard.pipeSpeed, t),
        .pipeGap = std::lerp(kEasy.pipeGap, kHard.pipeGap, t),
        .spawnInterval = std::lerp(kEasy.spawnInterval, kHard.spawnInterval, t),
        .gravity = std::lerp(kEasy.gravity, kHard.gravity, t),
        .jumpStrength = std::lerp(kEasy.jumpStrength, kHard.jumpStrength, t),
    };
}
