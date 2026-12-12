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
                               const std::vector< CORE::CString >& args )
{GUCEF_TRACE;

    return RunProgram( program, args, CORE::CStringMap() );
}

/*-------------------------------------------------------------------------*/

bool
CIPackageProvider::RunProgram( const CORE::CString& program               ,
                               const std::vector< CORE::CString >& args   ,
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
                                        const std::vector< CORE::CString >& args   ,
                                        const CORE::CStringMap& envOverrides       ,
                                        std::string& output                        )
{GUCEF_TRACE;

    static const size_t maxOutputBytes = 64 * 1024 * 1024;
    static const CORE::UInt32 timeoutInMs = 30 * 60 * 1000;

    output.clear();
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
        if ( output.size() + got > maxOutputBytes )
        {
            tooMuch = true;
            break;
        }
        output.append( buffer, got );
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
CIPackageProvider::ValidateArchiveMemberNames( const std::vector< CORE::CString >& names, CORE::CString& problem )
{GUCEF_TRACE;

    // names as an archive lists them: a dir ends with '/'
    std::set< std::string > nonDirs;
    std::vector< std::string > paths;
    for ( size_t i=0; i<names.size(); ++i )
    {
        std::string name = names[ i ].STL_String();
        if ( name.empty() )
            continue;
        if ( '/' == name[ 0 ] || '\\' == name[ 0 ] || name.find( '\\' ) != std::string::npos ||
             ( name.size() >= 2 && ':' == name[ 1 ] ) )
        {
            problem = "the archive has an absolute path or a path with a backslash: \"" + names[ i ] + "\"";
            return false;
        }
        const bool isDir = '/' == name[ name.size()-1 ];
        while ( !name.empty() && '/' == name[ name.size()-1 ] )
            name.erase( name.size()-1 );
        // ".." as a whole part of the path
        const std::string padded = "/" + name + "/";
        if ( padded.find( "/../" ) != std::string::npos )
        {
            problem = "the archive has a path that goes up: \"" + names[ i ] + "\"";
            return false;
        }
        std::string normalized;
        size_t from = 0;
        while ( from <= name.size() )
        {
            size_t slash = name.find( '/', from );
            if ( slash == std::string::npos )
                slash = name.size();
            const std::string part = name.substr( from, slash - from );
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
        while ( slash != std::string::npos )
        {
            if ( nonDirs.end() != nonDirs.find( paths[ i ].substr( 0, slash ) ) )
            {
                problem = "the archive has \"" + CORE::CString( paths[ i ] ) + "\" below \"" + CORE::CString( paths[ i ].substr( 0, slash ) ) +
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

    std::vector< CORE::CString > args;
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
