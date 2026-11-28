# microbit-polyphonic-audio — V3.5.0 app compatibility

Native MakeCode extension for **BBC micro:bit V2**. This package retains the
current upstream extension implementation and documents the exact API contract
used by `app/music_app_v3_5_0.ts`.

## Compatibility check

The V3.5.0 app calls only these exported functions, all present in `main.ts` and
implemented by the native shims in `polyphonic.cpp`:

| TypeScript API | Purpose |
|---|---|
| `setToneShape(shape)` | Select sine, triangle, square, or sawtooth |
| `init(voiceCount)` | Allocate 1–12 independent mixer voices |
| `playNote(voice, frequencyHz, durationMs, velocity)` | Start one note |
| `setVoiceGain(voice, gainPermille)` | Set mixer-channel gain |
| `stopVoice(voice)` | Stop one voice |
| `stopAll()` | Stop every allocated voice |

No converter-specific native API was needed: chord merging is performed offline
by the Python converter, while the extension continues to render the resulting
notes. The app's existing voice allocator remains the final fallback if a
hand-authored or externally generated library exceeds its configured voice cap.

## Audio behavior

- Up to twelve independently scheduled `SoundEmojiSynthesizer` voices.
- Selectable sine, triangle, square, and sawtooth tone profiles.
- Adaptive smooth attack/release envelope to soften note boundaries.
- MIDI velocity mapped through a gentle 1.25-power amplitude curve.
- Independent voice stop and master-mixer gain control.
- Only the configured number of synthesizers and mixer channels are allocated.

There is no General MIDI soundfont, stereo output, or reverb. The micro:bit V2
built-in speaker is a small mono output device.

## Installation

1. Keep a backup of the existing MakeCode project.
2. Import `https://github.com/Phuocws13/microbit-polyphonic-audio` from
   **Extensions** in MakeCode.
3. Confirm the extension exposes the six functions listed above.
4. Add `app/music_app_v3_5_0.ts` as the app's main TypeScript source.
5. Compile for micro:bit V2, then test on the physical board.

## Build and hardware status

The TypeScript/native source contract has been checked against the V3.5.0 app.
This package has **not** been compiled by the hosted MakeCode C++ toolchain or
verified on a physical board in this environment. Treat the first flash as a
test build; keep the previous working `.hex` and project backup.
