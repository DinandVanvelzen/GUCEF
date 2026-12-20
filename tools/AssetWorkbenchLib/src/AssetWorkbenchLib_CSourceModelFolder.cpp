/*
 *  AssetWorkbenchLib: the files that go with source models that are shown without a conversion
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CSourceModelFolder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const MountPoint = "wbsm";
const char* const MountName = "AssetWorkbench/source-models";

/*-------------------------------------------------------------------------*/

/** The folder on the disk; it goes with the process */
class CFolder
{
    public:

    CFolder( void )
        : m_lock()
        , m_disk()
        , m_isMounted( false )
    {GUCEF_TRACE;

    }

    ~CFolder()
    {GUCEF_TRACE;

        if ( !m_disk.IsNULLOrEmpty() )
            CORE::DeleteDir( m_disk, true );
    }

    /** Makes and mounts the folder when that is not done; false when it cannot be made */
    bool Mount( void )
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( m_lock );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( m_isMounted && vfs.DirExists( MountPoint ) )
            return true;
        if ( m_disk.IsNULLOrEmpty() )
            m_disk = CORE::CombinePath( CORE::TempDir(), "AssetWorkbench-source-models-" + CORE::UInt64ToString( (UInt64) CORE::GetOwnProcessId() ) );
        // what a process with the same id left behind goes; after an unmount by others the folder is kept
        if ( !m_isMounted && CORE::DirExists( m_disk ) )
            CORE::DeleteDir( m_disk, true );
        if ( !CORE::CreateDirs( m_disk ) || !vfs.MountArchive( MountName, m_disk, VFS::CVFS::FileSystemArchiveTypeName, MountPoint, true, false, m_disk ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSourceModelFolder: The folder " << m_disk << " cannot be written: source models are shown without the pictures inside them" );
            return false;
        }
        m_isMounted = true;
        return true;
    }

    bool IsMounted( void ) const
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( m_lock );
        return m_isMounted;
    }

    CORE::CString GetTextureDiskPath( void ) const
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( m_lock );
        return CORE::CombinePath( m_disk, "textures" );
    }

    private:

    CFolder( const CFolder& src );              /**< not implemented */
    CFolder& operator=( const CFolder& src );   /**< not implemented */

    private:

    MT::CMutex m_lock;
    CORE::CString m_disk;
    bool m_isMounted;
};

CFolder g_folder;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CSourceModelFolder::GetPictureFolder( const CORE::CString& sourceVfsFolder )
{GUCEF_TRACE;

    if ( !g_folder.Mount() )
        return CORE::CString::Empty;
    return CORE::CString( MountPoint ) + "/pictures/" + ASSETCONVERTER::CContentHash::HashText( ASSETCONVERTER::CVfsPaths::Normalize( sourceVfsFolder ) ).SubstrFromRange( 0, 16 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSourceModelFolder::GetTextureRoot( void )
{GUCEF_TRACE;

    if ( !g_folder.Mount() || !CORE::CreateDirs( g_folder.GetTextureDiskPath() ) )
        return CORE::CString::Empty;
    return CORE::CString( MountPoint ) + "/textures";
}

/*-------------------------------------------------------------------------*/

void
CSourceModelFolder::RemoveTextures( const CORE::CString& builtName )
{GUCEF_TRACE;

    if ( builtName.IsNULLOrEmpty() || builtName.HasSubstr( "/" ) >= 0 || builtName.HasSubstr( "\\" ) >= 0 || builtName.HasSubstr( ".." ) >= 0 || !g_folder.IsMounted() )
        return;
    const CORE::CString disk = CORE::CombinePath( g_folder.GetTextureDiskPath(), builtName );
    if ( CORE::DirExists( disk ) && !CORE::DeleteDir( disk, true ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSourceModelFolder: The folder " << disk << " cannot be removed" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
