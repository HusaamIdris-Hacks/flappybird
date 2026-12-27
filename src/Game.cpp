#include "Game.hpp"

#include "HighScore.hpp"
#include "raylib.h"

#include <algorithm>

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
 * @brief Constructs a game with the bird on the left quarter of the screen.
 *
 * The game opens on the customize screen, where the preview bird sits in the middle.
 */
Game::Game()
    : bird_(kScreenWidth * 0.25f, static_cast<float>(kScreenHeight) * 0.5f)
    , previewBird_(kScreenWidth * 0.5f, 230.0f)
    , highScore_(loadHighScore())
    , rng_(std::random_device{}()) {
    applyDifficulty();
    syncPreview();
}

/**
 * @brief Opens the window and runs the update/draw loop until the window closes.
 */
void Game::run() {
    InitWindow(kScreenWidth, kScreenHeight, "Flappy Bird");
    SetTargetFPS(60);
    sounds_.emplace();

    while (!WindowShouldClose()) {
        update(GetFrameTime());

        BeginDrawing();
        draw();
        EndDrawing();
    }

    sounds_.reset();  // Closes the audio device before the window goes away.
    CloseWindow();
}

/**
 * @brief Advances the match by one frame according to the current game state.
 * @param dt Elapsed time since the previous frame, in seconds.
 */
void Game::update(float dt) {
    switch (state_) {
        case State::Customize:
            updateCustomize();
            break;

        case State::Ready:
            if (IsKeyPressed(KEY_C)) {
                enterCustomize();
            } else if (IsKeyPressed(KEY_SPACE)) {
                state_ = State::Playing;
                flap();
            }
            break;

        case State::Playing:
            updatePlaying(dt);
            break;

        case State::GameOver:
            if (IsKeyPressed(KEY_C)) {
                enterCustomize();
            } else if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_R)) {
                reset();
            }
            break;
    }
}

/**
 * @brief Handles character cycling, name typing, and confirming on the customize screen.
 */
void Game::updateCustomize() {
    if (IsKeyPressed(KEY_RIGHT)) {
        selectedCharacter_ = (selectedCharacter_ + 1) % kCharacterCount;
    }
    if (IsKeyPressed(KEY_LEFT)) {
        // Adding the count first keeps the unsigned index from wrapping below zero.
        selectedCharacter_ = (selectedCharacter_ + kCharacterCount - 1) % kCharacterCount;
    }

    // GetCharPressed returns one typed character per call, and 0 once the queue is empty.
    while (const int ch = GetCharPressed()) {
        const bool printable = ch >= 32 && ch <= 126;
        if (printable && nameInput_.size() < kMaxNameLength) {
            nameInput_.push_back(static_cast<char>(ch));
        }
    }

    // The repeat variant lets holding backspace keep deleting.
    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !nameInput_.empty()) {
        nameInput_.pop_back();
    }

    syncPreview();

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        finishCustomize();
    }
}

/**
 * @brief Handles flapping, physics, pipe spawn/scroll, collisions, and scoring.
 * @param dt Elapsed time since the previous frame, in seconds.
 */
void Game::updatePlaying(float dt) {
    if (IsKeyPressed(KEY_SPACE)) {
        flap();
    }

    // Floor hit ends the round, but this frame still spawns and scrolls pipes.
    if (bird_.update(dt, static_cast<float>(kScreenHeight))) {
        endRound();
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
            endRound();
            break;
        }

        // Skip scoring once the round has ended, so the saved high score matches the final score.
        if (state_ == State::Playing && pipe.markCleared(bird_)) {
            ++score_;
            applyDifficulty();
        }
    }

    // Remove off-screen pipes
    std::erase_if(pipes_, [](const Pipe& pipe) {
        return pipe.isOffScreen();
    });

    // The scenery only moves while the bird is alive, so it freezes on the death frame.
    if (state_ == State::Playing) {
        background_.update(dt, difficulty_.pipeSpeed);
    }
}

/**
 * @brief Renders the scenery, pipes, bird, score, and state-specific prompts.
 */
void Game::draw() const {
    background_.draw();

    if (state_ == State::Customize) {
        drawCustomize();
        return;
    }

    for (const auto& pipe : pipes_) {
        pipe.draw();
    }
    bird_.draw();

    const char* scoreText = TextFormat("%d", score_);
    drawCentered(scoreText, 48, 24, WHITE, kScreenWidth);

    // The best score keeps pace with the current one once you pass it.
    const char* bestText = TextFormat("Best: %d", std::max(highScore_, score_));
    drawCentered(bestText, 20, 80, WHITE, kScreenWidth);

    if (state_ == State::Ready) {
        drawCentered("Press SPACE to Start", 32, kScreenHeight / 2 - 110, WHITE, kScreenWidth);
        drawCentered("Press C to Customize", 22, kScreenHeight / 2 - 65, WHITE, kScreenWidth);
    } else if (state_ == State::GameOver) {
        if (newHighScore_) {
            drawCentered("NEW HIGH SCORE!", 30, kScreenHeight / 2 - 100, GOLD, kScreenWidth);
        }
        drawCentered("Game Over", 48, kScreenHeight / 2 - 50, RED, kScreenWidth);
        drawCentered("Press R or SPACE to Restart", 24, kScreenHeight / 2 + 10, WHITE, kScreenWidth);
        drawCentered("Press C to Customize", 24, kScreenHeight / 2 + 45, WHITE, kScreenWidth);
    }
}

/**
 * @brief Renders the customize screen: enlarged preview, character info, and the name box.
 */
void Game::drawCustomize() const {
    const Character& character = characterAt(selectedCharacter_);

    drawCentered("Customize Your Bird", 40, 40, WHITE, kScreenWidth);
    previewBird_.draw(kPreviewScale);

    // DrawText needs a null-terminated string, which a string_view does not guarantee.
    const std::string characterName(character.name);
    const std::string traitLabel(character.traitLabel);
    drawCentered(TextFormat("<  %s  >", characterName.c_str()), 32, 320, WHITE, kScreenWidth);
    drawCentered(traitLabel.c_str(), 22, 360, RAYWHITE, kScreenWidth);

    // Name box with a blinking cursor while there is still room to type.
    constexpr int boxWidth = 320;
    constexpr int boxHeight = 44;
    constexpr int boxY = 410;
    constexpr int fontSize = 24;
    const int boxX = (kScreenWidth - boxWidth) / 2;

    DrawRectangle(boxX, boxY, boxWidth, boxHeight, Color{0, 0, 0, 120});
    DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, WHITE);

    std::string shown = nameInput_;
    const bool cursorOn = static_cast<int>(GetTime() * 2.0) % 2 == 0;
    if (cursorOn && nameInput_.size() < kMaxNameLength) {
        shown.push_back('_');
    }
    DrawText(shown.c_str(), boxX + 12, boxY + (boxHeight - fontSize) / 2, fontSize, WHITE);
    drawCentered("Bird name", 18, boxY - 24, RAYWHITE, kScreenWidth);

    drawCentered("LEFT / RIGHT: character     Type: name     ENTER: continue", 20, 500, WHITE, kScreenWidth);
}

/**
 * @brief Clears pipes and score, then returns the match to the Ready state.
 */
void Game::reset() {
    bird_.reset(static_cast<float>(kScreenHeight) * 0.5f);
    state_ = State::Ready;
    score_ = 0;
    newHighScore_ = false;
    pipes_.clear();
    spawnTimer_ = 0.0f;
    background_.reset();
    applyDifficulty();
}

/**
 * @brief Resets the match and switches to the customize screen.
 */
void Game::enterCustomize() {
    reset();
    state_ = State::Customize;

    // The key that opened this screen also queued a typed character; drop it so
    // pressing C does not put a "c" in the name box.
    while (GetCharPressed() != 0) {
    }
    syncPreview();
}

/**
 * @brief Gives the playable bird the chosen character and name, then readies a new match.
 */
void Game::finishCustomize() {
    bird_.setCharacter(characterAt(selectedCharacter_));
    bird_.setName(resolvedName());
    reset();
}

/**
 * @brief Copies the current character and name choices onto the preview bird.
 */
void Game::syncPreview() {
    previewBird_.setCharacter(characterAt(selectedCharacter_));
    previewBird_.setName(resolvedName());
}

/**
 * @brief Chooses the name to display.
 * @return The typed name, or the selected character's own name when the box is empty.
 */
std::string Game::resolvedName() const {
    if (nameInput_.empty()) {
        return std::string(characterAt(selectedCharacter_).name);
    }
    return nameInput_;
}

/**
 * @brief Flaps the bird and plays the flap sound.
 */
void Game::flap() {
    bird_.jump();
    if (sounds_) {
        sounds_->playFlap();
    }
}

/**
 * @brief Ends the round, plays the crash sound, and saves a new high score.
 *
 * Safe to call more than once in a frame (floor and pipe hit together); only the
 * first call has any effect. The score is written only when it beats the old best,
 * not on every death.
 */
void Game::endRound() {
    if (state_ == State::GameOver) {
        return;
    }
    state_ = State::GameOver;

    if (sounds_) {
        sounds_->playCrash();
    }

    if (score_ > highScore_) {
        highScore_ = score_;
        newHighScore_ = true;
        if (!saveHighScore(highScore_)) {
            TraceLog(LOG_WARNING, "Could not save the high score");
        }
    }
}

/**
 * @brief Recomputes difficulty from the current score and applies it to the bird.
 *
 * The character's traits scale the difficulty values instead of replacing them, so a
 * heavy bird stays proportionally heavier as the game speeds up. Pipes read
 * difficulty_ when they spawn, so pipes already on screen keep the speed and gap
 * they were created with.
 */
void Game::applyDifficulty() {
    const Character& character = characterAt(selectedCharacter_);
    difficulty_ = Difficulty::scaledForScore(score_);
    bird_.setPhysics(
        difficulty_.gravity * character.gravityScale,
        difficulty_.jumpStrength * character.jumpScale);
}
 