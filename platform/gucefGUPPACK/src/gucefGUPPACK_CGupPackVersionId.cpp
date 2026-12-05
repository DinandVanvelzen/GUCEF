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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackVersionId.h"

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

CGupPackVersionId::CGupPackVersionId( void )
    : m_generation( 0 )
    , m_kind( GUPPACK_VERSION_UNKNOWN )
{GUCEF_TRACE;

    memset( m_packId, 0, sizeof( m_packId ) );
    memset( m_titleId, 0, sizeof( m_titleId ) );
    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackVersionId::CGupPackVersionId( const CGupPackVersionId& src )
    : m_generation( src.m_generation )
    , m_kind( src.m_kind )
{GUCEF_TRACE;

    memcpy( m_packId, src.m_packId, sizeof( m_packId ) );
    memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
    memcpy( m_digest, src.m_digest, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackVersionId&
CGupPackVersionId::operator=( const CGupPackVersionId& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        memcpy( m_packId, src.m_packId, sizeof( m_packId ) );
        memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
        m_generation = src.m_generation;
        m_kind = src.m_kind;
        memcpy( m_digest, src.m_digest, sizeof( m_digest ) );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackVersionId::~CGupPackVersionId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackVersionId::GetPackId( void ) const
{GUCEF_TRACE;

    return m_packId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackVersionId::SetPackId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_packId )
        memcpy( m_packId, value16, sizeof( m_packId ) );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackVersionId::GetTitleId( void ) const
{GUCEF_TRACE;

    return m_titleId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackVersionId::SetTitleId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_titleId )
        memcpy( m_titleId, value16, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackVersionId::GetGeneration( void ) const
{GUCEF_TRACE;

    return m_generation;
}

/*-------------------------------------------------------------------------*/

void
CGupPackVersionId::SetGeneration( UInt64 value )
{GUCEF_TRACE;

    m_generation = value;
}

/*-------------------------------------------------------------------------*/

EGupPackVersionKind
CGupPackVersionId::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CGupPackVersionId::SetKind( EGupPackVersionKind value )
{GUCEF_TRACE;

    m_kind = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackVersionId::GetDigest( void ) const
{GUCEF_TRACE;

    return m_digest;
}

/*-------------------------------------------------------------------------*/

void
CGupPackVersionId::SetDigest( const UInt8* value32 )
{GUCEF_TRACE;

    if ( value32 != m_digest )
        memcpy( m_digest, value32, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVersionId::IsKnown( void ) const
{GUCEF_TRACE;

    return m_kind != GUPPACK_VERSION_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVersionId::IsSamePack( const CGupPackVersionId& other ) const
{GUCEF_TRACE;

    return 0 == memcmp( m_packId, other.m_packId, 16 ) && 0 == memcmp( m_titleId, other.m_titleId, 16 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackVersionId::IsSameVersion( const CGupPackVersionId& other ) const
{GUCEF_TRACE;

    return IsSamePack( other ) && m_generation == other.m_generation && m_kind == other.m_kind && 0 == memcmp( m_digest, other.m_digest, 32 );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
HexText( const UInt8* bytes, UInt32 count )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < count; ++i )
    {
        text += CORE::CString( digits + ( bytes[ i ] >> 4 ), 1 );
        text += CORE::CString( digits + ( bytes[ i ] & 15 ), 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackVersionId::Describe( void ) const
{GUCEF_TRACE;

    const char* kindText = "unknown";
    if ( m_kind == GUPPACK_VERSION_SIGNED_ROOT )
        kindText = "signed root";
    else if ( m_kind == GUPPACK_VERSION_CONTENT_CATALOG )
        kindText = "content catalog";
    return "pack " + HexText( m_packId, 16 ) + " generation " + CORE::UInt64ToString( m_generation ) + " " + kindText + " digest " + HexText( m_digest, 32 );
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
