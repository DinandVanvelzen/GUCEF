# ProcessMetrics

Service that collects metrics of processes, checks thresholds and publishes the values, with a REST API.

## Main classes

`ProcessMetrics`, `CProcInfo`, `MetricThreshold`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefPUBSUB.
- Used by: a program run on its own.
