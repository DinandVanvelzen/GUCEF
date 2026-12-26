/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#include <algorithm>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSHA512_H
#include "gucefCORE_CSha512.h"
#define GUCEF_CORE_CSHA512_H
#endif /* GUCEF_CORE_CSHA512_H ? */

#include "ProjectGenNuGetPackages_CNuGetUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace NUGETPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsDigit( char c )
{GUCEF_TRACE;

    return c >= '0' && c <= '9';
}

/*-------------------------------------------------------------------------*/

static bool
IsNumeric( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return false;
    const char* s = text.C_String();
    const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( CORE::UInt32 i=0; i<len; ++i )
        if ( !IsDigit( s[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
Split( const CORE::CString& text, char separator )
{GUCEF_TRACE;

    CORE::CString::StringVector parts;
    const char* s = text.C_String();
    const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::UInt32 start = 0;
    while ( true )
    {
        CORE::UInt32 end = start;
        while ( end < len && s[ end ] != separator )
            ++end;
        CORE::CString part;
        if ( end > start )
            part.Set( s + start, end - start );
        parts.push_back( part );
        if ( end >= len )
            return parts;
        start = end + 1;
    }
}

/*-------------------------------------------------------------------------*/

/** Splits a version into the numeric core and the pre-release label, dropping the build metadata */
static void
SplitVersion( const CORE::CString& version, CORE::CString& core, CORE::CString& label )
{GUCEF_TRACE;

    CORE::CString text = version;
    CORE::Int32 plus = text.HasChar( '+', true );
    if ( plus >= 0 )
        text = text.SubstrToIndex( static_cast< CORE::UInt32 >( plus ), true );
    CORE::Int32 dash = text.HasChar( '-', true );
    if ( dash >= 0 )
    {
        label = text.SubstrToIndex( static_cast< CORE::UInt32 >( dash + 1 ), false );
        core = text.SubstrToIndex( static_cast< CORE::UInt32 >( dash ), true );
    }
    else
    {
        label.Clear();
        core = text;
    }
}

/*-------------------------------------------------------------------------*/

/** Compares two strings of digits as numbers of any length */
static int
CompareNumbers( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    const char* sa = a.C_String();
    const char* sb = b.C_String();
    const CORE::UInt32 lenA = a.ByteSize() > 0 ? a.ByteSize() - 1 : 0;
    const CORE::UInt32 lenB = b.ByteSize() > 0 ? b.ByteSize() - 1 : 0;
    CORE::UInt32 ia = 0, ib = 0;
    while ( ia + 1 < lenA && sa[ ia ] == '0' ) ++ia;
    while ( ib + 1 < lenB && sb[ ib ] == '0' ) ++ib;
    const CORE::UInt32 la = lenA - ia, lb = lenB - ib;
    if ( la != lb )
        return la < lb ? -1 : 1;
    const int c = la > 0 ? memcmp( sa + ia, sb + ib, la ) : 0;
    return c < 0 ? -1 : ( c > 0 ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
StripLeadingZeros( const CORE::CString& number )
{GUCEF_TRACE;

    const char* s = number.C_String();
    const CORE::UInt32 len = number.ByteSize() > 0 ? number.ByteSize() - 1 : 0;
    CORE::UInt32 i = 0;
    while ( i + 1 < len && s[ i ] == '0' )
        ++i;
    CORE::CString result;
    if ( len > i )
        result.Set( s + i, len - i );
    return result;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CNuGetUtils::NormalizeVersion( const CORE::CString& version )
{GUCEF_TRACE;

    CORE::CString core, label;
    SplitVersion( version.Lowercase(), core, label );
    CORE::CString::StringVector parts = Split( core, '.' );
    for ( size_t i=0; i<parts.size(); ++i )
        parts[ i ] = StripLeadingZeros( parts[ i ] );
    while ( parts.size() > 3 && parts.back() == "0" )
        parts.pop_back();
    while ( parts.size() < 3 )
        parts.push_back( "0" );

    CORE::CString result;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( i > 0 )
            result += '.';
        result += parts[ i ];
    }
    if ( !label.IsNULLOrEmpty() )
    {
        result += '-';
        result += label;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

int
CNuGetUtils::CompareVersions( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    CORE::CString coreA, labelA, coreB, labelB;
    SplitVersion( a, coreA, labelA );
    SplitVersion( b, coreB, labelB );

    CORE::CString::StringVector partsA = Split( coreA, '.' );
    CORE::CString::StringVector partsB = Split( coreB, '.' );
    const size_t count = std::max( partsA.size(), partsB.size() );
    for ( size_t i=0; i<count; ++i )
    {
        const int c = CompareNumbers( i < partsA.size() ? partsA[ i ] : CORE::CString( "0" ), i < partsB.size() ? partsB[ i ] : CORE::CString( "0" ) );
        if ( 0 != c )
            return c;
    }

    // a version with a label comes before the same version without
    if ( labelA.IsNULLOrEmpty() || labelB.IsNULLOrEmpty() )
        return labelA.IsNULLOrEmpty() == labelB.IsNULLOrEmpty() ? 0 : ( labelA.IsNULLOrEmpty() ? 1 : -1 );

    CORE::CString::StringVector idsA = Split( labelA.Lowercase(), '.' );
    CORE::CString::StringVector idsB = Split( labelB.Lowercase(), '.' );
    for ( size_t i=0; i<idsA.size() && i<idsB.size(); ++i )
    {
        const bool numericA = IsNumeric( idsA[ i ] );
        const bool numericB = IsNumeric( idsB[ i ] );
        int c = 0;
        if ( numericA && numericB )
            c = CompareNumbers( idsA[ i ], idsB[ i ] );
        else
        if ( numericA != numericB )
            c = numericA ? -1 : 1;
        else
        {
            const int cmp = strcmp( idsA[ i ].C_String(), idsB[ i ].C_String() );
            c = cmp < 0 ? -1 : ( cmp > 0 ? 1 : 0 );
        }
        if ( 0 != c )
            return c;
    }
    if ( idsA.size() == idsB.size() )
        return 0;
    return idsA.size() < idsB.size() ? -1 : 1;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetUtils::IsPrerelease( const CORE::CString& version )
{GUCEF_TRACE;

    CORE::CString core, label;
    SplitVersion( version, core, label );
    return !label.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CNuGetUtils::IsPlainName( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || name.C_String()[ 0 ] == '.' )
        return false;
    const char* c = name.C_String();
    while ( *c != '\0' )
    {
        const bool plain = ( *c >= 'a' && *c <= 'z' ) || ( *c >= 'A' && *c <= 'Z' ) || IsDigit( *c ) ||
                           *c == '.' || *c == '-' || *c == '_' || *c == '+';
        if ( !plain )
            return false;
        ++c;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNuGetUtils::Base64ToHex( const CORE::CString& base64 )
{GUCEF_TRACE;

    if ( base64.IsNULLOrEmpty() )
        return CORE::CString();
    const CORE::UInt32 b64Len = base64.ByteSize() > 0 ? base64.ByteSize() - 1 : 0;
    if ( 0 == b64Len )
        return CORE::CString();
    GUCEF::vector< CORE::UInt8 > bytes( b64Len );
    CORE::UInt32 used = 0;
    if ( !CORE::Base64Decode( base64, &bytes[ 0 ], static_cast< CORE::UInt32 >( bytes.size() ), used ) || 0 == used )
        return CORE::CString();
    return CORE::Base16Encode( &bytes[ 0 ], used ).Lowercase();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNuGetUtils::Sha512OfFile( const CORE::CString& filePath )
{GUCEF_TRACE;

    if ( !CORE::FileExists( filePath ) )
        return CORE::CString();

    static const CORE::UInt32 chunkSize = 1024 * 1024;
    const CORE::UInt64 fileSize = CORE::FileSize( filePath );

    CORE::CSha512 hash;
    CORE::CDynamicBuffer chunk;
    CORE::UInt64 offset = 0;
    while ( offset < fileSize )
    {
        const CORE::UInt64 remaining = fileSize - offset;
        const CORE::Int32 bytesWanted = (CORE::Int32) ( remaining < chunkSize ? remaining : chunkSize );
        chunk.Clear( true );
        if ( !chunk.LoadContentFromFile( filePath, (CORE::UInt32) offset, bytesWanted ) || chunk.GetDataSize() != (CORE::UInt32) bytesWanted )
            return CORE::CString();
        hash.Update( chunk.GetConstBufferPtr(), chunk.GetDataSize() );
        offset += (CORE::UInt64) bytesWanted;
    }

    CORE::UInt8 digest[ CORE::CSha512::DigestSize ];
    hash.Final( digest );
    return CORE::Base16Encode( digest, CORE::CSha512::DigestSize ).Lowercase();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNuGetUtils::GetDefaultRuntimeId( void )
{GUCEF_TRACE;

    #if GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_ARM64
    const char* arch = "arm64";
    #elif GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_ARM
    const char* arch = "arm";
    #elif GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_X86
    const char* arch = "x86";
    #else
    const char* arch = "x64";
    #endif

    #if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN
    const char* os = "win";
    #elif GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS
    const char* os = "osx";
    #elif GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID
    const char* os = "android";
    #else
    const char* os = "linux";
    #endif

    return CORE::CString( os ) + "-" + arch;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetUtils::LooksLikeRuntimeId( const CORE::CString& name )
{GUCEF_TRACE;

    static const char* prefixes[] = { "win-", "win7-", "win10-", "win11-", "linux-", "osx-", "android-", "ios-", "freebsd-", "browser-", "tizen-", GUCEF_NULL };
    for ( int i=0; GUCEF_NULL != prefixes[ i ]; ++i )
        if ( name.StartsWith( prefixes[ i ] ) )
            return true;
    return name == "any" || name == "unix" || name == "win" || name == "linux" || name == "osx";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace NUGETPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
