/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The only way in which the library reaches the files of a pack: the index file, its volumes and the patch packs
 *  that are named next to it. The library never calls a native file API itself, a consumer supplies the access:
 *  tools and tests use CGupPackNativeFileAccess (files through gucefCORE), a VFS plugin supplies an implementation
 *  over the files of its VFS. Paths are what the implementation understands: native paths for the native one, VFS
 *  paths for a VFS backed one. The library only derives sibling paths (a volume or a patch pack next to an index
 *  file) with the path utilities of gucefCORE, which treat both forms alike.
 *
 *  Implementations have to be usable from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP IGupPackFileAccess
{
    public:

    virtual ~IGupPackFileAccess() {}

    /**
     *  Opens an existing file for reading and seeking. A NULL pointer if the file does not exist, if it cannot be
     *  opened, or if it is not a plain file: a directory is refused, and an implementation that can tell does not
     *  follow a symbolic link or a reparse point (a pack file is never reached through a link that a pack names).
     */
    virtual CORE::IOAccessPtr OpenForRead( const CORE::CString& path ) = 0;

    /**
     *  Creates the file, or empties it if it exists, and opens it for writing and seeking, as the builder needs it.
     *  An implementation decides whether it makes a directory that is not there (the native one does). A NULL pointer
     *  if the file cannot be made.
     */
    virtual CORE::IOAccessPtr Create( const CORE::CString& path ) = 0;

    /** whether a plain file with this path exists */
    virtual bool FileExists( const CORE::CString& path ) = 0;

    /**
     *  The operations that the block level updater and the compaction need to change what is installed. An
     *  implementation that cannot do them keeps the defaults, which fail: the updater then refuses with the reason that
     *  the file access cannot modify files, before anything is written.
     */

    /**
     *  Moves a plain file to another path, replacing a plain file that is there and making the directories of the new
     *  path. For a move within one directory tree the implementation does it in one step (a rename), so that a reader of
     *  the new path sees the old file or the new one whole.
     */
    virtual bool Rename( const CORE::CString& fromPath, const CORE::CString& toPath ) {GUCEF_TRACE; return false;}

    /** removes a plain file; true when it is gone, also when it was not there */
    virtual bool Delete( const CORE::CString& path ) {GUCEF_TRACE; return false;}

    /** whether a directory with this path exists */
    virtual bool DirectoryExists( const CORE::CString& path ) {GUCEF_TRACE; return false;}

    /** makes the directory with the directories above it; true when it exists afterwards */
    virtual bool MakeDirectory( const CORE::CString& path ) {GUCEF_TRACE; return false;}

    /**
     *  removes a directory; with 'recursive' everything below it goes too, without it only an empty directory is removed
     *  and a directory that holds something is left. True when the directory is gone, also when it was not there
     */
    virtual bool DeleteDirectory( const CORE::CString& path, bool recursive ) {GUCEF_TRACE; return false;}

    /**
     *  Stores the bytes as the whole content of a file, or not at all: a reader of the path sees the old content or the
     *  new one, never a part of it, and the data is on storage when this returns where the implementation can do that
     *  (the journal of the updater is written this way)
     */
    virtual bool WriteAtomically( const CORE::CString& path, const void* data, UInt32 size ) {GUCEF_TRACE; return false;}
};

typedef CORE::CTSharedPtr< IGupPackFileAccess, MT::CMutex > TGupPackFileAccessPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */
