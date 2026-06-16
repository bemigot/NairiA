# Measuring RTC drift (without reloading the Pico)

The RP2040 has no battery-backed RTC or WiFi, so `analog_clock.py` relies on
Thonny synchronizing the Pico's clock to the host at connect. The crystal is
spec'd at ±30 ppm, so the displayed time slowly drifts. You can measure that
drift on the **running** clock — no reflash, no reset.

## Why it works

`analog_clock.py` runs an infinite `while True:` loop. Pressing **Ctrl-C** in
Thonny's Shell breaks out to the `>>>` REPL but only raises `KeyboardInterrupt`
— it does **not** reset `machine.RTC`, so the Pico keeps counting time across
the interrupt. Sample the time, then press **F5** to resume; the clock picks up
at the correct second.

This clock was started around **2026-06-16 23:22:20** local time (Thonny synced
the RTC at that connect), which is the reference `t0` for the one-shot method
below.

## One-shot method (offset since sync)

A single reading gives the accumulated offset since the sync at `t0`. Ctrl-C in
the Shell, then paste:

```python
import time
t0 = time.time()
while time.time() == t0:   # align to the Pico's second boundary
    pass
print("PICO", time.time())
```

The instant it prints `PICO ...`, grab the host time in a terminal:

```bash
date '+%s.%N'
```

Then, with `sync_epoch` = host epoch of 2026-06-16 23:22:20 = **1781637740**
(`date -d '2026-06-16 23:22:20' +%s`):

```
offset_s  = pico_epoch - host_epoch          # +ve => Pico runs fast
elapsed_s = host_epoch - 1781637740
drift_ppm = offset_s / elapsed_s * 1e6
```

Press **F5** to resume the clock.

## Two-sample method (more rigorous)

Differencing two samples cancels any error in the initial sync, so you measure
the crystal itself rather than the sync offset.

1. Take **Sample 1** with the snippet above → record `(pico_1, host_1)`. F5.
2. Hours later, take **Sample 2** → record `(pico_2, host_2)`. F5.
3. Compute:

```
drift_ppm = ((pico_2 - pico_1) - (host_2 - host_1)) / (host_2 - host_1) * 1e6
```

Positive = Pico runs fast.

## Accuracy and gotchas

- The Pico-side alignment loop removes sub-second error; the only slop is your
  reaction time reading `date` (~0.1–0.3 s). Over an 8 h window (~28800 s) that
  is <10 ppm of noise — well under the ±30 ppm being measured. Longer windows
  tighten the estimate.
- **Don't** run `mpremote` or any other serial tool in parallel to automate the
  host capture — Thonny holds `/dev/ttyACM0` exclusively and a second opener
  will fail. Do everything from Thonny's Shell.
- Expectation: within ±0.9 s over 8 h given the ±30 ppm XTAL spec.
