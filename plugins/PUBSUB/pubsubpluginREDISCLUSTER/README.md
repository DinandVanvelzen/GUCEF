# pubsubpluginREDISCLUSTER

gucefPUBSUB backend `ClusteredRedis`: Redis Cluster, using hiredis and redis-plus-plus.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefPUBSUB, hiredis, redis-plus-plus.
- Loaded at run time through the plugin system by the application that wants it.
