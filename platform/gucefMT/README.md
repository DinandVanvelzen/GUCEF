# gucefMT

Threads, locks and the exchange of data between threads. The lowest module of the platform: it depends on no other library.

| Header | Role |
|---|---|
| `dvmtoswrap.h`, `gucefMT_ThreadName.h` | threads, sleeping and the precision timer of the system behind one interface |
| `CActiveObject` | an object with a thread of its own. Work of applications goes through the task manager of gucefCORE instead |
| `CMutex`, `CReadWriteLock`, `CSemaphore`, `CCondition` | the locks; `CNoLock` is the one that does nothing, for templates |
| `CScopeMutex`, `CScopeReaderLock`, `CScopeWriterLock`, `CObjectScopeLock` | locks that are held for a scope of code |
| `CTAtomic` | atomic integers, booleans, enumerations and pointers with memory orders. The backend follows the compiler (`gucefMT_atomic_config.h`), down to C++98 |
| `CTSpscQueue` | a queue for one producer and one consumer that never locks and never allocates after its construction |
| `CTBoundedQueue` | a queue of a fixed size for any number of both, with a lock |
| `CTSlotDataExchange` | values from one writer to one or more readers: every value in order, or the newest one only |
| `CTMailBox`, `CMailboxForCloneables` | messages with their data for another thread |
| `CRealtimeSchedulingScope` | real time scheduling of the calling thread for a scope of code |
