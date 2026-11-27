/**
 * Polyphonic audio helper for BBC micro:bit V2 / MakeCode.
 *
 * Uses the built-in CODAL MicroBitAudio mixer and eight additional
 * SoundEmojiSynthesizer data sources. The built-in speaker remains the
 * physical output; no external hardware is required.
 *
 * This extension intentionally targets micro:bit V2 only.
 */
#include "pxt.h"
#include "MicroBit.h"
#include "MicroBitAudio.h"
#include "SoundEmojiSynthesizer.h"
#include "Synthesizer.h"
#include <string.h>

using namespace pxt;
using namespace codal;

namespace microbitPolyAudio {

static const int POLY_VOICE_COUNT = 8;
static const int POLY_SAMPLE_RATE = 44100;

static const uint16_t POLY_VOICE_IDS[POLY_VOICE_COUNT] = {
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_1,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_2,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_3,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_4,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_5,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_6,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_7,
    DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_8
};

static SoundEmojiSynthesizer *polyVoices[POLY_VOICE_COUNT] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

static MixerChannel *polyChannels[POLY_VOICE_COUNT] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

static bool polyInitialized = false;
static bool polyInitFailed = false;

/**
 * Initialize the built-in mixer and register all note sources.
 * MicroBitAudio::requestActivation() ensures the V2 audio pipeline is
 * activated; addChannel() connects each independent synthesizer to it.
 */
//%
int init() {
#if MICROBIT_CODAL
    if (polyInitialized)
        return 0;

    if (polyInitFailed)
        return -1;

    MicroBitAudio::requestActivation();

    for (int i = 0; i < POLY_VOICE_COUNT; i++) {
        if (polyVoices[i] == NULL) {
            polyVoices[i] = new SoundEmojiSynthesizer(
                POLY_VOICE_IDS[i], POLY_SAMPLE_RATE
            );

            if (polyVoices[i] == NULL) {
                polyInitFailed = true;
                return -2;
            }

            // Return empty buffers while the voice is idle, reducing work.
            polyVoices[i]->allowEmptyBuffers(true);
            polyVoices[i]->setSampleRange(1023);
            polyVoices[i]->setOrMask(0);

            polyChannels[i] = uBit.audio.mixer.addChannel(*polyVoices[i]);
            if (polyChannels[i] == NULL) {
                polyInitFailed = true;
                return -3;
            }

            // Start muted. TypeScript assigns a normalized gain when notes
            // become active, preventing multiple square waves from clipping.
            polyChannels[i]->setVolume(0.0f);
        }
    }

    polyInitialized = true;
    return 0;
#else
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
    return -4;
#endif
}

/**
 * Play a single note using the selected independent synthesizer channel.
 * Each call uses a different source when the TypeScript scheduler assigns
 * a free voice, so simultaneous notes are mixed by CODAL rather than by
 * repeatedly replacing music.ringTone().
 */
//%
int playNote(int voice, int frequencyHz, int durationMs, int velocity) {
#if MICROBIT_CODAL
    if (!polyInitialized) {
        int result = init();
        if (result != 0)
            return result;
    }

    if (voice < 0 || voice >= POLY_VOICE_COUNT)
        return -10;

    if (frequencyHz < 20 || frequencyHz > 12000)
        return -11;

    if (durationMs < 1 || durationMs > 60000)
        return -12;

    if (velocity < 1 || velocity > 127)
        return -13;

    SoundEmojiSynthesizer *synth = polyVoices[voice];
    if (synth == NULL)
        return -14;

    ManagedBuffer sound(sizeof(SoundEffect));
    if (sound.length() < (int)sizeof(SoundEffect))
        return -15;

    memset(&sound[0], 0, sizeof(SoundEffect));

    SoundEffect *effect = (SoundEffect *)&sound[0];
    effect->frequency = (float)frequencyHz;
    effect->volume = (float)velocity / 127.0f;
    effect->duration = (float)durationMs;
    effect->tone.tonePrint = Synthesizer::SquareWaveTone;
    effect->tone.parameter = NULL;

    // An inactive effect slot must have at least one step. Zeroed effects
    // are therefore explicitly configured as one-step, no-op effects.
    for (int i = 0; i < EMOJI_SYNTHESIZER_TONE_EFFECTS; i++) {
        effect->effects[i].effect = NULL;
        effect->effects[i].step = 0;
        effect->effects[i].steps = 1;
        effect->effects[i].parameter[0] = 0.0f;
        effect->effects[i].parameter[1] = 0.0f;
    }

    return synth->play(sound);
#else
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
    return -16;
#endif
}

/**
 * Set one channel's mix gain. gainPermille (0..1000) is mapped to the
 * CODAL MixerChannel range (0..1023).
 */
//%
void setVoiceGain(int voice, int gainPermille) {
#if MICROBIT_CODAL
    if (voice < 0 || voice >= POLY_VOICE_COUNT)
        return;

    if (polyChannels[voice] == NULL)
        return;

    if (gainPermille < 0)
        gainPermille = 0;
    if (gainPermille > 1000)
        gainPermille = 1000;

    polyChannels[voice]->setVolume((float)gainPermille * 1023.0f / 1000.0f);
#endif
}

/**
 * Ask one source to stop its current note. CODAL applies the stop on the
 * next audio-buffer pull. This is used by the TypeScript voice-stealing
 * scheduler so the other seven voices continue playing.
 */
//%
void stopVoice(int voice) {
#if MICROBIT_CODAL
    if (voice < 0 || voice >= POLY_VOICE_COUNT)
        return;

    if (polyVoices[voice] != NULL)
        polyVoices[voice]->stop();
#else
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
#endif
}

/**
 * Ask each source to stop its current note. CODAL applies the stop on the
 * next audio-buffer pull, after which that source can accept another note.
 */
//%
void stopAll() {
#if MICROBIT_CODAL
    for (int i = 0; i < POLY_VOICE_COUNT; i++) {
        if (polyVoices[i] != NULL)
            polyVoices[i]->stop();
    }
#endif
}

} // namespace microbitPolyAudio
