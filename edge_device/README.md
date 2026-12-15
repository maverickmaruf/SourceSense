# SourceSense edge firmware (ESP32)

The edge node only **senses**. Nothing is wired to an actuator and the firmware
never switches a relay. Every mitigation action is decided and dispatched by
the SourceSense cloud (`backend/app/services/ai/actions.py`) per pollution class
and situation.

## Two firmware variants

Both sketches are the same code. The only difference is one line:
`#define BANDWIDTH_SAVER 0` or `1`.

| Sketch | Upload policy | Use it for |
|---|---|---|
| `EdgeNode/EdgeNode.ino` | **Continuous**: uploads every sample (5 s) | Live demos and data analysis. This is the node shown on the dashboard. |
| `EdgeNode_BandwidthSaver/EdgeNode_BandwidthSaver.ino` | **Bandwidth saver**: samples every 5 s, uploads every sample while the local AQI is above `AQI_ALERT_THRESHOLD` (100), otherwise one heartbeat every 2 min | Field deployments on metered links |
| `EdgeNode_DataCollect2s/EdgeNode_DataCollect2s.ino` | **Data collection (temporary)**: uploads every 2 s as its own node (id 90), see its README | Recording labelled training data. Delete the node afterwards. |

Bandwidth saver details:
- Entering alert mode is immediate (the first bad sample is uploaded right away).
- Leaving alert mode needs `CLEAR_SAMPLES_REQUIRED` (3) consecutive OK samples; the
  sample that ends the alert is also uploaded so the cloud sees the recovery.
- If the PMS7003 has no fresh frame, the sample never counts as "bad" and only
  heartbeats are sent.
- The local AQI uses PM2.5/PM10 only (`calculateAQI` in the sketch). The cloud
  recomputes the official CPCB AQI with humidity correction.

Each packet also carries `"upload_mode": "continuous"` or `"bandwidth_saver"`.
The dashboard uses it to judge when a node is late: a continuous node is
**Live** if a packet arrived in the last 30 s, a bandwidth-saver node within
3 min (one heartbeat plus margin). Older firmware without the field still works;
the mode is then inferred from the gaps between packets.

## No made-up values

- A failed DHT22 read is sent as `"Temperature_C": null` / `"Humidity_Percent": null`,
  and a stale PMS7003 frame as `null` PM values. Nothing is replaced by a fixed
  number (older firmware sent 25 °C / 60 % / PM 0). The cloud flags these as
  `no_data`, computes no AQI without PM, and the classifier abstains.
- Local inference is skipped (`Class=no_data`) when its inputs are missing.
- The board has no battery monitor, so `battery_level` and `is_solar_charging`
  are not sent at all.

## No lost packets (store and forward)

Every sample that should go to the cloud is put in a queue in RAM first and is
only removed after the server answers 2xx.

- Wi-Fi drop, timeout or a 5xx (for example a cold start): the packet stays
  queued and is resent, oldest first, up to 6 per loop until the backlog is gone.
  Wi-Fi is re-joined every 15 s while it is down.
- The queue holds 360 samples (30 min at 5 s). When it is full the oldest sample
  is dropped and counted in the serial log ("dropped when full").
- Each sample keeps the time it was measured. A sample taken before NTP sync is
  back-dated from `millis()` once the clock is set, so no packet is sent with a
  made-up time.
- If NTP gets no answer (some campus and venue Wi-Fi blocks UDP port 123), the
  node reads the time from the `Date` header of the server's `/health` answer
  after 20 s and retries every 30 s, so uploads never stall waiting for NTP.
- A resend of a packet that was in fact stored is harmless: the server keeps one
  copy of an exact repeat (same node, time and sensor values) and answers
  `"status": "duplicate"`.
- A 4xx other than 401/408/429 can never succeed, so that packet is dropped and
  logged instead of blocking the queue.

Keep the two `.ino` files in sync when editing: edit the continuous sketch,
then regenerate the bandwidth-saver copy:

```bash
sed 's/^#define BANDWIDTH_SAVER 0$/#define BANDWIDTH_SAVER 1/' \
  edge_device/EdgeNode/EdgeNode.ino \
  > edge_device/EdgeNode_BandwidthSaver/EdgeNode_BandwidthSaver.ino
```

`cd backend && python export_tinyml.py` writes `model.h` into both sketch folders.

## Wi-Fi, server and device key (secrets.h)

The sketches read the Wi-Fi name and password, the server URL, the node id and
the device key from `secrets.h` in the sketch folder. It is git-ignored.

1. Copy `secrets.example.h` to `secrets.h` in the sketch folder you flash.
2. Fill in `WIFI_SSID`, `WIFI_PASSWORD`, `SERVER_URL` and `NODE_ID`.
3. Make a key: `python -c "import secrets; print(secrets.token_hex(24))"`.
   Put it in `DEVICE_KEY`, and add `30:<the same key>` to the server's
   `DEVICE_KEYS` environment variable (comma-separate several nodes).

`SERVER_URL` may be `https://...` (cloud) or `http://<laptop-IP>:8000/...`
(local demo); the sketch picks TLS or plain HTTP from the prefix. With no
`DEVICE_KEYS` set on the server (local runs), leave `DEVICE_KEY` empty.

## Pinout

| Component | Pin |
|---|---|
| MQ-2 | GPIO 34 (ADC1) |
| MQ-7 | GPIO 35 (ADC1) |
| MQ-135 | GPIO 32 (ADC1) |
| DHT22 | GPIO 4 |
| PMS7003 | UART2 RX=16, TX=17 |

GPIO 26 is no longer used.

## MQ-7 reads 0 most of the time

The ESP32 ADC (11 dB attenuation) reads 0 for anything under about 0.1-0.15 V.
In clean air an MQ-7 module with its usual 1 kOhm load resistor ("102" SMD next
to the potentiometer) outputs less than that, so the channel showed 0 and only
rose when gas (a lighter) reached it. The sensor works; the voltage is below
what the ADC can see.

* **Firmware (all three variants, 2026-12-15):** MQ-7 is read with
  `readMq7LowRange()`: 0 dB attenuation (finer at the bottom, about 0.95 V full
  scale) and calibrated `analogReadMilliVolts()`, falling back to 11 dB near the
  top. Still sent on the 10-bit-of-3.3 V scale. Flash it and MQ-7 should show
  small non-zero values in clean air.
* **Hardware (better):** replace the module's 1 kOhm load resistor with
  10 kOhm. The clean-air output rises about tenfold, well inside the range.
  Check that the highest reading (lighter held close) stays below full scale.
* **Server:** a 0 that follows another 0 or a low value is now flagged
  `below_detection` (valid, clean air for that sensor), not `failed_read`, so
  it no longer lowers sensor trust. A sudden drop from a real level to 0 is
  still `failed_read`.

## Power (the board keeps restarting at "Connecting to WiFi")

The three MQ heaters draw about 150 mA each at 5 V, the PMS7003 about 100 mA,
and the ESP32's Wi-Fi radio takes 300-500 mA peaks when it starts. Fed from one
USB port through the dev board, the 5 V line sags, the ESP32's brownout detector
resets it, and the boot banner repeats. The serial log now prints the reason
for the last restart; `BROWNOUT` confirms this.

Hardware fix (in order of effect):
1. Power the MQ modules and the PMS7003 from a separate 5 V, 2 A (or more)
   supply, not from the ESP32's 5V/VIN pin. Join its GND to the ESP32 GND.
2. Put a 470-1000 µF electrolytic capacitor (plus 0.1 µF ceramic) across 5 V and
   GND near the ESP32, and one near the MQ heaters.
3. Use a short, thick USB cable and a 5 V 2 A adapter; a laptop port gives 500 mA.
4. Do not disable the brownout detector: the board would then run on a sagging
   supply and give wrong ADC readings or corrupt flash.

MQ modules powered at 5 V can output up to 5 V on AO, above the ESP32's 3.3 V
ADC limit. Use a divider on each AO (for example 10 kΩ over 20 kΩ). The DHT22
runs on 3.3 V.

Firmware side: the sketch waits 4 s after power-up (8 s after a brownout) so the
heaters take their start-up current first, then starts Wi-Fi at reduced
transmit power (11 dBm) to keep the radio's current peaks smaller.
