"""SourceSense – the one list of source labels an operator may record."""

# Classes the current model predicts (see train_classifier.LABELS).
MODEL_LABELS = (
    "clean",
    "construction_dust",
    "humid_haze",
    "industrial_emissions",
    "regional_haze",
    "vehicle_combustion",
    "waste_burning",
)

# Labels accepted for a recording session. cooking_smoke is proposed as a new
# class: it is easy to record and is a common real-world confounder for smoke.
RECORDABLE_LABELS = MODEL_LABELS + ("cooking_smoke",)
