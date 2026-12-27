#pragma once

#include "raylib.h"

// Owns the audio device and the game's sound effects.
// The sounds are synthesized from simple tones at startup, so no audio files are needed.
// Create it after InitWindow and let it go out of scope before CloseWindow.
class SoundEffects {
public:
    SoundEffects();
    ~SoundEffects();

    // Owns a device and sound handles, so copying would double-free them.
    SoundEffects(const SoundEffects&) = delete;
    SoundEffects& operator=(const SoundEffects&) = delete;

    void playFlap() const;
    void playCrash() const;

private:
    // False when no audio device could be opened; every play call then does nothing.
    bool ready_ = false;
    Sound flap_{};
    Sound crash_{};
};
