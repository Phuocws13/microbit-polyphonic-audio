# microbit-polyphonic-audio — V3.3.0 (BBC micro:bit V2)

This MakeCode extension provides up to **12 independently scheduled triangle-wave note voices** through CODAL's audio mixer. It is designed for the Music App V3.3.0 selector/player architecture.

## Files

- `pxt.json` — MakeCode extension manifest (micro:bit V2 target only).
- `main.ts` — TypeScript shim declarations.
- `polyphonic.cpp` — native CODAL implementation.

## API

```typescript
microbitPolyAudio.init(voiceCount); // 1..12
microbitPolyAudio.playNote(voice, frequencyHz, durationMs, velocity);
microbitPolyAudio.setVoiceGain(voice, gainPermille);
microbitPolyAudio.stopVoice(voice);
microbitPolyAudio.stopAll();
```

`init()` allocates only the requested number of synthesizers and mixer channels. It returns `0` on success. `playNote()` also returns `0` on success. `stopVoice()` stops one channel without interrupting the others.

## Why the extension uses private component IDs

The micro:bit V2 runtime constructs its built-in sound-expression synthesizer with component ID `3010`. Reusing that ID for an extension voice risks an ID collision. This extension instead assigns unique 16-bit component IDs `0x7F00` through `0x7F0B`. These are extension-private IDs, not additional predefined CODAL device constants.

The runtime header lists ten predefined sound-expression synthesizer IDs, but the `SoundEmojiSynthesizer` constructor accepts a `uint16_t` component ID. The private IDs allow the extension to experiment with twelve sources without reusing the runtime's built-in ID. This has not been validated by a native MakeCode build or on a physical micro:bit V2.

## Memory and performance

The extension allocates no synthesizers for inactive voice slots. Each created synthesizer still owns audio working buffers, and each note is passed in a small independent `ManagedBuffer` because CODAL's audio source retains note data asynchronously. Reusing a note descriptor before playback releases it could corrupt audio. Therefore 12 voices can materially increase RAM and CPU use. Start hardware testing at 6 or 8 voices if stability is uncertain, then try 10 and 12.

## Installation

1. Put `pxt.json`, `main.ts`, `polyphonic.cpp`, and this README at the root of a public GitHub repository.
2. In MakeCode for micro:bit, open **Extensions** and import the repository URL.
3. Confirm that `microbitPolyAudio.init(voiceCount)` appears in the TypeScript API.
4. Ensure the app calls `music.setBuiltInSpeakerEnabled(true)` before `microbitPolyAudio.init(...)`.

## Validation status

The extension source and API have been inspected for consistency. This package has **not** been compiled with the MakeCode C++ toolchain and has **not** been tested on physical hardware. The additional IDs and 12-source mixer setup are experimental until those tests pass.
