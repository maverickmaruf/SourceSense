# Reference data for the source classifier

The classifier has no labelled field recordings from the SourceSense node yet.
Its training rows are built from the public data below (see
`app/ml/train_classifier.py` for exactly how). Rebuild the fetched files with
`python -m app.ml.reference_data.fetch_reference_data --dhaka --uci`.

## 1. Dhaka hourly PM2.5: `dhaka_us_embassy_pm25_hourly.csv.gz`

- **What:** 48,759 hourly PM2.5 values (µg/m³, local time UTC+6) from the
  beta-attenuation monitor at the US Embassy, Dhaka (23.796 N, 90.425 E),
  January 2019 to 24 March 2025 (the feed ended then).
- **Source:** US Department of State air quality monitoring program via
  AirNow, as archived by OpenAQ: `s3://openaq-data-archive/records/csv.gz/locationid=8415/`
  (public bucket, https://openaq-data-archive.s3.amazonaws.com).
- **License:** US Government data, public domain; OpenAQ archive published
  under CC BY 4.0. Credit: "US Department of State / AirNow, via OpenAQ".
- **Use:** PM2.5 of every clean, regional-haze and humid-haze row, and the
  background PM of every polluting row, is one of these real hours.
  Training uses 2019-2022, the held-out test uses 2023-2025.
- **QC in code:** values <= 0 and >= 985 (instrument fault codes) are dropped.
- Validity of this monitor for Dhaka is discussed in Sarwar et al. (2023),
  Atmospheric Environment 296, 119587, doi:10.1016/j.atmosenv.2023.119587.

## 2. Dhaka PM2.5/PM10 by season: `dhaka_doe_cams_seasonal_2018_2023.csv`

- **What:** seasonal mean PM2.5, PM10 and PM2.5/PM10 (from hourly values) at
  three Dhaka Continuous Air Monitoring Stations: Agargaon, BARC Farmgate,
  Darus-Salam. Winter = Nov-Jan, summer = Feb-Apr, wet = May-Oct.
- **Source:** Department of Environment, Government of Bangladesh,
  *Ambient Air Quality in Bangladesh (2018-2023)*, 2025, Table 4-3 (p. 33).
  https://objectstorage.ap-dcc-gazipur-1.oraclecloud15.com/n/axvjbnqprylg/b/V2Ministry/o/office-doe/2024/12/014a6e225cf849098389d835538afdc9.pdf
- **License:** the report permits reproduction for educational or other
  non-commercial purposes with full acknowledgement of the source.
- **Use:** the PM10/PM2.5 ratio of each row's background (1.32 to 2.0).

## 3. Gas-sensor response law: `uci_air_quality_summary.json`

- **What:** statistics computed from the UCI Air Quality data set (9,358 hourly
  rows, Italian city, 2004-2005): a road-level metal-oxide sensor array
  co-located with a certified reference analyzer. The raw data is not copied
  here; the JSON holds the numbers we use and the SHA-256 of the original zip.
- **Source:** S. De Vito et al., "On field calibration of an electronic nose
  for benzene estimation in an urban pollution monitoring scenario",
  Sensors and Actuators B 129(2), 2008. https://archive.ics.uci.edu/dataset/360/air+quality
- **License:** UCI lists the data set under CC BY 4.0; its description also
  says it is for research use only and excludes commercial use. SourceSense
  uses only derived statistics for a non-commercial competition prototype.
- **Use:** the tin-oxide CO sensor response scales as CO^0.22 (r = 0.85,
  log-log) against the reference analyzer. Applied to CO rises of 5x to 300x
  over background, this sets how much the MQ-7 reading rises in
  vehicle_combustion rows (x1.4 to x3.5).

## What is not from public data

- MQ-2 / MQ-7 / MQ-135 background readings (10-bit ADC). There is no public
  data set of these modules labelled by pollution source. The ranges cover
  typical warm-sensor baselines, including what node 30 reported in Dhaka on
  2026-12-09.
- Gas multipliers for smoke, VOCs and industrial plumes, and the size of each
  local source's PM increment: engineering assumptions.
- PMS7003 coarse-particle under-count (observed PM10/PM2.5 = 1 + k (true - 1),
  k 0.3-1.0), motivated by Kuula et al., Atmos. Meas. Tech. 13, 2413-2423
  (2020), and node 30 reading 1.15 in winter haze where the DoE reference
  ratio is 1.3 to 1.7.

No accuracy here is a field accuracy. The model card reports accuracy on
held-out generated rows, and the node's labelled recording sessions
(`app/ml/train_real.py`) are the way to a real one.
