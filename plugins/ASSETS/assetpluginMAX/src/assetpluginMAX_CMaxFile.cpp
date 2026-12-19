/*
 *  assetpluginMAX: a 3ds Max file: the compound file with the streams of the scene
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "assetpluginMAX_CMaxFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CMaxFile::StreamScene = "Scene";
const char* const CMaxFile::StreamClassDirectory = "ClassDirectory3";
const char* const CMaxFile::StreamAssetMetaData = "FileAssetMetaData3";

/*-------------------------------------------------------------------------*/

CMaxFile::CMaxFile( void )
    : m_mountName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaxFile::~CMaxFile()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CMaxFile::Open( const CORE::CString& vfsPath, CORE::CString& error )
{GUCEF_TRACE;

    Close();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( vfsPath ) )
    {
        error = "the file does not exist";
        return false;
    }

    // a name of its own, so that files that are read at the same time do not share a mount
    const CORE::CString mountName = "max_" + CORE::UInt64ToLowerHexString( (UInt64) reinterpret_cast< size_t >( this ) );
    if ( !vfs.MountArchive( mountName, vfsPath, "cfb", mountName, false, false ) )
    {
        error = "the file cannot be mounted as a compound file: it is not one, or the plugin vfspluginCFB is not loaded";
        return false;
    }
    m_mountName = mountName;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaxFile::Close( void )
{GUCEF_TRACE;

    if ( !m_mountName.IsNULLOrEmpty() )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mountName );
        m_mountName.Clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaxFile::IsOpen( void ) const
{GUCEF_TRACE;

    return !m_mountName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CMaxFile::HasStream( const CORE::CString& name ) const
{GUCEF_TRACE;

    return IsOpen() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( m_mountName + "/" + name );
}

/*-------------------------------------------------------------------------*/

bool
CMaxFile::LoadStream( const CORE::CString& name, CORE::CDynamicBuffer& stream ) const
{GUCEF_TRACE;

    stream.Clear();
    if ( !IsOpen() )
        return false;
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( stream, m_mountName + "/" + name, "rb" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
