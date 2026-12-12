/*
 *  vfspluginCFB: Generic GUCEF VFS plugin for Microsoft Compound File Binary containers
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdio.h>

#include "vfspluginCFB_CCfbStreamAccess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace CFB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CCfbStreamAccess::CCfbStreamAccess( TCfbDocumentPtr document, UInt32 entryIndex )
    : CORE::CIOAccess()
    , m_document( document )
    , m_entryIndex( entryIndex )
    , m_size( 0 )
    , m_position( 0 )
{GUCEF_TRACE;

    if ( !m_document.IsNULL() && entryIndex < m_document->GetEntryCount() )
        m_size = m_document->GetEntry( entryIndex ).size;
}

/*-------------------------------------------------------------------------*/

CCfbStreamAccess::~CCfbStreamAccess()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CCfbStreamAccess::Open( void )
{GUCEF_TRACE;

    m_position = 0;
}

/*-------------------------------------------------------------------------*/

void
CCfbStreamAccess::Close( void )
{GUCEF_TRACE;

    m_document.Unlink();
    m_position = 0;
}

/*-------------------------------------------------------------------------*/

bool
CCfbStreamAccess::Opened( void ) const
{GUCEF_TRACE;

    return !m_document.IsNULL();
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbStreamAccess::Read( void* dest, UInt32 esize, UInt32 elements )
{GUCEF_TRACE;

    if ( m_document.IsNULL() || 0 == esize || 0 == elements || m_position >= m_size )
        return 0;

    // partial elements at the end are not returned
    const UInt64 elementsLeft = ( m_size - m_position ) / esize;
    if ( elementsLeft < elements )
        elements = (UInt32) elementsLeft;
    if ( 0 == elements )
        return 0;

    const UInt64 wanted = (UInt64) elements * esize;
    const UInt64 bytesRead = m_document->ReadStream( m_entryIndex, m_position, dest, wanted );
    const UInt32 elementsRead = (UInt32) ( bytesRead / esize );
    m_position += (UInt64) elementsRead * esize;
    return elementsRead;
}

/*-------------------------------------------------------------------------*/

UInt64
CCfbStreamAccess::Tell( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

Int32
CCfbStreamAccess::Seek( Int64 offset, Int32 origin )
{GUCEF_TRACE;

    Int64 target = 0;
    switch ( origin )
    {
        case SEEK_SET: { target = offset; break; }
        case SEEK_CUR: { target = (Int64) m_position + offset; break; }
        case SEEK_END: { target = (Int64) m_size + offset; break; }
        default: { return 1; }
    }

    // as fseek(): before the start fails, beyond the end is allowed and reads there return nothing
    if ( target < 0 )
        return 1;

    m_position = (UInt64) target;
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbStreamAccess::Setpos( UInt64 position )
{GUCEF_TRACE;

    m_position = position;
    return 0;
}

/*-------------------------------------------------------------------------*/

char
CCfbStreamAccess::GetChar( void )
{GUCEF_TRACE;

    char c = 0;
    if ( 1 == Read( &c, 1, 1 ) )
        return c;
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CCfbStreamAccess::Eof( void ) const
{GUCEF_TRACE;

    return m_position >= m_size;
}

/*-------------------------------------------------------------------------*/

bool
CCfbStreamAccess::IsReadable( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbStreamAccess::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCfbStreamAccess::IsValid( void )
{GUCEF_TRACE;

    return !m_document.IsNULL() && m_document->IsLoaded();
}

/*-------------------------------------------------------------------------*/

void
CCfbStreamAccess::Flush( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CCfbStreamAccess::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CCfbStreamAccess::Clone( void ) const
{GUCEF_TRACE;

    if ( m_document.IsNULL() )
        return GUCEF_NULL;
    return GUCEF_NEW CCfbStreamAccess( m_document, m_entryIndex );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
