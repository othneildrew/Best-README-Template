# ESP32 sound player (code template)

For agents and humans adding **sounds, jingles or short songs** to a dpx ESP32 project. `beeps_template.h` is a
non-blocking player for `{Hz, ms}` tone tables on one speaker or piezo pin. It came out of two real projects:
`dpx_cyd_spkrtestr` (CYD board, class-D amp on GPIO 26) and `dpx_radialtwo_frm` (piezo badge). Both are private
repos of the owner's; the lessons that matter are written down here so you do not need them.

## Use it

1. Copy `beeps_template.h` to `firmware/include/beeps.h`; replace the project name in the header.
2. In `config.h` define `SPEAKER_PIN` and `SPEAKER_LEDC_CH` (and `SPEAKER_HAS_DAC` if the pin is also an ESP32 DAC pin).
3. Put your tables in their own header: `static const BeepTone BEEP_ON[] = { {2217,365}, {1760,190} };`
4. Start with `beepStart(BEEP_ON, BEEP_COUNT(BEEP_ON), duty)`; call `beepUpdate()` once per `loop()` pass;
   `beepStop()` stops it. Do not `delay()` while a sound plays (use `delay(1)` at most).
5. Keep one `allStop()` in `main` that stops every player (beeps, songs, DAC audio) and is called before any sound starts.

## Rules learned the hard way

- **One owner of the speaker pin.** Two players on one pin sound like garbage. `allStop()` before every start.
- **Silence the pin at boot and when idle** (set it LOW). A floating pin hums through a class-D amp.
- **Volume is duty cycle.** For a square wave 50% duty (128/255) is loudest; lower duty is quieter and buzzier.
- **Add a short silent tail to every tone** (12 to 30 ms) or repeated pitches blur into one long note.
- **Low notes are weak** on small speakers and piezos (below roughly 1 kHz). Expect to boost or avoid them.
- **Do not block** in the main loop while sound plays, or touch, serial and buttons go dead. (A DAC-rendered sound
  that busy-waits, like the CYD's fart, is a deliberate exception; document it.)
- **Core 3.x LEDC API differs** from the 2.x calls in the template (see the header comment).
- **Do not store copyrighted audio.** Store measured pitches and lengths, which is what both projects do. Check
  licences before borrowing code: M-vance and Prysm (synth projects) are GPL-3.0, so use them as idea references only.

## Getting the notes right (by ear workflow)

1. Record the real sound on a phone, as video if you can, near the source.
2. Pitch-track it frame by frame (the radial_two project used 5 ms frames, accurate to about 15 ms) to get a first
   `{Hz, ms}` table.
3. Play it on the device and tune **by ear** against the real thing: the gap (`BEEP_GAP_MS`), the last note length,
   and any rests are usually what needs fixing. Mark uncertain values in a doc with a confidence note.
4. Name sounds by what the owner calls them by ear, not by shape (the radial_two chime letters A/B/C were
   by shape and led to ON/OFF being swapped in a copy once).

## Where the full notes live

- `dpx_cyd_spkrtestr/docs/reference/samsung_system_sounds.md`: a worked example (three jingles, sources, confidence).
- `dpx_cyd_spkrtestr/docs/reference/die_forelle.md`: a 79-note song table and a stoppable song player.
- `dpx_radialtwo_frm/docs/audio_work.md`: the long version (piezo/PWM notes, by-ear audit loop, RTTTL player design).
- `dpx_cyd_spkrtestr/firmware/include/beeps.h`, `forelle.h`, `system_beeps.h`: the working code.

Status: the player is proven on the CYD (owner confirmed by ear). SD-card audio and video playback are only a plan
so far (see `dpx_cyd_spkrtestr/docs/HANDOFF.md`).
