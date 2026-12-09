// Copy this file to secrets.h (same folder) and fill in your values.
// secrets.h is git-ignored, so your Wi-Fi password and device key stay private.
#pragma once

#define WIFI_SSID     "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"

// Cloud:  "https://<your-app>.onrender.com/api/v1/readings"
// Laptop: "http://<laptop-LAN-IP>:8000/api/v1/readings"
#define SERVER_URL    "http://192.168.1.10:8000/api/v1/readings"

#define NODE_ID       90   // data-collection node; do not use 30 (the main physical node)

// Must match an entry "90:<key>" in the server's DEVICE_KEYS variable.
// Make one with:  python -c "import secrets; print(secrets.token_hex(24))"
// Leave empty ("") only for a local server that has no DEVICE_KEYS set.
#define DEVICE_KEY    ""
