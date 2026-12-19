/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefINPUT_CGamepadMappingDatabase.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char HexDigits[] = "0123456789abcdef";

/*-------------------------------------------------------------------------*/

void
WriteByte( char* out, UInt8 value )
{GUCEF_TRACE;

    out[ 0 ] = HexDigits[ ( value >> 4 ) & 0xF ];
    out[ 1 ] = HexDigits[ value & 0xF ];
}

/*-------------------------------------------------------------------------*/

void
WriteLe16( char* out, UInt16 value )
{GUCEF_TRACE;

    WriteByte( out, (UInt8)( value & 0xFF ) );
    WriteByte( out + 2, (UInt8)( ( value >> 8 ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

Int32
HexValue( char c )
{GUCEF_TRACE;

    if ( c >= '0' && c <= '9' ) return c - '0';
    if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
    if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
ReadLe16( const char* text, UInt16& value )
{GUCEF_TRACE;

    Int32 d[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        d[ i ] = HexValue( text[ i ] );
        if ( d[ i ] < 0 )
            return false;
    }
    value = (UInt16)( ( d[ 0 ] << 4 ) | d[ 1 ] | ( ( ( d[ 2 ] << 4 ) | d[ 3 ] ) << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
ZeroRange( const CString& guid, UInt32 firstChar, UInt32 charCount )
{GUCEF_TRACE;

    if ( 32 != guid.Length() )
        return guid;
    char buffer[ 33 ];
    memcpy( buffer, guid.C_String(), 32 );
    buffer[ 32 ] = '\0';
    for ( UInt32 i=0; i<charCount; ++i )
        buffer[ firstChar + i ] = '0';
    return CString( buffer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadMappingDatabase::CGamepadMappingDatabase( void )
    : m_mappings()
    , m_platformFilter( GetCurrentPlatformName() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CGamepadMappingDatabase::GetCurrentPlatformName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "Windows";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    return "Linux";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )
    return "Mac OS X";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    return "Android";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS )
    return "iOS";
    #else
    return "";
    #endif
}

/*-------------------------------------------------------------------------*/

void
CGamepadMappingDatabase::SetPlatformFilter( const CString& platformName )
{GUCEF_TRACE;

    m_platformFilter = platformName;
}

/*-------------------------------------------------------------------------*/

const CString&
CGamepadMappingDatabase::GetPlatformFilter( void ) const
{GUCEF_TRACE;

    return m_platformFilter;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMappingDatabase::AddMapping( const CGamepadMapping& mapping )
{GUCEF_TRACE;

    if ( mapping.GetGuid().IsNULLOrEmpty() )
        return false;
    if ( !m_platformFilter.IsNULLOrEmpty() && !mapping.GetPlatform().IsNULLOrEmpty() &&
         !mapping.GetPlatform().Equals( m_platformFilter, false ) )
        return false;
    m_mappings[ mapping.GetGuid() ] = mapping;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMappingDatabase::AddMappingLine( const CString& line, bool quiet )
{GUCEF_TRACE;

    CGamepadMapping mapping;
    CString error;
    if ( !mapping.Parse( line, &error ) )
    {
        if ( !quiet )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGamepadMappingDatabase: rejected a mapping line: " << error );
        return false;
    }
    return AddMapping( mapping );
}

/*-------------------------------------------------------------------------*/

UInt32
CGamepadMappingDatabase::AddMappingsFromText( const CString& text, UInt32* rejectedLineCount )
{GUCEF_TRACE;

    UInt32 added = 0;
    UInt32 rejected = 0;
    CString firstError;

    const char* p = text.C_String();
    const char* end = p + ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    CString line;
    while ( p < end )
    {
        const char* lineEnd = p;
        while ( lineEnd < end && '\n' != *lineEnd && '\r' != *lineEnd )
            ++lineEnd;

        const char* b = p;
        while ( b < lineEnd && ( ' ' == *b || '\t' == *b ) )
            ++b;
        if ( b < lineEnd && '#' != *b )
        {
            line.Set( b, (UInt32)( lineEnd - b ) );
            CGamepadMapping mapping;
            CString error;
            if ( mapping.Parse( line, &error ) )
            {
                if ( AddMapping( mapping ) )
                    ++added;
            }
            else
            {
                if ( 0 == rejected )
                    firstError = error;
                ++rejected;
            }
        }

        p = lineEnd;
        while ( p < end && ( '\n' == *p || '\r' == *p ) )
            ++p;
    }

    if ( rejected > 0 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGamepadMappingDatabase: rejected " << rejected
                           << " mapping line(s), the first: " << firstError );
    }
    if ( GUCEF_NULL != rejectedLineCount )
        *rejectedLineCount = rejected;
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMappingDatabase::LoadFromFile( const CString& filePath, UInt32* addedCount )
{GUCEF_TRACE;

    CString text;
    if ( !CORE::LoadTextFileAsString( filePath, text ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGamepadMappingDatabase: cannot read the mapping file " << filePath );
        return false;
    }
    const UInt32 added = AddMappingsFromText( text );
    if ( GUCEF_NULL != addedCount )
        *addedCount = added;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CGamepadMappingDatabase: " << added << " mapping(s) from " << filePath );
    return true;
}

/*-------------------------------------------------------------------------*/

const CGamepadMapping*
CGamepadMappingDatabase::FindMapping( const CString& guid ) const
{GUCEF_TRACE;

    const CString lower = guid.Lowercase();
    TMappingMap::const_iterator i = m_mappings.find( lower );
    if ( i != m_mappings.end() )
        return &(*i).second;

    const CString withoutCrc = ClearGuidCrc( lower );
    i = m_mappings.find( withoutCrc );
    if ( i != m_mappings.end() )
        return &(*i).second;

    const CString withoutVersion = ClearGuidVersion( withoutCrc );
    i = m_mappings.find( withoutVersion );
    if ( i != m_mappings.end() )
        return &(*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CGamepadMapping*
CGamepadMappingDatabase::FindMappingByName( const CString& name ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return GUCEF_NULL;
    for ( TMappingMap::const_iterator i=m_mappings.begin(); i!=m_mappings.end(); ++i )
        if ( (*i).second.GetName() == name )
            return &(*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMappingDatabase::RemoveMapping( const CString& guid )
{GUCEF_TRACE;

    return m_mappings.erase( guid.Lowercase() ) > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CGamepadMappingDatabase::GetMappingCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mappings.size();
}

/*-------------------------------------------------------------------------*/

void
CGamepadMappingDatabase::Clear( void )
{GUCEF_TRACE;

    m_mappings.clear();
}

/*-------------------------------------------------------------------------*/

CString
CGamepadMappingDatabase::BuildGuid( UInt16 bus, UInt16 vendorId, UInt16 productId, UInt16 version,
                                    const CString& name, UInt8 driverSignature, UInt8 driverData )
{GUCEF_TRACE;

    char buffer[ 33 ];
    memset( buffer, '0', 32 );
    buffer[ 32 ] = '\0';

    WriteLe16( buffer, bus );
    // bytes 2 and 3: the CRC of the name, left 0 so database entries without a CRC match
    if ( 0 != vendorId || 0 != productId )
    {
        WriteLe16( buffer + 8, vendorId );
        WriteLe16( buffer + 16, productId );
        WriteLe16( buffer + 24, version );
        WriteByte( buffer + 28, driverSignature );
        WriteByte( buffer + 30, driverData );
    }
    else
    {
        // no ids: the name fills bytes 4 to 15
        const char* n = name.C_String();
        const UInt32 length = (UInt32) strlen( n );
        for ( UInt32 i=0; i<12 && i<length; ++i )
            WriteByte( buffer + 8 + i * 2, (UInt8) n[ i ] );
    }
    return CString( buffer );
}

/*-------------------------------------------------------------------------*/

CString
CGamepadMappingDatabase::ClearGuidCrc( const CString& guid )
{GUCEF_TRACE;

    return ZeroRange( guid, 4, 4 );
}

/*-------------------------------------------------------------------------*/

CString
CGamepadMappingDatabase::ClearGuidVersion( const CString& guid )
{GUCEF_TRACE;

    return ZeroRange( guid, 24, 4 );
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMappingDatabase::ParseGuid( const CString& guid, UInt16& bus, UInt16& vendorId, UInt16& productId, UInt16& version )
{GUCEF_TRACE;

    if ( 32 != guid.Length() )
        return false;
    const char* p = guid.C_String();
    return ReadLe16( p, bus ) && ReadLe16( p + 8, vendorId ) && ReadLe16( p + 16, productId ) && ReadLe16( p + 24, version );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
