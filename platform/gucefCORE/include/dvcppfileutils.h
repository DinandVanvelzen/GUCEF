/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#define GUCEF_CORE_DVCPPFILEUTILS_H

/*-------------------------------------------------------------------------*/

/*
 *      The utilities are meant to be cross-platform replacements for
 *      O/S dependent file utilities. Compile time build switches are used
 *      to direct these functions to the O/S native versions of the function.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include  <time.h>
#include  <stdio.h>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"     /* often used gucef macros */
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"     /* simple types used */
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_IFILESYSTEMITERATOR_H
#include "gucefCORE_IFileSystemIterator.h"
#define GUCEF_CORE_IFILESYSTEMITERATOR_H
#endif /* GUCEF_CORE_IFILESYSTEMITERATOR_H ? */

#undef MoveFile
#undef CopyFile
#undef DeleteFile

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

class CDynamicBuffer;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Function which resolves an Operating System 'special' directory to a path
 *  The path is written into resolvedPath. If an error occurs false is returned.
 */
GUCEF_CORE_PUBLIC_CPP bool
TryResolveSpecialDir( TSpecialDirs dir, CString& resolvedPath );

/*-------------------------------------------------------------------------*/

typedef GUCEF::set< TSpecialDirs > TSpecialDirSet;

/**
 *  The special directories TryResolveSpecialDir() can resolve on this platform, so callers do not have to try every id.
 *  Whether a directory exists is not checked.
 */
GUCEF_CORE_PUBLIC_CPP bool
ListAvailableSpecialDirs( TSpecialDirSet& specialDirs );

/*-------------------------------------------------------------------------*/

/** A stable name of a special directory id, for example "SPECIALDIR_HOME_DIR", for logs and configuration */
GUCEF_CORE_PUBLIC_CPP const char*
SpecialDirToString( TSpecialDirs dir );

/*-------------------------------------------------------------------------*/

/**
 *  Returns the modification time of the indicated resource
 */
GUCEF_CORE_PUBLIC_CPP CDateTime
GetFileModificationTime( const CString& path );

/*-------------------------------------------------------------------------*/

/**
 *  Returns the creation time of the indicated resource
 */
GUCEF_CORE_PUBLIC_CPP CDateTime
GetFileCreationTime( const CString& path );

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to set various file meta-data using the file system
 *  The implementation will apply the meta-data 'best effort' based on the constraints of the actual underlying storage
 *  and return true if within the constraints of the file system the meta-data was applied successfully.
 */
GUCEF_CORE_PUBLIC_CPP bool
SetFileMetaData( const CString& filePath           ,
                 const CResourceMetaData& metaData );

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to obtain various file meta-data from the file system
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFileMetaData( const CString& filePath     ,
                 CResourceMetaData& metaData );

/*-------------------------------------------------------------------------*/

/**
 *  fopen() for a file name held in a CString, which is UTF-8. On MS Windows fopen() reads a name in the ANSI
 *  code page, so the name is opened through the wide character API there. A name that is not valid UTF-8 is
 *  taken to be in the ANSI code page.
 */
GUCEF_CORE_PUBLIC_CPP FILE*
OpenFileStream( const CString& filename, const char* mode );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
FileExists( const CString& filename );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
DeleteFile( const CString& filename );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
MoveFile( const CString& oldPath ,
          const CString& newPath ,
          const bool overwrite   );

/*-------------------------------------------------------------------------*/

/**
 *  Moves a file in one atomic step or not at all: a rename within one file system (rename() on POSIX, MoveFileExW
 *  without MOVEFILE_COPY_ALLOWED on Windows), never a copy and a delete, so a failure leaves the target as it was and a
 *  reader of the target sees the old file or the new one, whole. Without overwrite an existing target makes it fail,
 *  also one that another thread or process makes at the same moment: the rename itself refuses to replace (MoveFileExW
 *  without MOVEFILE_REPLACE_EXISTING, renameat2() with RENAME_NOREPLACE on Linux, renamex_np() with RENAME_EXCL on macOS,
 *  a hard link and an unlink where the file system has no such rename); only a file system without hard links that also
 *  lacks those falls back to a check and a rename. On POSIX a reader holding the old file keeps reading
 *  it; on Windows the move is refused while another handle holds the target open without FILE_SHARE_DELETE (callers
 *  retry). On POSIX a replaced target passes on its permissions: the moved file gets the mode both files have in
 *  common, set before the rename. Regular files only; false on platforms without an atomic rename.
 */
GUCEF_CORE_PUBLIC_CPP bool
MoveFileAtomically( const CString& oldPath ,
                    const CString& newPath ,
                    const bool overwrite   );

/*-------------------------------------------------------------------------*/

/** Copies a file; an existing destination is only replaced with 'overwrite'. False when the source cannot be read
 *  or when both paths are one file, also through a link: the file stays as it is */
GUCEF_CORE_PUBLIC_CPP bool
CopyFile( const CString& sourcePath      ,
          const CString& destinationPath ,
          const bool overwrite           );

/*-------------------------------------------------------------------------*/

/**
 *  Durably replaces the content of a file: the data is written to a temporary file in the same
 *  directory, synced to storage and then moved over the target with MoveFileAtomically. Readers (and
 *  a crash at any point) see either the complete old content or the complete new content, never a
 *  partial file. If anything fails the original file is left untouched and the temporary file is
 *  removed. On POSIX the file keeps the permissions of the file it replaces (never wider, also not
 *  the temporary file while it is written); a new file gets 0666 less the umask.
 */
GUCEF_CORE_PUBLIC_CPP bool
WriteFileAtomically( const CString& path         ,
                     const void* data            ,
                     UInt32 dataSizeInBytes      );

GUCEF_CORE_PUBLIC_CPP bool
WriteFileAtomically( const CString& path          ,
                     const CDynamicBuffer& buffer );

/**
 *  WriteFileAtomically() that only replaces an existing file with 'overwrite'. Without it an existing file makes it fail,
 *  also one that another writer makes while the data is written: of writers that race for one new name exactly one
 *  succeeds (see MoveFileAtomically()) and the others leave no temporary file behind.
 */
GUCEF_CORE_PUBLIC_CPP bool
WriteFileAtomically( const CString& path         ,
                     const void* data            ,
                     UInt32 dataSizeInBytes      ,
                     const bool overwrite        );

GUCEF_CORE_PUBLIC_CPP bool
WriteFileAtomically( const CString& path          ,
                     const CDynamicBuffer& buffer ,
                     const bool overwrite         );

/*-------------------------------------------------------------------------*/

/**
 *  Restricts a file or a directory to the user that runs the process, for keys and credentials.
 *  Linux and Android: mode 0600 for a file, 0700 for a directory. Windows: a protected ACL (no inheritance from the
 *  parent) with full control for the current user only; a directory passes that on to what is created in it.
 *  False when the path does not exist or the restriction could not be applied.
 */
GUCEF_CORE_PUBLIC_CPP bool
SetOwnerOnlyAccess( const CString& path );

/*-------------------------------------------------------------------------*/

/**
 *  Makes a new file that only the user that runs the process can access, and writes 'data' to it. The restriction
 *  is part of the creation, so the file is never more open than that, whatever the umask:
 *  POSIX: open() with O_CREAT | O_EXCL | O_NOFOLLOW and mode 0600, then fchmod() to exactly 0600;
 *  Windows: CreateFileW() with CREATE_NEW and a protected DACL that grants the current user alone.
 *  Nothing that exists at the path is used: a file, a directory or a symbolic link, also one that points nowhere,
 *  makes it fail. That is what keeps a file planted beforehand from being trusted or written through.
 *  A file that was made but could not be written whole is deleted again.
 *  @param problem  why it failed, for a log line
 */
GUCEF_CORE_PUBLIC_CPP bool
CreateOwnerOnlyFile( const CString& path      ,
                     const void* data         ,
                     UInt32 dataSizeInBytes   ,
                     CString& problem         );

/*-------------------------------------------------------------------------*/

/**
 *  Reads a file that holds a secret, after checking that nobody but its owner can have put it there or read it:
 *  POSIX: opened with O_NOFOLLOW (a symbolic link is refused, never followed), a regular file, owned by the effective
 *  user of the process, without any permission for the group or others; a FIFO or a device is refused without
 *  blocking. Windows: no reparse point, owned by the current user, and no access granted to anyone but the current
 *  user, LocalSystem and the Administrators group. At most 1 MiB is read.
 *  @param isMissing    when given: set to whether the path does not exist at all, so that the caller can make it
 *  @param problem      why it failed, for a log line
 */
GUCEF_CORE_PUBLIC_CPP bool
ReadOwnerOnlyFile( const CString& path      ,
                   CDynamicBuffer& content  ,
                   CString& problem         ,
                   bool* isMissing = GUCEF_NULL );

/*-------------------------------------------------------------------------*/

/**
 *  Makes a new file that only the user that runs the process can access, as CreateOwnerOnlyFile() does (nothing that
 *  exists at the path is used, a symbolic link included), and gives the open file to the caller instead of closing it:
 *  a C runtime file descriptor opened for writing in binary mode, for CFileAccess::OpenFromFileDescriptor( fd, "wb" ).
 *  Writing through it, never through the path again, is what keeps something that is put at the path after the
 *  creation from being written to. POSIX: open() with O_CREAT | O_EXCL | O_NOFOLLOW, mode exactly 0600; Windows:
 *  CreateFileW() with CREATE_NEW and a protected DACL of the current user, the handle given to _open_osfhandle().
 *  @return the descriptor, or -1 with the reason in 'problem'; the caller closes it (or lets CFileAccess own it)
 */
GUCEF_CORE_PUBLIC_CPP int
OpenNewOwnerOnlyFile( const CString& path ,
                      CString& problem    );

/*-------------------------------------------------------------------------*/

/**
 *  Makes a new directory that only the user that runs the process can access. Nothing that exists at the path is
 *  used: an existing directory (whoever made it), a file or a symbolic link makes it fail, so a directory planted
 *  beforehand at a predictable path is never trusted. The parent must exist. POSIX: mkdir() with mode 0700, then the
 *  result is checked with lstat() (a directory of the effective user) and set to exactly 0700; Windows:
 *  CreateDirectoryW() with a protected DACL of the current user that is passed on to what is made in it.
 */
GUCEF_CORE_PUBLIC_CPP bool
CreateOwnerOnlyDirectory( const CString& path ,
                          CString& problem    );

/*-------------------------------------------------------------------------*/

/**
 *  Makes the entries of a directory durable: a rename into it, a file made or removed in it survives a power loss
 *  only once the directory itself is on storage (POSIX). Call it after MoveFileAtomically(), a creation or a removal
 *  whose outcome must outlive a crash. POSIX: fsync() of the directory; false when it cannot be opened or synced.
 *  Windows: the directory is opened with FILE_FLAG_BACKUP_SEMANTICS and flushed with FlushFileBuffers(); NTFS logs
 *  its directory changes and MoveFileAtomically() moves with MOVEFILE_WRITE_THROUGH, so a file system that refuses the
 *  flush of a directory is no failure (true); false only when the path is not a directory.
 *  An empty path is the working directory.
 */
GUCEF_CORE_PUBLIC_CPP bool
SyncDirectory( const CString& dirPath );

/*-------------------------------------------------------------------------*/

/**
 *  Makes an open file private to this process: a process this process starts does not inherit it. A child process
 *  that inherited a file keeps it open (and a socket, a port) after this process closed it. POSIX: the descriptor is
 *  marked close-on-exec; Windows: the handle is marked not inheritable.
 *  @return whether the file is now not inherited
 */
GUCEF_CORE_PUBLIC_CPP bool
SetFileNotInheritable( FILE* file );

/*-------------------------------------------------------------------------*/

/**
 *  Whether the path itself is a symbolic link, which is not followed: a link to a directory is a link and no directory
 *  here. POSIX: lstat(); Windows: a reparse point whose tag is that of a symbolic link or of a junction.
 *  False when the path does not exist.
 */
GUCEF_CORE_PUBLIC_CPP bool
IsSymbolicLink( const CString& path );

/*-------------------------------------------------------------------------*/

/**
 *  The text a symbolic link holds as its target, as it was made: a relative target stays relative to the directory of the
 *  link and is not resolved or checked for existence. POSIX: readlink(); Windows: the print name (or the substitute name
 *  without its \??\ prefix) of the reparse point of the link.
 *  @return false when the path is not a symbolic link or cannot be read, and then the target is empty
 */
GUCEF_CORE_PUBLIC_CPP bool
ReadLink( const CString& linkPath ,
          CString& target         );

/*-------------------------------------------------------------------------*/

/**
 *  The absolute path of what a path names with every symbolic link in it followed, also the links of the directories on the
 *  way, and without "." and ".." elements: the file or directory that is opened through the path at this moment. Two paths
 *  that name the same file give the same result; a path whose link was made to point elsewhere gives another one.
 *  POSIX: realpath(); Windows: GetFinalPathNameByHandleW() of the opened path, without its \\?\ prefix.
 *  @return false when the path does not exist or cannot be resolved, and then resolvedPath is empty
 */
GUCEF_CORE_PUBLIC_CPP bool
ResolveRealPath( const CString& path    ,
                 CString& resolvedPath  );

/*-------------------------------------------------------------------------*/

/**
 *  Makes a symbolic link at linkPath that holds target as its target text (relative to the directory of the link when it is
 *  relative). Nothing that exists at linkPath is replaced, a link that points nowhere included: that fails. The
 *  target need not exist. POSIX: symlink(); Windows: CreateSymbolicLinkW() with the flag for a directory when
 *  targetIsDirectory, and with the flag that allows it without the privilege for it where the system has that (developer
 *  mode); the separators of the target become backslashes there. Otherwise a system without the right to make links
 *  fails.
 */
GUCEF_CORE_PUBLIC_CPP bool
CreateSymbolicLink( const CString& linkPath ,
                    const CString& target   ,
                    bool targetIsDirectory  );

/*-------------------------------------------------------------------------*/

/**
 *  Removes a symbolic link and only the link: what it points to stays, also for a link to a directory. False when the
 *  path is not a symbolic link or it cannot be removed. POSIX: unlink(); Windows: RemoveDirectoryW() for a link to a
 *  directory, DeleteFileW() for a link to a file.
 */
GUCEF_CORE_PUBLIC_CPP bool
DeleteLink( const CString& linkPath );

/*-------------------------------------------------------------------------*/

/**
 *  Tells whether a path is on a file system that keeps its files in memory, so that what is written there never
 *  reaches a disk (unless the system swaps). Linux and Android: tmpfs or ramfs (statfs()); macOS: tmpfs. Windows has no
 *  such file system of its own and a RAM disk driver cannot be told from a disk.
 *  @return whether the platform could tell; 'memoryBacked' is the answer when it could, false otherwise
 */
GUCEF_CORE_PUBLIC_CPP bool
IsOnMemoryBackedFileSystem( const CString& path ,
                            bool& memoryBacked  );

/*-------------------------------------------------------------------------*/

/**
 *  The free space of the storage volume that a native path is on, in bytes that the process may use (what is
 *  free for an ordinary user: the reserved blocks of a file system are not counted). The path need not exist: the
 *  closest directory above it that does is asked, so that the space for a file or a directory that is about to be
 *  made can be found without making a probe file. A relative path is relative to the working directory.
 *  POSIX: statvfs(); Windows: GetDiskFreeSpaceExW().
 *  @return false when no part of the path exists or the system does not tell, and freeBytes is 0
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFreeStorageSpace( const CString& path ,
                     UInt64& freeBytes   );

/*-------------------------------------------------------------------------*/

/**
 *  An identifier of the storage volume (the mounted file system) that a native path is on, to tell whether two
 *  paths are on the same volume: the ids of paths on one volume are equal, those on different volumes differ. The
 *  path need not exist, the closest directory above it that does is used. The id is a text that has no meaning
 *  beyond that and is stable while the volume stays mounted: POSIX: the device number of the file system; Windows:
 *  the volume GUID path, or the root of the volume where it has none.
 *  @return false when no part of the path exists or the system does not tell, and volumeId is empty
 */
GUCEF_CORE_PUBLIC_CPP bool
GetStorageVolumeIdOfPath( const CString& path ,
                          CString& volumeId   );

/*-------------------------------------------------------------------------*/

/**
 *  Reads a secret from a read only mount provisioned for the process by someone else, such as a Kubernetes Secret
 *  volume, where ReadOwnerOnlyFile() cannot apply: the files are owned by root, each one is a symbolic link into a
 *  "..data" directory, and a group may read them (fsGroup). POSIX (Linux, Android) only:
 *  - the path is resolved (realpath()): symbolic links are followed only within the directory that holds the given
 *    path; a link that leads out of it is refused
 *  - the resolved file is opened with O_NOFOLLOW and must be a regular file (no FIFO, device or directory)
 *  - owned by root or by the effective user of the process
 *  - no write permission for the group or others, no read permission for others (group read is allowed)
 *  - on a file system that is mounted read only (fstatvfs(), ST_RDONLY), so nothing in the container can replace it
 *  - at most 1 MiB is read
 *  Other platforms: refused, "mounted-secret is a POSIX mode".
 *  @param isMissing    when given: set to whether the path (or what a link of it points to) does not exist
 *  @param problem      why it failed, for a log line
 *  @param assumeReadOnlyFileSystemForTesting   for tests that cannot mount a file system read only: the read only
 *                      file system rule is taken as met. Never set outside tests
 */
GUCEF_CORE_PUBLIC_CPP bool
ReadMountedSecretFile( const CString& path                             ,
                       CDynamicBuffer& content                         ,
                       CString& problem                                ,
                       bool* isMissing = GUCEF_NULL                    ,
                       bool assumeReadOnlyFileSystemForTesting = false );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
DirExists( const CString& path );

/*-------------------------------------------------------------------------*/

/**
 *  Removes a directory. With deleteContents the files and sub directories in it are removed first,
 *  symbolic links are removed as links and not followed. Without it only an empty directory is removed.
 */
GUCEF_CORE_PUBLIC_CPP bool
DeleteDir( const CString& path          ,
           const bool deleteContents    );

/*-------------------------------------------------------------------------*/

/**
 *  Creates the directories of the path of a file: everything before the last directory separator.
 *  The last part of the path is taken for a file name and not created; use CreateDirs() for a directory.
 */
GUCEF_CORE_PUBLIC_CPP bool
CreatePathDirectories( const CString& path );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP UInt64
FileSize( const CString& filename );

/*-------------------------------------------------------------------------*/

/**
 *  Sets the size of an existing file, as truncate() does: a larger size extends it with zero bytes, a smaller one cuts
 *  off what is beyond it. For an appender that has to take back a record it could not write whole (a full disk) so
 *  that the next record does not follow a fragment. False when the file does not exist or cannot be changed.
 */
GUCEF_CORE_PUBLIC_CPP bool
TruncateFile( const CString& filename, UInt64 newSize );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
PathExists( const CString& path );

/*-------------------------------------------------------------------------*/

class CStorageVolumeInfoOSDataImpl;

/**
 *  Class that holds the O/S specific data needed to repeatedly access the storage volume
 *  Intended to be kept thread-private 
 */
class GUCEF_CORE_PUBLIC_CPP CStorageVolumeInfoOSData
{
    public:
    
    CStorageVolumeInfoOSData( void );
    ~CStorageVolumeInfoOSData();

    CStorageVolumeInfoOSDataImpl* GetOsData( void ) const;

    void SetVolumeId( const CString& volumeId );
    void SetAnyPathForVolume( const CString& anyPathForVolume );

    const CString& GetVolumeId( void ) const;
    const CString& GetAnyPathForVolume( void ) const;

    private:
    CStorageVolumeInfoOSData( const CStorageVolumeInfoOSData& src );             /**< do not copy */
    CStorageVolumeInfoOSData& operator=( const CStorageVolumeInfoOSData& src );  /**< do not assign */
    
    private:

    class CStorageVolumeInfoOSDataImpl* m_impl;
    CString m_volumeId;         /**< the volume id of the volume this object is for */
    CString m_anyPathForVolume; /**< a path that is guaranteed to be backed by the volume */
};

typedef CTSharedPtr< CStorageVolumeInfoOSData, MT::CMutex > CStorageVolumeInfoOSDataPtr;

/*-------------------------------------------------------------------------*/

class CStorageDeviceInfoOSDataImpl;

/**
 *  Class that holds the O/S specific data needed to repeatedly access the storage device
 *  Intended to be kept thread-private 
 */
class GUCEF_CORE_PUBLIC_CPP CStorageDeviceInfoOSData
{
    public:
    CStorageDeviceInfoOSData( const CString& deviceId );
    ~CStorageDeviceInfoOSData();

    CStorageDeviceInfoOSDataImpl* GetOsData( void ) const;

    const CString& GetDeviceId( void ) const;

    private:
    CStorageDeviceInfoOSData( void );                                            /**< do not use */
    CStorageDeviceInfoOSData( const CStorageDeviceInfoOSData& src );             /**< do not copy */
    CStorageDeviceInfoOSData& operator=( const CStorageDeviceInfoOSData& src );  /**< do not assign */
    
    private:

    class CStorageDeviceInfoOSDataImpl* m_impl;
    CString m_deviceId;
};

typedef CTSharedPtr< CStorageDeviceInfoOSData, MT::CMutex > CStorageDeviceInfoOSDataPtr;

/*-------------------------------------------------------------------------*/

class GUCEF_CORE_PUBLIC_CPP CStorageDeviceGeometry
{
    public:

    bool hasCylinderCount;
    UInt64 cylinderCount;
    bool hasTracksPerCylinder;
    UInt64 tracksPerCylinder;
    bool hasSectorsPerTrack;
    UInt64 sectorsPerTrack;
    bool hasBytesPerSector;
    UInt64 bytesPerSector;
    bool hasIsRemovable;
    bool isRemovable;

    CStorageDeviceGeometry( void );
    void Clear( void );
};

/*-------------------------------------------------------------------------*/

class GUCEF_CORE_PUBLIC_CPP CStoragePerfStats
{
    public:

    bool hasBytesRead;
    UInt64 bytesRead;
    bool hasBytesReadPerSec;
    UInt64 bytesReadPerSec;
    bool hasBytesWritten;
    UInt64 bytesWritten;
    bool hasBytesWrittenPerSec;
    UInt64 bytesWrittenPerSec;
    bool hasReadTimeInMs;
    UInt64 readTimeInMs;
    bool hasWriteTimeInMs;
    UInt64 writeTimeInMs;
    bool hasIdleTimeInMs;
    UInt64 idleTimeInMs;
    bool hasAvgReadTimePerOperationInMs;
    Float32 avgReadTimePerOperationInMs;
    bool hasAvgWriteTimePerOperationInMs;
    Float32 avgWriteTimePerOperationInMs;
    bool hasRequestQueueDepth;
    UInt64 requestQueueDepth;
    bool hasRequestSplitCount;
    UInt64 requestSplitCount;
    bool hasRequestSplitCountPerSec;
    UInt64 requestSplitCountPerSec;

    CStoragePerfStats( void );
    void Clear( void );
};

/*-------------------------------------------------------------------------*/

class GUCEF_CORE_PUBLIC_CPP CStorageDeviceInformation
{
    public:

    bool hasDeviceId;
    CString deviceId;
    bool hasDeviceIndex;
    UInt32 deviceIndex;

    bool hasGeometry;
    CStorageDeviceGeometry geometry;
    bool hasPerfStats;
    CStoragePerfStats perfStats;

    CStorageDeviceInformation( void );
    void Clear( void );
};

typedef CTSharedPtr< CStorageDeviceInformation, MT::CMutex > CStorageDeviceInformationPtr;

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to obtain information about the storage device backing the given device id
 *  You can obtain the device id via the volume information since a volume maps to one or more devices
 */
GUCEF_CORE_PUBLIC_CPP bool
GetStorageDeviceInformationByDeviceId( CStorageDeviceInfoOSData& osData ,
                                       CStorageDeviceInformation& info  );

/*-------------------------------------------------------------------------*/

class GUCEF_CORE_PUBLIC_CPP CStorageVolumeInformation
{
    public:
    
    bool hasVolumeId;
    CString volumeId;

    bool hasFreeBytesAvailableToCaller;
    UInt64 freeBytesAvailableToCaller;
    bool hasTotalNumberOfBytes;
    UInt64 totalNumberOfBytes;
    bool hasTotalNumberOfFreeBytes;
    UInt64 totalNumberOfFreeBytes;

    bool hasIsReadOnly;
    bool isReadOnly;
    bool hasVolumeName;
    CString volumeName;
    bool hasPaths;
    CStringSet paths;
    bool hasPartitionId2deviceIdMapping;
    CStringMap partitionId2deviceId;     /**< if available maps 1-N partition ids to device ids */

    bool hasPerfStats;
    CStoragePerfStats perfStats;

    CStorageVolumeInformation( void );
    void Clear( void );
};

typedef CTSharedPtr< CStorageVolumeInformation, MT::CMutex > CStorageVolumeInformationPtr;

/*-------------------------------------------------------------------------*/

/**
 *  Obtains the aggregate volume information for the entire system
 *  Note that this function is optimized to be called repeatedly for the same operation via volumeInfoOSData
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFileSystemTotalStorageVolumeInformation( CStorageVolumeInfoOSData& volumeInfoOSData , 
                                            CStorageVolumeInformation& info            );

/*-------------------------------------------------------------------------*/

/**
 *  Obtains the volume information for the given volume id
 *  Note that this function is optimized to be called repeatedly for the same volume via volumeInfoOSData
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFileSystemStorageVolumeInformation( CStorageVolumeInfoOSData& volumeInfoOSData , 
                                       CStorageVolumeInformation& info            );

/*-------------------------------------------------------------------------*/

/**
 *  Convenience function to obtain the volume information for a given volume id
 *  Use GetFileSystemStorageVolumeInformation() for repeated usage
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFileSystemStorageVolumeInformationByVolumeId( CStorageVolumeInformation& info , 
                                                 const CString& volumeId         );

/*-------------------------------------------------------------------------*/

/**
 *  Convenience function to obtain the volume information for a given path
 *  Use GetFileSystemStorageVolumeInformation() for repeated usage
 */
GUCEF_CORE_PUBLIC_CPP bool
GetFileSystemStorageVolumeInformationByDirPath( CStorageVolumeInformation& info , 
                                                const CString& path             );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
GetFileSystemStorageVolumeIdByDirPath( CString& volumeId, const CString& path );

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
GetAllFileSystemStorageVolumes( CString::StringSet& volumeIds );

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to obtain a path specifically pointing directly to the volume with the id given
 *  This is the more low level path name which is used to access the volume directly
 *  Not to be confused with the more human friendly path names which are normally used for accessing files
 */
GUCEF_CORE_PUBLIC_CPP bool
GetVolumePathForVolumeId( const CString& volumeId ,
                          CString& volumePath     );

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to obtain all filesystem path names for the given volume id
 *  These are the more human friendly path names that are normally used for accessing files
 *  Path names returned represent root paths which are garantueed to be backed by the given volume
 */
GUCEF_CORE_PUBLIC_CPP bool
GetAllFileSystemPathNamesForVolume( const CString& volumeId       ,
                                    CString::StringSet& pathNames );

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to obtain all filesystem mount points for the given volume id
 *  These are alternate logical mappings which are in reality mapped to a different underlying volume
 */
GUCEF_CORE_PUBLIC_CPP bool
GetAllFileSystemMountPointsForVolume( const CString& volumeId         ,
                                      CString::StringSet& mountPoints );

/*-------------------------------------------------------------------------*/

/**
 *  When needing to iterate the file system this class can be used to do so
 *  It is a cross-platform implementation which provides meta-data for each
 *  resource found to the extent available
 *
 *  The class is not thread safe, keep the iterator object private to the thread
 *  Also note that the interface intentionally mimics the C API style for easy mapping
 */
class GUCEF_CORE_PUBLIC_CPP CFileSystemIterator : public IFileSystemIterator
{
    public:

    CFileSystemIterator( void );
    virtual ~CFileSystemIterator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindFirst( const CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FindNext( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FindClose( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsADirectory( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAFile( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsSymlink( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool TryReadMetaData( CResourceMetaData& metaData ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CString GetResourceName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CString GetResourcePath( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool TryReadSymlinkedMetaData( CResourceMetaData& metaData );
    CString GetSymlinkedResourceName( void ) const;
    CString GetSymlinkedResourcePath( void ) const;

    private:

    class CFileSystemIteratorOsData;

    class CFileSystemIteratorOsData* m_osData;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */
