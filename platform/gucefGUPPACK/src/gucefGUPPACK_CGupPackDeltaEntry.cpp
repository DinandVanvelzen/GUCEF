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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include "gucefGUPPACK_CGupPackDeltaEntry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackDeltaEntry::CGupPackDeltaEntry( void )
    : m_name()
    , m_operation( CGupPackDeltaFormat::OpAdd )
    , m_directory( false )
    , m_explicitDirectory( false )
    , m_resultEntryFlags( 0 )
    , m_firstBlockRef( 0 )
    , m_blockRefCount( 0 )
    , m_offsetInFirstBlock( 0 )
    , m_resultSize( 0 )
    , m_baseSize( 0 )
    , m_extensions()
    , m_codecIdx( 0xFFFF )
    , m_archiveTypeIdx( 0xFFFF )
    , m_hasContentDigest( false )
{GUCEF_TRACE;

    memset( m_contentDigest, 0, sizeof( m_contentDigest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaEntry::CGupPackDeltaEntry( const CGupPackDeltaEntry& src )
    : m_name( src.m_name )
    , m_operation( src.m_operation )
    , m_directory( src.m_directory )
    , m_explicitDirectory( src.m_explicitDirectory )
    , m_resultEntryFlags( src.m_resultEntryFlags )
    , m_firstBlockRef( src.m_firstBlockRef )
    , m_blockRefCount( src.m_blockRefCount )
    , m_offsetInFirstBlock( src.m_offsetInFirstBlock )
    , m_resultSize( src.m_resultSize )
    , m_baseSize( src.m_baseSize )
    , m_extensions( src.m_extensions )
    , m_codecIdx( src.m_codecIdx )
    , m_archiveTypeIdx( src.m_archiveTypeIdx )
    , m_hasContentDigest( src.m_hasContentDigest )
{GUCEF_TRACE;

    memcpy( m_contentDigest, src.m_contentDigest, sizeof( m_contentDigest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaEntry&
CGupPackDeltaEntry::operator=( const CGupPackDeltaEntry& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_name = src.m_name;
        m_operation = src.m_operation;
        m_directory = src.m_directory;
        m_explicitDirectory = src.m_explicitDirectory;
        m_resultEntryFlags = src.m_resultEntryFlags;
        m_firstBlockRef = src.m_firstBlockRef;
        m_blockRefCount = src.m_blockRefCount;
        m_offsetInFirstBlock = src.m_offsetInFirstBlock;
        m_resultSize = src.m_resultSize;
        m_baseSize = src.m_baseSize;
        m_extensions = src.m_extensions;
        m_codecIdx = src.m_codecIdx;
        m_archiveTypeIdx = src.m_archiveTypeIdx;
        m_hasContentDigest = src.m_hasContentDigest;
        memcpy( m_contentDigest, src.m_contentDigest, sizeof( m_contentDigest ) );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaEntry::~CGupPackDeltaEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaEntry::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaFormat::EOperation
CGupPackDeltaEntry::GetOperation( void ) const
{GUCEF_TRACE;

    return m_operation;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetOperation( CGupPackDeltaFormat::EOperation value )
{GUCEF_TRACE;

    m_operation = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaEntry::GetDirectory( void ) const
{GUCEF_TRACE;

    return m_directory;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetDirectory( bool value )
{GUCEF_TRACE;

    m_directory = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaEntry::GetExplicitDirectory( void ) const
{GUCEF_TRACE;

    return m_explicitDirectory;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetExplicitDirectory( bool value )
{GUCEF_TRACE;

    m_explicitDirectory = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaEntry::GetResultEntryFlags( void ) const
{GUCEF_TRACE;

    return m_resultEntryFlags;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetResultEntryFlags( UInt32 value )
{GUCEF_TRACE;

    m_resultEntryFlags = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaEntry::GetFirstBlockRef( void ) const
{GUCEF_TRACE;

    return m_firstBlockRef;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetFirstBlockRef( UInt32 value )
{GUCEF_TRACE;

    m_firstBlockRef = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaEntry::GetBlockRefCount( void ) const
{GUCEF_TRACE;

    return m_blockRefCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetBlockRefCount( UInt32 value )
{GUCEF_TRACE;

    m_blockRefCount = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaEntry::GetOffsetInFirstBlock( void ) const
{GUCEF_TRACE;

    return m_offsetInFirstBlock;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetOffsetInFirstBlock( UInt32 value )
{GUCEF_TRACE;

    m_offsetInFirstBlock = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaEntry::GetResultSize( void ) const
{GUCEF_TRACE;

    return m_resultSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetResultSize( UInt64 value )
{GUCEF_TRACE;

    m_resultSize = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaEntry::GetBaseSize( void ) const
{GUCEF_TRACE;

    return m_baseSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetBaseSize( UInt64 value )
{GUCEF_TRACE;

    m_baseSize = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CGupPackDeltaEntry::GetExtensions( void ) const
{GUCEF_TRACE;

    return m_extensions;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetExtensions( const CORE::CDynamicBuffer& value )
{GUCEF_TRACE;

    m_extensions = value;
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackDeltaEntry::GetCodecIdx( void ) const
{GUCEF_TRACE;

    return m_codecIdx;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetCodecIdx( UInt16 value )
{GUCEF_TRACE;

    m_codecIdx = value;
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackDeltaEntry::GetArchiveTypeIdx( void ) const
{GUCEF_TRACE;

    return m_archiveTypeIdx;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetArchiveTypeIdx( UInt16 value )
{GUCEF_TRACE;

    m_archiveTypeIdx = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaEntry::GetHasContentDigest( void ) const
{GUCEF_TRACE;

    return m_hasContentDigest;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetHasContentDigest( bool value )
{GUCEF_TRACE;

    m_hasContentDigest = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackDeltaEntry::GetContentDigest( void ) const
{GUCEF_TRACE;

    return m_contentDigest;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaEntry::SetContentDigest( const UInt8* value32 )
{GUCEF_TRACE;

    if ( value32 != m_contentDigest )
        memcpy( m_contentDigest, value32, sizeof( m_contentDigest ) );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
