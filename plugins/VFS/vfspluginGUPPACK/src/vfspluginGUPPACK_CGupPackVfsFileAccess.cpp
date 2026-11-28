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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#include "vfspluginGUPPACK_CGupPackVfsFileAccess.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackVfsFileAccess::CGupPackVfsFileAccess( void )
    : PACKLIB::IGupPackFileAccess()
    , m_vfs( &VFS::CVfsGlobal::Instance()->GetVfs() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackVfsFileAccess::CGupPackVfsFileAccess( VFS::CVFS& vfs )
    : PACKLIB::IGupPackFileAccess()
    , m_vfs( &vfs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackVfsFileAccess::~CGupPackVfsFileAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackVfsFileAccess::OpenForRead( const CORE::CString& path )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr resource = m_vfs->GetFile( path, "rb", false );
    if ( resource.IsNULL() )
        return CORE::IOAccessPtr();
    return resource->GetAccess();
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackVfsFileAccess::Create( const CORE::CString& path )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr resource = m_vfs->GetFile( path, "wb", true );
    if ( resource.IsNULL() )
        return CORE::IOAccessPtr();
    return resource->GetAccess();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::FileExists( const CORE::CString& path )
{GUCEF_TRACE;

    return m_vfs->FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::Rename( const CORE::CString& fromPath, const CORE::CString& toPath )
{GUCEF_TRACE;

    // a rename in one step where an archive of the VFS holds both paths, else the move of the VFS
    if ( m_vfs->MoveFileAtomically( fromPath, toPath, true ) )
        return true;
    return m_vfs->MoveFile( fromPath, toPath, true );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::Delete( const CORE::CString& path )
{GUCEF_TRACE;

    return m_vfs->DeleteFile( path, true );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::DirectoryExists( const CORE::CString& path )
{GUCEF_TRACE;

    return m_vfs->DirExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::MakeDirectory( const CORE::CString& path )
{GUCEF_TRACE;

    return m_vfs->DirExists( path ) || m_vfs->CreateDir( path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::DeleteDirectory( const CORE::CString& path, bool recursive )
{GUCEF_TRACE;

    return !m_vfs->DirExists( path ) || m_vfs->DeleteDir( path, recursive );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVfsFileAccess::WriteAtomically( const CORE::CString& path, const void* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer( size, true );
    if ( size > 0 )
        buffer.Append( data, size );
    return m_vfs->StoreAsFileAtomically( path, buffer, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
