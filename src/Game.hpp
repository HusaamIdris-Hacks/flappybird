#pragma once

#include "Background.hpp"
#include "Bird.hpp"
#include "Character.hpp"
#include "Difficulty.hpp"
#include "Pipe.hpp"
#include "SoundEffects.hpp"

#include <cstddef>
#include <optional>
#include <random>
#include <string>
#include <vector>

// Owns the match: state, score, pipes, and the frame loop.
class Game {
public:
    Game();

    void run();

private:
    enum class State {
        Customize,
        Ready,
        Playing,
        GameOver,
    };

    void update(float dt);
    void updateCustomize();
    void updatePlaying(float dt);
    void draw() const;
    void drawCustomize() const;
    void reset();
    // Resets the match, then shows the customize screen.
    void enterCustomize();
    // Applies the chosen character and name to the playable bird, then readies a new match.
    void finishCustomize();
    // Copies the current choices onto the preview bird.
    void syncPreview();
    // The typed name, or the character's own name when nothing is typed.
    [[nodiscard]] std::string resolvedName() const;
    // Recomputes difficulty from the current score and pushes it to the bird.
    void applyDifficulty();
    // Flaps the bird and plays the flap sound.
    void flap();
    // Ends the round once: plays the crash sound and records a new high score.
    void endRound();

    static constexpr int kScreenWidth = 800;
    static constexpr int kScreenHeight = 600;
    static constexpr std::size_t kMaxNameLength = 14;
    static constexpr float kPreviewScale = 4.0f;

    Bird bird_;
    Bird previewBird_;
    std::vector<Pipe> pipes_;
    State state_ = State::Customize;
    int score_ = 0;
    int highScore_ = 0;
    bool newHighScore_ = false;
    float spawnTimer_ = 0.0f;
    std::mt19937 rng_;
    Difficulty difficulty_{};
    Background background_{static_cast<float>(kScreenWidth), static_cast<float>(kScreenHeight)};
    std::size_t selectedCharacter_ = 0;
    std::string nameInput_ = "Flappy";
    // Created in run() because the audio device needs the window system to be up first.
    std::optional<SoundEffects> sounds_;
};
