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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#include "gucefGUPPACK_CGupPackEntryDigest.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#include "vfspluginGUPPACK_CGupPackMountPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#include "vfspluginGUPPACK_CGupPackTreeLister.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H ? */

#include "vfspluginGUPPACK_CGupPackLayeredArchive.h"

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

const VFS::CString CGupPackLayeredArchive::GupPackLayeredArchiveTypeName = "guppacklayers";

static const char* SettingLayers = "guppack.layers";
static const char* SettingBlockCacheBytes = "blockCacheBytes";
static const char* SettingVerifyBlocks = "verifyBlocks";

/*-------------------------------------------------------------------------*/

CGupPackLayeredArchive::CGupPackLayeredArchive( void )
    : VFS::CArchive()
    , m_archiveName()
    , m_archivePath()
    , m_chain()
    , m_loadFailure()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLayeredArchive::~CGupPackLayeredArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

const PACKLIB::CGupPackLayerChain&
CGupPackLayeredArchive::GetChain( void ) const
{GUCEF_TRACE;

    return m_chain;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackLayeredArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return m_loadFailure;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::ParseLayerNames( const CORE::CString& setting, CORE::CString::StringVector& names, CORE::CString& error )
{GUCEF_TRACE;

    names.clear();
    if ( CORE::CString( setting ).Trim( true ).Trim( false ).IsNULLOrEmpty() )
        return true;                // no layers: the pack on its own
    const CORE::CString::StringVector elements = setting.ParseElements( ',', true );
    for ( size_t i = 0; i < elements.size(); ++i )
    {
        const CORE::CString name = CORE::CString( elements[ i ] ).Trim( true ).Trim( false );
        const UInt32 size = PACKLIB::CGupPackFormat::ByteLength( name );
        if ( size == 0 )
        {
            error = "The list of layers has an empty name";
            return false;
        }
        // a name is a file in the directory of the pack: no separator, no drive, no reference to a directory
        for ( UInt32 c = 0; c < size; ++c )
        {
            const char ch = name.C_String()[ c ];
            if ( ch == '/' || ch == '\\' || ch == ':' || ch == '\0' )
            {
                error = "A layer is named by a file name in the directory of the pack, never by a path: " + name;
                return false;
            }
        }
        if ( name == "." || name == ".." )
        {
            error = "A layer cannot be named by a reference to a directory: " + name;
            return false;
        }
        names.push_back( name );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    UnloadArchive();
    m_loadFailure.Clear();
    if ( settings.GetWriteableRequested() )
    {
        m_loadFailure = "A pack with layers is read only";
        return false;
    }

    const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    CORE::CString::StringVector layerNames;
    if ( specific.HasKey( SettingLayers ) && !ParseLayerNames( specific.GetValue( SettingLayers ).AsString(), layerNames, m_loadFailure ) )
        return false;

    // the base pack is loaded as a mount of a pack is: the policy for the mount path, the options of the mount
    PACKLIB::CGupPackTrustPolicy policy;
    bool havePolicy = false;
    if ( !CGupPackMountPolicy::Resolve( settings.GetArchiveName(), &settings, policy, havePolicy, m_loadFailure ) )
        return false;
    PACKLIB::CGupPackLoader loader;
    if ( havePolicy )
        loader.SetPolicy( policy );
    if ( specific.HasKey( SettingBlockCacheBytes ) )
        loader.SetBlockCacheBytes( specific.GetValue( SettingBlockCacheBytes ).AsUInt64( 16 * 1024 * 1024 ) );
    if ( specific.HasKey( SettingVerifyBlocks ) && specific.GetValue( SettingVerifyBlocks ).AsString().Lowercase() == "always" )
        loader.SetVerifyBlocks( true );
    if ( specific.HasKey( CGupPackMountPolicy::SettingKeyProvider ) )
        loader.SetCheckContentKeys( true );
    PACKLIB::TGupPackReaderPtr base = loader.LoadReaderFromFile( settings.GetActualArchivePath() );
    if ( base.IsNULL() )
    {
        m_loadFailure = "The base pack is not accepted: " + loader.GetErrorMessage();
        return false;
    }

    const CORE::CString directory = CORE::StripFilename( settings.GetActualArchivePath() );
    if ( !m_chain.SetBase( base, true ) )
    {
        m_loadFailure = m_chain.GetErrorMessage();
        return false;
    }
    for ( size_t i = 0; i < layerNames.size(); ++i )
    {
        const CORE::CString layerPath = directory.IsNULLOrEmpty() ? layerNames[ i ] : CORE::CombinePath( directory, layerNames[ i ] );
        PACKLIB::TGupPackDeltaReaderPtr delta( GUCEF_NEW PACKLIB::CGupPackDeltaReader() );
        if ( !delta->LoadFromFile( PACKLIB::CGupPackNativeFileAccess::Make(), layerPath, havePolicy ? &policy : GUCEF_NULL ) )
        {
            m_loadFailure = "The layer " + CORE::UInt32ToString( (UInt32) i + 1 ) + " (" + layerNames[ i ] + ") is not accepted: " + delta->GetErrorMessage();
            m_chain.Clear();
            return false;
        }
        if ( !m_chain.AddLayer( delta ) )
        {
            m_loadFailure = m_chain.GetErrorMessage();
            m_chain.Clear();
            return false;
        }
    }
    if ( !m_chain.Build() )
    {
        m_loadFailure = m_chain.GetErrorMessage();
        m_chain.Clear();
        return false;
    }
    m_archiveName = settings.GetArchiveName();
    m_archivePath = settings.GetArchivePath();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackLayeredArchive: Loaded pack \"" << m_archiveName << "\" with " << m_chain.GetLayerCount() << " layers and " << m_chain.GetEntryCount() << " entries" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::LoadArchive( const VFS::CString& archiveName       ,
                                     VFS::TBasicVfsResourcePtr vfsResource ,
                                     const bool writeableRequest           )
{GUCEF_TRACE;

    // the layers are files next to the pack: a pack inside another archive has none
    m_loadFailure = "A pack with layers is mounted from a file, not from a resource of another archive";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::LoadArchive( const VFS::CArchiveSettings& settings ,
                                     VFS::TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    m_loadFailure = "A pack with layers is mounted from a file, not from a resource of another archive";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::UnloadArchive( void )
{GUCEF_TRACE;

    m_chain.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::FindFile( const VFS::CString& path, UInt32& index ) const
{GUCEF_TRACE;

    CORE::CString canonical;
    if ( !m_chain.IsBuilt() || !PACKLIB::CGupPackFormat::ToCanonicalPath( path, canonical ) )
        return false;
    return m_chain.FindEntry( canonical, index ) && !m_chain.GetEntry( index ).GetDirectory();
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CGupPackLayeredArchive::GetFile( const VFS::CString& file      ,
                                 const char* mode              ,
                                 const VFS::UInt32 memLoadSize ,
                                 const bool overwrite          )
{GUCEF_TRACE;

    if ( GUCEF_NULL == mode || *mode != 'r' )
        return VFS::TBasicVfsResourcePtr();
    UInt32 index = 0;
    if ( !FindFile( file, index ) )
        return VFS::TBasicVfsResourcePtr();
    CORE::IOAccessPtr access = m_chain.OpenFile( index );
    if ( access.IsNULL() )
        return VFS::TBasicVfsResourcePtr();

    const PACKLIB::CGupPackLayerEntry& entry = m_chain.GetEntry( index );
    CORE::CString name;
    PACKLIB::CGupPackFormat::ToCanonicalPath( file, name );
    CORE::CString filePath = m_archivePath;
    CORE::AppendToPath( filePath, file );
    const CORE::CString baseName = name.SubstrToChar( '/', false );
    if ( entry.GetSize() <= memLoadSize )
    {
        VFS::CVFSHandle::TDynamicBufferPtr buffer( GUCEF_NEW CORE::CDynamicBuffer( (UInt32) entry.GetSize() + 1, true ) );
        buffer->SetDataSize( (UInt32) entry.GetSize() );
        if ( entry.GetSize() > 0 && entry.GetSize() != access->Read( buffer->GetBufferPtr(), 1, (UInt32) entry.GetSize() ) )
            return VFS::TBasicVfsResourcePtr();
        access = CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( static_cast< const CORE::CDynamicBuffer& >( *buffer ) ) );
        return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, baseName, filePath, buffer ), this );
    }
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, baseName, filePath ), this );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::StoreAsFile( const CORE::CString& filepath    ,
                                     const CORE::CDynamicBuffer& data ,
                                     const CORE::UInt64 offset        ,
                                     const bool overwrite             )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayeredArchive::GetFileList( TStringVector& outputList                   ,
                                     const CORE::CString& mountLocation          ,
                                     const CORE::CString& archiveLocation        ,
                                     bool recursive                              ,
                                     bool includePathInFilename                  ,
                                     const CORE::CString::StringSet& nameFilters ,
                                     UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( !m_chain.IsBuilt() )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_chain.GetTree(), outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, false, recursive, includePathInFilename, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayeredArchive::GetDirList( TStringVector& outputList                   ,
                                    const CORE::CString& mountLocation          ,
                                    const CORE::CString& archiveLocation        ,
                                    bool recursive                              ,
                                    bool includeParentDirInName                 ,
                                    const CORE::CString::StringSet& nameFilters ,
                                    UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( !m_chain.IsBuilt() )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_chain.GetTree(), outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, true, recursive, includeParentDirInName, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::MoveFile( const VFS::CString& oldFilePath ,
                                  const VFS::CString& newFilePath ,
                                  const bool overwrite            )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                         CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();
    UInt32 index = 0;
    if ( !FindFile( filePath, index ) )
        return false;
    const PACKLIB::CGupPackLayerEntry& entry = m_chain.GetEntry( index );
    CORE::CString name;
    PACKLIB::CGupPackFormat::ToCanonicalPath( filePath, name );
    metaData.resourceExists = true;
    metaData.name = name.SubstrToChar( '/', false );
    metaData.hasName = true;
    metaData.resourceSizeInBytes = entry.GetSize();
    metaData.hasResourceSizeInBytes = true;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;
    if ( entry.GetHasModificationTime() )
    {
        metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( entry.GetModificationTimeMs() );
        metaData.hasModifiedDateTime = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    return FindFile( filePath, index );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    return m_chain.IsBuilt() && m_chain.GetTree().DirectoryExists( dirPath );
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CGupPackLayeredArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    return FindFile( filePath, index ) ? m_chain.GetEntry( index ).GetSize() : 0;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CGupPackLayeredArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindFile( file, index ) )
        return VFS::CString::Empty;
    CORE::IOAccessPtr access = m_chain.OpenFile( index );
    if ( access.IsNULL() )
        return VFS::CString::Empty;
    UInt8 digest[ 16 ];
    if ( !PACKLIB::CGupPackEntryDigest::Md5( *access.GetPointerAlways(), digest ) )
        return VFS::CString::Empty;             // the content could not be read to its end
    return CORE::MD5ToString( digest );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsDigest
CGupPackLayeredArchive::GetFileDigest( const VFS::CString& file ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindFile( file, index ) )
        return VFS::CVfsDigest();
    CORE::IOAccessPtr access = m_chain.OpenFile( index );
    if ( access.IsNULL() )
        return VFS::CVfsDigest();
    UInt8 digest[ CORE::CSha256::DigestSize ];
    if ( !PACKLIB::CGupPackEntryDigest::Sha256( *access.GetPointerAlways(), digest ) )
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
CGupPackLayeredArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    CORE::CDateTime time;
    UInt32 index = 0;
    if ( FindFile( filePath, index ) && m_chain.GetEntry( index ).GetHasModificationTime() )
        time.FromUnixEpochBasedTicksInMillisecs( m_chain.GetEntry( index ).GetModificationTimeMs() );
    return time;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackLayeredArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayeredArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackLayeredArchive::GetType( void ) const
{GUCEF_TRACE;

    return GupPackLayeredArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayeredArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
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
