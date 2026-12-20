# udp2redis

Service that writes received UDP packets to Redis streams, with a REST API.

## Main classes

`Udp2Redis`, `Udp2RedisChannel`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefWEB, gucefCOM, gucefCOMCORE, gucefCORE, gucefMT, hiredis.
- Used by: a program run on its own.
