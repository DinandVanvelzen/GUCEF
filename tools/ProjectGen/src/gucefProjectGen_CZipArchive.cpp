/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#include "gucefProjectGen_CZipArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static unsigned long
ReadLe16( const unsigned char* p )
{GUCEF_TRACE;

    return (unsigned long) p[ 0 ] | ( (unsigned long) p[ 1 ] << 8 );
}

/*-------------------------------------------------------------------------*/

static unsigned long
ReadLe32( const unsigned char* p )
{GUCEF_TRACE;

    return (unsigned long) p[ 0 ] | ( (unsigned long) p[ 1 ] << 8 ) | ( (unsigned long) p[ 2 ] << 16 ) | ( (unsigned long) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

static CORE::UInt64
ReadLe64( const unsigned char* p )
{GUCEF_TRACE;

    return (CORE::UInt64) ReadLe32( p ) | ( (CORE::UInt64) ReadLe32( p + 4 ) << 32 );
}

/*-------------------------------------------------------------------------*/

static bool
ReadFileRange( const CORE::CString& filePath, CORE::UInt64 offset, CORE::UInt64 size, CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    buffer.Clear( true );
    if ( 0 == size )
        return true;
    if ( size > 0x7FFFFFFF || offset > 0xFFFFFFFF )
        return false;
    return buffer.LoadContentFromFile( filePath, (CORE::UInt32) offset, (CORE::Int32) size ) && buffer.GetDataSize() == (CORE::UInt32) size;
}

bool
IsSharedLibraryName( const std::string& name )
{GUCEF_TRACE;

    // lib<name>.so, lib<name>.so.1.2.3 and lib<name>.1.dylib: a link has no slash, and sits next to the file it points at
    if ( name.find( '/' ) != std::string::npos || name.find( '\\' ) != std::string::npos )
        return false;
    return name.find( ".so" ) != std::string::npos || name.find( ".dylib" ) != std::string::npos;
}

/*-------------------------------------------------------------------------*/


}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CZipArchive::ReadEntries( const CORE::CString& filePath, TZipEntryVector& entries )
{GUCEF_TRACE;

    entries.clear();
    if ( !CORE::FileExists( filePath ) )
        return false;
    const CORE::UInt64 fileSize = CORE::FileSize( filePath );
    if ( fileSize < 22 || fileSize > 0xFFFFFFFFULL )
        return false;

    // the end of central directory record is in the last 64 KiB and 22 bytes
    const CORE::UInt64 tailSize = fileSize < 65557 ? fileSize : 65557;
    const CORE::UInt64 tailStart = fileSize - tailSize;
    CORE::CDynamicBuffer tail;
    if ( !ReadFileRange( filePath, tailStart, tailSize, tail ) )
        return false;
    const unsigned char* t = static_cast< const unsigned char* >( tail.GetConstBufferPtr() );

    CORE::Int64 eocd = -1;
    for ( CORE::Int64 i = (CORE::Int64) tailSize - 22; i >= 0; --i )
    {
        if ( ReadLe32( t + i ) == 0x06054b50UL )
        {
            const CORE::UInt64 commentLength = ReadLe16( t + i + 20 );
            if ( (CORE::UInt64) i + 22 + commentLength == tailSize )
            {
                eocd = i;
                break;
            }
        }
    }
    if ( eocd < 0 )
        return false;

    CORE::UInt64 entryCount = ReadLe16( t + eocd + 10 );
    CORE::UInt64 directorySize = ReadLe32( t + eocd + 12 );
    CORE::UInt64 directoryOffset = ReadLe32( t + eocd + 16 );

    if ( entryCount == 0xFFFF || directorySize == 0xFFFFFFFFULL || directoryOffset == 0xFFFFFFFFULL )
    {
        // zip64: the locator sits right before the end record
        if ( eocd < 20 || ReadLe32( t + eocd - 20 ) != 0x07064b50UL )
            return false;
        const CORE::UInt64 recordOffset = ReadLe64( t + eocd - 20 + 8 );
        CORE::CDynamicBuffer record;
        if ( recordOffset + 56 > fileSize || !ReadFileRange( filePath, recordOffset, 56, record ) )
            return false;
        const unsigned char* r = static_cast< const unsigned char* >( record.GetConstBufferPtr() );
        if ( ReadLe32( r ) != 0x06064b50UL )
            return false;
        entryCount = ReadLe64( r + 32 );
        directorySize = ReadLe64( r + 40 );
        directoryOffset = ReadLe64( r + 48 );
    }

    if ( directorySize > 64 * 1024 * 1024 || directoryOffset + directorySize > fileSize || entryCount > 1000000 )
        return false;

    CORE::CDynamicBuffer directory;
    if ( !ReadFileRange( filePath, directoryOffset, directorySize, directory ) )
        return false;
    const unsigned char* d = static_cast< const unsigned char* >( directory.GetConstBufferPtr() );

    CORE::UInt64 pos = 0;
    for ( CORE::UInt64 e=0; e<entryCount; ++e )
    {
        if ( pos + 46 > directorySize || ReadLe32( d + pos ) != 0x02014b50UL )
            return false;
        const unsigned long madeBy = ReadLe16( d + pos + 4 );
        const CORE::UInt64 uncompressedSize = ReadLe32( d + pos + 24 );
        const CORE::UInt64 nameLength = ReadLe16( d + pos + 28 );
        const CORE::UInt64 extraLength = ReadLe16( d + pos + 30 );
        const CORE::UInt64 commentLength = ReadLe16( d + pos + 32 );
        const unsigned long externalAttributes = ReadLe32( d + pos + 38 );
        if ( pos + 46 + nameLength + extraLength + commentLength > directorySize )
            return false;

        SZipEntry entry;
        entry.name.assign( reinterpret_cast< const char* >( d + pos + 46 ), (size_t) nameLength );
        entry.uncompressedSize = uncompressedSize;
        entry.isDirectory = !entry.name.empty() && ( entry.name[ entry.name.size()-1 ] == '/' || entry.name[ entry.name.size()-1 ] == '\\' );
        // the upper half of the external attributes is the Unix mode when the archive was made on Unix (host 3)
        const unsigned long mode = ( madeBy >> 8 ) == 3 ? ( externalAttributes >> 16 ) : 0;
        entry.isSymbolicLink = ( mode & 0170000UL ) == 0120000UL;
        entries.push_back( entry );

        pos += 46 + nameLength + extraLength + commentLength;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZipArchive::ValidateEntries( const TZipEntryVector& entries, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::UInt64 totalSize = 0;
    std::vector< std::string > links;
    TZipEntryVector::const_iterator i = entries.begin();
    while ( i != entries.end() )
    {
        const std::string& name = (*i).name;
        if ( name.empty() )
        {
            problem = "an entry has no name";
            return false;
        }
        if ( name[ 0 ] == '/' || name[ 0 ] == '\\' || ( name.size() > 1 && name[ 1 ] == ':' ) )
        {
            problem = "entry \"" + CORE::CString( name ) + "\" is an absolute path";
            return false;
        }
        for ( size_t c=0; c<name.size(); ++c )
        {
            if ( (unsigned char) name[ c ] < 0x20 )
            {
                problem = "an entry name holds a control character";
                return false;
            }
        }

        std::string component;
        for ( size_t c=0; c<=name.size(); ++c )
        {
            if ( c == name.size() || name[ c ] == '/' || name[ c ] == '\\' )
            {
                if ( component == ".." )
                {
                    problem = "entry \"" + CORE::CString( name ) + "\" leaves the dir it is unpacked into";
                    return false;
                }
                component.clear();
            }
            else
                component += name[ c ];
        }

        if ( (*i).isSymbolicLink )
        {
            std::string leaf = name.substr( name.find_last_of( "/\\" ) == std::string::npos ? 0 : name.find_last_of( "/\\" ) + 1 );
            if ( !IsSharedLibraryName( leaf ) || (*i).uncompressedSize > 255 )
            {
                problem = "entry \"" + CORE::CString( name ) + "\" is a symbolic link that is not for a shared library";
                return false;
            }
            links.push_back( name + "/" );
        }
        totalSize += (*i).uncompressedSize;
        if ( totalSize > 16ULL * 1024 * 1024 * 1024 )
        {
            problem = "the package unpacks to more than 16 GiB";
            return false;
        }
        ++i;
    }

    // nothing may be unpacked through a link
    for ( size_t l=0; l<links.size(); ++l )
    {
        for ( i = entries.begin(); i != entries.end(); ++i )
        {
            if ( (*i).name.compare( 0, links[ l ].size(), links[ l ] ) == 0 )
            {
                problem = "entry \"" + CORE::CString( (*i).name ) + "\" is below a symbolic link";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZipArchive::ValidateLinks( const CORE::CString& dir, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL == data )
        return true;

    bool success = true;
    std::vector< CORE::CString > subDirs;
    do
    {
        CORE::CString name = CORE::DI_Name( data );
        if ( name == "." || name == ".." )
            continue;
        CORE::CString path = CORE::CombinePath( dir, name );
        if ( CORE::IsSymbolicLink( path ) )
        {
            CORE::CString target;
            if ( !CORE::ReadLink( path, target ) || target.IsNULLOrEmpty() || target.HasChar( '/' ) >= 0 ||
                 target.HasChar( '\\' ) >= 0 || target == ".." || target == "." || !CORE::FileExists( path ) )
            {
                problem = "\"" + path + "\" is a symbolic link that does not point at a file next to it";
                success = false;
            }
        }
        else
        if ( 0 == CORE::DI_Is_It_A_File( data ) )
            subDirs.push_back( path );
    }
    while ( success && 0 != CORE::DI_Next_Dir_Entry( data ) );
    CORE::DI_Cleanup( data );

    for ( size_t i=0; success && i<subDirs.size(); ++i )
        success = ValidateLinks( subDirs[ i ], problem );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CZipArchive::Extract( const CORE::CString& filePath   ,
                      const CORE::CString& destDir    ,
                      const CORE::CString& onlyBelow  )
{GUCEF_TRACE;

    // nothing is unpacked before the archive is known to stay inside its dir: unzip and tar are not trusted with that
    TZipEntryVector entries;
    CORE::CString problem;
    if ( !ReadEntries( filePath, entries ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ZipArchive: " + filePath + " is not a zip archive" );
        return false;
    }
    if ( !ValidateEntries( entries, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ZipArchive: Refusing " + filePath + ": " + problem );
        return false;
    }

    CORE::DeleteDir( destDir, true );
    if ( !CORE::CreateDirs( destDir ) )
        return false;

    std::vector< CORE::CString > args;
    bool success = false;
    #if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN
    // the tar of Windows is bsdtar, which reads zip files
    args.push_back( "-xf" ); args.push_back( filePath ); args.push_back( "-C" ); args.push_back( destDir );
    if ( !onlyBelow.IsNULLOrEmpty() )
        args.push_back( onlyBelow );
    success = CIPackageProvider::RunProgram( "tar", args );
    #else
    args.push_back( "-q" ); args.push_back( "-o" ); args.push_back( filePath );
    if ( !onlyBelow.IsNULLOrEmpty() )
        args.push_back( onlyBelow + "/*" );
    args.push_back( "-d" ); args.push_back( destDir );
    success = CIPackageProvider::RunProgram( "unzip", args );
    if ( !success )
    {
        args.clear();
        args.push_back( "-xf" ); args.push_back( filePath ); args.push_back( "-C" ); args.push_back( destDir );
        if ( !onlyBelow.IsNULLOrEmpty() )
            args.push_back( onlyBelow );
        success = CIPackageProvider::RunProgram( "bsdtar", args );
    }
    #endif

    if ( success && !ValidateLinks( destDir, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ZipArchive: Refusing " + filePath + ": " + problem );
        success = false;
    }
    if ( !success )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ZipArchive: Unable to unpack " + filePath );
        CORE::DeleteDir( destDir, true );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CZipArchive::Extract( const CORE::CString& filePath   ,
                      const CORE::CString& destDir    )
{GUCEF_TRACE;

    return Extract( filePath, destDir, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
