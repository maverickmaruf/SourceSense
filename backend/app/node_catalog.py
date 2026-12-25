"""SourceSense – names and places of the special nodes.

The network is laid out in and around Dhaka, Bangladesh. These constants are shared by the database seed, the ingest route and
the city simulator so a node is named the same way everywhere.
"""

# Real ESP32 hardware. Id 30 is what the firmware sends (NODE_ID in secrets.h).
PHYSICAL_NODE_ID = 30
PHYSICAL_NODE_NAME = "Live ESP32 node (physical) · Dhaka"
PHYSICAL_NODE_LAT = 23.8103
PHYSICAL_NODE_LON = 90.4125
PHYSICAL_NODE_DESCRIPTION = "Physical ESP32 hardware: PMS7003, DHT22, MQ-2, MQ-7, MQ-135. Uploads every 5 s."

# Temporary ESP32 for recording training data every 2 s (edge_device/EdgeNode_DataCollect2s).
# Created by its first upload; the user deletes it from the Nodes page afterwards.
# "Physical" and "hardware" in the description make every page treat it as real hardware.
DATA_COLLECTION_NODE_ID = 90
DATA_COLLECTION_NODE_NAME = "Data collection node (temporary)"
DATA_COLLECTION_NODE_DESCRIPTION = "Physical ESP32 hardware for recording labelled training data. Uploads every 2 s. Temporary: delete when collection is done."

# Simulated node that cycles through every pollution class for a quick demo.
JUDGE_NODE_NAME = "Judge demo node (simulated) · Dhaka"
JUDGE_NODE_LAT = 23.8105
JUDGE_NODE_LON = 90.4130
JUDGE_NODE_DESCRIPTION = "Simulated demonstrator: cycles through each pollution source and its cloud action every 10 s, without the 5 min wait."

# Earlier names, renamed in place on startup so their history is kept.
LEGACY_PHYSICAL_NAMES = ("Live ESP32 node (physical) · IIT Bombay", "00 - AI Edge Test Node")
LEGACY_JUDGE_NAMES = ("Judge demo node (simulated) · IIT Main Gate", "01 - Judge View Node (Sim)", "00 - Judge View Node")

# Map centre for the dashboard and new nodes: central Dhaka.
NETWORK_CENTER_LAT = 23.8103
NETWORK_CENTER_LON = 90.4125
