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

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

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

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#include "gucefGUPPACK_CGupPackEntryDigest.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#include "vfspluginGUPPACK_CGupPackMountPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#include "vfspluginGUPPACK_CGupPackTreeLister.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#include "vfspluginGUPPACK_CGupPackLayeredArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H ? */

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
static const char* SettingLayers = "guppack.layers";

/*-------------------------------------------------------------------------*/

CGupPackArchive::CGupPackArchive( void )
    : VFS::CArchive()
    , m_archiveName()
    , m_archivePath()
    , m_resource()
    , m_set()
    , m_tree()
    , m_layered( GUCEF_NULL )
    , m_loadFailure()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackArchive::~CGupPackArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

PACKLIB::TGupPackReaderPtr
CGupPackArchive::GetReader( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetChain().GetBase();
    return m_set.GetPackCount() > 0 ? m_set.GetReader( 0 ) : PACKLIB::TGupPackReaderPtr();
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackArchive::GetEntryCount( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetChain().GetEntryCount();
    return m_set.GetTotalEntryCount();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::ConfigureLoader( PACKLIB::CGupPackLoader& loader       ,
                                  const VFS::CString& archiveName       ,
                                  const VFS::CArchiveSettings* settings ,
                                  CORE::CString& error                  )
{GUCEF_TRACE;

    if ( GUCEF_NULL != settings )
    {
        const CORE::CValueList& specific = settings->GetArchiveSpecificSettings();
        if ( specific.HasKey( SettingBlockCacheBytes ) )
            loader.SetBlockCacheBytes( specific.GetValue( SettingBlockCacheBytes ).AsUInt64( 16 * 1024 * 1024 ) );
        if ( specific.HasKey( SettingVerifyBlocks ) && specific.GetValue( SettingVerifyBlocks ).AsString().Lowercase() == "always" )
            loader.SetVerifyBlocks( true );
        if ( specific.HasKey( CGupPackMountPolicy::SettingKeyProvider ) )
            loader.SetCheckContentKeys( true );
    }
    // the application's policy is looked up by the mount path of the pack, the settings of the mount add to it
    PACKLIB::CGupPackTrustPolicy policy;
    bool havePolicy = false;
    if ( !CGupPackMountPolicy::Resolve( archiveName, settings, policy, havePolicy, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The pack \"" << archiveName << "\" is not mounted: " << error );
        return false;
    }
    loader.SetPolicyPath( CGupPackMountPolicy::GetPolicyPath( archiveName, settings ) );
    if ( havePolicy )
        loader.SetPolicy( policy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadFromAccess( const VFS::CString& archiveName               ,
                                 const VFS::CString& archivePath               ,
                                 CORE::IOAccessPtr access                      ,
                                 const VFS::CArchiveSettings* settings         )
{GUCEF_TRACE;

    UnloadArchive();
    m_loadFailure.Clear();
    PACKLIB::CGupPackLoader loader;
    if ( !ConfigureLoader( loader, archiveName, settings, m_loadFailure ) )
        return false;
    if ( !loader.LoadBase( access, PACKLIB::TGupPackVolumeOpenerPtr(), m_set ) )
    {
        m_loadFailure = loader.GetErrorMessage();
        return false;
    }
    m_archiveName = archiveName;
    m_archivePath = archivePath;
    m_tree.Build( m_set );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: Loaded pack \"" << m_archiveName << "\" with " << m_set.GetReader( 0 )->GetIndex().GetEntryCount() << " entries" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    if ( settings.GetWriteableRequested() )
        return false;

    // a pack with delta packs laid over it is one tree through the layered archive, which holds the rules of the chain
    UnloadArchive();
    m_loadFailure.Clear();
    if ( settings.GetArchiveSpecificSettings().HasKey( SettingLayers ) )
    {
        if ( settings.GetArchiveSpecificSettings().HasKey( SettingPatches ) )
        {
            m_loadFailure = "A mount has layers or patch packs, not both";
            return false;
        }
        m_layered = GUCEF_NEW CGupPackLayeredArchive();
        if ( !m_layered->LoadArchive( settings ) )
        {
            m_loadFailure = m_layered->GetLastLoadFailureReason();
            GUCEF_DELETE m_layered;
            m_layered = GUCEF_NULL;
            return false;
        }
        m_archiveName = settings.GetArchiveName();
        m_archivePath = settings.GetArchivePath();
        return true;
    }

    // the patch packs of the base: files in the directory of the base, named in the order of the chain
    CORE::CString::StringVector patchNames;
    const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    if ( specific.HasKey( SettingPatches ) )
        patchNames = specific.GetValue( SettingPatches ).AsString().ParseElements( ',', false );

    // the vfs hands over the actual path of the pack file: the volumes and the patch packs are files next to it
    PACKLIB::CGupPackLoader loader;
    if ( !ConfigureLoader( loader, settings.GetArchiveName(), &settings, m_loadFailure ) )
        return false;
    if ( !loader.LoadSet( settings.GetActualArchivePath(), patchNames, m_set ) )
    {
        m_loadFailure = loader.GetErrorMessage();
        return false;
    }
    m_archiveName = settings.GetArchiveName();
    m_archivePath = settings.GetArchivePath();
    m_tree.Build( m_set );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: Loaded pack \"" << m_archiveName << "\" with " << m_set.GetReader( 0 )->GetIndex().GetEntryCount() << " entries" );
    if ( m_set.GetPackCount() > 1 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: Pack \"" << m_archiveName << "\" has " << m_set.GetPackCount() << " packs in its set" );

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

    const PACKLIB::SGupPackLimits limits;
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
        const PACKLIB::CGupPackIndex& index = m_set.GetIndexOf( visible[ v ] );
        const PACKLIB::SGupPackEntry& entry = m_set.GetEntry( visible[ v ] );
        if ( 0 == ( entry.flags & PACKLIB::CGupPackFormat::EntryFlagIsArchive ) || 0 != ( entry.flags & PACKLIB::CGupPackFormat::EntryFlagTombstone ) )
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
        CGupPackMountPolicy::Inherit( specific, subSettings.GetArchiveSpecificSettings() );
        --budget;
        if ( !vfs.MountArchive( subSettings, resource ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchive: The archive \"" + name + "\" of type \"" + type + "\" could not be mounted" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::UnloadArchive( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_layered;
    m_layered = GUCEF_NULL;
    m_tree.Clear();
    m_set.Clear();
    m_resource.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CGupPackArchive::GetFile( const VFS::CString& file      ,
                          const char* mode              ,
                          const VFS::UInt32 memLoadSize ,
                          const bool overwrite          )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFile( file, mode, memLoadSize, overwrite );

    // read only
    if ( GUCEF_NULL == mode || *mode != 'r' )
        return VFS::TBasicVfsResourcePtr();

    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( file, entryIndex ) )
        return VFS::TBasicVfsResourcePtr();

    const PACKLIB::SGupPackEntry& entry = m_set.GetEntry( entryIndex );
    CORE::CString name;
    PACKLIB::CGupPackFormat::ToCanonicalPath( file, name );          // the name of a pack with hidden names is the one it was asked for

    UInt32 localEntry = 0;
    PACKLIB::TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    CORE::IOAccessPtr access( GUCEF_NEW PACKLIB::CGupPackEntryIOAccess( entryReader, localEntry ) );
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
CGupPackArchive::GetFileList( TStringVector& outputList                   ,
                              const CORE::CString& mountLocation          ,
                              const CORE::CString& archiveLocation        ,
                              bool recursive                              ,
                              bool includePathInFilename                  ,
                              const CORE::CString::StringSet& nameFilters ,
                              UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        { m_layered->GetFileList( outputList, mountLocation, archiveLocation, recursive, includePathInFilename, nameFilters, maxListEntries ); return; }

    if ( m_set.GetPackCount() == 0 )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_tree, outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, false, recursive, includePathInFilename, nameFilters, maxListEntries );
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

    if ( GUCEF_NULL != m_layered )
        { m_layered->GetDirList( outputList, mountLocation, archiveLocation, recursive, includeParentDirInName, nameFilters, maxListEntries ); return; }

    if ( m_set.GetPackCount() == 0 )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_tree, outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, true, recursive, includeParentDirInName, nameFilters, maxListEntries );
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
EntryModificationTime( const PACKLIB::CGupPackIndex& index, const PACKLIB::SGupPackEntry& entry )
{GUCEF_TRACE;

    UInt64 unixMs = 0;
    CORE::CDateTime time;
    if ( index.GetEntryModificationTimeMs( entry, unixMs ) )
        time.FromUnixEpochBasedTicksInMillisecs( unixMs );
    return time;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                  CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFileMetaData( filePath, metaData );

    metaData.Clear();
    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( filePath, entryIndex ) )
        return false;

    const PACKLIB::CGupPackIndex& index = m_set.GetIndexOf( entryIndex );
    const PACKLIB::SGupPackEntry& entry = m_set.GetEntry( entryIndex );
    CORE::CString name;
    PACKLIB::CGupPackFormat::ToCanonicalPath( filePath, name );

    metaData.resourceExists = true;
    metaData.name = name.SubstrToChar( '/', false );
    metaData.hasName = true;
    metaData.resourceSizeInBytes = entry.size;
    metaData.hasResourceSizeInBytes = true;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;

    UInt64 unixMs = 0;
    if ( index.GetEntryModificationTimeMs( entry, unixMs ) )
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

    if ( GUCEF_NULL != m_layered )
        return m_layered->FileExists( filePath );

    UInt32 entryIndex = 0;
    return m_set.ResolveFile( filePath, entryIndex );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->DirExists( dirPath );

    if ( m_set.GetPackCount() == 0 )
        return false;
    return m_tree.DirectoryExists( dirPath );
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CGupPackArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFileSize( filePath );

    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( filePath, entryIndex ) )
        return 0;
    return m_set.GetEntry( entryIndex ).size;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CGupPackArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFileHash( file );

    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( file, entryIndex ) )
        return VFS::CString::Empty;

    UInt32 localEntry = 0;
    PACKLIB::TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    UInt8 digest[ 16 ];
    if ( !PACKLIB::CGupPackEntryDigest::Md5( entryReader, localEntry, digest ) )
        return VFS::CString::Empty;             // the content could not be read to its end
    return CORE::MD5ToString( digest );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsDigest
CGupPackArchive::GetFileDigest( const VFS::CString& file ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFileDigest( file );

    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( file, entryIndex ) )
        return VFS::CVfsDigest();

    UInt32 localEntry = 0;
    PACKLIB::TGupPackReaderPtr entryReader = m_set.GetReaderOf( entryIndex, localEntry );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    if ( !PACKLIB::CGupPackEntryDigest::Sha256( entryReader, localEntry, digest ) )
        return VFS::CVfsDigest();           // the content could not be read to its end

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

    if ( GUCEF_NULL != m_layered )
        return m_layered->GetFileModificationTime( filePath );

    UInt32 entryIndex = 0;
    if ( !m_set.ResolveFile( filePath, entryIndex ) )
        return CORE::CDateTime();
    return EntryModificationTime( m_set.GetIndexOf( entryIndex ), m_set.GetEntry( entryIndex ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return m_loadFailure;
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
