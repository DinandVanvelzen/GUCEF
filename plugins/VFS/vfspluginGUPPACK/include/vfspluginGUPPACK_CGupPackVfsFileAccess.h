/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the guppack library, which holds the format and everything that does not need the VFS */
namespace PACKLIB = ::GUCEF::GUPPACK;

/**
 *  The file access of the guppack library over the files of a VFS: the paths are VFS paths and the files are those
 *  that the VFS serves, whatever archive holds them. It lets a consumer that has VFS paths of packs, their volumes
 *  and their patch packs use the library without native files.
 *
 *  A mount of a pack by the archive of this plugin does not use it: the VFS hands the archive the actual path of the
 *  pack file in the file system, and the archive reaches the files next to it with the native file access of the
 *  library, as every archive that is made from a file in the file system does.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackVfsFileAccess : public PACKLIB::IGupPackFileAccess
{
    public:

    /** over the VFS of the VFS global */
    CGupPackVfsFileAccess( void );

    explicit CGupPackVfsFileAccess( VFS::CVFS& vfs );

    virtual ~CGupPackVfsFileAccess() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr OpenForRead( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr Create( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Rename( const CORE::CString& fromPath, const CORE::CString& toPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Delete( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirectoryExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeDirectory( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DeleteDirectory( const CORE::CString& path, bool recursive ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool WriteAtomically( const CORE::CString& path, const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackVfsFileAccess( const CGupPackVfsFileAccess& src );
    CGupPackVfsFileAccess& operator=( const CGupPackVfsFileAccess& src );

    private:

    VFS::CVFS* m_vfs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H ? */
