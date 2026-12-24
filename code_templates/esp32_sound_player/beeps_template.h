// ================================================================================
// HEADER - beeps: a small non-blocking player for {Hz, ms} tone sequences
// ================================================================================
// Template: copy into firmware/include/, then replace the placeholders.
// ================================================================================
// PROJECT: dpx_replace_projectName
// ================================================================================
//
// File:         beeps.h
// Purpose:      Step a table of {hz, ms} tones from loop() without blocking, so
//               touch/serial/buttons can stop it mid-sound. Each tone is followed by a
//               short silent tail so repeated pitches re-articulate. Phase ends are
//               chained from the schedule, so loop() latency never stretches a sound.
// Dependencies: Arduino.h, config.h (must define SPEAKER_PIN and SPEAKER_LEDC_CH)
//
// Proven on an ESP32 CYD (ESP32-2432S028) with arduino-esp32 2.x (espressif32 @ 6.5.0)
// and on a piezo on the radial_two badge. arduino-esp32 3.x replaced ledcSetup /
// ledcAttachPin with ledcAttach(pin, freq, bits) and ledcWrite(pin, duty): adapt the
// three LEDC calls below if you build against core 3.x.
//
// RULES (see README.md next to this file):
//   - Only ONE thing may own the speaker pin at a time. Keep an allStop() in your
//     main file that stops every player before any new sound starts.
//   - Park the pin LOW when idle: a floating pin hums through a class-D amp.
//   - Never block in loop() while a sound plays; call beepUpdate() every pass.
//
// CHANGE LOG: (full history in CHANGELOG.md)
//   template: copied from dpx_cyd_spkrtestr firmware/include/beeps.h (v0.6.2)
// ================================================================================

#pragma once

#include <Arduino.h>
#include "config.h"

// hz 0 = rest. ms is the whole length INCLUDING the silent tail (measured jingles
// fold the gap into the length). Keep tables const, in their own header, e.g.:
//   static const BeepTone BEEP_EXAMPLE[] = { {1760, 90}, {1976, 100}, {2637, 450} };
// and start it with: beepStart(BEEP_EXAMPLE, BEEP_COUNT(BEEP_EXAMPLE), 128);
struct BeepTone {
  uint16_t hz;
  uint16_t ms;
};
#define BEEP_COUNT(a) ((uint8_t)(sizeof(a) / sizeof((a)[0])))

// Silent tail at the end of each tone, capped to a third of the tone. Tune by ear
// (the CYD uses 30 ms, the radial_two badge 12 ms).
#define BEEP_GAP_MS 30

struct BeepState {
  bool            playing;
  bool            inGap;
  const BeepTone *seq;
  uint8_t         count;
  uint8_t         idx;
  uint8_t         duty;        // LEDC duty, 8-bit; 128 = 50% = loudest for a square wave
  uint32_t        phaseEndMs;  // millis() at which the current phase ends
};
static BeepState beepSt = {false, false, nullptr, 0, 0, 128, 0};

static inline uint32_t beepGapMs(uint16_t ms) {
  uint32_t third = ms / 3;
  return BEEP_GAP_MS < third ? BEEP_GAP_MS : third;
}

// Park the pin LOW (a floating pin hums through the amp).
static inline void beepSilence() {
  ledcWrite(SPEAKER_LEDC_CH, 0);
  ledcDetachPin(SPEAKER_PIN);
  pinMode(SPEAKER_PIN, OUTPUT);
  digitalWrite(SPEAKER_PIN, LOW);
}

static inline bool beepIsPlaying() { return beepSt.playing; }

// Abort at any time. Safe to call when idle.
static inline void beepStop() {
  if (!beepSt.playing) return;
  beepSt.playing = false;
  beepSilence();
}

// Change volume mid-sound; applies from the next tone. Lower duty = quieter AND buzzier.
static inline void beepSetDuty(uint8_t duty) { beepSt.duty = duty; }

// t0 = scheduled start in millis() (chained from the previous phase end).
static inline void beepBegin(uint8_t idx, uint32_t t0) {
  if (idx >= beepSt.count) {
    beepSt.playing = false;
    beepSilence();
    return;
  }
  const BeepTone &t = beepSt.seq[idx];
  beepSt.idx   = idx;
  beepSt.inGap = false;
  if (t.hz == 0) {                          // rest
    ledcWrite(SPEAKER_LEDC_CH, 0);
    beepSt.phaseEndMs = t0 + t.ms;
    return;
  }
  ledcSetup(SPEAKER_LEDC_CH, t.hz, 8);
  ledcAttachPin(SPEAKER_PIN, SPEAKER_LEDC_CH);
  ledcWrite(SPEAKER_LEDC_CH, beepSt.duty);
  beepSt.phaseEndMs = t0 + t.ms - beepGapMs(t.ms);
}

// Start a sequence from the top. duty: LEDC duty 0..255.
static inline void beepStart(const BeepTone *seq, uint8_t count, uint8_t duty) {
  beepSt.seq     = seq;
  beepSt.count   = count;
  beepSt.duty    = duty;
  beepSt.playing = true;
#ifdef SPEAKER_HAS_DAC
  dacDisable(SPEAKER_PIN);                  // define SPEAKER_HAS_DAC if the pin is also a DAC output
#endif
  beepBegin(0, millis());
}

// Call every loop() pass. Returns true while the sequence is still playing.
// Signed subtraction keeps millis() rollover harmless.
static inline bool beepUpdate() {
  if (!beepSt.playing) return false;
  if ((int32_t)(millis() - beepSt.phaseEndMs) < 0) return true;
  const BeepTone &t = beepSt.seq[beepSt.idx];
  if (t.hz != 0 && !beepSt.inGap && beepGapMs(t.ms) > 0) {
    ledcWrite(SPEAKER_LEDC_CH, 0);          // silent tail
    beepSt.inGap = true;
    beepSt.phaseEndMs += beepGapMs(t.ms);
    return true;
  }
  beepBegin(beepSt.idx + 1, beepSt.phaseEndMs);
  return beepSt.playing;
}
