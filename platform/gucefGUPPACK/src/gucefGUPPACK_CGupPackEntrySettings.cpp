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

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#include "gucefGUPPACK_CGupPackEntrySettings.h"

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

CGupPackEntrySettings::CGupPackEntrySettings( void )
    : m_scope( GUPPACK_SCOPE_NONE )
    , m_codecFamily( CORE::CoreCodecTypes::CompressionCodec )
    , m_codecType( "deflate" )
    , m_codecParams()
    , m_passthrough( false )
    , m_allowSolid( true )
    , m_isArchive( false )
    , m_archiveType()
    , m_modificationTimeMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackEntrySettings::CGupPackEntrySettings( const CGupPackEntrySettings& src )
    : m_scope( src.m_scope )
    , m_codecFamily( src.m_codecFamily )
    , m_codecType( src.m_codecType )
    , m_codecParams( src.m_codecParams )
    , m_passthrough( src.m_passthrough )
    , m_allowSolid( src.m_allowSolid )
    , m_isArchive( src.m_isArchive )
    , m_archiveType( src.m_archiveType )
    , m_modificationTimeMs( src.m_modificationTimeMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackEntrySettings&
CGupPackEntrySettings::operator=( const CGupPackEntrySettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_scope = src.m_scope;
        m_codecFamily = src.m_codecFamily;
        m_codecType = src.m_codecType;
        m_codecParams = src.m_codecParams;
        m_passthrough = src.m_passthrough;
        m_allowSolid = src.m_allowSolid;
        m_isArchive = src.m_isArchive;
        m_archiveType = src.m_archiveType;
        m_modificationTimeMs = src.m_modificationTimeMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackEntrySettings::~CGupPackEntrySettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

EGupPackCompressionScope
CGupPackEntrySettings::GetScope( void ) const
{GUCEF_TRACE;

    return m_scope;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetScope( EGupPackCompressionScope value )
{GUCEF_TRACE;

    m_scope = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackEntrySettings::GetCodecFamily( void ) const
{GUCEF_TRACE;

    return m_codecFamily;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetCodecFamily( const CORE::CString& value )
{GUCEF_TRACE;

    m_codecFamily = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackEntrySettings::GetCodecType( void ) const
{GUCEF_TRACE;

    return m_codecType;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetCodecType( const CORE::CString& value )
{GUCEF_TRACE;

    m_codecType = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CGupPackEntrySettings::GetCodecParams( void ) const
{GUCEF_TRACE;

    return m_codecParams;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetCodecParams( const CORE::CString::StringMap& value )
{GUCEF_TRACE;

    m_codecParams = value;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetCodecParamValue( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    m_codecParams[ key ] = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntrySettings::GetPassthrough( void ) const
{GUCEF_TRACE;

    return m_passthrough;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetPassthrough( bool value )
{GUCEF_TRACE;

    m_passthrough = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntrySettings::GetAllowSolid( void ) const
{GUCEF_TRACE;

    return m_allowSolid;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetAllowSolid( bool value )
{GUCEF_TRACE;

    m_allowSolid = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntrySettings::GetIsArchive( void ) const
{GUCEF_TRACE;

    return m_isArchive;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetIsArchive( bool value )
{GUCEF_TRACE;

    m_isArchive = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackEntrySettings::GetArchiveType( void ) const
{GUCEF_TRACE;

    return m_archiveType;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetArchiveType( const CORE::CString& value )
{GUCEF_TRACE;

    m_archiveType = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackEntrySettings::GetModificationTimeMs( void ) const
{GUCEF_TRACE;

    return m_modificationTimeMs;
}

/*-------------------------------------------------------------------------*/

void
CGupPackEntrySettings::SetModificationTimeMs( UInt64 value )
{GUCEF_TRACE;

    m_modificationTimeMs = value;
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
