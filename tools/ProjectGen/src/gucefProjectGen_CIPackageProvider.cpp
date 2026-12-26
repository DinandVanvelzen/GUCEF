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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include <set>
#include <string>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CPROCESSPIPE_H
#include "gucefCORE_CProcessPipe.h"
#define GUCEF_CORE_CPROCESSPIPE_H
#endif /* GUCEF_CORE_CPROCESSPIPE_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CIARCHIVEWRITER_H
#include "gucefVFS_CIArchiveWriter.h"
#define GUCEF_VFS_CIARCHIVEWRITER_H
#endif /* GUCEF_VFS_CIARCHIVEWRITER_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
#include <unistd.h>
#endif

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Deletes a file when it goes out of scope, unless the path is empty */
class CFileRemover
{
    public:

    CFileRemover( void ) : path() {}
    ~CFileRemover() { if ( !path.IsNULLOrEmpty() ) CORE::DeleteFile( path ); }

    CORE::CString path;
};

/*-------------------------------------------------------------------------*/

/** The URL without a "sparse+" prefix (Cargo registries), trimmed */
std::string
WithoutProtocolPrefix( const CORE::CString& url )
{GUCEF_TRACE;

    std::string text = url.Trim( true ).Trim( false ).STL_String();
    if ( 0 == text.compare( 0, 7, "sparse+" ) )
        text = text.substr( 7 );
    return text;
}

/*-------------------------------------------------------------------------*/

std::string
LowerAscii( std::string text )
{GUCEF_TRACE;

    for ( size_t i=0; i<text.size(); ++i )
        if ( text[ i ] >= 'A' && text[ i ] <= 'Z' )
            text[ i ] = (char) ( text[ i ] - 'A' + 'a' );
    return text;
}

/*-------------------------------------------------------------------------*/

/** Whether the URL has a scheme other than file: it is served by something else than this computer */
bool
IsRemoteUrl( const CORE::CString& url )
{GUCEF_TRACE;

    const std::string text = LowerAscii( WithoutProtocolPrefix( url ) );
    const size_t schemeEnd = text.find( "://" );
    return schemeEnd != std::string::npos && schemeEnd > 0 && text.substr( 0, schemeEnd ) != "file";
}

/*-------------------------------------------------------------------------*/

/** Whether the URL is a http or https URL */
bool
IsHttpUrl( const CORE::CString& url )
{GUCEF_TRACE;

    const std::string text = LowerAscii( url.STL_String().substr( 0, 8 ) );
    return 0 == text.compare( 0, 7, "http://" ) || 0 == text.compare( 0, 8, "https://" );
}

}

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
    , description()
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

bool
CIPackageProvider::ServesPackageDefinitions( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::DescribePackage( const CPackageFeed& feed                       ,
                                    const CPackageRecord& package                  ,
                                    const CPackageFeed::SRequirement& definition   ,
                                    const CORE::CString& packageDir                )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: The provider of feed \"" + feed.name + "\" does not serve BinaryPackage definitions" );
    return false;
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

bool
CIPackageProvider::IsAbsoluteLocation( const CORE::CString& location )
{GUCEF_TRACE;

    if ( location.HasSubstr( "://" ) >= 0 || location.StartsWith( "/" ) || location.StartsWith( "\\\\" ) )
        return true;
    // a drive letter: C:\dir or C:/dir
    if ( location.Length() >= 3 && ':' == location.C_String()[ 1 ] && ( '\\' == location.C_String()[ 2 ] || '/' == location.C_String()[ 2 ] ) )
    {
        char drive = location.C_String()[ 0 ];
        return ( drive >= 'A' && drive <= 'Z' ) || ( drive >= 'a' && drive <= 'z' );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackageProvider::GetUrlOrigin( const CORE::CString& url )
{GUCEF_TRACE;

    const std::string text = WithoutProtocolPrefix( url );
    const size_t schemeEnd = text.find( "://" );
    if ( schemeEnd == std::string::npos || 0 == schemeEnd )
        return CORE::CString::Empty;
    const std::string scheme = LowerAscii( text.substr( 0, schemeEnd ) );
    if ( scheme != "http" && scheme != "https" )
        return CORE::CString::Empty;

    const size_t authorityStart = schemeEnd + 3;
    size_t authorityEnd = text.find_first_of( "/?#", authorityStart );
    if ( authorityEnd == std::string::npos )
        authorityEnd = text.size();
    std::string authority = text.substr( authorityStart, authorityEnd - authorityStart );
    // what tells programs apart in how they read an authority: no origin for it
    for ( size_t i=0; i<authority.size(); ++i )
    {
        const unsigned char c = (unsigned char) authority[ i ];
        if ( c <= 0x20 || c >= 0x7f || '\\' == c )
            return CORE::CString::Empty;
    }
    const size_t at = authority.rfind( '@' );
    if ( at != std::string::npos )
        authority = authority.substr( at + 1 );

    std::string host;
    std::string port;
    if ( !authority.empty() && '[' == authority[ 0 ] )
    {
        const size_t close = authority.find( ']' );
        if ( close == std::string::npos )
            return CORE::CString::Empty;
        host = authority.substr( 0, close + 1 );
        if ( close + 1 < authority.size() )
        {
            if ( ':' != authority[ close + 1 ] )
                return CORE::CString::Empty;
            port = authority.substr( close + 2 );
        }
    }
    else
    {
        const size_t colon = authority.find( ':' );
        host = authority.substr( 0, colon );
        if ( colon != std::string::npos )
            port = authority.substr( colon + 1 );
    }
    host = LowerAscii( host );
    while ( !host.empty() && '.' == host[ host.size()-1 ] )
        host.erase( host.size()-1 );
    if ( host.empty() )
        return CORE::CString::Empty;

    CORE::UInt32 portNumber = 0;
    if ( port.empty() )
        portNumber = scheme == "https" ? 443 : 80;
    else
    {
        if ( port.size() > 5 )
            return CORE::CString::Empty;
        for ( size_t i=0; i<port.size(); ++i )
        {
            if ( port[ i ] < '0' || port[ i ] > '9' )
                return CORE::CString::Empty;
            portNumber = portNumber * 10 + (CORE::UInt32) ( port[ i ] - '0' );
        }
        if ( 0 == portNumber || portNumber > 65535 )
            return CORE::CString::Empty;
    }
    return CORE::CString( scheme + "://" + host + ":" ) + CORE::ToString( portNumber );
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::IsTokenOrigin( const CPackageFeed& feed, const CORE::CString& url )
{GUCEF_TRACE;

    const CORE::CString origin = GetUrlOrigin( url );
    if ( origin.IsNULLOrEmpty() )
        return false;

    CORE::CString::StringVector trusted;
    trusted.push_back( feed.GetAttribute( "Url" ) );
    trusted.push_back( feed.GetAttribute( "SetUrl" ) );
    CORE::CString::StringVector extra = feed.GetAttribute( "TokenOrigins" ).ParseElements( ';', false );
    trusted.insert( trusted.end(), extra.begin(), extra.end() );
    for ( size_t i=0; i<trusted.size(); ++i )
    {
        if ( origin == GetUrlOrigin( trusted[ i ] ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::IsRemoteFeed( const CPackageFeed& feed )
{GUCEF_TRACE;

    return IsRemoteUrl( feed.GetAttribute( "Url" ) ) || IsRemoteUrl( feed.GetAttribute( "SetUrl" ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackageProvider::Sha256OfFile( const CORE::CString& filePath )
{GUCEF_TRACE;

    if ( !CORE::FileExists( filePath ) )
        return CORE::CString();

    // read front to back: no offsets, so files of any size
    static const CORE::UInt32 chunkSize = 1024 * 1024;
    const CORE::UInt64 fileSize = CORE::FileSize( filePath );
    CORE::CFileAccess file( filePath, "rb" );
    if ( !file.Opened() )
        return CORE::CString();

    CORE::CSha256 hash;
    std::vector< CORE::UInt8 > chunk( chunkSize );
    CORE::UInt64 bytesHashed = 0;
    while ( bytesHashed < fileSize )
    {
        const CORE::UInt64 remaining = fileSize - bytesHashed;
        const CORE::UInt32 bytesWanted = (CORE::UInt32) ( remaining < chunkSize ? remaining : chunkSize );
        if ( bytesWanted != file.Read( &chunk[ 0 ], 1, bytesWanted ) )
            return CORE::CString();
        hash.Update( &chunk[ 0 ], bytesWanted );
        bytesHashed += bytesWanted;
    }

    CORE::UInt8 digest[ CORE::CSha256::DigestSize ];
    hash.Final( digest );
    return CORE::Base16Encode( digest, CORE::CSha256::DigestSize ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::RunProgram( const CORE::CString& program               ,
                               const CORE::CString::StringVector& args    )
{GUCEF_TRACE;

    return RunProgram( program, args, CORE::CStringMap() );
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::RunProgram( const CORE::CString& program               ,
                               const CORE::CString::StringVector& args    ,
                               const CORE::CStringMap& envOverrides       )
{GUCEF_TRACE;

    CORE::CProcess process;
    CORE::CProcess::TStringVector processArgs( args.begin(), args.end() );
    CORE::CProcess::TStringMap processEnv( envOverrides.begin(), envOverrides.end() );
    if ( !process.Launch( program, processArgs, CORE::CString::Empty, processEnv ) )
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
CIPackageProvider::RunProgramForOutput( const CORE::CString& program               ,
                                        const CORE::CString::StringVector& args    ,
                                        const CORE::CStringMap& envOverrides       ,
                                        CORE::CString& output                      )
{GUCEF_TRACE;

    static const size_t maxOutputBytes = 64 * 1024 * 1024;
    static const CORE::UInt32 timeoutInMs = 30 * 60 * 1000;

    output.Clear();
    CORE::CProcess process;
    CORE::CProcess::TStringVector processArgs( args.begin(), args.end() );
    CORE::CProcess::TStringMap processEnv( envOverrides.begin(), envOverrides.end() );
    if ( !process.LaunchWithPipes( program, processArgs, false, true, false, CORE::CString::Empty, processEnv ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to start \"" + program + "\", is it installed?" );
        return false;
    }

    CORE::CProcessPipe* out = process.GetStdoutPipe();
    const CORE::UInt64 start = MT::PrecisionTickCount();
    bool tooMuch = false;
    bool timedOut = false;
    char buffer[ 16384 ];
    size_t totalBytes = 0;
    while ( GUCEF_NULL != out )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (CORE::Float64) timeoutInMs )
        {
            timedOut = true;
            break;
        }
        if ( !out->WaitForData( 100 ) )
            continue;
        const CORE::UInt32 got = out->ReadSome( buffer, sizeof( buffer ) );
        if ( 0 == got )
            break;
        if ( totalBytes + got > maxOutputBytes )
        {
            tooMuch = true;
            break;
        }
        output.Append( buffer, got );
        totalBytes += got;
    }

    CORE::Int32 exitCode = -1;
    if ( timedOut || tooMuch || !process.WaitForExit( 60 * 1000, exitCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: \"" + program + "\" " +
            ( tooMuch ? "wrote more than is expected of it" : "did not finish in time" ) );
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
CIPackageProvider::ValidateArchiveMemberNames( const CORE::CString::StringVector& names, CORE::CString& problem )
{GUCEF_TRACE;

    // names as an archive lists them: a dir ends with '/'
    GUCEF::set< GUCEF::string > nonDirs;
    GUCEF::vector< GUCEF::string > paths;
    for ( size_t i=0; i<names.size(); ++i )
    {
        const char* rawPtr = names[ i ].C_String();
        const size_t rawLen = names[ i ].ByteSize() > 0 ? names[ i ].ByteSize() - 1 : 0;
        GUCEF::string name( rawPtr, rawLen );
        if ( name.empty() )
            continue;
        if ( '/' == name[ 0 ] || '\\' == name[ 0 ] || name.find( '\\' ) != GUCEF::string::npos ||
             ( name.size() >= 2 && ':' == name[ 1 ] ) )
        {
            problem = "the archive has an absolute path or a path with a backslash: \"" + names[ i ] + "\"";
            return false;
        }
        const bool isDir = '/' == name[ name.size()-1 ];
        while ( !name.empty() && '/' == name[ name.size()-1 ] )
            name.erase( name.size()-1 );
        // ".." as a whole part of the path
        const GUCEF::string padded = "/" + name + "/";
        if ( padded.find( "/../" ) != GUCEF::string::npos )
        {
            problem = "the archive has a path that goes up: \"" + names[ i ] + "\"";
            return false;
        }
        GUCEF::string normalized;
        size_t from = 0;
        while ( from <= name.size() )
        {
            size_t slash = name.find( '/', from );
            if ( slash == GUCEF::string::npos )
                slash = name.size();
            const GUCEF::string part = name.substr( from, slash - from );
            if ( !part.empty() && part != "." )
                normalized += ( normalized.empty() ? "" : "/" ) + part;
            from = slash + 1;
        }
        if ( normalized.empty() )
            continue;
        if ( !isDir )
            nonDirs.insert( normalized );
        paths.push_back( normalized );
    }

    // a member below one that is not a dir is written through it: through a link that can point anywhere
    for ( size_t i=0; i<paths.size(); ++i )
    {
        size_t slash = paths[ i ].find( '/' );
        while ( slash != GUCEF::string::npos )
        {
            if ( nonDirs.end() != nonDirs.find( paths[ i ].substr( 0, slash ) ) )
            {
                problem = "the archive has \"" + CORE::CString( paths[ i ].c_str() ) + "\" below \"" + CORE::CString( paths[ i ].substr( 0, slash ).c_str() ) +
                          "\", which is not a dir";
                return false;
            }
            slash = paths[ i ].find( '/', slash + 1 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::ReadPackageSet( const CPackageFeed& feed     ,
                                   const CORE::CString& url     ,
                                   const CORE::CString& workDir ,
                                   CPackageSnapshot& snapshot   )
{GUCEF_TRACE;

    CORE::CString manifestPath = CORE::CombinePath( workDir, "set.xml" );
    if ( !FetchUrl( feed, url, manifestPath ) )
        return false;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    CORE::CDataNode document;
    if ( codec.IsNULL() || !codec->BuildDataTree( &document, manifestPath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to read the package set from " + url );
        return false;
    }
    const CORE::CDataNode* root = document.GetName() == "PackageSet" ? &document : document.Find( "PackageSet" );
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: What " + url + " returns is not a package set" );
        return false;
    }

    snapshot.id = root->GetAttributeValueOrChildValueByName( "Snapshot" ).AsString();
    snapshot.sourceRevision = root->GetAttributeValueOrChildValueByName( "SourceRevision" ).AsString();
    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode* node = (*i);
        if ( node->GetName() == "Package" )
        {
            CPackageRecord package;
            package.name = node->GetAttributeValueOrChildValueByName( "Name" ).AsString();
            package.version = node->GetAttributeValueOrChildValueByName( "Version" ).AsString();
            package.location = node->GetAttributeValueOrChildValueByName( "Location" ).AsString();
            package.checksum = node->GetAttributeValueOrChildValueByName( "Checksum" ).AsString();
            package.modules = node->GetAttributeValueOrChildValueByName( "Modules" ).AsString().ParseUniqueElements( ';', false );
            package.dependencies = node->GetAttributeValueOrChildValueByName( "Depends" ).AsString().ParseUniqueElements( ';', false );
            package.provides = node->GetAttributeValueOrChildValueByName( "Provides" ).AsString().ParseUniqueElements( ';', false );
            package.isBuildTool = node->GetAttributeValueOrChildValueByName( "Tool" ).AsString() == "true";
            snapshot.packages.push_back( package );
        }
        ++i;
    }
    if ( snapshot.id.IsNULLOrEmpty() || snapshot.packages.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: The package set at " + url + " is empty or has no id" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

// True when the local location lies in the dir of a local Url or SetUrl the feed is configured with: those come from
// the configuration of this computer, not from the metadata of a server. The dir of a template ends before its first '{'.
static bool
IsInConfiguredLocalDir( const CPackageFeed& feed, const CORE::CString& url )
{GUCEF_TRACE;

    const std::string location( url.C_String(), url.Length() );
    const char* attributeNames[] = { "Url", "SetUrl" };
    for ( size_t a=0; a<2; ++a )
    {
        const CORE::CString configured = feed.GetAttribute( attributeNames[ a ] );
        if ( configured.IsNULLOrEmpty() || IsRemoteUrl( configured ) )
            continue;

        std::string dir( configured.C_String(), configured.Length() );
        dir = dir.substr( 0, dir.find( '{' ) );
        const std::string::size_type lastSep = dir.find_last_of( "/\\" );
        if ( std::string::npos == lastSep )
            continue;
        dir = dir.substr( 0, lastSep+1 );
        if ( location.size() <= dir.size() || 0 != location.compare( 0, dir.size(), dir ) )
            continue;

        // no way out of the dir through ".."
        bool escapes = false;
        std::string::size_type start = dir.size();
        while ( start <= location.size() )
        {
            std::string::size_type end = location.find_first_of( "/\\", start );
            if ( std::string::npos == end )
                end = location.size();
            if ( 0 == location.compare( start, end-start, ".." ) && 2 == end-start )
                escapes = true;
            start = end+1;
        }
        if ( !escapes )
            return true;
    }
    return false;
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

    // What the metadata of a feed on a server names is fetched from a server: a path or a file URL there would read
    // a file of this computer, a scheme other than http(s) something curl offers besides. A location in the dir of a
    // local Url or SetUrl of the configuration is not one of those.
    if ( !IsHttpUrl( url ) && IsRemoteFeed( feed ) && !IsInConfiguredLocalDir( feed, url ) &&
         !feed.GetAttribute( "AllowLocalLocations" ).Equals( "true", false ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Feed \"" + feed.name + "\" is served over the network, it does not "
            "get \"" + url + "\": only http and https URLs (feed attribute AllowLocalLocations=\"true\" allows local paths and file URLs)" );
        return false;
    }

    if ( url.StartsWith( "file://" ) || url.HasSubstr( "://" ) < 0 )
    {
        CORE::CString sourcePath = url.StartsWith( "file://" ) ? url.SubstrFromRange( 7, url.Length() ) : url;
        // file:///C:/dir is the file C:/dir
        if ( url.StartsWith( "file:///" ) && sourcePath.Length() >= 3 && '/' == sourcePath.C_String()[ 0 ] && ':' == sourcePath.C_String()[ 2 ] )
            sourcePath = sourcePath.SubstrFromRange( 1, sourcePath.Length() );
        if ( !CORE::CopyFile( sourcePath, destFilePath, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to copy \"" + sourcePath + "\"" );
            return false;
        }
        return true;
    }

    CORE::CString::StringVector args;
    args.push_back( "--fail" );
    args.push_back( "--silent" );
    args.push_back( "--show-error" );
    args.push_back( "--location" );
    // servers that compress what they serve (the registration resources of nuget.org are gzip) are read as what they serve
    args.push_back( "--compressed" );
    // only http and https, redirects included: curl speaks other protocols too, file:// among them
    args.push_back( "--proto" );
    args.push_back( "=http,https" );
    args.push_back( "--proto-redir" );
    args.push_back( "=http,https" );
    args.push_back( "--retry" );
    args.push_back( "3" );
    args.push_back( "--output" );
    args.push_back( partialFilePath );

    // The token goes into a file only the user can read: command lines are visible to other users. It goes only to the
    // servers of the feed itself, not to wherever its metadata points. curl drops the header on a redirect to another host
    CFileRemover headerFile;
    CORE::CString tokenEnvVar = feed.GetAttribute( "TokenEnvVar" );
    if ( !tokenEnvVar.IsNULLOrEmpty() )
    {
        CORE::CString token = CORE::GetEnv( tokenEnvVar ).Trim( true ).Trim( false );
        if ( !token.IsNULLOrEmpty() )
        {
            if ( IsTokenOrigin( feed, url ) )
            {
                headerFile.path = destFilePath + ".auth";
                CORE::DeleteFile( headerFile.path );
                CORE::CString header = "Authorization: token " + token + "\n";
                CORE::CString problem;
                if ( !CORE::CreateOwnerOnlyFile( headerFile.path, header.C_String(), header.ByteSize()-1, problem ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to write the authorization header file: " + problem );
                    return false;
                }
                args.push_back( "--header" );
                args.push_back( "@" + headerFile.path );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: The token of feed \"" + feed.name + "\" is not sent to " +
                    GetUrlOrigin( url ) + ": it is not the server of the Url or SetUrl of the feed (feed attribute TokenOrigins)" );
            }
        }
    }
    // as the value of an option: a URL that starts with '-' cannot be taken for one
    args.push_back( "--url" );
    args.push_back( url );

    bool success = RunProgram( "curl", args );

    if ( !success || !CORE::MoveFile( partialFilePath, destFilePath, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackageProvider: Unable to download " + url );
        CORE::DeleteFile( partialFilePath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CCodecRegistry::TICodecPtr
CIPackageProvider::GetCompressionCodec( const CORE::CString& codecName )
{GUCEF_TRACE;

    return CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec(
        CORE::CoreCodecTypes::CompressionCodec,
        codecName.Lowercase() );
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::CompressFileWithCodec( const CORE::CString& codecName  ,
                                          const CORE::CString& sourcePath ,
                                          const CORE::CString& destPath   )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec = GetCompressionCodec( codecName );
    if ( codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Compression codec \"" + codecName + "\" is not registered; ensure a plugin providing it is configured" );
        return false;
    }

    CORE::CString destParent = CORE::StripFilename( destPath );
    if ( !destParent.IsNULLOrEmpty() && !CORE::CreateDirs( destParent ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to create directory for \"" + destPath + "\"" );
        return false;
    }

    CORE::CFileAccess src( sourcePath, "rb" );
    if ( !src.Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to open \"" + sourcePath + "\" for compression" );
        return false;
    }
    CORE::CFileAccess dst( destPath, "wb" );
    if ( !dst.Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to open \"" + destPath + "\" for writing compressed data" );
        return false;
    }

    bool success = codec->Encode( src, dst );
    dst.Close();
    src.Close();
    if ( !success )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Failed to compress \"" + sourcePath + "\" with codec \"" + codecName + "\"" );
        CORE::DeleteFile( destPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::DecompressFileWithCodec( const CORE::CString& codecName  ,
                                            const CORE::CString& sourcePath ,
                                            const CORE::CString& destPath   )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec = GetCompressionCodec( codecName );
    if ( codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Compression codec \"" + codecName + "\" is not registered; ensure a plugin providing it is configured" );
        return false;
    }

    CORE::CString destParent = CORE::StripFilename( destPath );
    if ( !destParent.IsNULLOrEmpty() && !CORE::CreateDirs( destParent ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to create directory for \"" + destPath + "\"" );
        return false;
    }

    CORE::CFileAccess src( sourcePath, "rb" );
    if ( !src.Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to open \"" + sourcePath + "\" for decompression" );
        return false;
    }
    CORE::CFileAccess dst( destPath, "wb" );
    if ( !dst.Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to open \"" + destPath + "\" for writing decompressed data" );
        return false;
    }

    bool success = codec->Decode( src, dst );
    dst.Close();
    src.Close();
    if ( !success )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Failed to decompress \"" + sourcePath + "\" with codec \"" + codecName + "\"" );
        CORE::DeleteFile( destPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

bool
ArchiveHasControlChar( const GUCEF::string& text )
{
    for ( size_t i=0; i<text.size(); ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( c < 0x20 || 0x7f == c )
            return true;
    }
    return false;
}

bool
ArchiveIsDrivePath( const GUCEF::string& text )
{
    return text.size() >= 2 &&
           ( ( text[ 0 ] >= 'A' && text[ 0 ] <= 'Z' ) || ( text[ 0 ] >= 'a' && text[ 0 ] <= 'z' ) ) &&
           ':' == text[ 1 ];
}

bool
ArchiveIsSharedLibraryName( const GUCEF::string& name )
{
    if ( name.size() > 3 && 0 == name.compare( name.size() - 3, 3, ".so" ) )
        return true;
    if ( name.find( ".so." ) != GUCEF::string::npos )
        return true;
    if ( name.size() > 6 && 0 == name.compare( name.size() - 6, 6, ".dylib" ) )
        return true;
    if ( name.size() > 4 && 0 == name.compare( name.size() - 4, 4, ".dll" ) )
        return true;
    return false;
}

GUCEF::string
ArchiveNormalizeSlashes( GUCEF::string text )
{
    for ( size_t i=0; i<text.size(); ++i )
        if ( '\\' == text[ i ] )
            text[ i ] = '/';
    return text;
}

GUCEF::string
ArchiveStripRelativeDecorators( GUCEF::string path )
{
    while ( path.size() >= 2 && '.' == path[ 0 ] && '/' == path[ 1 ] )
        path = path.substr( 2 );
    while ( !path.empty() && '/' == path[ path.size() - 1 ] )
        path.erase( path.size() - 1 );
    if ( "." == path )
        path.clear();
    return path;
}

bool
ArchiveResolveParts( const GUCEF::string& path, GUCEF::vector< GUCEF::string >& parts )
{
    size_t start = 0;
    while ( start <= path.size() )
    {
        size_t end = path.find( '/', start );
        if ( GUCEF::string::npos == end )
            end = path.size();
        const GUCEF::string part = path.substr( start, end - start );
        if ( ".." == part )
        {
            if ( parts.empty() )
                return false;
            parts.pop_back();
        }
        else if ( !part.empty() && "." != part )
        {
            parts.push_back( part );
        }
        start = end + 1;
    }
    return true;
}

bool
ArchivePathHasParentSegment( const GUCEF::string& normalized )
{
    size_t start = 0;
    while ( start <= normalized.size() )
    {
        size_t end = normalized.find( '/', start );
        if ( GUCEF::string::npos == end )
            end = normalized.size();
        if ( 2 == end - start && 0 == normalized.compare( start, 2, ".." ) )
            return true;
        start = end + 1;
    }
    return false;
}

CORE::CString
ArchiveJoinDestPath( const CORE::CString& destDir, const GUCEF::string& relPath )
{
    CORE::CString result = destDir;
    size_t start = 0;
    while ( start <= relPath.size() )
    {
        size_t end = relPath.find( '/', start );
        if ( GUCEF::string::npos == end )
            end = relPath.size();
        const GUCEF::string part = relPath.substr( start, end - start );
        if ( !part.empty() && "." != part )
            result = CORE::CombinePath( result, CORE::CString( part.c_str() ) );
        start = end + 1;
    }
    return result;
}

bool
ArchiveAddDirRecursive( VFS::CIArchiveWriter& writer                  ,
                        const CORE::CString& diskDir                  ,
                        const CORE::CString& archiveDir               ,
                        const VFS::CArchiveWriterEntrySettings& settings )
{
    bool addedAny = false;
    bool ok = true;
    CORE::SDI_Data* sdiData = CORE::DI_First_Dir_Entry( diskDir.C_String() );
    if ( GUCEF_NULL != sdiData )
    {
        do
        {
            const CORE::CString entryName = CORE::DI_Name( sdiData );
            if ( "." == entryName || ".." == entryName )
                continue;
            const CORE::CString fullDiskPath = CORE::CombinePath( diskDir, entryName );
            const CORE::CString fullArchivePath = archiveDir.IsNULLOrEmpty() ? entryName : ( archiveDir + "/" + entryName );
            if ( 0 != CORE::DI_Is_It_A_File( sdiData ) )
            {
                if ( !writer.AddFileFromPath( fullArchivePath, fullDiskPath, settings ) )
                {
                    ok = false;
                    break;
                }
                addedAny = true;
            }
            else
            {
                if ( !ArchiveAddDirRecursive( writer, fullDiskPath, fullArchivePath, settings ) )
                {
                    ok = false;
                    break;
                }
                addedAny = true;
            }
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( sdiData ) );
        CORE::DI_Cleanup( sdiData );
    }
    if ( ok && !addedAny && !archiveDir.IsNULLOrEmpty() )
    {
        ok = writer.AddDirectory( archiveDir + "/", settings.modificationTime );
    }
    return ok;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::ListArchiveEntries( const CORE::CString& archivePath                 ,
                                       const CORE::CString& archiveType                 ,
                                       VFS::CArchive::TArchiveEntryInfoVector& outEntries )
{GUCEF_TRACE;

    outEntries.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TArchivePtr archive = vfs.CreateArchive( archiveType );
    if ( archive.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: No VFS archive plugin registered for archive type \"" + archiveType + "\"" );
        return false;
    }

    VFS::CArchiveSettings settings;
    settings.SetArchiveName( archivePath );
    settings.SetArchivePath( archivePath );
    settings.SetActualArchivePath( archivePath );
    settings.SetArchiveType( archiveType );
    settings.SetWriteableRequested( false );

    if ( !archive->LoadArchive( settings ) )
        return false;

    const bool ok = archive->GetRawArchiveEntries( outEntries );
    archive->UnloadArchive();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::ValidateArchiveEntries( const VFS::CArchive::TArchiveEntryInfoVector& entries ,
                                           ESymlinkPolicy symlinkPolicy                          ,
                                           CORE::CString& problem                                )
{GUCEF_TRACE;

    problem.Clear();
    GUCEF::set< GUCEF::string > symlinkPaths;
    GUCEF::vector< GUCEF::string > cleanedPaths;
    cleanedPaths.reserve( entries.size() );

    for ( size_t i=0; i<entries.size(); ++i )
    {
        const VFS::CArchive::SArchiveEntryInfo& entry = entries[ i ];
        if ( !entry.isRegularFile && !entry.isDirectory && !entry.isSymlink )
        {
            problem = "archive contains an unsupported entry type: \"" + entry.rawPath + "\"";
            return false;
        }

        const GUCEF::string raw( entry.rawPath.C_String(), entry.rawPath.ByteSize() > 0 ? entry.rawPath.ByteSize() - 1 : 0 );
        if ( ArchiveHasControlChar( raw ) )
        {
            problem = "archive entry name contains control characters";
            return false;
        }
        if ( raw.empty() )
        {
            problem = "archive contains an entry with an empty name";
            return false;
        }
        if ( '/' == raw[ 0 ] || '\\' == raw[ 0 ] || ArchiveIsDrivePath( raw ) )
        {
            problem = "archive entry name is absolute: \"" + entry.rawPath + "\"";
            return false;
        }

        const GUCEF::string slashed = ArchiveNormalizeSlashes( raw );
        if ( ArchivePathHasParentSegment( slashed ) )
        {
            problem = "archive entry name escapes the destination directory: \"" + entry.rawPath + "\"";
            return false;
        }

        const GUCEF::string clean = ArchiveStripRelativeDecorators( slashed );
        if ( clean.empty() && !entry.isDirectory )
        {
            problem = "archive contains an invalid entry name: \"" + entry.rawPath + "\"";
            return false;
        }
        cleanedPaths.push_back( clean );

        if ( entry.isSymlink )
        {
            const GUCEF::string target( entry.symlinkTarget.C_String(), entry.symlinkTarget.ByteSize() > 0 ? entry.symlinkTarget.ByteSize() - 1 : 0 );
            if ( SYMLINK_POLICY_FORBID == symlinkPolicy )
            {
                problem = "archive contains a symbolic link: \"" + entry.rawPath + "\"";
                return false;
            }
            if ( target.empty() || ArchiveHasControlChar( target ) )
            {
                problem = "symbolic link has an empty or invalid target: \"" + entry.rawPath + "\"";
                return false;
            }
            if ( SYMLINK_POLICY_SHARED_LIB_ONLY == symlinkPolicy )
            {
                const size_t lastSlash = clean.rfind( '/' );
                const GUCEF::string baseName = ( GUCEF::string::npos == lastSlash ) ? clean : clean.substr( lastSlash + 1 );
                if ( !ArchiveIsSharedLibraryName( baseName ) )
                {
                    problem = "symbolic link is not a shared library: \"" + entry.rawPath + "\"";
                    return false;
                }
                if ( target.find( '/' ) != GUCEF::string::npos || target.find( '\\' ) != GUCEF::string::npos ||
                     "." == target || ".." == target || ArchiveIsDrivePath( target ) )
                {
                    problem = "symbolic link target is not a plain filename: \"" + entry.rawPath + "\" -> \"" + entry.symlinkTarget + "\"";
                    return false;
                }
            }
            else if ( SYMLINK_POLICY_RELATIVE_IN_TREE == symlinkPolicy )
            {
                if ( '/' == target[ 0 ] || '\\' == target[ 0 ] || target.find( '\\' ) != GUCEF::string::npos || ArchiveIsDrivePath( target ) )
                {
                    problem = "symbolic link points outside the package: \"" + entry.rawPath + "\" -> \"" + entry.symlinkTarget + "\"";
                    return false;
                }
                GUCEF::vector< GUCEF::string > parts;
                const size_t lastSlash = clean.rfind( '/' );
                const GUCEF::string parentDir = ( GUCEF::string::npos == lastSlash ) ? GUCEF::string() : clean.substr( 0, lastSlash );
                if ( !ArchiveResolveParts( parentDir, parts ) || !ArchiveResolveParts( target, parts ) )
                {
                    problem = "symbolic link points outside the package: \"" + entry.rawPath + "\" -> \"" + entry.symlinkTarget + "\"";
                    return false;
                }
            }
            symlinkPaths.insert( clean );
        }
    }

    if ( !symlinkPaths.empty() )
    {
        for ( size_t i=0; i<cleanedPaths.size(); ++i )
        {
            const GUCEF::string& p = cleanedPaths[ i ];
            size_t slash = p.find( '/' );
            while ( GUCEF::string::npos != slash )
            {
                if ( symlinkPaths.find( p.substr( 0, slash ) ) != symlinkPaths.end() )
                {
                    problem = "archive entry traverses through a symbolic link: \"" + entries[ i ].rawPath + "\"";
                    return false;
                }
                slash = p.find( '/', slash + 1 );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::ExtractArchive( const CORE::CString& archivePath  ,
                                   const CORE::CString& archiveType  ,
                                   const CORE::CString& destDir      ,
                                   const CORE::CString& onlyBelow    ,
                                   CORE::UInt32 stripComponents      ,
                                   ESymlinkPolicy symlinkPolicy      )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TArchivePtr archive = vfs.CreateArchive( archiveType );
    if ( archive.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: No VFS archive plugin registered for archive type \"" + archiveType + "\"" );
        return false;
    }

    VFS::CArchiveSettings settings;
    settings.SetArchiveName( archivePath );
    settings.SetArchivePath( archivePath );
    settings.SetActualArchivePath( archivePath );
    settings.SetArchiveType( archiveType );
    settings.SetWriteableRequested( false );

    if ( !archive->LoadArchive( settings ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to open archive \"" + archivePath + "\" as type \"" + archiveType + "\"" );
        return false;
    }

    VFS::CArchive::TArchiveEntryInfoVector entries;
    CORE::CString problem;
    if ( !archive->GetRawArchiveEntries( entries ) || !ValidateArchiveEntries( entries, symlinkPolicy, problem ) )
    {
        archive->UnloadArchive();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Refusing archive \"" + archivePath + "\": " + problem );
        return false;
    }

    // the packages of a feed unpack into one prefix, so what destDir holds stays
    if ( !CORE::CreateDirs( destDir ) )
    {
        archive->UnloadArchive();
        return false;
    }

    const GUCEF::string filterDir = ArchiveStripRelativeDecorators( ArchiveNormalizeSlashes( GUCEF::string( onlyBelow.C_String(), onlyBelow.ByteSize() > 0 ? onlyBelow.ByteSize() - 1 : 0 ) ) );
    const GUCEF::string filterPrefix = filterDir.empty() ? GUCEF::string() : ( filterDir + "/" );
    size_t matched = 0;
    bool ok = true;
    static const CORE::UInt32 chunkSize = 64 * 1024;
    CORE::CDynamicBuffer buffer( chunkSize, true );

    for ( size_t i=0; i<entries.size() && ok; ++i )
    {
        const VFS::CArchive::SArchiveEntryInfo& entry = entries[ i ];
        GUCEF::string relPath = ArchiveStripRelativeDecorators( ArchiveNormalizeSlashes( GUCEF::string( entry.rawPath.C_String(), entry.rawPath.ByteSize() > 0 ? entry.rawPath.ByteSize() - 1 : 0 ) ) );
        if ( relPath.empty() )
            continue;

        if ( !filterDir.empty() )
        {
            if ( relPath != filterDir && 0 != relPath.compare( 0, filterPrefix.size(), filterPrefix ) )
                continue;
        }

        if ( stripComponents > 0 )
        {
            CORE::UInt32 remaining = stripComponents;
            size_t pos = 0;
            while ( remaining > 0 )
            {
                const size_t slash = relPath.find( '/', pos );
                if ( GUCEF::string::npos == slash )
                {
                    relPath.clear();
                    break;
                }
                pos = slash + 1;
                --remaining;
            }
            if ( remaining > 0 || relPath.empty() )
                continue;
            relPath = relPath.substr( pos );
            if ( relPath.empty() )
                continue;
        }

        ++matched;
        const CORE::CString targetPath = ArchiveJoinDestPath( destDir, relPath );

        if ( entry.isDirectory )
        {
            ok = CORE::CreateDirs( targetPath );
        }
        else if ( entry.isSymlink )
        {
            const CORE::CString parentDir = CORE::StripFilename( targetPath );
            if ( !parentDir.IsNULLOrEmpty() && !CORE::CreateDirs( parentDir ) )
            {
                ok = false;
                break;
            }
            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            CORE::DeleteFile( targetPath );
            ok = ( 0 == symlink( entry.symlinkTarget.C_String(), targetPath.C_String() ) );
            #else
            const CORE::UInt32 targetBytes = entry.symlinkTarget.ByteSize() > 0 ? entry.symlinkTarget.ByteSize() - 1 : 0;
            ok = CORE::WriteFileAtomically( targetPath, entry.symlinkTarget.C_String(), targetBytes, true );
            #endif
        }
        else if ( entry.isRegularFile )
        {
            const CORE::CString parentDir = CORE::StripFilename( targetPath );
            if ( !parentDir.IsNULLOrEmpty() && !CORE::CreateDirs( parentDir ) )
            {
                ok = false;
                break;
            }

            VFS::TBasicVfsResourcePtr resource = archive->GetFile( entry.normalizedPath, "rb" );
            CORE::IOAccessPtr access = resource.IsNULL() ? CORE::IOAccessPtr() : resource->GetAccess();
            if ( access.IsNULL() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: Unable to read archive member \"" + entry.normalizedPath + "\" from \"" + archivePath + "\"" );
                ok = false;
                break;
            }

            // a file or link of an archive unpacked before is replaced, not written through
            CORE::DeleteFile( targetPath );
            CORE::CFileAccess out( targetPath, "wb" );
            if ( !out.Opened() )
            {
                ok = false;
                break;
            }

            CORE::UInt64 totalWritten = 0;
            while ( ok )
            {
                const CORE::UInt32 got = access->Read( buffer.GetBufferPtr(), 1, chunkSize );
                if ( 0 == got )
                    break;
                if ( got != out.Write( buffer.GetBufferPtr(), 1, got ) )
                {
                    ok = false;
                    break;
                }
                totalWritten += got;
            }
            out.Close();
            if ( ok && entry.size > 0 && totalWritten != entry.size )
                ok = false;
        }
    }

    archive->UnloadArchive();

    if ( ok && !filterDir.empty() && 0 == matched )
        ok = false;

    if ( !ok )
        CORE::DeleteDir( destDir, true );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::CreateArchiveFromDir( const CORE::CString& sourceDir       ,
                                         const CORE::CString& entryRootName   ,
                                         const CORE::CString& destArchivePath ,
                                         const CORE::CString& archiveType     )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( archiveType );
    if ( writer.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProvider: No VFS archive writer plugin registered for archive type \"" + archiveType + "\"" );
        return false;
    }

    const CORE::CString parentDir = CORE::StripFilename( destArchivePath );
    if ( !parentDir.IsNULLOrEmpty() && !CORE::CreateDirs( parentDir ) )
        return false;

    CORE::DeleteFile( destArchivePath );
    CORE::CFileAccess output( destArchivePath, "wb" );
    if ( !output.Opened() || !writer->Open( output ) )
    {
        output.Close();
        CORE::DeleteFile( destArchivePath );
        return false;
    }

    VFS::CArchiveWriterEntrySettings settings;
    settings.compression = VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE;
    const CORE::CString diskRoot = entryRootName.IsNULLOrEmpty() ? sourceDir : CORE::CombinePath( sourceDir, entryRootName );
    bool ok = ArchiveAddDirRecursive( *writer, diskRoot, entryRootName, settings );
    const bool closed = writer->Close();
    output.Close();
    if ( !ok || !closed )
    {
        CORE::DeleteFile( destArchivePath );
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
