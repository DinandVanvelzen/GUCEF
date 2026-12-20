# MsmqMetrics

Windows service that collects MSMQ queue statistics and reports them as metrics, with a REST API.

## Main classes

`MsmqMetrics`, `MsmqQueue`.

## Dependencies and users

- Built as: executable for mswin.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefVFS, gucefWEB, Mqrt.lib.
- Used by: a program run on its own.
