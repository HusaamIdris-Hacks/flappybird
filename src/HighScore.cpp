#include "HighScore.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <system_error>

namespace fs = std::filesystem;

namespace {

constexpr std::string_view kFileName = "highscore.txt";
constexpr std::string_view kTempFileName = "highscore.txt.tmp";

/**
 * @brief Finds the per-user folder where the game stores its data.
 * @return The folder path; the current directory if no home location can be found.
 */
fs::path saveDirectory() {
#if defined(_WIN32)
    if (const char* appData = std::getenv("APPDATA")) {
        return fs::path(appData) / "FlappyBird";
    }
#elif defined(__APPLE__)
    if (const char* home = std::getenv("HOME")) {
        return fs::path(home) / "Library" / "Application Support" / "FlappyBird";
    }
#else
    if (const char* dataHome = std::getenv("XDG_DATA_HOME")) {
        return fs::path(dataHome) / "FlappyBird";
    }
    if (const char* home = std::getenv("HOME")) {
        return fs::path(home) / ".local" / "share" / "FlappyBird";
    }
#endif
    return fs::path(".");
}

}  // namespace

/**
 * @brief Reads the saved high score.
 * @return The stored score, or 0 if the file is missing, unreadable, or not a number.
 */
int loadHighScore() {
    std::ifstream file(saveDirectory() / kFileName);

    int score = 0;
    if (!(file >> score)) {
        return 0;
    }
    return std::max(score, 0);
}

/**
 * @brief Saves the high score, creating the data folder if needed.
 * @param score Score to store.
 * @return True if the score was written; false on any file system error.
 *
 * Writes to a temporary file and renames it into place, so a crash or full disk
 * mid-write cannot leave a half-written score behind.
 */
bool saveHighScore(int score) {
    const fs::path directory = saveDirectory();

    std::error_code error;
    fs::create_directories(directory, error);
    if (error) {
        return false;
    }

    const fs::path tempPath = directory / kTempFileName;
    {
        std::ofstream file(tempPath, std::ios::trunc);
        file << score << '\n';
        file.close();
        if (file.fail()) {
            return false;
        }
    }

    fs::rename(tempPath, directory / kFileName, error);
    return !error;
}
