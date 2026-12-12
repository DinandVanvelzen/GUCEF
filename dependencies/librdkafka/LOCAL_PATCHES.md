Local patches of librdkafka in GUCEF
====================================

The vendored librdkafka (2.3.0) differs from upstream in these places, each marked with a `GUCEF local patch` comment:

1. **Exported API on GCC and Clang** (`src/rdkafka.h` and `src-cpp/rdkafkacpp.h`, definition of `RD_EXPORT`): upstream
   defines `RD_EXPORT` empty outside Windows and relies on the default symbol visibility. GUCEF compiles with
   `-fvisibility=hidden` (`projects/CMake/GUCEFBuildSetup.cmake`), which left the shared `RdKafka` library without any
   exported `rd_kafka_*` or `RdKafka::` symbols, so consumers such as `udp2kafka` failed to link. On GCC and Clang
   `RD_EXPORT` is `__attribute__((visibility("default")))` unless `LIBRDKAFKA_STATICLIB` is defined. The Windows
   `dllexport`/`dllimport` definitions are those of upstream.
