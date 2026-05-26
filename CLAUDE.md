# Paddle Tracker

Pickleball swing sensor — real-time 3D paddle orientation in the browser.

**Goal:** TrackMan-style face angle measurement at ball contact. Tell players what angle their paddle face is at the moment of impact.

## Files

- `paddle_live/paddle_live.ino` — streams calibrated gyro data at ~100Hz over USB serial (115200 baud). Prints "CALIBRATING" then "READY" on boot.
- `paddle_live.html` — browser app (Chrome only, Web Serial API). Reads serial, integrates orientation, renders 3D paddle in Three.js.
- `paddle_gyro.ino` + `replay.html` — offline swing recorder and replay viewer. Separate tool, not the live one.
- `i2c_scanner` — utility for scanning I2C bus.

## Hardware

- ESP32 Dev Module + Adafruit L3GD20H gyro
- I2C: `Wire.begin(21, 22)`, 400kHz, addr 0x6B
- CTRL1 = 0xCF (800Hz ODR), scale = 0.00875 dps/LSB (245 dps range)
- Breadboard physically on the **back** of the paddle, long axis along handle direction

## Orientation tracking (paddle_live.html)

- Quaternion integration (replaced broken Euler angle accumulation)
- Body-frame angular velocity → delta quaternion → right-multiply onto `orientQ`
- Axis signs: `wx = -gx`, `wy = -gy`, `wz = +gz` (tuned by user testing physical motions)
- `anglesGroup.quaternion.copy(orientQ)` applied each animation frame

## Scene hierarchy

- `calibOrient` (Euler 0, PI, 0) → `anglesGroup` → paddle mesh
- `CALIB_ROT = Euler(0, Math.PI, 0)`: paddle upright, handle down, breadboard facing camera

## Paddle model geometry

- Face surface at z = +0.024 (front/hitting face)
- Breadboard: cream box at (0, 0.20, -0.026) — back face, upper center
- ESP32: dark blue box at (0, -0.05, -0.026) — back face, below breadboard

## Gyro axis mapping

- gx = roll (spin around handle axis) → wx = -gx
- gy = tilt (tip face up/down) → wy = -gy
- gz = swing (forehand sweep) → wz = +gz

## Camera

- `position.set(2.5, 0.4, 6.0)`, `lookAt(0, -0.5, 0)`
- Side-level view, slightly right of center — watching from behind the player
- OrbitControls target: (0, -0.5, 0)

## Calibration flow

1. User holds paddle upright in ready-to-hit position (face toward net, handle down)
2. Clicks "Calibrate" → ghost wireframe appears
3. Clicks "Set Zero" → `orientQ` reset to identity
- Arduino does 500-sample bias calibration on boot before browser connects
- Browser auto-detects live stream

## Current state

- Quaternion integration working; axis signs last confirmed by user as "animations are better"
- Face angle at ball contact not yet implemented — gz (swing/Z axis) is the primary axis of interest

## Visual design

- iOS minimalist — light blue-gray background (#c8dae8), Inter font, frosted glass cards
- Status dot: red = disconnected, amber = calibrating, green = live
