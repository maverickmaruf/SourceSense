"""SourceSense – Pydantic schemas for sensor readings."""
from datetime import datetime, timezone
from typing import Optional
from pydantic import BaseModel, Field, field_validator, field_serializer


class SensorPayload(BaseModel):
    """Incoming JSON payload from a hardware node. Column names match CSV schema exactly."""
    node_id: int
    Timestamp: datetime
    # None (JSON null) means the sensor gave no valid value for this sample
    # (DHT22 read failed, PMS7003 frame stale). Firmware sends null instead of
    # a made-up number so placeholder values are never stored as real data.
    Temperature_C: Optional[float] = None
    Humidity_Percent: Optional[float] = None
    PM1_0: Optional[float] = Field(default=None, alias="PM1.0")
    PM2_5: Optional[float] = Field(default=None, alias="PM2.5")
    PM10: Optional[float] = None
    MQ2: float
    MQ4: Optional[float] = None
    MQ6: Optional[float] = None
    MQ7: float
    MQ8: Optional[float] = None
    MQ131: Optional[float] = None
    MQ135: float
    battery_level: Optional[float] = None
    is_solar_charging: Optional[bool] = None
    # Upload policy of the device: "continuous" (every sample) or
    # "bandwidth_saver" (on AQI > 100, else a 2 min heartbeat). Optional.
    upload_mode: Optional[str] = Field(default=None, pattern="^(continuous|bandwidth_saver)$")

    model_config = {"populate_by_name": True}

    @field_validator("Timestamp")
    @classmethod
    def to_naive_utc(cls, ts: datetime) -> datetime:
        """Store timestamps as naive UTC, matching the DateTime(timezone=False)
        columns. Offset-aware input (e.g. "...Z" from the simulator) used to be
        rejected by PostgreSQL/asyncpg, so every reading failed on Postgres."""
        if ts.tzinfo is not None:
            ts = ts.astimezone(timezone.utc).replace(tzinfo=None)
        return ts


class ReadingOut(BaseModel):
    """Response schema for a reading record."""
    id: int
    node_id: int
    timestamp: datetime
    temperature_c: Optional[float]
    humidity_percent: Optional[float]
    pm1_0_raw: Optional[float]
    pm2_5_raw: Optional[float]
    pm10_raw: Optional[float]
    pm2_5_corrected: Optional[float]
    pm10_corrected: Optional[float]
    humidity_used: Optional[float]
    mq2: Optional[float]
    mq4: Optional[float]
    mq6: Optional[float]
    mq7: Optional[float]
    mq8: Optional[float]
    mq131: Optional[float]
    mq135: Optional[float]
    aqi: Optional[int]
    aqi_category: Optional[str]
    aqi_pm25_subindex: Optional[int]
    aqi_pm10_subindex: Optional[int]
    classifier_label: Optional[str]
    classifier_confidence: Optional[float]
    relay_state: bool
    action_reason: Optional[str] = None
    action_type: Optional[str] = None
    action_plan: Optional[dict] = None
    intensity: Optional[float] = None
    duration_min: Optional[int] = None
    quality_flags: dict
    is_synthetic: bool = False
    sensor_trust_score: float = 100.0
    forecast_10m: Optional[float] = None
    forecast_20m: Optional[float] = None
    forecast_30m: Optional[float] = None
    forecast_aqi_10m: Optional[int] = None
    forecast_aqi_20m: Optional[int] = None
    forecast_aqi_30m: Optional[int] = None
    battery_level: Optional[float] = None
    is_solar_charging: Optional[bool] = None
    power_consumption_w: Optional[float] = None
    created_at: datetime

    model_config = {"from_attributes": True}

    @field_serializer('timestamp', 'created_at')
    def serialize_dt(self, dt: datetime, _info):
        if dt.tzinfo is None:
            return dt.isoformat() + "Z"
        return dt.isoformat()


class IngestionResponse(BaseModel):
    """Response returned after a POST /api/v1/readings call."""
    status: str
    reading_id: int
    quality_flags: dict
    validation_summary: dict
    aqi: Optional[int]
    aqi_category: Optional[str]
    classifier_label: Optional[str]
    classifier_confidence: Optional[float]
    relay_state: bool
    relay_action: Optional[str]  # "ON" | "OFF" | None  (cloud dispatch, not hardware)
    action_type: Optional[str] = None
    action_reason: Optional[str] = None
    is_synthetic: bool = False
    sensor_trust_score: float = 100.0
    forecast_10m: Optional[float] = None
    forecast_20m: Optional[float] = None
    forecast_30m: Optional[float] = None
