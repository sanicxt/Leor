# Leor CLI + BLE Command API (ESP-IDF)

This is the active command surface for the ESP-IDF firmware in this repository.

- Commands can be sent over BLE command characteristic or serial.
- Format: `command` or `command=value`
- Some groups use prefixes like `s:`, `sh:`, `display:`, `clock:`.

## Expressions

- `happy`
- `sad`
- `angry`
- `love`
- `surprised`
- `confused`
- `sleepy`
- `curious`
- `nervous`
- `knocked` / `dizzy`
- `neutral` / `normal` / `reset`
- `idle`
- `raised`
- Eye-shape set: `glee`, `worried`, `focused`, `annoyed`, `skeptic`, `frustrated`,
  `unimpressed`, `suspicious`, `squint`, `furious`, `scared`, `awe`
- Eye types: `joy` (closed `^ ^` arcs), `serene` (closed `u u` arcs),
  `squeeze` (`> <`), `blank` (dot eyes), `sparkle` (big eyes with a glint)
- `uwu` (cupped eyes, `w` mouth, blush) and `xd` (`> <` eyes, open `D` mouth)
  turn the eyes themselves into those shapes; `laugh` closes them into `^ ^`

## Mouth + Actions

- Mouth shapes: `smile`, `frown`, `open`, `ooo`, `flat`, `uwum`, `xdm`
- Timed animations: `talk [ms]`, `chew [ms]`, `wobble [ms]`
- Actions: `blink`, `wink`, `winkr`, `laugh`, `cry`

## Gaze

- `center`
- `n`/`up`, `ne`, `e`/`right`, `se`, `s`/`down`, `sw`, `w`/`left`, `nw`

## Breathing + Effects

- `sweat`
- `cyclops`
- `mouth`
- `mpulog`
- `br:` status
- `br=1` / `br=0`
- `br` toggle
- `bri=<float>` intensity
- `brs=<float>` speed

## 3D Face + Transitions

- `depth:` returns the 3D depth; `depth:<0-100>` sets and persists it (NVS `dep`, default 60).
  0 is the flat face; higher values turn and tilt the head with its gaze, lean it with
  the IMU, and show dithered side walls on the eyes when the head is turned.
- `tr:` returns the transition style; `tr:auto|morph|slide|turn|wipe` sets and persists it (NVS `tr`).
  - `morph`: springy squash & stretch into the new shape
  - `slide`: the old face slides out as the new one slides in
  - `turn`: the head turns edge-on and comes back with the new expression
  - `wipe`: a quick blink hides the swap
  - `auto`: wipe to/from sleepy, turn between positive and negative moods, slide into
    side-eye expressions (skeptic, suspicious, unimpressed, annoyed), morph otherwise
  - Most expressions also get a short wind-up first (duck, rise, glance away or squint).
- `head:<yaw>,<pitch>,<roll>` adds a manual head offset in degrees (testing); `head:` resets it.
- `perf:` returns the average and peak render time over the last 5 s.
- `confused` and `laugh` now play for about 1.2 s / 1.6 s and fade out instead of running forever.

## Settings Sync (`s:` / `set:`)

- `s:` returns full sync JSON
- `s:key=value,...` applies and persists settings

Common keys:

- `ew`, `eh`, `es`, `er`, `mw`
- `td` touch hold ms
- `bi`, `gs`, `os`, `ss`
- `tr` transition style (0 auto, 1 morph, 2 slide, 3 turn, 4 wipe), `dp` 3D depth 0-100, `ee` eye side edges when the head turns (0 off, 1 dotted, 2 solid; NVS `ee`)
- `wp` wake pin, `pp` power pin

## Gesture Commands

- `gs` / `gx`
- `ga=index:action`
- `gm=1|0`
- `gc`
- `gi`
- `gs:` gesture settings payload
- `grt=<ms>`
- `gcf=<percent>`
- `gcd=<ms>`

## BLE Commands

- `ble:` -> BLE window status
- `ble:win=<ms>`
- `ble:name`
- `ble:name=<new_name>`

## Touch / Power

- `tw:` -> touch wake status

## Shuffle

- `sh:` status
- `sh:on`, `sh:off`, `sh:quick`, `sh:slow`
- `sh:expr=min-max`, `sh:neutral=min-max`

## Display

- `display:type=sh1106|ssd1306`
- `display:addr=0x3C|0x3D`
- `display:test`
- `display:clear`
- `display:info`

## Clock

- `clock:` status
- `clock:on` / `clock:off`
- `clock:set=HH:MM[:SS]`
- `clock:sync=EPOCH_MS[,TZ]`
- `clock:fmt=12|24`

## System

- `restart` / `reboot`
- `help` / `?`
- `music` — plays Beethoven's "Ode to Joy" on the buzzer
- `hw:status` — returns a JSON object `{"type":"hw","display":N,"gyro":N,"buzzer":N,"touch":N,"power":N}` where N is 0=present, 1=absent, 2=probe-failed
- `wifi:ssid=<ssid>` — stores the WiFi SSID in NVS (used for time sync)
- `wifi:pass=<password>` — stores the WiFi password in NVS
- `wifi:sync` — one-shot WiFi connect + NTP sync (pool.ntp.org), sets the clock, then disconnects WiFi

## OTA Notes

- OTA transport is BLE chunked full-image update (`.bin`)
- Credit notifications are used for throughput/backpressure
- Web OTA panel streams chunks and finalizes with DONE/ACK control sequence
