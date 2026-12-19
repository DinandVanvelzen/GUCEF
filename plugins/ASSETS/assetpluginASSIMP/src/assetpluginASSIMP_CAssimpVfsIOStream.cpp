/*
 *  assetpluginASSIMP: CAssimpVfsIOStream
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

#include <stdio.h>

#include "assetpluginASSIMP_CAssimpVfsIOStream.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssimpVfsIOStream::CAssimpVfsIOStream( const VFS::TBasicVfsResourcePtr& resource )
    : Assimp::IOStream()
    , m_resource( resource )
    , m_access()
{GUCEF_TRACE;

    if ( !m_resource.IsNULL() )
        m_access = m_resource->GetAccess();
}

/*-------------------------------------------------------------------------*/

CAssimpVfsIOStream::~CAssimpVfsIOStream()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssimpVfsIOStream::IsValid( void ) const
{GUCEF_TRACE;

    return !m_access.IsNULL();
}

/*-------------------------------------------------------------------------*/

size_t
CAssimpVfsIOStream::Read( void* buffer, size_t size, size_t count )
{GUCEF_TRACE;

    if ( m_access.IsNULL() || GUCEF_NULL == buffer || 0 == size || 0 == count )
        return 0;

    // the access object counts in 32 bits: the elements are read in steps that fit
    UInt8* out = static_cast< UInt8* >( buffer );
    size_t done = 0;
    while ( done < count )
    {
        const size_t most = GUCEF_UINT32MAX / size;
        const UInt32 step = (UInt32) ( count - done < most ? count - done : most );
        if ( 0 == step )
            break;
        const UInt32 read = m_access->Read( out + done * size, (UInt32) size, step );
        done += read;
        if ( read < step )
            break;
    }
    return done;
}

/*-------------------------------------------------------------------------*/

size_t
CAssimpVfsIOStream::Write( const void* /* buffer */, size_t /* size */, size_t /* count */ )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

aiReturn
CAssimpVfsIOStream::Seek( size_t offset, aiOrigin origin )
{GUCEF_TRACE;

    if ( m_access.IsNULL() )
        return aiReturn_FAILURE;

    Int32 whence = SEEK_SET;
    switch ( origin )
    {
        case aiOrigin_CUR : whence = SEEK_CUR; break;
        case aiOrigin_END : whence = SEEK_END; break;
        default : whence = SEEK_SET; break;
    }
    return 0 == m_access->Seek( (Int64) offset, whence ) ? aiReturn_SUCCESS : aiReturn_FAILURE;
}

/*-------------------------------------------------------------------------*/

size_t
CAssimpVfsIOStream::Tell( void ) const
{GUCEF_TRACE;

    return m_access.IsNULL() ? 0 : (size_t) m_access->Tell();
}

/*-------------------------------------------------------------------------*/

size_t
CAssimpVfsIOStream::FileSize( void ) const
{GUCEF_TRACE;

    return m_access.IsNULL() ? 0 : (size_t) m_access->GetSize();
}

/*-------------------------------------------------------------------------*/

void
CAssimpVfsIOStream::Flush( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
