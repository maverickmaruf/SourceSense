"""SourceSense – names and places of the special nodes.

The network is laid out in Powai, Mumbai (around IIT Bombay, the InnovateX
venue). These constants are shared by the database seed, the ingest route and
the city simulator so a node is named the same way everywhere.
"""

# Real ESP32 hardware. Id 30 is what the firmware sends (NODE_ID in secrets.h).
PHYSICAL_NODE_ID = 30
PHYSICAL_NODE_NAME = "Live ESP32 node (physical) · IIT Bombay"
PHYSICAL_NODE_LAT = 19.1334
PHYSICAL_NODE_LON = 72.9133
PHYSICAL_NODE_DESCRIPTION = "Physical ESP32 hardware: PMS7003, DHT22, MQ-2, MQ-7, MQ-135. Uploads every 5 s."

# Simulated node that cycles through every pollution class for a quick demo.
JUDGE_NODE_NAME = "Judge demo node (simulated) · IIT Main Gate"
JUDGE_NODE_LAT = 19.1257
JUDGE_NODE_LON = 72.9172
JUDGE_NODE_DESCRIPTION = "Simulated demonstrator: cycles through each pollution source and its cloud action every 10 s."

# Earlier names, renamed in place on startup so their history is kept.
LEGACY_PHYSICAL_NAMES = ("00 - AI Edge Test Node",)
LEGACY_JUDGE_NAMES = ("01 - Judge View Node (Sim)", "00 - Judge View Node")

# Map centre for the dashboard and new nodes: Powai.
NETWORK_CENTER_LAT = 19.1197
NETWORK_CENTER_LON = 72.9081
