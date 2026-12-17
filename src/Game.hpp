#pragma once

#include "Bird.hpp"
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

    static constexpr int kScreenWidth = 800;
    static constexpr int kScreenHeight = 600;
    static constexpr float kSpawnInterval = 1.5f;

    Bird bird_;
    std::vector<Pipe> pipes_;
    State state_ = State::Ready;
    int score_ = 0;
    float spawnTimer_ = 0.0f;
    std::mt19937 rng_;
};
