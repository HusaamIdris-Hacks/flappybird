#include "SoundEffects.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <span>
#include <vector>

namespace {

constexpr unsigned kSampleRate = 44100;
constexpr float kAttackSamples = 0.005f * kSampleRate;  // 5 ms fade-in avoids a click at the start.
constexpr float kTwoPi = 2.0f * std::numbers::pi_v<float>;

enum class Waveform {
    Sine,    // Soft and round.
    Square,  // Buzzy, retro.
};

// One note: pitch glides from startHz to endHz over the given duration.
struct Tone {
    Waveform waveform;
    float startHz;
    float endHz;
    float seconds;
    float volume;  // 0 to 1.
};

constexpr std::array kFlapTones{
    Tone{Waveform::Sine, 320.0f, 640.0f, 0.09f, 0.45f},
};

constexpr std::array kCrashTones{
    Tone{Waveform::Square, 260.0f, 60.0f, 0.30f, 0.50f},
};

/**
 * @brief Renders a list of tones one after another into 16-bit mono samples.
 * @param tones Notes to play in order.
 * @return PCM samples at kSampleRate.
 *
 * Each note fades in quickly and fades out to silence, so notes join without clicks.
 * The oscillator phase carries across notes and the pitch glides smoothly within one.
 */
std::vector<short> synthesize(std::span<const Tone> tones) {
    std::vector<short> samples;
    float phase = 0.0f;

    for (const Tone& tone : tones) {
        const auto count = static_cast<std::size_t>(tone.seconds * kSampleRate);

        for (std::size_t i = 0; i < count; ++i) {
            const float progress = static_cast<float>(i) / static_cast<float>(count);
            const float hz = std::lerp(tone.startHz, tone.endHz, progress);
            phase = std::fmod(phase + kTwoPi * hz / kSampleRate, kTwoPi);

            float wave = std::sin(phase);
            if (tone.waveform == Waveform::Square) {
                wave = wave >= 0.0f ? 0.6f : -0.6f;  // Scaled down; square waves sound louder.
            }

            const float attack = std::min(static_cast<float>(i) / kAttackSamples, 1.0f);
            const float decay = (1.0f - progress) * (1.0f - progress);
            const float amplitude = wave * attack * decay * tone.volume;

            samples.push_back(static_cast<short>(amplitude * 32767.0f));
        }
    }

    return samples;
}

/**
 * @brief Builds a raylib Sound from synthesized tones.
 * @param tones Notes that make up the effect.
 * @return A Sound the caller must release with UnloadSound.
 */
Sound makeSound(std::span<const Tone> tones) {
    std::vector<short> samples = synthesize(tones);

    const Wave wave{
        .frameCount = static_cast<unsigned>(samples.size()),
        .sampleRate = kSampleRate,
        .sampleSize = 16,
        .channels = 1,
        .data = samples.data(),
    };

    // LoadSoundFromWave copies the samples into its own buffer, so the vector can be
    // freed afterward. The Wave is not owned by raylib, so there is no UnloadWave.
    return LoadSoundFromWave(wave);
}

}  // namespace

/**
 * @brief Opens the audio device and builds the flap and crash sounds.
 *
 * If no audio device is available the game still runs; it is just silent.
 */
SoundEffects::SoundEffects() {
    InitAudioDevice();
    ready_ = IsAudioDeviceReady();
    if (!ready_) {
        TraceLog(LOG_WARNING, "No audio device available; running without sound");
        return;
    }

    flap_ = makeSound(kFlapTones);
    crash_ = makeSound(kCrashTones);
}

/**
 * @brief Releases the sounds, then closes the audio device.
 */
SoundEffects::~SoundEffects() {
    if (!ready_) {
        return;
    }
    UnloadSound(flap_);
    UnloadSound(crash_);
    CloseAudioDevice();
}

/**
 * @brief Plays the short rising chirp used when the bird flaps.
 */
void SoundEffects::playFlap() const {
    if (ready_) {
        PlaySound(flap_);
    }
}

/**
 * @brief Plays the falling buzz used when the round ends.
 */
void SoundEffects::playCrash() const {
    if (ready_) {
        PlaySound(crash_);
    }
}
