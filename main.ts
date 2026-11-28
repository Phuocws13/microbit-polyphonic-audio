/**
 * microbit-polyphonic-audio — MakeCode shim declarations.
 * The native implementation is in polyphonic.cpp and targets micro:bit V2.
 */
namespace microbitPolyAudio {
    /**
     * Initialize exactly voiceCount independent mixer voices.
     * Supported count: 1..10. Returns 0 on success, negative on failure.
     */
    //% shim=microbitPolyAudio::init
    export function init(voiceCount: number): number {
        return 0;
    }

    /**
     * Play a note on voice 0..voiceCount-1.
     * frequencyHz: 20..12000, durationMs: 1..60000, velocity: 1..127.
     */
    //% shim=microbitPolyAudio::playNote
    export function playNote(voice: number, frequencyHz: number, durationMs: number, velocity: number): number {
        return 0;
    }

    /** Set one voice's gain in thousandths (0..1000). */
    //% shim=microbitPolyAudio::setVoiceGain
    export function setVoiceGain(voice: number, gainPermille: number): void {
    }

    /** Stop only the selected voice. */
    //% shim=microbitPolyAudio::stopVoice
    export function stopVoice(voice: number): void {
    }

    /** Stop every allocated voice. */
    //% shim=microbitPolyAudio::stopAll
    export function stopAll(): void {
    }
}
