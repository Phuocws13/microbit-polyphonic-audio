# microbit-polyphonic-audio — configurable V2 extension

Native MakeCode extension for BBC micro:bit V2. It exposes `init(voiceCount)`,
`playNote`, `setVoiceGain`, `stopVoice`, and `stopAll`.

## Voice count

The supported configuration range is **1–10 voices**. The app passes the
selected count to `init()`; the C++ extension allocates exactly that many
`SoundEmojiSynthesizer` instances and mixer channels. It does not allocate the
unused slots. The upper bound follows the ten `DEVICE_ID_SOUND_EMOJI_SYNTHESIZER_0`
through `_9` identifiers exposed by the current micro:bit V2 CODAL runtime.

The limit is not a measured performance guarantee. More voices increase CPU
and RAM use, and dense passages must be tested on the physical board.

## Memory-conscious choices

- Fixed ten-entry pointer tables; only the configured prefix is allocated.
- No voice objects or mixer channels are created during playback.
- Idle voices return empty buffers via `allowEmptyBuffers(true)`.
- A compact `ManagedBuffer` is still created for each note event. CODAL's
  synthesizer retains note descriptors asynchronously, so reusing and
  overwriting a single descriptor would risk corrupting a note still playing.
- The CODAL synthesizer owns two 512-byte working buffers per voice, plus
  object, mixer, and runtime overhead. This is why the active count matters.

## Installation

1. Publish this folder as the root of a GitHub repository (the `pxt.json` file
   must be at the repository root).
2. In MakeCode, choose **Extensions** and paste that repository URL.
3. Import the matching `music_app_v3_2_configurable.ts` source.

This extension targets V2 CODAL only; `pxt.json` disables the V1 DAL variant.

## Native build status

The C++ source is written against the public micro:bit V2 CODAL APIs, but this
package has **not** been compiled by the MakeCode C++ toolchain or tested on a
physical micro:bit in this environment. Treat first compilation and speaker
playback as required validation, not as an already verified result.


## V3.2.1 sound profile

The note generator uses `Synthesizer::TriangleTone` instead of a square wave.
This reduces the strong odd harmonics that can make the previous timbre sound
harsh or buzzy. App-level master volume and aggregate headroom are controlled
by the TypeScript app through `setVoiceGain()`. The app holds the global CODAL
mixer master at 255 to avoid applying the same volume setting twice.
