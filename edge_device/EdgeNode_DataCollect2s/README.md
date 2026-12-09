# Data collection node (2 s, temporary)

Same sensors, payload and store-and-forward queue as `../EdgeNode`, but it
samples and uploads **every 2 seconds**, always (no bandwidth-saver rule). Use it
to record labelled training data. It posts as its own node, **id 90**, so node 30
(the main physical node) is not touched.

## What differs from EdgeNode
- `SAMPLE_INTERVAL = 2000` ms on a fixed schedule (a slow upload does not drift it).
- The HTTPS connection is kept open between posts (keep-alive). A new TLS
  handshake per sample would take longer than 2 s on an ESP32.
- ADC averaging is shorter (0.12 s per sample instead of 0.3 s).
- Queue holds 450 samples (15 min at 2 s); the oldest is dropped when full.
- Failed sensors still go out as `null`, never as made-up numbers.

## Setup
1. Copy `secrets.example.h` to `secrets.h` (git-ignored) and set `WIFI_SSID`,
   `WIFI_PASSWORD`, `SERVER_URL` and `DEVICE_KEY`. Leave `NODE_ID` at **90**.
2. Device key: if the server has `DEVICE_KEYS` set, add `90:<key>` to it (or save a key for node 90 on the
   dashboard Settings page) and put the same key in `DEVICE_KEY`.
   Make one with `python -c "import secrets; print(secrets.token_hex(24))"`.
3. Arduino IDE: board **ESP32 Dev Module**, libraries `DHT sensor library` (+ Adafruit Unified Sensor).
   Open `EdgeNode_DataCollect2s.ino` (keep `model.h` and `secrets.h` in the same folder), upload at 115200 baud.
4. Serial Monitor shows `[Node ID: 90] POST ... -> 201` for each sample.

## On the dashboard
The first packet creates the node **"Data collection node (temporary)"**. Pick it in the node picker.
It counts as a physical node, so the Overview **Record labelled session** card works for it.

## Deleting it afterwards
Nodes page, **Remove**. This deactivates the node (it disappears from the picker and map);
its stored readings and label sessions stay in the database, so exported training data is not lost.
Switch the board off first: a node that keeps posting after removal still stores rows.

## Cost of 2 s
About 43,000 readings per day. On the free Render Postgres plan, collect for a few days at most and export
(`/api/v1/classifier/dataset.csv`) before removing it.
