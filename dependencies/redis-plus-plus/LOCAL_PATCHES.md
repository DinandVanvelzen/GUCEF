Local patches of redis-plus-plus in GUCEF
========================================

The vendored redis-plus-plus (1.3.9) differs from upstream in these places, each marked with a `DV edit: add minid
variant` comment. Together they add one function.

1. **XADD with MINID trimming** (`src/sw/redis++/command.h` `cmd::dvcustom_xadd_minid_range()`,
   `src/sw/redis++/queued_redis.h` `QueuedRedis::dvcustom_xadd_minid()`, `src/sw/redis++/redis_cluster.h` and
   `src/sw/redis++/redis_cluster.hpp` `RedisCluster::dvcustom_xadd_minid()`): upstream offers `xadd` with `MAXLEN`
   trimming only. The added function sends `XADD key MINID [~] minid id field value ...`, which trims the stream of the
   entries with an ID below `minid` (approximately with `~`, the default). The class `Redis` (single node) has no such
   function.

Users: `plugins/PUBSUB/pubsubpluginREDISCLUSTER` (`CRedisClusterPubSubClientTopic`, which passes its `maxAgeTimestamp` as `minid`, on the
pipeline and on the cluster).
