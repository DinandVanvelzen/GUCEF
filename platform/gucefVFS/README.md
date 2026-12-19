# gucefVFS

One tree of paths over directories, archives and remote places. Code that reads files by VFS path does not know where they are. No third party
dependency: the archive formats are plugins (`plugins/VFS`).

| Class | Role |
|---|---|
| `CVfsGlobal` | the instance of the VFS and its start and end |
| `CVFS` | mounts, files, directories, metadata and change events, on the calling thread or as a task |
| `CArchive`, `CArchiveSettings` | what a mounted thing can do, and the settings of a mount. A plugin registers a factory of its type |
| `CFileSystemArchive` | a directory of the system |
| `CIArchiveWriter` | makes archives |
| `CVFSHandle` | an open file |
| `CVfsSubArchiveHost`, `CVfsSubArchiveLease` | an archive inside of an archive |
| `CVfsRemoteArchive`, `CVfsRemoteArchiveCore`, `CIVfsRemoteBackend` | the base of the archives of remote or slow places: cached reads, fetches in the background, offline use |
| `CVfsFetchScheduler`, `CVfsBlockCache`, `CVfsRemoteMetadataCache` | the bounded background jobs and the caches of those |
| `CVfsThreadPolicy`, `CVfsThreadPolicyScope` | whether a thread may wait for a remote place, for user interfaces and render loops |
| `CVfsUriResourceAccessor`, `CVfsFileSystemAccess` | the VFS as an accessor of URIs and as the file access of gucefCORE |

A synchronous call does its work on the calling thread. The asynchronous form of a call is a task of the task manager with a `CFutureResult`; a remote
archive tells in the result that content is not there yet, and an event tells when it is.
