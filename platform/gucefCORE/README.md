# gucefCORE

The base of all GUCEF libraries: the abstraction of the operating system and the solutions that every module uses. It depends on gucefMT and on no third party
library.

| Area | Main classes and headers |
|---|---|
| start and globals | `CCoreGlobal`, `CGUCEFApplication`, `CSingleInstance`, `CServiceLifecycle` |
| strings and values | `CString` (UTF-8), `CUtf16String`, `CVariant`, `CDecimal`, `CInt128`, `CBigInteger`, `dvcppstringutils.h` |
| time | `CDateTime`, `CTimestamp`, `CTimeZoneRules`, `CCronSchedule`, `CStopwatch` |
| files and streams | `CIOAccess` and its implementations, `CDynamicBuffer`, `CMemoryMappedFile`, `CRollingFileAccess`, `dvcppfileutils.h`, directory watchers |
| data trees | `CDataNode`, the data store codecs (`CDStoreCodec`, INI and a binary form are built in, others are plugins), JSON schemas |
| tables | `CIDataTable`, `CDataTableSchema`, `CDataTableQuery`, `CDataTableBatch`, the table codecs (CSV is built in, others are plugins) |
| codecs and cryptography | `CCodecRegistry`, `CSha256`, `CAes`, `CPbkdf2HmacSha256`, `CSecureBuffer`; the codecs of the system where it has them |
| events | `CNotifier`, `CObserver`, `CEvent` and functors as handlers, `CPulseGenerator` and `CTimer` that drive an application |
| tasks | `CTaskManager`, `CThreadPool`, `CTaskConsumer`, `CFutureResult` |
| jobs | `CJobScheduler` with triggers, lanes, throttling, retries and a stored state |
| plugins | `CPluginControl`, `CPluginGroup`, `CPluginMetaData` |
| configuration | `CConfigStore`, `CIConfigurable`, `CGloballyConfigurable` |
| logging | `gucefCORE_Logging.h`, `CLogManager`, the loggers and their formatters |
| processes and services | `CProcess`, `ProcessArguments.h`, `DVCPPOSWRAP.h`, `CSystemServiceControl` |
| building blocks | factories (`CTAbstractFactory`, `CTFactory`), registries, reference counted pointers (`CTSharedPtr`, `CTBasicSharedPtr`, `CTWeakPtr`), object pools |

Code of one operating system is in the directories `mswin`, `linux`, `osx` and `android` below `src` and, where it has headers, below `include`.

The C interface is in `include/c_api`.
