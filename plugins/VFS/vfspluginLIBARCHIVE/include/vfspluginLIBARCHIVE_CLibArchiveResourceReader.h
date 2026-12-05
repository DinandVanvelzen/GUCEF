/*
 *  vfspluginLIBARCHIVE: Generic GUCEF VFS plugin for archives handled by libarchive
 *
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

#ifndef GUCEF_VFSPLUGIN_LIBARCHIVE_CLIBARCHIVERESOURCEREADER_H
#define GUCEF_VFSPLUGIN_LIBARCHIVE_CLIBARCHIVERESOURCEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CSUBIOACCESS_H
#include "gucefCORE_CSubIOAccess.h"
#define GUCEF_CORE_CSUBIOACCESS_H
#endif /* GUCEF_CORE_CSUBIOACCESS_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_VFSPLUGIN_LIBARCHIVE_MACROS_H
#include "vfspluginLIBARCHIVE_macros.h"
#define GUCEF_VFSPLUGIN_LIBARCHIVE_MACROS_H
#endif /* GUCEF_VFSPLUGIN_LIBARCHIVE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// Forward declaration to avoid a header file dependency on libarchive
struct archive;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace LIBARCHIVE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A libarchive reader that reads its archive from the stream of a VFS resource, the way libarchive reads a file
 *  by name. The resource can be a file of the native file system or a member of another mounted archive, the reader
 *  does not tell them apart.
 *  Every reader has a position of its own in the stream (a window on the stream of the resource, see CORE::CSubIOAccess):
 *  any number of readers on the same resource, also on different threads, read independently of each other and take
 *  turns on the stream for the duration of a single read. The stream is seekable, so seekable formats (zip, 7z) work.
 *  The reader keeps the resource alive for as long as it exists.
 */
class CLibArchiveResourceReader
{
    public:

    CLibArchiveResourceReader( void );

    /** Frees the libarchive reader first and then lets go of the resource */
    ~CLibArchiveResourceReader();

    /**
     *  Opens a libarchive reader for all formats and filters libarchive supports, on the stream of the resource.
     *  @param failure  why the reader could not be opened, empty on success
     *  @return false when the resource is unusable or libarchive refused it, nothing is open then
     */
    bool Open( const VFS::TBasicVfsResourcePtr& resource ,
               CORE::CString& failure                    );

    /** Frees the libarchive reader and lets go of the resource; Open() may be called again */
    void Close( void );

    /** The libarchive reader while open, NULL otherwise. It belongs to this object: do not free it */
    struct archive* GetArchive( void ) const;

    /** For the callbacks of libarchive: the next bytes of the stream, 0 at the end. The buffer is valid until the next call */
    Int64 ReadNext( const void** buffer );

    /** For the callbacks of libarchive: moves forward at most the requested number of bytes, returns what was skipped */
    Int64 Skip( Int64 request );

    /** For the callbacks of libarchive: positions the stream, returns the new position or a negative number on failure */
    Int64 Seek( Int64 offset, Int32 whence );

    private:

    CLibArchiveResourceReader( const CLibArchiveResourceReader& src );              /**< not supported */
    CLibArchiveResourceReader& operator=( const CLibArchiveResourceReader& src );   /**< not supported */

    struct archive* m_archive;
    VFS::TBasicVfsResourcePtr m_resource;
    CORE::CSubIOAccess m_window;
    GUCEF::vector< char > m_buffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LIBARCHIVE */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_LIBARCHIVE_CLIBARCHIVERESOURCEREADER_H ? */
