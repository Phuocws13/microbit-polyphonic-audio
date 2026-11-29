# Native audio backend included with Smart Chord Player V3.10.0

This folder contains the native MakeCode audio extension source used by the
player. The upstream extension is a reusable 1–12-voice audio backend, but
**this project initializes and uses exactly one voice**. The converter also
serializes every song to non-overlapping note intervals, so simultaneous MIDI
notes are never sent to the speaker.

## TypeScript API used by the app

| API | Purpose |
|---|---|
| `setToneShape(shape)` | Select sine, triangle, square, or sawtooth waveform |
| `init(voiceCount)` | Allocate voices; the app passes `1` |
| `playNote(voice, frequencyHz, durationMs, velocity)` | Start a selected note on voice 0 |
| `setVoiceGain(voice, gainPermille)` | Apply user master volume to voice 0 |
| `stopVoice(voice)` | Stop the single tone if a hand-edited song overlaps |
| `stopAll()` | Stop the allocated audio source |

The native source still exposes the upstream multi-voice capacity for
compatibility, but the Smart Chord Player app contains one voice of state and
never initializes more than one synthesizer. This is single-note playback, not
polyphonic chord rendering. The note envelope evaluates the current output
segment, including CODAL's longer terminal segment, so its release is audible
rather than being applied only after the final sample.

## Audio behavior and limitations

- One app voice is allocated for the onboard mono speaker.
- Four selectable oscillator profiles with a soft attack/release envelope.
- MIDI velocity is preserved through the native note amplitude curve.
- No General MIDI soundfont, stereo output, sampled instruments, reverb or
  sampled drum kit.
- The native extension still needs a hosted PXT/CODAL build and a physical
  micro:bit V2 listening test before it can be considered hardware-certified.

`main.ts` declares the MakeCode TypeScript shims; `polyphonic.cpp` contains the
CODAL implementation; `pxt.json` identifies the extension package.

## Volume-control relationship

The extension's `setVoiceGain(0, gainPermille)` API is the app's user master
attenuation point. Its input is clamped to 0–1000 and mapped to the CODAL
mixer-channel range. MIDI velocity remains independent and is applied when
`playNote()` creates the note envelope. The app leaves `music.setVolume(255)`
at full output so the custom master gain is not applied twice. The app itself
smooths user changes over 64 ms; the native setter is a direct channel-gain
setter and does not own the user-facing ramp.
