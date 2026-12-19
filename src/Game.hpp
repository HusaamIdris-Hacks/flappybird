#pragma once

#include "Bird.hpp"
#include "Difficulty.hpp"
#include "Pipe.hpp"

#include <random>
#include <vector>

// Owns the match: state, score, pipes, and the frame loop.
class Game {
public:
    Game();

    void run();

private:
    enum class State {
        Ready,
        Playing,
        GameOver,
    };

    void update(float dt);
    void updatePlaying(float dt);
    void draw() const;
    void reset();
    // Recomputes difficulty from the current score and pushes it to the bird.
    void applyDifficulty();

    static constexpr int kScreenWidth = 800;
    static constexpr int kScreenHeight = 600;

    Bird bird_;
    std::vector<Pipe> pipes_;
    State state_ = State::Ready;
    int score_ = 0;
    float spawnTimer_ = 0.0f;
    std::mt19937 rng_;
    Difficulty difficulty_{};
};
