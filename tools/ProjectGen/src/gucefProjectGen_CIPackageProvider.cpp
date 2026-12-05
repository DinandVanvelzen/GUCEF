/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#include "gucefProjectGen_CIPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CPackageFeed::GetAttribute( const CORE::CString& attributeName ) const
{GUCEF_TRACE;

    CORE::CStringMap::const_iterator i = attributes.find( attributeName );
    if ( i == attributes.end() )
        return CORE::CString();
    return CORE::ResolveVars( (*i).second );
}

/*-------------------------------------------------------------------------*/

CPackageRecord::CPackageRecord( void )
    : name()
    , version()
    , location()
    , checksum()
    , modules()
    , dependencies()
    , provides()
    , isBuildTool( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackageProvider::CIPackageProvider( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackageProvider::~CIPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackageProvider::GetPackageFileName( const CPackageRecord& package ) const
{GUCEF_TRACE;

    // keep the extension of the file in the feed, name the rest after the package so that names are unique
    CORE::CString fileName = CORE::ExtractFilename( package.location );
    CORE::CString extension;
    CORE::Int32 dotIndex = fileName.HasChar( '.', false );
    if ( dotIndex >= 0 )
        extension = CORE::ExtractFileExtention( fileName );

    CORE::CString result = package.name + "_" + package.version;
    if ( !extension.IsNULLOrEmpty() )
        result += "." + extension;
    return result.ReplaceChar( ':', '-' ).ReplaceChar( '/', '-' ).ReplaceChar( '\\', '-' );
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::Verify( const CPackageFeed& feed      ,
                           const CPackageRecord& package ,
                           const CORE::CString& filePath )
{GUCEF_TRACE;

    if ( !package.checksum.StartsWith( "sha256:" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Package \"" + package.name + "\" of feed \"" + feed.name +
            "\" has no SHA-256 checksum, it cannot be verified" );
        return false;
    }

    CORE::CString expected = package.checksum.SubstrFromRange( 7, package.checksum.Length() ).Lowercase();
    CORE::CString actual = Sha256OfFile( filePath );
    if ( actual.IsNULLOrEmpty() || actual != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Checksum mismatch for package \"" + package.name + "\" version " +
            package.version + ": expected " + expected + " but the file has " + actual );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackageProvider::Sha256OfFile( const CORE::CString& filePath )
{GUCEF_TRACE;

    if ( !CORE::FileExists( filePath ) )
        return CORE::CString();

    static const CORE::UInt32 chunkSize = 1024 * 1024;
    const CORE::UInt64 fileSize = CORE::FileSize( filePath );

    CORE::CSha256 hash;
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

    CORE::UInt8 digest[ CORE::CSha256::DigestSize ];
    hash.Final( digest );
    return CORE::Base16Encode( digest, CORE::CSha256::DigestSize ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::RunProgram( const CORE::CString& program               ,
                               const std::vector< CORE::CString >& args )
{GUCEF_TRACE;

    CORE::CProcess process;
    CORE::CProcess::TStringVector processArgs( args.begin(), args.end() );
    if ( !process.Launch( program, processArgs ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to start \"" + program + "\", is it installed?" );
        return false;
    }

    CORE::Int32 exitCode = -1;
    if ( !process.WaitForExit( 30 * 60 * 1000, exitCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: \"" + program + "\" did not finish in time" );
        process.Terminate( false );
        return false;
    }
    if ( 0 != exitCode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: \"" + program + "\" failed with exit code " + CORE::ToString( exitCode ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::FetchUrl( const CPackageFeed& feed          ,
                             const CORE::CString& url          ,
                             const CORE::CString& destFilePath )
{GUCEF_TRACE;

    CORE::CString partialFilePath = destFilePath + ".part";
    CORE::DeleteFile( partialFilePath );
    CORE::DeleteFile( destFilePath );

    if ( url.StartsWith( "file://" ) || url.HasSubstr( "://" ) < 0 )
    {
        CORE::CString sourcePath = url.StartsWith( "file://" ) ? url.SubstrFromRange( 7, url.Length() ) : url;
        if ( !CORE::CopyFile( sourcePath, destFilePath, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to copy \"" + sourcePath + "\"" );
            return false;
        }
        return true;
    }

    std::vector< CORE::CString > args;
    args.push_back( "--fail" );
    args.push_back( "--silent" );
    args.push_back( "--show-error" );
    args.push_back( "--location" );
    args.push_back( "--retry" );
    args.push_back( "3" );
    args.push_back( "--output" );
    args.push_back( partialFilePath );

    // The token goes into a file only the user can read: command lines are visible to other users
    CORE::CString headerFilePath;
    CORE::CString tokenEnvVar = feed.GetAttribute( "TokenEnvVar" );
    if ( !tokenEnvVar.IsNULLOrEmpty() )
    {
        CORE::CString token = CORE::GetEnv( tokenEnvVar ).Trim( true ).Trim( false );
        if ( !token.IsNULLOrEmpty() )
        {
            headerFilePath = destFilePath + ".auth";
            CORE::DeleteFile( headerFilePath );
            CORE::CString header = "Authorization: token " + token + "\n";
            CORE::CString problem;
            if ( !CORE::CreateOwnerOnlyFile( headerFilePath, header.C_String(), header.ByteSize()-1, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to write the authorization header file: " + problem );
                return false;
            }
            args.push_back( "--header" );
            args.push_back( "@" + headerFilePath );
        }
    }
    args.push_back( url );

    bool success = RunProgram( "curl", args );
    if ( !headerFilePath.IsNULLOrEmpty() )
        CORE::DeleteFile( headerFilePath );

    if ( !success || !CORE::MoveFile( partialFilePath, destFilePath, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to download " + url );
        CORE::DeleteFile( partialFilePath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
