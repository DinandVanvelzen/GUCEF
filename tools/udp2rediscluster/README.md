# udp2rediscluster

Service that writes received UDP packets to streams of a Redis cluster, with a REST API.

## Main classes

`Udp2RedisCluster`, `Udp2RedisClusterChannel`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefWEB, gucefCOM, gucefCOMCORE, gucefCORE, gucefMT, hiredis, redis-plus-plus.
- Used by: a program run on its own.
