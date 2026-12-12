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
IsNumeric( const std::string& text )
{GUCEF_TRACE;

    if ( text.empty() )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
        if ( !IsDigit( text[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static std::string
LowerCase( const std::string& text )
{GUCEF_TRACE;

    std::string result = text;
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return result;
}

/*-------------------------------------------------------------------------*/

static std::vector< std::string >
Split( const std::string& text, char separator )
{GUCEF_TRACE;

    std::vector< std::string > parts;
    size_t start = 0;
    while ( true )
    {
        const size_t end = text.find( separator, start );
        if ( std::string::npos == end )
        {
            parts.push_back( text.substr( start ) );
            return parts;
        }
        parts.push_back( text.substr( start, end - start ) );
        start = end + 1;
    }
}

/*-------------------------------------------------------------------------*/

/** Splits a version into the numeric core and the pre-release label, dropping the build metadata */
static void
SplitVersion( const std::string& version, std::string& core, std::string& label )
{GUCEF_TRACE;

    std::string text = version;
    const size_t plus = text.find( '+' );
    if ( std::string::npos != plus )
        text = text.substr( 0, plus );
    const size_t dash = text.find( '-' );
    if ( std::string::npos != dash )
    {
        label = text.substr( dash + 1 );
        core = text.substr( 0, dash );
    }
    else
    {
        label.clear();
        core = text;
    }
}

/*-------------------------------------------------------------------------*/

/** Compares two strings of digits as numbers of any length */
static int
CompareNumbers( const std::string& a, const std::string& b )
{GUCEF_TRACE;

    size_t ia = 0, ib = 0;
    while ( ia + 1 < a.size() && a[ ia ] == '0' ) ++ia;
    while ( ib + 1 < b.size() && b[ ib ] == '0' ) ++ib;
    const size_t la = a.size() - ia, lb = b.size() - ib;
    if ( la != lb )
        return la < lb ? -1 : 1;
    const int c = a.compare( ia, la, b, ib, lb );
    return c < 0 ? -1 : ( c > 0 ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

static std::string
StripLeadingZeros( const std::string& number )
{GUCEF_TRACE;

    size_t i = 0;
    while ( i + 1 < number.size() && number[ i ] == '0' )
        ++i;
    return number.substr( i );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

std::string
CNuGetUtils::NormalizeVersion( const std::string& version )
{GUCEF_TRACE;

    std::string core, label;
    SplitVersion( LowerCase( version ), core, label );
    std::vector< std::string > parts = Split( core, '.' );
    for ( size_t i=0; i<parts.size(); ++i )
        parts[ i ] = StripLeadingZeros( parts[ i ] );
    while ( parts.size() > 3 && parts.back() == "0" )
        parts.pop_back();
    while ( parts.size() < 3 )
        parts.push_back( "0" );

    std::string result;
    for ( size_t i=0; i<parts.size(); ++i )
        result += ( i > 0 ? "." : "" ) + parts[ i ];
    if ( !label.empty() )
        result += "-" + label;
    return result;
}

/*-------------------------------------------------------------------------*/

int
CNuGetUtils::CompareVersions( const std::string& a, const std::string& b )
{GUCEF_TRACE;

    std::string coreA, labelA, coreB, labelB;
    SplitVersion( a, coreA, labelA );
    SplitVersion( b, coreB, labelB );

    std::vector< std::string > partsA = Split( coreA, '.' );
    std::vector< std::string > partsB = Split( coreB, '.' );
    const size_t count = std::max( partsA.size(), partsB.size() );
    for ( size_t i=0; i<count; ++i )
    {
        const int c = CompareNumbers( i < partsA.size() ? partsA[ i ] : "0", i < partsB.size() ? partsB[ i ] : "0" );
        if ( 0 != c )
            return c;
    }

    // a version with a label comes before the same version without
    if ( labelA.empty() || labelB.empty() )
        return labelA.empty() == labelB.empty() ? 0 : ( labelA.empty() ? 1 : -1 );

    std::vector< std::string > idsA = Split( LowerCase( labelA ), '.' );
    std::vector< std::string > idsB = Split( LowerCase( labelB ), '.' );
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
            c = idsA[ i ].compare( idsB[ i ] ) < 0 ? -1 : ( idsA[ i ].compare( idsB[ i ] ) > 0 ? 1 : 0 );
        if ( 0 != c )
            return c;
    }
    if ( idsA.size() == idsB.size() )
        return 0;
    return idsA.size() < idsB.size() ? -1 : 1;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetUtils::IsPrerelease( const std::string& version )
{GUCEF_TRACE;

    std::string core, label;
    SplitVersion( version, core, label );
    return !label.empty();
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
CNuGetUtils::Base64ToHex( const std::string& base64 )
{GUCEF_TRACE;

    if ( base64.empty() )
        return CORE::CString();
    std::vector< CORE::UInt8 > bytes( base64.size() );
    CORE::UInt32 used = 0;
    if ( !CORE::Base64Decode( CORE::CString( base64 ), &bytes[ 0 ], (CORE::UInt32) bytes.size(), used ) || 0 == used )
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
