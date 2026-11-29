# microbit-polyphonic-audio — extension source included with Smart Chord Player V3.6.3

Native MakeCode extension for **BBC micro:bit V2**. It provides up to twelve
independent `SoundEmojiSynthesizer` voices mixed through CODAL.

## TypeScript API contract

| TypeScript API | Purpose |
|---|---|
| `setToneShape(shape)` | Select sine, triangle, square, or sawtooth |
| `init(voiceCount)` | Allocate 1–12 independent voices |
| `playNote(voice, frequencyHz, durationMs, velocity)` | Start one note |
| `setVoiceGain(voice, gainPermille)` | Set an individual mixer-channel gain |
| `stopVoice(voice)` | Stop one selected voice |
| `stopAll()` | Stop every allocated voice |

The app calls only these functions. Chord reduction is performed offline by the
Python converter; runtime voice stealing remains a final fallback for
hand-authored libraries or arrangements that exceed the configured capacity.

## Audio behavior and limitations

- Configurable 1–12 voice capacity; only configured voices are allocated.
- Four selectable oscillator profiles with an adaptive attack/release envelope.
- MIDI velocity is mapped through a gentle 1.25-power amplitude curve.
- No General MIDI soundfont, stereo output, reverb, or sampled drum kit.
- Each active synthesizer owns CODAL audio working buffers. Twelve voices are
  an upper experimental configuration, not a guaranteed real-time performance
  or memory target for every board/runtime build.

## Local source

- `main.ts` declares the MakeCode shims.
- `polyphonic.cpp` contains the native implementation.
- `pxt.json` identifies the extension and its MakeCode target support.

The MakeCode project folder in `../makecode_project/` references the public
`Phuocws13/microbit-polyphonic-audio` repository. This exact local source copy is
included for auditability and for publishing a pinned fork/tag when a
reproducible build is needed.

## Build status

The TypeScript shim API and manifest are checked locally. This environment has
not run the hosted MakeCode C++ toolchain, compiled the native CODAL extension,
flashed a micro:bit V2, or performed physical audio tests. Keep a working
firmware backup until those checks are complete.
