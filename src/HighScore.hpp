#pragma once

// Persists the best score between sessions in a small text file inside the user's
// per-user data folder (for example ~/Library/Application Support/FlappyBird on macOS).

// Returns the saved high score, or 0 if none exists or the file cannot be read.
[[nodiscard]] int loadHighScore();

// Writes the high score to disk. Returns false if it could not be saved.
[[nodiscard]] bool saveHighScore(int score);
