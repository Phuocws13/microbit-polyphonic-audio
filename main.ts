/**
 * microbit-polyphonic-audio
 *
 * MakeCode shim declarations. The hardware implementation lives in
 * polyphonic.cpp and requires the micro:bit V2 CODAL audio mixer.
 */
namespace microbitPolyAudio {
    /**
     * Initialize the V2 audio mixer and its eight independent note voices.
     * Returns 0 on success and a negative value on failure.
     */
    //% shim=microbitPolyAudio::init
    export function init(): number {
        return 0;
    }

    /**
     * Start a note on one independent voice.
     * voice: 0..7; frequencyHz: integer Hz; durationMs: 1..60000;
     * velocity: 1..127. Returns 0 on success.
     */
    //% shim=microbitPolyAudio::playNote
    export function playNote(voice: number, frequencyHz: number, durationMs: number, velocity: number): number {
        return 0;
    }

    /**
     * Set one mixer's per-voice gain in thousandths (0..1000).
     * The native layer maps it to CODAL MixerChannel volume (0..1023).
     * The Music App uses this to normalize simultaneous notes and reduce clipping.
     */
    //% shim=microbitPolyAudio::setVoiceGain
    export function setVoiceGain(voice: number, gainPermille: number): void {
    }

    /**
     * Stop one selected note voice. Used by the Music App when replacing
     * a lower-priority note during voice stealing.
     * voice: 0..7. Invalid voice numbers are ignored by the native layer.
     */
    //% shim=microbitPolyAudio::stopVoice
    export function stopVoice(voice: number): void {
    }

    /**
     * Request all currently active note voices to stop.
     */
    //% shim=microbitPolyAudio::stopAll
    export function stopAll(): void {
    }
}
