/*
 *  ProjectGenRpmPackages: ProjectGen plugin which provides packages from Rpm package feeds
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "ProjectGenRpmPackages_RepoMetadata.h"
#include "ProjectGenRpmPackages_CRpmPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace RPMPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
FeedAttributeOr( const CPackageFeed& feed, const CORE::CString& name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    CORE::CString value = feed.GetAttribute( name );
    return value.IsNULLOrEmpty() ? defaultValue : value;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinUrl( const CORE::CString& base, const CORE::CString& path )
{GUCEF_TRACE;

    if ( CIPackageProvider::IsAbsoluteLocation( path ) )
        return path;
    return base.EndsWith( "/" ) ? base + path : base + "/" + path;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
ListSubDirs( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString::StringVector result;
    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL != data )
    {
        do
        {
            if ( 0 == CORE::DI_Is_It_A_File( data ) )
            {
                CORE::CString name = CORE::DI_Name( data );
                if ( name != "." && name != ".." )
                    result.push_back( CORE::CombinePath( dir, name ) );
            }
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
        CORE::DI_Cleanup( data );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** Read-only CIOAccess wrapper limited to a byte slice starting at startOffset */
class CRpmPayloadSliceAccess : public CORE::CIOAccess
{
    public:

    CRpmPayloadSliceAccess( CORE::CFileAccess& file, CORE::UInt64 startOffset, CORE::UInt64 length )
        : CORE::CIOAccess()
        , m_file( file )
        , m_startOffset( startOffset )
        , m_length( length )
        , m_position( 0 )
    {GUCEF_TRACE;

        m_file.Setpos( m_startOffset );
    }

    virtual ~CRpmPayloadSliceAccess() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_file.Opened(); }

    virtual CORE::UInt32 Read( void* dest, CORE::UInt32 esize, CORE::UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 == esize || 0 == elements || m_position >= m_length )
            return 0;
        const CORE::UInt64 remaining = m_length - m_position;
        const CORE::UInt64 maxElements = remaining / esize;
        const CORE::UInt32 toRead = (CORE::UInt32) ( (CORE::UInt64) elements < maxElements ? (CORE::UInt64) elements : maxElements );
        if ( 0 == toRead )
            return 0;
        const CORE::UInt32 got = m_file.Read( dest, esize, toRead );
        m_position += (CORE::UInt64) got * esize;
        return got;
    }

    virtual CORE::UInt32 Write( const void* srcdata, CORE::UInt32 esize, CORE::UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual CORE::UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_position; }

    virtual CORE::Int32 Seek( CORE::Int64 offset, CORE::Int32 origin ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::Int64 target = 0;
        if ( SEEK_SET == origin )
            target = offset;
        else
        if ( SEEK_CUR == origin )
            target = (CORE::Int64) m_position + offset;
        else
        if ( SEEK_END == origin )
            target = (CORE::Int64) m_length + offset;
        else
            return -1;
        if ( target < 0 )
            target = 0;
        if ( (CORE::UInt64) target > m_length )
            target = (CORE::Int64) m_length;
        if ( 0 != m_file.Setpos( m_startOffset + (CORE::UInt64) target ) )
            return -1;
        m_position = (CORE::UInt64) target;
        return 0;
    }

    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        char ch = 0;
        return 1 == Read( &ch, 1, 1 ) ? ch : (char) EOF;
    }

    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_position >= m_length || m_file.Eof(); }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return m_file.IsValid(); }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_length; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CRpmPayloadSliceAccess( const CRpmPayloadSliceAccess& src );
    CRpmPayloadSliceAccess& operator=( const CRpmPayloadSliceAccess& src );

    CORE::CFileAccess& m_file;
    CORE::UInt64 m_startOffset;
    CORE::UInt64 m_length;
    CORE::UInt64 m_position;
};

/*-------------------------------------------------------------------------*/

static CORE::UInt32
ReadBe32( const unsigned char* p )
{GUCEF_TRACE;

    return ( (CORE::UInt32) p[ 0 ] << 24 ) | ( (CORE::UInt32) p[ 1 ] << 16 ) | ( (CORE::UInt32) p[ 2 ] << 8 ) | (CORE::UInt32) p[ 3 ];
}

/*-------------------------------------------------------------------------*/

/**
 *  Attempts to extract an RPM's payload directly into payloadPath (cpio) using GUCEF's bundled compression codec
 *  plugins (gzip via codecspluginZLIB, zstd via codecspluginZSTD). Returns 1 on success, 0 if codec is unavailable or
 *  the payload is in the stripped form (caller should fall back to external tool), or -1 on hard error.
 */
static int
ExtractRpmPayloadWithCodec( const CORE::CString& rpmPath, const CORE::CString& payloadPath )
{GUCEF_TRACE;

    CORE::CFileAccess rpmFile( rpmPath, "rb" );
    if ( !rpmFile.Opened() )
        return -1;
    const CORE::UInt64 fileSize = rpmFile.GetSize();
    if ( fileSize < 96 + 16 )
        return -1;

    unsigned char lead[ 96 ];
    if ( 96 != rpmFile.Read( lead, 1, 96 ) || 0xED != lead[ 0 ] || 0xAB != lead[ 1 ] || 0xEE != lead[ 2 ] || 0xDB != lead[ 3 ] )
        return -1;

    // Signature header (8-byte aligned)
    unsigned char hdr[ 16 ];
    if ( 16 != rpmFile.Read( hdr, 1, 16 ) || 0x8E != hdr[ 0 ] || 0xAD != hdr[ 1 ] || 0xE8 != hdr[ 2 ] || 0x01 != hdr[ 3 ] )
        return -1;
    const CORE::UInt64 sigIndexCount = ReadBe32( hdr + 8 );
    const CORE::UInt64 sigDataSize = ReadBe32( hdr + 12 );
    CORE::UInt64 sigTotal = 16 + sigIndexCount * 16 + sigDataSize;
    sigTotal += ( 8 - ( sigTotal % 8 ) ) % 8;

    const CORE::UInt64 mainHeaderOffset = 96 + sigTotal;
    if ( mainHeaderOffset + 16 > fileSize || 0 != rpmFile.Setpos( mainHeaderOffset ) )
        return -1;
    if ( 16 != rpmFile.Read( hdr, 1, 16 ) || 0x8E != hdr[ 0 ] || 0xAD != hdr[ 1 ] || 0xE8 != hdr[ 2 ] || 0x01 != hdr[ 3 ] )
        return -1;
    const CORE::UInt64 mainIndexCount = ReadBe32( hdr + 8 );
    const CORE::UInt64 mainDataSize = ReadBe32( hdr + 12 );
    const CORE::UInt64 payloadOffset = mainHeaderOffset + 16 + mainIndexCount * 16 + mainDataSize;
    if ( payloadOffset + 4 > fileSize || 0 != rpmFile.Setpos( payloadOffset ) )
        return -1;

    unsigned char magic[ 4 ];
    if ( 4 != rpmFile.Read( magic, 1, 4 ) )
        return -1;

    const char* codecName = GUCEF_NULL;
    if ( 0x1F == magic[ 0 ] && 0x8B == magic[ 1 ] )
        codecName = "gzip";
    else
    if ( 0x28 == magic[ 0 ] && 0xB5 == magic[ 1 ] && 0x2F == magic[ 2 ] && 0xFD == magic[ 3 ] )
        codecName = "zstd";

    if ( GUCEF_NULL == codecName )
        return 0; // unsupported compression format; fall back to external tool

    CORE::CCodecRegistry::TICodecPtr codec = CIPackageProvider::GetCompressionCodec( codecName );
    if ( codec.IsNULL() )
        return 0; // plugin not available; fall back to external tool

    CORE::CFileAccess out( payloadPath, "wb" );
    if ( !out.Opened() )
        return -1;

    CRpmPayloadSliceAccess slice( rpmFile, payloadOffset, fileSize - payloadOffset );
    const bool decoded = codec->Decode( slice, out );
    out.Close();
    if ( !decoded )
    {
        CORE::DeleteFile( payloadPath );
        return -1;
    }

    // Packages of format 6, and those with files of 4 GiB and more, have a stripped cpio payload: a member is only the
    // index of its file in the header of the package. rpm2cpio turns it into cpio with names
    char memberMagic[ 6 ];
    CORE::CFileAccess payload( payloadPath, "rb" );
    const bool isStripped = payload.Opened() && 6 == payload.Read( memberMagic, 1, 6 ) && 0 == memcmp( memberMagic, "07070X", 6 );
    payload.Close();
    if ( isStripped )
    {
        CORE::DeleteFile( payloadPath );
        return 0;
    }
    return 1;
}

/*-------------------------------------------------------------------------*/

/** The codec/program name that decompresses a metadata file by its file name extension, empty when it is not compressed */
static CORE::CString
DecompressorOf( const CORE::CString& fileName )
{GUCEF_TRACE;

    if ( fileName.EndsWith( ".gz" ) )
        return "gzip";
    if ( fileName.EndsWith( ".xz" ) )
        return "xz";
    if ( fileName.EndsWith( ".zst" ) )
        return "zstd";
    if ( fileName.EndsWith( ".bz2" ) )
        return "bzip2";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRpmPackageProvider::CRpmPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "rpm" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRpmPackageProvider::~CRpmPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRpmPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Resolve( const CPackageFeed& feed          ,
                              const CORE::CString& snapshotId   ,
                              const CORE::CString& workDir      ,
                              CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( !feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
        return ResolveFromSetManifest( feed, snapshotId, workDir, snapshot );

    if ( !snapshotId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: Feed \"" + feed.name + "\" has no SetUrl, the metadata of a repository has no package sets to pick from" );
        return false;
    }
    return ResolveFromRepoMetadata( feed, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::ResolveFromSetManifest( const CPackageFeed& feed        ,
                                             const CORE::CString& snapshotId ,
                                             const CORE::CString& workDir    ,
                                             CPackageSnapshot& snapshot      )
{GUCEF_TRACE;

    CORE::CString id = snapshotId.IsNULLOrEmpty() ? "latest-" + FeedAttributeOr( feed, "Distribution", "rpm" ) : snapshotId;
    CORE::CString url = feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id );
    return ReadPackageSet( feed, url, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::ResolveFromRepoMetadata( const CPackageFeed& feed     ,
                                              const CORE::CString& workDir ,
                                              CPackageSnapshot& snapshot   )
{GUCEF_TRACE;

    CORE::CString baseUrl = feed.GetAttribute( "Url" );
    CORE::CString repomdPath = CORE::CombinePath( workDir, "repomd.xml" );
    if ( !FetchUrl( feed, JoinUrl( baseUrl, "repodata/repomd.xml" ), repomdPath ) )
        return false;

    RPMPACKAGES::SRepoDataFile primary;
    if ( !RPMPACKAGES::ReadRepomd( repomdPath, "primary", primary ) )
        return false;

    CORE::CString compressedName = CORE::ExtractFilename( primary.location );
    CORE::CString compressedPath = CORE::CombinePath( workDir, compressedName );
    if ( !FetchUrl( feed, JoinUrl( baseUrl, primary.location ), compressedPath ) )
        return false;

    // the checksums of the packages come from the primary metadata: it has to be the one repomd.xml names
    const CORE::CString checksum = primary.checksum.Lowercase();
    if ( checksum.StartsWith( "sha256:" ) )
    {
        if ( checksum.SubstrFromRange( 7, checksum.Length() ) != Sha256OfFile( compressedPath ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: The checksum of " + primary.location + " does not match the one in repomd.xml" );
            return false;
        }
    }
    else
    if ( FeedAttributeOr( feed, "AllowUnverifiedMetadata", "false" ).Lowercase() == "true" )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RpmPackageProvider: repomd.xml has no sha256 checksum for " + primary.location +
            ", it is not verified (feed attribute AllowUnverifiedMetadata)" );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: repomd.xml has no sha256 checksum for " + primary.location +
            ", without it the checksums of the packages cannot be trusted (feed attribute AllowUnverifiedMetadata=\"true\" takes it anyway)" );
        return false;
    }

    CORE::CString primaryPath = compressedPath;
    CORE::CString decompressor = DecompressorOf( compressedName );
    if ( !decompressor.IsNULLOrEmpty() )
    {
        primaryPath = compressedPath.SubstrFromRange( 0, compressedPath.Length() - CORE::ExtractFileExtention( compressedName ).Length() - 1 );
        CORE::CCodecRegistry::TICodecPtr codec = GetCompressionCodec( decompressor );
        if ( !codec.IsNULL() )
        {
            if ( !DecompressFileWithCodec( decompressor, compressedPath, primaryPath ) )
                return false;
        }
        else
        {
            CORE::CString::StringVector args;
            args.push_back( "-d" );
            args.push_back( "-f" );
            args.push_back( compressedPath );
            if ( !RunProgram( decompressor, args ) )
                return false;
        }
    }

    RPMPACKAGES::TPackageRecordVector packages;
    if ( !RPMPACKAGES::ReadPrimary( primaryPath, FeedAttributeOr( feed, "Architecture", "x86_64" ), packages ) )
        return false;

    RPMPACKAGES::TPackageRecordVector selected = RPMPACKAGES::SelectNewest( packages );
    snapshot.packages.assign( selected.begin(), selected.end() );
    if ( snapshot.packages.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: The repository at " + baseUrl + " lists no packages" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Fetch( const CPackageFeed& feed          ,
                            const CPackageRecord& package     ,
                            const CORE::CString& destFilePath )
{GUCEF_TRACE;

    return FetchUrl( feed, JoinUrl( feed.GetAttribute( "Url" ), package.location ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Unpack( const CPackageFeed& feed      ,
                             const CPackageRecord& package ,
                             const CORE::CString& filePath ,
                             const CORE::CString& destDir  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( destDir ) )
        return false;

    // The payload of an rpm is a cpio archive. It is written to a file and checked before anything is unpacked: the
    // members stay in the dir, and links point into it (CheckCpioArchive()), so that nothing is written through a link
    const CORE::CString payloadPath = filePath + ".cpio";
    CORE::DeleteFile( payloadPath );

    const int codecResult = ExtractRpmPayloadWithCodec( filePath, payloadPath );
    bool success = ( 1 == codecResult );
    if ( 0 == codecResult )
    {
        CORE::CString::StringVector args;

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )

        // The tar of Windows and macOS is bsdtar (libarchive), which reads an rpm file and writes its payload as cpio
        args.push_back( "-cf" ); args.push_back( payloadPath );
        args.push_back( "--format" ); args.push_back( "newc" );
        args.push_back( "@" + filePath );
        success = RunProgram( "tar", args );

        #else

        // Paths reach the shell as arguments, never as part of the script
        args.push_back( "-c" );
        args.push_back( "rpm2cpio \"$1\" > \"$2\"" );
        args.push_back( "unpack" );
        args.push_back( filePath );
        args.push_back( payloadPath );
        success = RunProgram( "sh", args );

        #endif
    }

    if ( success && !ExtractArchive( payloadPath, "cpio", destDir, CORE::CString::Empty, 0, SYMLINK_POLICY_RELATIVE_IN_TREE ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: Refusing " + package.name + " " + package.version );
        success = false;
    }
    CORE::DeleteFile( payloadPath );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Describe( const CPackageFeed& feed      ,
                               const CORE::CString& destDir  ,
                               CPackageContent& content      )
{GUCEF_TRACE;

    // packages which install below /opt/<name>
    CORE::CString::StringVector roots = ListSubDirs( CORE::CombinePath( destDir, "opt" ) );
    CORE::CString::StringVector::const_iterator r = roots.begin();
    while ( r != roots.end() )
    {
        content.cmakePrefixDirs.insert( *r );

        CORE::CString libDir = CORE::CombinePath( *r, "lib" );
        if ( CORE::DirExists( libDir ) )
            content.runtimeLibraryDirs.insert( libDir );
        CORE::CString pluginDir = CORE::CombinePath( *r, "plugins" );
        if ( CORE::DirExists( pluginDir ) )
            content.runtimeLibraryDirs.insert( pluginDir );

        CORE::CString::StringVector shareDirs = ListSubDirs( CORE::CombinePath( *r, "share" ) );
        CORE::CString::StringVector::const_iterator s = shareDirs.begin();
        while ( s != shareDirs.end() )
        {
            if ( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( *s, "projects" ), "CMake" ) ) )
                content.buildFilesDir = (*s);

            CORE::CString::StringVector moduleDirs = ListSubDirs( CORE::CombinePath( *s, "modules" ) );
            CORE::CString::StringVector::const_iterator m = moduleDirs.begin();
            while ( m != moduleDirs.end() )
            {
                CORE::CString definitionFile = CORE::CombinePath( *m, "ModuleInfo.xml" );
                if ( CORE::FileExists( definitionFile ) )
                    content.moduleDefinitionFiles.insert( definitionFile );
                ++m;
            }
            ++s;
        }
        ++r;
    }

    // packages which install below /usr, and separate debug symbols
    CORE::CString usrDir = CORE::CombinePath( destDir, "usr" );
    const char* libDirNames[] = { "lib", "lib64" };
    for ( int i = 0; i < 2; ++i )
    {
        CORE::CString usrLibDir = CORE::CombinePath( usrDir, libDirNames[ i ] );
        if ( CORE::DirExists( CORE::CombinePath( usrLibDir, "cmake" ) ) )
            content.cmakePrefixDirs.insert( usrDir );
        CORE::CString debugDir = CORE::CombinePath( usrLibDir, "debug" );
        if ( CORE::DirExists( debugDir ) )
            content.debugSymbolDirs.insert( debugDir );
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RPMPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
