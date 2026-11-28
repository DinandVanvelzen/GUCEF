/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

#ifndef md5_INCLUDED
#include "md5.h"
#endif /* md5_INCLUDED ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "vfspluginGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "vfspluginGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "vfspluginGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#include "vfspluginGUPPACK_CGupPackArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const VFS::CString CGupPackArchive::GupPackArchiveTypeName = "guppack";

static const char* SettingBlockCacheBytes = "blockCacheBytes";
static const char* SettingVerifyBlocks = "verifyBlocks";
static const char* SettingDepth = "guppack.depth";
static const char* SettingMounts = "guppack.mounts";
static const char* SettingPatches = "guppack.patches";

/*-------------------------------------------------------------------------*/

CGupPackArchive::CGupPackArchive( void )
    : VFS::CArchive()
    , m_archiveName()
    , m_archivePath()
    , m_resource()
    , m_set()
    , m_dirs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackArchive::~CGupPackArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackArchive::NormalizeDir( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( CGupPackFormat::ByteLength( result ) > 0 && result.C_String()[ 0 ] == '/' )
        result = result.CutChars( 1, true );
    while ( CGupPackFormat::ByteLength( result ) > 0 && result.C_String()[ CGupPackFormat::ByteLength( result ) - 1 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackArchive::GetReader( void ) const
{GUCEF_TRACE;

    return m_set.GetPackCount() > 0 ? m_set.GetReader( 0 ) : TGupPackReaderPtr();
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackArchive::GetEntryCount( void ) const
{GUCEF_TRACE;

    return m_set.GetTotalEntryCount();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadFromAccess( const VFS::CString& archiveName               ,
                                 const VFS::CString& archivePath               ,
                                 CORE::IOAccessPtr access                      ,
                                 const VFS::CArchiveSettings* settings         ,
                                 TGupPackVolumeOpenerPtr volumeOpener          )
{GUCEF_TRACE;

    UnloadArchive();
    TGupPackReaderPtr reader = LoadReader( archiveName, access, settings, volumeOpener );
    if ( reader.IsNULL() )
        return false;
    CORE::CString setError;
    m_set.Clear();
    if ( !m_set.Add( reader, setError ) )
        return false;
    m_archiveName = archiveName;
    m_archivePath = archivePath;
    BuildDirectories();

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: Loaded pack \"" << m_archiveName << "\" with " << reader->GetIndex().GetEntryCount() << " entries" );
    return true;
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackArchive::LoadReader( const VFS::CString& archiveName               ,
                             CORE::IOAccessPtr access                      ,
                             const VFS::CArchiveSettings* settings         ,
                             TGupPackVolumeOpenerPtr volumeOpener          )
{GUCEF_TRACE;

    if ( access.IsNULL() )
        return TGupPackReaderPtr();

    TGupPackReaderPtr reader( GUCEF_NEW CGupPackReader() );
    if ( GUCEF_NULL != settings )
    {
        const CORE::CValueList& specific = settings->GetArchiveSpecificSettings();
        if ( specific.HasKey( SettingBlockCacheBytes ) )
            reader->SetBlockCacheBytes( specific.GetValue( SettingBlockCacheBytes ).AsUInt64( 16 * 1024 * 1024 ) );
        if ( specific.HasKey( SettingVerifyBlocks ) && specific.GetValue( SettingVerifyBlocks ).AsString().Lowercase() == "always" )
            reader->SetVerifyBlocks( true );
    }
    // the application's policy for this mount path: without one a pack that is signed or protected is refused
    CGupPackTrustPolicy policy;
    const CORE::CString policyPath = GUCEF_NULL != settings && !settings->GetMountPath().IsNULLOrEmpty() ? settings->GetMountPath() : archiveName;
    const bool havePolicy = CGupPackPolicyRegistry::Instance().FindPolicy( policyPath, policy );
    if ( !reader->Load( access, SGupPackLimits(), havePolicy ? &policy : GUCEF_NULL, volumeOpener ) )
        return TGupPackReaderPtr();
    return reader;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadPatches( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    // the patch packs of the base: files in the directory of the base, named in the order of the chain
    const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    if ( !specific.HasKey( SettingPatches ) )
        return true;
    const CORE::CString list = specific.GetValue( SettingPatches ).AsString();
    const CORE::CString directory = CORE::StripFilename( settings.GetActualArchivePath() );

    CORE::CString::StringVector names = list.ParseElements( ',', false );
    for ( size_t i = 0; i < names.size(); ++i )
    {
        const CORE::CString name = names[ i ].Trim( true ).Trim( false );
        if ( name.IsNULLOrEmpty() )
            continue;
        // a name and not a path: a setting cannot make the pack set reach for files elsewhere
        if ( name.HasChar( '/' ) >= 0 || name.HasChar( '\\' ) >= 0 || name.HasChar( ':' ) >= 0 || name == ".." || name == "." )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: A patch pack is named as a file in the directory of the base: \"" + name + "\"" );
            return false;
        }
        const CORE::CString path = CORE::CombinePath( directory, name );
        CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( path, "rb" ) );
        if ( !access->Opened() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: A patch pack cannot be opened: " + path );
            return false;
        }
        TGupPackVolumeOpenerPtr opener( GUCEF_NEW CGupPackFileVolumeOpener( path ) );
        TGupPackReaderPtr reader = LoadReader( m_archiveName, access, &settings, opener );
        CORE::CString setError;
        if ( reader.IsNULL() || !m_set.Add( reader, setError ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The patch pack \"" + name + "\" is not accepted: " + ( reader.IsNULL() ? CORE::CString( "it cannot be loaded" ) : setError ) );
            return false;
        }
    }
    BuildDirectories();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: Pack \"" << m_archiveName << "\" has " << m_set.GetPackCount() << " packs in its set" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    if ( settings.GetWriteableRequested() )
        return false;

    CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( settings.GetActualArchivePath(), "rb" ) );
    if ( !access->Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GupPackArchive: Failed to open pack file: " + settings.GetActualArchivePath() );
        return false;
    }
    // the volumes of a pack in the split layout are files next to this one
    TGupPackVolumeOpenerPtr volumeOpener( GUCEF_NEW CGupPackFileVolumeOpener( settings.GetActualArchivePath() ) );
    if ( !LoadFromAccess( settings.GetArchiveName(), settings.GetArchivePath(), access, &settings, volumeOpener ) )
        return false;
    if ( !LoadPatches( settings ) )
    {
        UnloadArchive();
        return false;
    }

    if ( settings.GetAutoMountSubArchives() )
        MountSubArchives( settings );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           )
{GUCEF_TRACE;

    if ( writeableRequest || vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
        return false;
    if ( !LoadFromAccess( archiveName, vfsResource->GetFilePath(), vfsResource->GetAccess(), GUCEF_NULL ) )
        return false;
    m_resource = vfsResource;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadArchive( const VFS::CArchiveSettings& settings ,
                              VFS::TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    if ( settings.GetWriteableRequested() || vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
        return false;
    if ( !LoadFromAccess( settings.GetArchiveName(), vfsResource->GetFilePath(), vfsResource->GetAccess(), &settings ) )
        return false;
    m_resource = vfsResource;

    if ( settings.GetAutoMountSubArchives() )
        MountSubArchives( settings );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::MountSubArchives( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    const SGupPackLimits limits;
    const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    const UInt32 depth = specific.HasKey( SettingDepth ) ? specific.GetValue( SettingDepth ).AsUInt32( 0 ) : 0;
    UInt32 budget = specific.HasKey( SettingMounts ) ? specific.GetValue( SettingMounts ).AsUInt32( 0 ) : limits.maxMountsPerTree;

    if ( depth >= limits.maxNestingDepth )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The nesting depth limit is reached, the archives in \"" + m_archiveName + "\" are not mounted" );
        return;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    GUCEF::vector< UInt32 > visible;
    m_set.GetVisibleEntries( visible );
    for ( size_t v = 0; v < visible.size(); ++v )
    {
        // only what the set serves is mounted: an archive that a later pack replaced or hid is not
        const CGupPackIndex& index = m_set.GetIndexOf( visible[ v ] );
        const SGupPackEntry& entry = m_set.GetEntry( visible[ v ] );
        if ( 0 == ( entry.flags & CGupPackFormat::EntryFlagIsArchive ) || 0 != ( entry.flags & CGupPackFormat::EntryFlagTombstone ) )
            continue;
        if ( budget == 0 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The limit of mounts is reached, not all archives in \"" + m_archiveName + "\" are mounted" );
            return;
        }

        CORE::CString name;
        if ( !index.GetEntryName( entry, name ) )
            continue;
        CORE::CString type = index.GetEntryArchiveType( entry );
        if ( type.IsNULLOrEmpty() && !vfs.TryGetArchiveTypeForFile( name, type ) )
            continue;

        VFS::TBasicVfsResourcePtr resource = GetFile( name, "rb", 0, false );
        if ( resource.IsNULL() )
            continue;

        VFS::CArchiveSettings subSettings = VFS::CVFS::MakeSubArchiveSettings( settings, name, type );
        subSettings.GetArchiveSpecificSettings().Set( SettingDepth, CORE::CVariant( depth + 1 ) );
        subSettings.GetArchiveSpecificSettings().Set( SettingMounts, CORE::CVariant( budget - 1 ) );
        --budget;
        if ( !vfs.MountArchive( subSettings, resource ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The archive \"" + name + "\" of type \"" + type + "\" could not be mounted" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::UnloadArchive( void )
{GUCEF_TRACE;

    m_dirs.clear();
    m_set.Clear();
    m_resource.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::BuildDirectories( void )
{GUCEF_TRACE;

    m_dirs.clear();
    m_dirs[ CORE::CString::Empty ] = TChildVector();

    GUCEF::vector< UInt32 > visible;
    m_set.GetVisibleEntries( visible );
    for ( size_t v = 0; v < visible.size(); ++v )
    {
        // what a later pack of the set has replaced or hidden is not listed
        const UInt32 i = visible[ v ];
        const CGupPackIndex& index = m_set.GetIndexOf( i );
        const SGupPackEntry& entry = m_set.GetEntry( i );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagTombstone ) )
            continue;
        CORE::CString name;
        if ( !index.GetEntryName( entry, name ) )
            continue;

        // register the directories on the way, then the file in the last of them (a directory entry is a directory itself)
        const bool isDirectoryEntry = 0 != ( entry.flags & CGupPackFormat::EntryFlagDirectory );
        CORE::CString dirPath;
        UInt32 start = 0;
        const UInt32 length = CGupPackFormat::ByteLength( name );
        for ( UInt32 p = 0; p <= length; ++p )
        {
            if ( p < length && name.C_String()[ p ] != '/' )
                continue;
            const CORE::CString segment( name.C_String() + start, p - start );
            start = p + 1;

            if ( p == length && !isDirectoryEntry )
            {
                SChild child;
                child.name = segment;
                child.isDir = false;
                child.entryIndex = i;
                m_dirs[ dirPath ].push_back( child );
            }
            else
            {
                const CORE::CString subPath = dirPath.IsNULLOrEmpty() ? segment : dirPath + "/" + segment;
                if ( m_dirs.find( subPath ) == m_dirs.end() )
                {
                    m_dirs[ subPath ] = TChildVector();
                    SChild child;
                    child.name = segment;
                    child.isDir = true;
                    m_dirs[ dirPath ].push_back( child );
                }
                dirPath = subPath;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::FindEntry( const VFS::CString& path, UInt32& entryIndex ) const
{GUCEF_TRACE;

    if ( m_set.GetPackCount() == 0 )
        return false;
    CORE::CString canonical;
    if ( !CGupPackFormat::ToCanonicalPath( path, canonical ) )
        return false;
    if ( !m_set.Resolve( canonical, entryIndex ) )
        return false;
    // tombstones and directories are entries, but not files
    return 0 == ( m_set.GetEntry( entryIndex ).flags & ( CGupPackFormat::EntryFlagTombstone | CGupPackFormat::EntryFlagDirectory ) );
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CGupPackArchive::GetFile( const VFS::CString& file      ,
                          const char* mode              ,
                          const VFS::UInt32 memLoadSize ,
                          const bool overwrite          )
{GUCEF_TRACE;

    // read only
    if ( GUCEF_NULL == mode || *mode != 'r' )
        return VFS::TBasicVfsResourcePtr();

    UInt32 entryIndex = 0;
    if ( !FindEntry( file, entryIndex ) )
        return VFS::TBasicVfsResourcePtr();

    const SGupPackEntry& entry = m_set.GetEntry( entryIndex );
    CORE::CString name;
    CGupPackFormat::ToCanonicalPath( file, name );          // the name of a pack with hidden names is the one it was asked for

    UInt32 localEntry = 0;
    TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    CORE::IOAccessPtr access( GUCEF_NEW CGupPackEntryIOAccess( entryReader, localEntry ) );
    if ( entry.size <= memLoadSize )
    {
        // small entries are read whole, which saves the user a stream. The handle owns the memory and gives read only access to it
        VFS::CVFSHandle::TDynamicBufferPtr buffer( GUCEF_NEW CORE::CDynamicBuffer( (UInt32) entry.size + 1, true ) );
        buffer->SetDataSize( (UInt32) entry.size );
        if ( entry.size > 0 && entry.size != access->Read( buffer->GetBufferPtr(), 1, (UInt32) entry.size ) )
            return VFS::TBasicVfsResourcePtr();
        // the buffer is handed over as a constant one, which makes the access read only
        access = CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( static_cast< const CORE::CDynamicBuffer& >( *buffer ) ) );

        CORE::CString memoryFilePath = m_archivePath;
        CORE::AppendToPath( memoryFilePath, file );
        const CORE::CString memoryBaseName = name.SubstrToChar( '/', false );
        return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, memoryBaseName, memoryFilePath, buffer ), this );
    }

    CORE::CString filePath = m_archivePath;
    CORE::AppendToPath( filePath, file );
    const CORE::CString baseName = name.SubstrToChar( '/', false );
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, baseName, filePath ), this );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::StoreAsFile( const CORE::CString& filepath    ,
                              const CORE::CDynamicBuffer& data ,
                              const CORE::UInt64 offset        ,
                              const bool overwrite             )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::AppendListing( TStringVector& outputList                    ,
                                const CORE::CString& dirKey                  ,
                                const CORE::CString& rootKey                 ,
                                const CORE::CString& relativePrefix          ,
                                const CORE::CString& mountLocation           ,
                                bool wantDirs                                ,
                                bool recursive                               ,
                                bool includePathInName                       ,
                                const CORE::CString::StringSet& nameFilters  ,
                                UInt32 maxListEntries                        ) const
{GUCEF_TRACE;

    TDirMap::const_iterator d = m_dirs.find( dirKey );
    if ( d == m_dirs.end() )
        return;

    const TChildVector& children = (*d).second;
    for ( TChildVector::const_iterator c = children.begin(); c != children.end(); ++c )
    {
        if ( outputList.size() >= maxListEntries )
            return;

        const CORE::CString relativePath = relativePrefix.IsNULLOrEmpty() ? (*c).name : relativePrefix + "/" + (*c).name;
        if ( (*c).isDir == wantDirs && VFS::CVFS::FilterValidation( (*c).name, nameFilters ) )
        {
            // below the location that is listed a directory is named relative to that location, a file by its own name
            CORE::CString listed = wantDirs ? relativePath : (*c).name;
            if ( includePathInName )
            {
                listed = CORE::CombinePath( mountLocation, rootKey.IsNULLOrEmpty() ? relativePath : rootKey + "/" + relativePath );
                listed = listed.ReplaceChar( '\\', '/' );
            }
            if ( wantDirs )
                listed += '/';
            outputList.push_back( listed );
        }
        if ( recursive && (*c).isDir )
        {
            const CORE::CString subKey = dirKey.IsNULLOrEmpty() ? (*c).name : dirKey + "/" + (*c).name;
            AppendListing( outputList, subKey, rootKey, relativePath, mountLocation, wantDirs, recursive, includePathInName, nameFilters, maxListEntries );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::GetFileList( TStringVector& outputList                   ,
                              const CORE::CString& mountLocation          ,
                              const CORE::CString& archiveLocation        ,
                              bool recursive                              ,
                              bool includePathInFilename                  ,
                              const CORE::CString::StringSet& nameFilters ,
                              UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( m_set.GetPackCount() == 0 )
        return;
    const CORE::CString dirKey = NormalizeDir( archiveLocation );
    AppendListing( outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, false, recursive, includePathInFilename, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::GetDirList( TStringVector& outputList                   ,
                             const CORE::CString& mountLocation          ,
                             const CORE::CString& archiveLocation        ,
                             bool recursive                              ,
                             bool includeParentDirInName                 ,
                             const CORE::CString::StringSet& nameFilters ,
                             UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( m_set.GetPackCount() == 0 )
        return;
    const CORE::CString dirKey = NormalizeDir( archiveLocation );
    AppendListing( outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, true, recursive, includeParentDirInName, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::MoveFile( const VFS::CString& oldFilePath ,
                           const VFS::CString& newFilePath ,
                           const bool overwrite            )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

static CORE::CDateTime
EntryModificationTime( const CGupPackIndex& index, const SGupPackEntry& entry )
{GUCEF_TRACE;

    const UInt8* value = GUCEF_NULL;
    UInt32 size = 0;
    CORE::CDateTime time;
    if ( index.GetEntryExtension( entry, CGupPackFormat::ExtModificationTime, value, size ) && size == 8 )
        time.FromUnixEpochBasedTicksInMillisecs( CGupPackFormat::ReadU64( value ) );
    return time;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                  CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();
    UInt32 entryIndex = 0;
    if ( !FindEntry( filePath, entryIndex ) )
        return false;

    const CGupPackIndex& index = m_set.GetIndexOf( entryIndex );
    const SGupPackEntry& entry = m_set.GetEntry( entryIndex );
    CORE::CString name;
    CGupPackFormat::ToCanonicalPath( filePath, name );

    metaData.resourceExists = true;
    metaData.name = name.SubstrToChar( '/', false );
    metaData.hasName = true;
    metaData.resourceSizeInBytes = entry.size;
    metaData.hasResourceSizeInBytes = true;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;

    const UInt8* value = GUCEF_NULL;
    UInt32 size = 0;
    if ( index.GetEntryExtension( entry, CGupPackFormat::ExtModificationTime, value, size ) && size == 8 )
    {
        metaData.modifiedDateTime = EntryModificationTime( index, entry );
        metaData.hasModifiedDateTime = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    return FindEntry( filePath, entryIndex );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    if ( m_set.GetPackCount() == 0 )
        return false;
    return m_dirs.find( NormalizeDir( dirPath ) ) != m_dirs.end();
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CGupPackArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindEntry( filePath, entryIndex ) )
        return 0;
    return m_set.GetEntry( entryIndex ).size;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CGupPackArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindEntry( file, entryIndex ) )
        return VFS::CString::Empty;

    UInt32 localEntry = 0;
    TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    CGupPackEntryIOAccess access( entryReader, localEntry );
    md5_state_t state;
    md5_init( &state );
    UInt8 buffer[ 16384 ];
    for ( ;; )
    {
        const UInt32 got = access.Read( buffer, 1, sizeof( buffer ) );
        if ( got == 0 )
            break;
        md5_append( &state, buffer, (int) got );
    }
    if ( !access.Eof() )
        return VFS::CString::Empty;             // the content could not be read to its end

    UInt8 digest[ 16 ];
    md5_finish( &state, digest );
    return CORE::MD5ToString( digest );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsDigest
CGupPackArchive::GetFileDigest( const VFS::CString& file ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindEntry( file, entryIndex ) )
        return VFS::CVfsDigest();

    UInt32 localEntry = 0;
    TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    CGupPackEntryIOAccess access( entryReader, localEntry );
    CORE::CSha256 hasher;
    UInt8 buffer[ 16384 ];
    for ( ;; )
    {
        const UInt32 got = access.Read( buffer, 1, sizeof( buffer ) );
        if ( got == 0 )
            break;
        hasher.Update( buffer, got );
    }
    if ( !access.Eof() )
        return VFS::CVfsDigest();           // the content could not be read to its end

    UInt8 digest[ CORE::CSha256::DigestSize ];
    hasher.Final( digest );
    static const char* hex = "0123456789abcdef";
    char text[ CORE::CSha256::DigestSize * 2 + 1 ];
    for ( UInt32 i = 0; i < CORE::CSha256::DigestSize; ++i )
    {
        text[ i * 2 ] = hex[ digest[ i ] >> 4 ];
        text[ i * 2 + 1 ] = hex[ digest[ i ] & 0x0F ];
    }
    text[ CORE::CSha256::DigestSize * 2 ] = '\0';
    return VFS::CVfsDigest( VFS::CVfsDigest::ALGORITHM_SHA256, VFS::CString( text ) );
}

/*-------------------------------------------------------------------------*/

CORE::CDateTime
CGupPackArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindEntry( filePath, entryIndex ) )
        return CORE::CDateTime();
    return EntryModificationTime( m_set.GetIndexOf( entryIndex ), m_set.GetEntry( entryIndex ) );
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackArchive::GetType( void ) const
{GUCEF_TRACE;

    return GupPackArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != objectToBeDestroyed )
    {
        objectToBeDestroyed->GetAccess().Unlink();
        GUCEF_DELETE objectToBeDestroyed;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
