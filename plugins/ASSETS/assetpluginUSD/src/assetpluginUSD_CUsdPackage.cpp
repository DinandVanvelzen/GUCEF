/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include <string.h>

#include "dvcppstringutils.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "assetpluginUSD_CUsdPackage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdPackage::CUsdPackage( void )
    : m_memory()
    , m_mountName()
    , m_defaultLayer()
    , m_isOpen( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdPackage::~CUsdPackage()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::IsPackage( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    return NULL != bytes && size >= 4 && 'P' == bytes[ 0 ] && 'K' == bytes[ 1 ] && 3 == bytes[ 2 ] && 4 == bytes[ 3 ];
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::Open( const CORE::CDynamicBuffer& bytes, CORE::CString& error )
{GUCEF_TRACE;

    Close();
    const UInt8* data = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    const UInt32 size = bytes.GetDataSize();
    if ( !IsPackage( data, size ) )
    {
        error = "The data is not a zip archive: a usdz package starts with a zip local file header";
        return false;
    }
    // the first file is the default layer: its name is in the first local file header
    const UInt32 nameLength = size >= 30 ? (UInt32) data[ 26 ] | ( (UInt32) data[ 27 ] << 8 ) : 0;
    if ( 0 == nameLength || 30 + nameLength > size )
    {
        error = "The first local file header of the usdz package is cut off";
        return false;
    }
    m_defaultLayer = CORE::CString( reinterpret_cast< const char* >( data + 30 ), nameLength );

    m_memory.Clear( true );
    m_memory.CopyFrom( size, data );
    m_mountName = "usdz_" + CORE::UInt64ToString( (UInt64) reinterpret_cast< size_t >( this ) );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( &m_memory, false ) );
    if ( !vfs.MountArchive( m_mountName, access, "zip", m_mountName, false ) )
    {
        error = "The usdz package cannot be mounted as a zip archive: the vfspluginZIP plugin has to be loaded and the archive has to be valid";
        m_defaultLayer.Clear();
        m_mountName.Clear();
        m_memory.Clear( true );
        return false;
    }
    m_isOpen = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::OpenFile( const CORE::CString& path, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path ) && !bytes.LoadContentFromFile( path ) )
    {
        error = "The file " + path + " cannot be read";
        return false;
    }
    return Open( bytes, error );
}

/*-------------------------------------------------------------------------*/

void
CUsdPackage::Close( void )
{GUCEF_TRACE;

    if ( m_isOpen )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mountName );
    m_isOpen = false;
    m_mountName.Clear();
    m_defaultLayer.Clear();
    m_memory.Clear( true );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::IsOpen( void ) const
{GUCEF_TRACE;

    return m_isOpen;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdPackage::GetMountName( void ) const
{GUCEF_TRACE;

    return m_mountName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdPackage::GetDefaultLayerPath( void ) const
{GUCEF_TRACE;

    return m_defaultLayer;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::GetFileList( CORE::CString::StringVector& files ) const
{GUCEF_TRACE;

    if ( !m_isOpen )
        return false;
    return VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, m_mountName, true, false, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPackage::ReadFile( const CORE::CString& pathInPackage, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    if ( !m_isOpen )
        return false;
    // LoadFile adds to what the buffer holds
    content.Clear( true );
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, m_mountName + "/" + pathInPackage );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
