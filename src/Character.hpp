#pragma once

#include "raylib.h"

#include <cstddef>
#include <string_view>

// Extra drawing detail that makes each character recognizable at a glance.
enum class CharacterStyle {
    Classic,
    Crest,
    Tail,
    OwlEyes,
};

// Read-only description of a playable character: looks plus physics traits.
// The scales multiply the values from Difficulty, so traits stay relative as the game speeds up.
struct Character {
    std::string_view name;
    std::string_view traitLabel;
    CharacterStyle style;
    Color body;
    Color accent;
    Color beak;
    float gravityScale;  // Multiplies gravity; above 1 falls faster.
    float jumpScale;     // Multiplies flap strength; above 1 flaps harder.
    float radius;        // Bird radius in pixels; also its hitbox.
};

inline constexpr std::size_t kCharacterCount = 4;

// Returns the roster entry for index, wrapping around so any value is safe.
[[nodiscard]] const Character& characterAt(std::size_t index);
