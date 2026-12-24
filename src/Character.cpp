#include "Character.hpp"

#include <array>

namespace {

constexpr std::array<Character, kCharacterCount> kRoster{{
    {
        .name = "Sunny",
        .traitLabel = "Balanced",
        .style = CharacterStyle::Classic,
        .body = Color{255, 220, 40, 255},
        .accent = Color{255, 180, 30, 255},
        .beak = Color{255, 120, 30, 255},
        .gravityScale = 1.0f,
        .jumpScale = 1.0f,
        .radius = 10.0f,
    },
    {
        .name = "Crimson",
        .traitLabel = "Heavy & Snappy",
        .style = CharacterStyle::Crest,
        .body = Color{215, 50, 50, 255},
        .accent = Color{140, 25, 25, 255},
        .beak = Color{255, 190, 50, 255},
        .gravityScale = 1.15f,
        .jumpScale = 1.10f,
        .radius = 11.0f,
    },
    {
        .name = "Breeze",
        .traitLabel = "Light & Floaty",
        .style = CharacterStyle::Tail,
        .body = Color{60, 190, 190, 255},
        .accent = Color{30, 130, 140, 255},
        .beak = Color{255, 160, 60, 255},
        .gravityScale = 0.85f,
        .jumpScale = 0.90f,
        .radius = 9.0f,
    },
    {
        .name = "Pip",
        .traitLabel = "Small Hitbox",
        .style = CharacterStyle::OwlEyes,
        .body = Color{150, 100, 210, 255},
        .accent = Color{95, 55, 150, 255},
        .beak = Color{255, 200, 60, 255},
        .gravityScale = 1.05f,
        .jumpScale = 0.98f,
        .radius = 8.0f,
    },
}};

}  // namespace

/**
 * @brief Looks up a character in the roster.
 * @param index Roster position; values past the end wrap back to the start.
 * @return Read-only reference to the roster entry, valid for the program's lifetime.
 */
const Character& characterAt(std::size_t index) {
    return kRoster[index % kRoster.size()];
}
