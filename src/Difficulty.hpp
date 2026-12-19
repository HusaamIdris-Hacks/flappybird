#pragma once

// Runtime tuning values for one moment in a run. Derived from the score so the
// game gets steadily harder; callers read these instead of hardcoded constants.
struct Difficulty {
    float pipeSpeed;      // Pixels per second pipes scroll left.
    float pipeGap;        // Vertical opening between top and bottom pipes, in pixels.
    float spawnInterval;  // Seconds between new pipe pairs.
    float gravity;        // Downward acceleration applied to the bird.
    float jumpStrength;   // Upward velocity set on a flap (negative = up).

    // Builds the parameters for the given score, ramping smoothly from easy to
    // hard and then plateauing.
    static Difficulty scaledForScore(int score);
};
