# Native audio backend included with Smart Chord Player V3.8.0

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
