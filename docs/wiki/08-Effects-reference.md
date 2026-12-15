# 08 / effects reference

[Index](Home.md) · [Previous](07-FX-editor.md) · [Next](09-Tempo-and-transport.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

The 14 core engines are independently implemented for VIBE. Their control domains and factory sound names match the authored Pocket FX library; identical sound to the original hardware is not established. Five additional lanes use verified public Pendel DSP. All lanes have individual MIX/WET. The following descriptions explain the intended behavior, not a guarantee of reference-device equivalence.

![Effect families](assets/effects.svg)

## 8.1 time and motion

### LOOP

Captures and repeats recent audio; LENGTH sets musical division, SPEED/DIR controls direction and playback rate. Capture must have enough history.

**Controls:** LENGTH · SPEED/DIR · SIZE +/- · PAN · DECAY · SWING · VOLUME · QUALITY · MIX.

**Factory sounds:** TIGHT ROLL · REVERSE · HALF SPEED · SIZE WALK · SWUNG CUT · LOFI BAR.

### VARSPEED

A repeated fragment with changing playback speed; SPEED and END SPD set the envelope endpoints.

**Controls:** LENGTH · SPEED · END SPD · SLOPE · DECAY · SWING · VOLUME · QUALITY · MIX.

**Factory sounds:** TAPE DIVE · TAPE RISE · DOUBLE · HALF · BENT ROLL · LOFI SLOW.

### VINYL

Tape-like stop/start effect. TIME is beat-related or milliseconds in MSEC mode; SLOPE and CURVE shape the speed envelope.

**Controls:** TIME · SLOPE · SCRATCH · SPEED · CURVE · PATTERN · MODE · SMOOTH · MIX.

**Factory sounds:** BRAKE · START UP · SLOW STOP · SCRATCH · PATTERN · MSEC STOP.

### MOD

Modulated delay for chorus/flange/vibrato colors; RATE, DEPTH, OFFSET and FEEDBACK shape the movement.

**Controls:** RATE · DEPTH · OFFSET · FEEDBACK · WIDTH · CUTOFF · RESO · F MODE · MIX.

**Factory sounds:** CHORUS · FLANGE · VIBRATO · DARK CHORUS · THIN FLANGE · ENSEMBLE.


## 8.2 texture and modulation

### GRAIN

Overlapping short windows change pitch and texture; SIZE, DENSITY and JITTER affect grain character.

**Controls:** SIZE · PITCH · TEMPO · DENSITY · STEREO · JITTER · CURVE · MIX.

**Factory sounds:** CLOUD · OCTAVE UP · OCTAVE DN · SPRAY · FROZEN HAZE · METAL DUST.

### RING

Multiplies signal by a carrier; FREQ and WAVE choose pitch/color, LFO adds motion.

**Controls:** FREQ · LFO AMT · LFO SPD · WIDTH · DRIVE · WAVE · MIX.

**Factory sounds:** SOFT BELL · METAL · WOBBLE · SQUARE · SAW UP · SAW DOWN.

### CRUSH

Quantizes amplitude and holds samples for reduced resolution. LOW/MID/HIGH shape the signal before crushing.

**Controls:** BITS · RATE · DRIVE · LOW · MID · HIGH · MIX.

**Factory sounds:** 8 BIT · RADIO · 2 BIT · DUST · BASS GRIT · BROKEN.

### SPECTRUM

Colored delayed taps; BANDS chooses count and DIFFUSE spreads timing.

**Controls:** DELAY · RESO · DIFFUSE · INPUT · FREQ · BANDS · PAN · MODE · MIX.

**Factory sounds:** DIFFUSE · NARROW · SYNC COMB · DARK TAPS · ONE BAND · STEREO.


## 8.3 tone

### FILTER

Shapes frequency response; MODE selects low/high/band/comb/ladder variants. VOWEL adds formant coloration.

**Controls:** CUTOFF · MODE · RESO · VOWEL · VOWEL A · VOWEL B · V RESO · A/B · MIX.

**Factory sounds:** LOW PASS · HIGH PASS · ACID · VOWEL A I · COMB · NOTCH.

### PHASER

All-pass sweep produces moving notches; FEEDBACK and POLES alter the character.

**Controls:** FREQ · LFO AMT · FEEDBACK · POLES · LFO SPD · STEREO · MIX.

**Factory sounds:** SLOW SWIRL · FAST PHASE · ONE POLE · HOLLOW · WIDE · STATIC.

### TONAL

Tuned feedback taps; NOTE and SPREAD control tonal resonance. Reduce FEEDBACK if the sound dominates.

**Controls:** NOTE · FEEDBACK · SPREAD · STEREO · INPUT · CUTOFF · RESO · MIX.

**Factory sounds:** C BASS · FIFTH · OCTAVE · MINOR · WIDE TONE · PLUCK.


## 8.4 space and level

### DELAY

Stereo musical echoes, independently timed left/right. FEEDBACK repeats; PITCH shifts feedback and quality changes resolution.

**Controls:** TIME L · FEEDBACK · TIME R · PITCH · PAN · CUTOFF · RESO · QUALITY · WET.

**Factory sounds:** SHORT ECHO · STEREO TAPS · PITCH RISE · PITCH FALL · LOFI DUB · LONG BAR.

### REVERB

Recirculating room-like tail; SIZE and DAMP change the tail, PREDELAY separates it from the input.

**Controls:** SIZE · DAMP · STEREO · PREDELAY · PAN · LOW CUT · HIGH CUT · WET.

**Factory sounds:** SMALL ROOM · DARK HALL · WIDE CLOUD · BRIGHT · MONO ROOM · PREDELAY.

### LEVEL

Gate, tremolo, auto-pan or gain mode; RATE/GAIN changes meaning with MODE. PAN/STEREO shape the image.

**Controls:** MODE · RATE/GAIN · VOLUME · PAN · GAIN · LIMITER · STEREO · MIX.

**Factory sounds:** GATE 25 · GATE 50 · TREMOLO · AUTO PAN · SOFT LEVEL · WIDE BOOST.


## 8.5 additional licensed Pendel effects

### TREM

Amplitude modulation. RATE changes movement and DEPTH its amount.

**Controls:** Rate · Depth · MIX.

**Additional effect:** simplified variations rather than the 84 core factory sounds.

### DRIVE

Adds saturation; DRIVE controls intensity and TONE shapes color.

**Controls:** Drive · Tone · MIX.

**Additional effect:** simplified variations rather than the 84 core factory sounds.

### WAH

Envelope-responsive filtering; SENSE controls response, RESO emphasis.

**Controls:** Sense · Reso · MIX.

**Additional effect:** simplified variations rather than the 84 core factory sounds.

### FUZZ

Nonlinear clipping; FUZZ and BIAS alter the distortion character.

**Controls:** Fuzz · Bias · MIX.

**Additional effect:** simplified variations rather than the 84 core factory sounds.

### NOISE

Adds hiss/crackle texture; adjust HISS and CRACKLE.

**Controls:** Hiss · Crackle · MIX.

**Additional effect:** simplified variations rather than the 84 core factory sounds.


### Parameter conventions

- LOOP/VARSPEED/DELAY divisions run from 1/1 to 1/256; quality choices are HQ and LOFI 8/16/32/64.
- FILTER modes include LP/HP/BP 6, COMB, LP/HP/BR/BP 12 and 24, and LADDER 1–4. Vowel endpoints can be blended.
- LEVEL modes: GATE 25, GATE 37, GATE 50, GATE 62, TREMOLO, AUTO PAN, GAIN. Rate/gain changes context.
- GRAIN PITCH and DELAY PITCH display signed semitone values; CRUSH BITS displays 16 down to 2; RATE is sample-rate dependent.
- VINYL STOP, START and MSEC change the time interpretation. RING waveform choices are SINE, SQUARE, SAW UP, SAW DOWN.
- For native automation, exact values are discrete state indices, not necessarily the displayed physical units. See [parameter metadata](https://github.com/zentreq/pocket-fx-vibe/blob/main/firmware/pocket-fx-vibe/parity_data.h).

For detailed DSP qualification and limits, see [parity audit](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/PARITY.md).

---

[Index](Home.md) · [Previous chapter](07-FX-editor.md) · [Next chapter](09-Tempo-and-transport.md)
