#include "Game.hpp"

#include "raylib.h"

namespace {

/**
 * @brief Draws a string horizontally centered in the window.
 * @param text Null-terminated text to draw.
 * @param fontSize Point size passed to MeasureText and DrawText.
 * @param y Vertical pixel position of the text baseline.
 * @param color Raylib color used for the text.
 * @param screenWidth Window width used to compute the centered x position.
 */
void drawCentered(const char* text, int fontSize, int y, Color color, int screenWidth) {
    const int width = MeasureText(text, fontSize);
    DrawText(text, (screenWidth - width) / 2, y, fontSize, color);
}

}  // namespace

/**
 * @brief Constructs a game with the bird centered on the left half of the screen.
 */
Game::Game()
    : bird_(kScreenWidth * 0.25f, static_cast<float>(kScreenHeight) * 0.5f)
    , rng_(std::random_device{}()) {
    applyDifficulty();
}

/**
 * @brief Opens the window and runs the update/draw loop until the window closes.
 */
void Game::run() {
    InitWindow(kScreenWidth, kScreenHeight, "Flappy Bird");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        update(GetFrameTime());

        BeginDrawing();
        draw();
        EndDrawing();
    }

    CloseWindow();
}

/**
 * @brief Advances the match by one frame according to the current game state.
 * @param dt Elapsed time since the previous frame, in seconds.
 */
void Game::update(float dt) {
    switch (state_) {
        case State::Ready:
            if (IsKeyPressed(KEY_SPACE)) {
                state_ = State::Playing;
                bird_.jump();
            }
            break;

        case State::Playing:
            updatePlaying(dt);
            break;

        case State::GameOver:
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_R)) {
                reset();
            }
            break;
    }
}

/**
 * @brief Handles flapping, physics, pipe spawn/scroll, collisions, and scoring.
 * @param dt Elapsed time since the previous frame, in seconds.
 */
void Game::updatePlaying(float dt) {
    if (IsKeyPressed(KEY_SPACE)) {
        bird_.jump();
    }

    // Floor hit ends the round, but this frame still spawns and scrolls pipes.
    if (bird_.update(dt, static_cast<float>(kScreenHeight))) {
        state_ = State::GameOver;
    }

    // Pipe spawning
    spawnTimer_ += dt;
    if (spawnTimer_ >= difficulty_.spawnInterval) {
        spawnTimer_ = 0.0f;
        const auto screenHeight = static_cast<float>(kScreenHeight);
        pipes_.emplace_back(
            static_cast<float>(kScreenWidth),
            Pipe::randomGapY(rng_, screenHeight, difficulty_.pipeGap),
            screenHeight,
            difficulty_.pipeSpeed,
            difficulty_.pipeGap);
    }

    // Pipe movement
    for (auto& pipe : pipes_) {
        pipe.update(dt);
    }

    // Pipe collision + scoring
    for (auto& pipe : pipes_) {
        if (pipe.collidesWith(bird_)) {
            state_ = State::GameOver;
            break;
        }

        if (pipe.markCleared(bird_)) {
            ++score_;
            applyDifficulty();
        }
    }

    // Remove off-screen pipes
    std::erase_if(pipes_, [](const Pipe& pipe) {
        return pipe.isOffScreen();
    });
}

/**
 * @brief Renders the sky, pipes, bird, score, and state-specific prompts.
 */
void Game::draw() const {
    ClearBackground(SKYBLUE);

    for (const auto& pipe : pipes_) {
        pipe.draw();
    }
    bird_.draw();

    const char* scoreText = TextFormat("%d", score_);
    drawCentered(scoreText, 48, 24, WHITE, kScreenWidth);

    if (state_ == State::Ready) {
        drawCentered("Press SPACE to Start", 32, kScreenHeight / 2 - 60, WHITE, kScreenWidth);
    } else if (state_ == State::GameOver) {
        drawCentered("Game Over", 48, kScreenHeight / 2 - 50, RED, kScreenWidth);
        drawCentered("Press R or SPACE to Restart", 24, kScreenHeight / 2 + 10, WHITE, kScreenWidth);
    }
}

/**
 * @brief Clears pipes and score, then returns the match to the Ready state.
 */
void Game::reset() {
    bird_.reset(static_cast<float>(kScreenHeight) * 0.5f);
    state_ = State::Ready;
    score_ = 0;
    pipes_.clear();
    spawnTimer_ = 0.0f;
    applyDifficulty();
}

/**
 * @brief Recomputes difficulty from the current score and applies it to the bird.
 *
 * Pipes read difficulty_ when they spawn, so pipes already on screen keep the
 * speed and gap they were created with.
 */
void Game::applyDifficulty() {
    difficulty_ = Difficulty::scaledForScore(score_);
    bird_.setPhysics(difficulty_.gravity, difficulty_.jumpStrength);
}
 