/**
 * Memory-conscious polyphonic audio backend for BBC micro:bit V2 / MakeCode.
 *
 * Creates up to twelve independent SoundEmojiSynthesizer sources.
 * The first built-in MakeCode sound-expression synthesizer already uses
 * DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_0 (3010), so this extension uses a private,
 * unique component-ID range (0x7F00..0x7F0B) rather than colliding with it.
 * Only the configured number of synthesizers and mixer channels are allocated
 * during init(); unused voices consume no synthesizer/channel memory.
 *
 * The active voice count is selected by TypeScript through init(voiceCount).
 * Triangle-wave notes reduce the harsh high harmonics of the previous square wave.
 * This avoids maintaining two separate configuration values.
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

static const int POLY_VOICE_CAPACITY = 12;
static const int POLY_SAMPLE_RATE = 44100;

// Private component IDs, separate from the built-in synthesizer (3010),
// the system mixer (3030), and CODAL's dynamic component-ID range (64000+).
// SoundEmojiSynthesizer takes a uint16_t component ID; these are unique within
// this extension and are not additional predefined runtime device constants.
static const uint16_t POLY_VOICE_IDS[POLY_VOICE_CAPACITY] = {
    0x7F00, 0x7F01, 0x7F02, 0x7F03,
    0x7F04, 0x7F05, 0x7F06, 0x7F07,
    0x7F08, 0x7F09, 0x7F0A, 0x7F0B
};

// Fixed pointer tables; only entries [0, activeVoiceCount) are allocated.
static SoundEmojiSynthesizer *polyVoices[POLY_VOICE_CAPACITY] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

static MixerChannel *polyChannels[POLY_VOICE_CAPACITY] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

static int polyActiveVoiceCount = 0;
static bool polyInitialized = false;
static bool polyInitFailed = false;

/**
 * Allocate exactly voiceCount synthesizers and mixer channels.
 * Valid range: 1..12. Calling again with the same count is harmless;
 * requesting a different count after initialization is rejected.
 * Twelve is an experimental upper configuration, not a guaranteed real-time
 * performance target; each voice owns audio buffers and mixer state.
 */
//%
int init(int voiceCount) {
#if MICROBIT_CODAL
    if (voiceCount < 1 || voiceCount > POLY_VOICE_CAPACITY)
        return -1;

    if (polyInitialized)
        return voiceCount == polyActiveVoiceCount ? 0 : -5;

    if (polyInitFailed)
        return -2;

    MicroBitAudio::requestActivation();

    for (int i = 0; i < voiceCount; i++) {
        polyVoices[i] = new SoundEmojiSynthesizer(
            POLY_VOICE_IDS[i], POLY_SAMPLE_RATE
        );

        if (polyVoices[i] == NULL) {
            polyInitFailed = true;
            return -3;
        }

        // Return empty buffers while idle. This saves synthesis work, though
        // each constructed source still owns its two CODAL working buffers.
        polyVoices[i]->allowEmptyBuffers(true);
        polyVoices[i]->setSampleRange(1023);
        polyVoices[i]->setOrMask(0);

        polyChannels[i] = uBit.audio.mixer.addChannel(*polyVoices[i]);
        if (polyChannels[i] == NULL) {
            polyInitFailed = true;
            return -4;
        }

        // Muted until the TypeScript mixer normalization assigns a gain.
        polyChannels[i]->setVolume(0.0f);
    }

    polyActiveVoiceCount = voiceCount;
    polyInitialized = true;
    return 0;
#else
    (void)voiceCount;
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
    return -6;
#endif
}

/**
 * Play a note on one preallocated synthesizer.
 * A small ManagedBuffer is created for each note because CODAL's asynchronous
 * synthesizer retains the note descriptor until playback completes. Keeping
 * that descriptor independent avoids overwriting data still read by audio.
 * This deliberately favors correctness over eliminating a tiny per-note
 * allocation; reusing a descriptor before asynchronous playback releases it
 * could corrupt a note. Song events themselves remain streamed in TypeScript.
 */
//%
int playNote(int voice, int frequencyHz, int durationMs, int velocity) {
#if MICROBIT_CODAL
    if (!polyInitialized)
        return -20;

    if (voice < 0 || voice >= polyActiveVoiceCount)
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
    effect->tone.tonePrint = Synthesizer::TriangleTone;
    effect->tone.parameter = NULL;

    for (int i = 0; i < EMOJI_SYNTHESIZER_TONE_EFFECTS; i++) {
        effect->effects[i].effect = NULL;
        effect->effects[i].step = 0;
        effect->effects[i].steps = 1;
        effect->effects[i].parameter[0] = 0.0f;
        effect->effects[i].parameter[1] = 0.0f;
    }

    return synth->play(sound);
#else
    (void)voice;
    (void)frequencyHz;
    (void)durationMs;
    (void)velocity;
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
    return -16;
#endif
}

/** Set one mixer's channel gain (0..1000 permille). */
//%
void setVoiceGain(int voice, int gainPermille) {
#if MICROBIT_CODAL
    if (voice < 0 || voice >= polyActiveVoiceCount || polyChannels[voice] == NULL)
        return;

    if (gainPermille < 0)
        gainPermille = 0;
    if (gainPermille > 1000)
        gainPermille = 1000;

    polyChannels[voice]->setVolume((float)gainPermille * 1023.0f / 1000.0f);
#else
    (void)voice;
    (void)gainPermille;
#endif
}

/** Stop one selected voice without disturbing the other notes. */
//%
void stopVoice(int voice) {
#if MICROBIT_CODAL
    if (voice < 0 || voice >= polyActiveVoiceCount)
        return;

    if (polyVoices[voice] != NULL)
        polyVoices[voice]->stop();
#else
    (void)voice;
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
#endif
}

/** Stop all currently allocated note voices. */
//%
void stopAll() {
#if MICROBIT_CODAL
    for (int i = 0; i < polyActiveVoiceCount; i++) {
        if (polyVoices[i] != NULL)
            polyVoices[i]->stop();
    }
#endif
}

} // namespace microbitPolyAudio
