/*
 *  AssetConverterLib: the results of build steps by key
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H
#include "AssetConverterLib_CPackBuildCacheEntry.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const FilesFolderName = "files";
const char* const EntryFileName = "entry.json";
const char* const UsedFileName = "used";
const char* const TemporaryFolderName = "tmp";
const char* const StepsFolderName = "steps";
const UInt64 AbandonedAfterInMs = (UInt64) 24 * 60 * 60 * 1000;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

UInt64
GetNow( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

bool
WriteTime( const CORE::CString& folder )
{GUCEF_TRACE;

    CORE::CDynamicBuffer text;
    text.CopyFrom( CORE::UInt64ToString( GetNow() ), 0, false );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( CVfsPaths::Join( folder, UsedFileName ), text, 0, true );
}

/*-------------------------------------------------------------------------*/

UInt64
ReadTime( const CORE::CString& folder )
{GUCEF_TRACE;

    CORE::CDynamicBuffer text;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( text, CVfsPaths::Join( folder, UsedFileName ), "rb" ) || 0 == text.GetDataSize() )
        return 0;
    return CORE::StringToUInt64( CORE::CString( static_cast< const char* >( text.GetConstBufferPtr() ), text.GetDataSize() ), 0 );
}

/*-------------------------------------------------------------------------*/

/** A key is a file name here: 64 lower case hexadecimal digits and nothing else */
bool
IsKey( const CORE::CString& key )
{GUCEF_TRACE;

    return CORE::IsLowerHexDigest( key, 64 );
}

/*-------------------------------------------------------------------------*/

/** What an entry was found by, for sorting: the one used longest ago first */
class CEntryUse
{
    public:

    CEntryUse( void )
        : m_time( 0 )
        , m_size( 0 )
        , m_key()
    {GUCEF_TRACE;

    }

    CEntryUse( UInt64 time, UInt64 size, const CORE::CString& key )
        : m_time( time )
        , m_size( size )
        , m_key( key )
    {GUCEF_TRACE;

    }

    UInt64 GetSize( void ) const
    {GUCEF_TRACE;

        return m_size;
    }

    const CORE::CString& GetKey( void ) const
    {GUCEF_TRACE;

        return m_key;
    }

    bool operator<( const CEntryUse& other ) const
    {GUCEF_TRACE;

        return m_time != other.m_time ? m_time < other.m_time : m_key < other.m_key;
    }

    private:

    UInt64 m_time;
    UInt64 m_size;
    CORE::CString m_key;
};

}

/*-------------------------------------------------------------------------*/

CPackBuildCache::CPackBuildCache( void )
    : m_lock()
    , m_vfsFolder()
    , m_limitInBytes( 0 )
    , m_isSwept( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildCache::~CPackBuildCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::Open( const CORE::CString& vfsFolder, UInt64 limitInBytes )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    m_vfsFolder.Clear();
    m_limitInBytes = limitInBytes;
    m_isSwept = false;
    const CORE::CString folder = CVfsPaths::Normalize( vfsFolder );
    if ( folder.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().IsWriteable( folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: The folder \"" << vfsFolder << "\" cannot be written to" );
        return false;
    }
    m_vfsFolder = folder;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCache::GetEntryFolder( const CORE::CString& key ) const
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::Join( m_vfsFolder, key.SubstrToIndex( 2, true ) ), key );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::LoadEntry( const CORE::CString& key, CPackBuildCacheEntry& entry ) const
{GUCEF_TRACE;

    entry = CPackBuildCacheEntry();
    if ( m_vfsFolder.IsNULLOrEmpty() || !IsKey( key ) )
        return false;
    const CORE::CString folder = GetEntryFolder( key );
    const CORE::CString document = CVfsPaths::Join( folder, EntryFileName );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( document ) )
        return false;
    CORE::CDataNode node;
    if ( !CCanonicalJson::Load( document, node ) || !entry.Deserialize( node ) || entry.GetKey() != key )
        return false;
    entry.SetVfsFolder( CVfsPaths::Join( folder, FilesFolderName ) );

    // each file of the result has a digest: a document that is cut off does not count
    for ( size_t i=0; i<entry.GetResult().GetFiles().size(); ++i )
        if ( CPackProject::ReadText( entry.GetFiles(), entry.GetResult().GetFiles()[ i ] ).IsNULLOrEmpty() )
            return false;
    return entry.GetResult().IsSuccess() && !entry.GetResult().GetFiles().empty();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::Peek( const CORE::CString& key, CPackBuildCacheEntry& entry ) const
{GUCEF_TRACE;

    if ( !LoadEntry( key, entry ) )
        return false;
    UInt64 size = 0;
    CORE::CDataNode::TAttributeMap::const_iterator i = entry.GetFiles().AttributeBegin();
    while ( i != entry.GetFiles().AttributeEnd() )
    {
        const CORE::CString path = CVfsPaths::Join( entry.GetVfsFolder(), (*i).first );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
            return false;
        size += VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path );
        ++i;
    }
    return size == entry.GetSizeInBytes();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::Find( const CORE::CString& key, CPackBuildCacheEntry& entry )
{GUCEF_TRACE;

    if ( m_vfsFolder.IsNULLOrEmpty() || !IsKey( key ) )
        return false;
    const CORE::CString folder = GetEntryFolder( key );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
        return false;

    CORE::CString damaged;
    if ( !LoadEntry( key, entry ) )
        damaged = EntryFileName;
    CORE::CDataNode::TAttributeMap::const_iterator i = entry.GetFiles().AttributeBegin();
    while ( damaged.IsNULLOrEmpty() && i != entry.GetFiles().AttributeEnd() )
    {
        if ( CContentHash::HashFile( CVfsPaths::Join( entry.GetVfsFolder(), (*i).first ) ) != (*i).second.AsString() )
            damaged = (*i).first;
        ++i;
    }
    if ( damaged.IsNULLOrEmpty() )
        return true;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: The entry " << key << " is damaged at \"" << damaged << "\" and is dropped" );
    entry = CPackBuildCacheEntry();
    MT::CObjectScopeLock lock( &m_lock );
    VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( folder, true );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCache::RemoveAbandoned( void )
{GUCEF_TRACE;

    // what a process left behind that ended during a step
    if ( m_isSwept )
        return;
    m_isSwept = true;
    const CORE::CString folder = CVfsPaths::Join( m_vfsFolder, TemporaryFolderName );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
        return;
    VFS::CVFS::TStringVector names;
    VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( names, folder, false, false, CORE::CString::Empty );
    const UInt64 now = GetNow();
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString path = CVfsPaths::Join( folder, CVfsPaths::NameOf( CVfsPaths::Normalize( names[ i ] ) ) );
        const UInt64 time = ReadTime( path );
        if ( time > 0 && time + AbandonedAfterInMs < now )
            VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( path, true );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::BeginEntry( const CORE::CString& key, CORE::CString& temporaryVfsFolder )
{GUCEF_TRACE;

    temporaryVfsFolder.Clear();
    if ( m_vfsFolder.IsNULLOrEmpty() || !IsKey( key ) )
        return false;

    UInt8 bytes[ 12 ];
    CORE::CString name;
    if ( !CORE::CRandom::GetRandomBytes( bytes, sizeof( bytes ) ) )
        return false;
    name = CORE::ConvertBytesToLowerHexString( bytes, sizeof( bytes ) );

    MT::CObjectScopeLock lock( &m_lock );
    RemoveAbandoned();
    const CORE::CString folder = CVfsPaths::Join( CVfsPaths::Join( m_vfsFolder, TemporaryFolderName ), name );
    const CORE::CString files = CVfsPaths::Join( folder, FilesFolderName );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( files ) || !WriteTime( folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: The folder \"" << files << "\" cannot be made" );
        VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( folder, true );
        return false;
    }
    temporaryVfsFolder = files;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::CommitEntry( const CORE::CString& key, const CORE::CString& temporaryVfsFolder, const CORE::CDataNode& keyParts, const CPackBuildStepResult& result, CPackBuildCacheEntry& entry )
{GUCEF_TRACE;

    entry = CPackBuildCacheEntry();
    if ( m_vfsFolder.IsNULLOrEmpty() || !IsKey( key ) || !result.IsSuccess() || result.GetFiles().empty() )
        return false;
    entry.SetKey( key );
    entry.SetKeyParts( keyParts );
    entry.SetResult( result );
    entry.GetFiles().SetNodeType( GUCEF_DATATYPE_OBJECT );
    for ( size_t i=0; i<result.GetFiles().size(); ++i )
    {
        const CORE::CString path = CVfsPaths::Join( temporaryVfsFolder, result.GetFiles()[ i ] );
        const CORE::CString digest = CContentHash::HashFile( path );
        if ( digest.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: The result \"" << path << "\" cannot be read" );
            return false;
        }
        if ( GUCEF_NULL == entry.GetFiles().GetAttribute( result.GetFiles()[ i ] ) )
            entry.SetSizeInBytes( entry.GetSizeInBytes() + ( VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) ) );
        entry.GetFiles().SetAttribute( result.GetFiles()[ i ], digest );
    }

    // every other file that the step left is not part of the result
    VFS::CVFS::TStringVector present;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( present, temporaryVfsFolder, true, true, CORE::CString::Empty );
    for ( size_t i=0; i<present.size(); ++i )
    {
        CORE::CString relative;
        if ( CVfsPaths::MakeRelative( temporaryVfsFolder, CVfsPaths::Normalize( present[ i ] ), relative ) && GUCEF_NULL == entry.GetFiles().GetAttribute( relative ) )
            VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( present[ i ], true );
    }

    const CORE::CString temporary = CVfsPaths::FolderOf( temporaryVfsFolder );
    CORE::CDataNode node( "entry", GUCEF_DATATYPE_OBJECT );
    if ( !entry.Serialize( node ) || !CCanonicalJson::Store( CVfsPaths::Join( temporary, EntryFileName ), node ) || !WriteTime( temporary ) )
        return false;

    const CORE::CString folder = GetEntryFolder( key );
    bool moved = false;
    {
        MT::CObjectScopeLock lock( &m_lock );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( folder ) );
        moved = !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) && VFS::CVfsGlobal::Instance()->GetVfs().MoveDir( temporary, folder );
    }
    if ( !moved )
    {
        // another build was first: equal keys stand for equal results
        if ( Find( key, entry ) )
        {
            AbandonEntry( temporaryVfsFolder );
            return true;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: The entry " << key << " cannot be moved to its place" );
        return false;
    }
    entry.SetVfsFolder( CVfsPaths::Join( folder, FilesFolderName ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCache::AbandonEntry( const CORE::CString& temporaryVfsFolder )
{GUCEF_TRACE;

    // only what BeginEntry() made
    const CORE::CString folder = CVfsPaths::FolderOf( temporaryVfsFolder );
    CORE::CString relative;
    if ( m_vfsFolder.IsNULLOrEmpty() || !CVfsPaths::MakeRelative( CVfsPaths::Join( m_vfsFolder, TemporaryFolderName ), folder, relative ) || relative.IsNULLOrEmpty() )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( folder, true );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCache::MarkUsed( const CORE::CString& key )
{GUCEF_TRACE;

    if ( m_vfsFolder.IsNULLOrEmpty() || !IsKey( key ) )
        return;
    const CORE::CString folder = GetEntryFolder( key );
    MT::CObjectScopeLock lock( &m_lock );
    if ( VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
        WriteTime( folder );
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildCache::Trim( const CORE::CString::StringVector& keysInUse )
{GUCEF_TRACE;

    if ( m_vfsFolder.IsNULLOrEmpty() || 0 == m_limitInBytes || !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( m_vfsFolder ) )
        return 0;

    GUCEF::set< CORE::CString > inUse;
    for ( size_t i=0; i<keysInUse.size(); ++i )
        inUse.insert( keysInUse[ i ] );

    MT::CObjectScopeLock lock( &m_lock );
    UInt64 total = 0;
    GUCEF::vector< CEntryUse > entries;
    VFS::CVFS::TStringVector groups;
    VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( groups, m_vfsFolder, false, false, CORE::CString::Empty );
    for ( size_t g=0; g<groups.size(); ++g )
    {
        const CORE::CString group = CVfsPaths::NameOf( CVfsPaths::Normalize( groups[ g ] ) );
        if ( 2 != group.Length() )
            continue;
        VFS::CVFS::TStringVector keys;
        VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( keys, CVfsPaths::Join( m_vfsFolder, group ), false, false, CORE::CString::Empty );
        for ( size_t k=0; k<keys.size(); ++k )
        {
            const CORE::CString key = CVfsPaths::NameOf( CVfsPaths::Normalize( keys[ k ] ) );
            if ( !IsKey( key ) )
                continue;
            CORE::CDataNode node;
            CCanonicalJson::Load( CVfsPaths::Join( GetEntryFolder( key ), EntryFileName ), node );
            const UInt64 size = CPackProject::ReadNumber( node, "size", 0 );
            total += size;
            if ( inUse.end() == inUse.find( key ) )
                entries.push_back( CEntryUse( ReadTime( GetEntryFolder( key ) ), size, key ) );
        }
    }

    UInt32 removed = 0;
    std::sort( entries.begin(), entries.end() );
    for ( size_t i=0; i<entries.size() && total > m_limitInBytes; ++i )
    {
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( GetEntryFolder( entries[ i ].GetKey() ), true ) )
            continue;
        total -= entries[ i ].GetSize();
        ++removed;
    }
    if ( removed > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCache: Removed " << removed << " entries that were used longest ago" );
    return removed;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::StoreKeyParts( const CORE::CString& stepName, const CORE::CDataNode& keyParts )
{GUCEF_TRACE;

    if ( m_vfsFolder.IsNULLOrEmpty() || stepName.IsNULLOrEmpty() )
        return false;
    MT::CObjectScopeLock lock( &m_lock );
    return CCanonicalJson::Store( CVfsPaths::Join( CVfsPaths::Join( m_vfsFolder, StepsFolderName ), CContentHash::HashText( stepName ) + ".json" ), keyParts );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCache::LoadKeyParts( const CORE::CString& stepName, CORE::CDataNode& keyParts ) const
{GUCEF_TRACE;

    keyParts.Clear();
    if ( m_vfsFolder.IsNULLOrEmpty() || stepName.IsNULLOrEmpty() )
        return false;
    const CORE::CString path = CVfsPaths::Join( CVfsPaths::Join( m_vfsFolder, StepsFolderName ), CContentHash::HashText( stepName ) + ".json" );
    return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) && CCanonicalJson::Load( path, keyParts );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackBuildCache::GetFolder( void ) const
{GUCEF_TRACE;

    return m_vfsFolder;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
