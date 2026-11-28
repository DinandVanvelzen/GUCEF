/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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
#include <algorithm>

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#include "gucefGUPPACK_CGupPackPackVersion.h"
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#include "gucefGUPPACK_CGupPackDeltaContentAccess.h"
#define GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#include "gucefGUPPACK_CGupPackLayerChain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the modification time in the extension items of an instruction */
static bool
ExtensionModificationTimeMs( const CORE::CDynamicBuffer& extensions, UInt64& unixMs )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( extensions.GetConstBufferPtr() );
    UInt32 pos = 0;
    for ( ;; )
    {
        UInt16 type = 0, flags = 0;
        const UInt8* value = GUCEF_NULL;
        UInt32 length = 0;
        if ( CGupPackFormat::NextTlv( data, extensions.GetDataSize(), pos, type, flags, value, length ) <= 0 )
            return false;
        if ( type == CGupPackFormat::ExtModificationTime && length == 8 )
        {
            unixMs = CGupPackFormat::ReadU64( value );
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

static bool
BelowDirectory( const CORE::CString& path, const CORE::CString& directoryWithSlash )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( directoryWithSlash );
    return CGupPackFormat::ByteLength( path ) >= length && 0 == memcmp( path.C_String(), directoryWithSlash.C_String(), length );
}

/*-------------------------------------------------------------------------*/

static bool
EntryPathLess( const CGupPackLayerEntry& a, const CGupPackLayerEntry& b )
{GUCEF_TRACE;

    return CGupPackRootVersion::ComparePaths( a.GetPath(), b.GetPath() ) < 0;
}

/*-------------------------------------------------------------------------*/

CGupPackLayerChain::CGupPackLayerChain( void )
    : m_base()
    , m_baseVersion()
    , m_topVersion()
    , m_haveBase( false )
    , m_useWorkers( true )
    , m_layers()
    , m_entries()
    , m_tree()
    , m_blocks()
    , m_replacedBytes( 0 )
    , m_built( false )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLayerChain::~CGupPackLayerChain()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerChain::Clear( void )
{GUCEF_TRACE;

    m_base.Unlink();
    m_baseVersion = CGupPackVersionId();
    m_topVersion = CGupPackVersionId();
    m_haveBase = false;
    m_layers.clear();
    m_entries.clear();
    m_tree.Clear();
    m_blocks.Unlink();
    m_replacedBytes = 0;
    m_built = false;
    m_error.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::SetBase( const TGupPackReaderPtr& base, bool useWorkers )
{GUCEF_TRACE;

    Clear();
    CORE::CString error;
    if ( !CGupPackPackVersion::Resolve( base, "the base pack of the layers", useWorkers, m_baseVersion, error ) )
        return Fail( "The version of the base pack cannot be found: " + error );
    m_base = base;
    m_topVersion = m_baseVersion;
    m_haveBase = true;
    m_useWorkers = useWorkers;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::AddLayer( const TGupPackDeltaReaderPtr& delta )
{GUCEF_TRACE;

    if ( !m_haveBase )
        return Fail( "The chain has no base pack" );
    if ( delta.IsNULL() )
        return Fail( "There is no delta pack" );
    CORE::CString reason;
    if ( m_layers.empty() )
    {
        // the first layer applies to the base pack, by its signed root or by its content
        CGupPackVersionId matched;
        if ( CGupPackDeltaReader::BASE_OK != CGupPackPackVersion::Match( *delta.GetPointerAlways(), m_base, "the base pack of the layers", m_useWorkers, matched, reason ) )
            return Fail( "The delta pack of layer 1 does not apply to the base pack: " + reason );
        m_baseVersion = matched;
        m_topVersion = matched;
    }
    else if ( !delta->CheckBase( m_topVersion, reason ) )
        return Fail( "The delta pack of layer " + CORE::UInt32ToString( (UInt32) m_layers.size() + 1 ) + " does not apply to the version below it: " + reason );
    if ( delta->GetResultVersion().GetGeneration() <= m_topVersion.GetGeneration() )
        return Fail( "The delta pack of layer " + CORE::UInt32ToString( (UInt32) m_layers.size() + 1 ) + " does not make a newer generation than the version below it" );
    m_layers.push_back( delta );
    m_topVersion = delta->GetResultVersion();
    m_built = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::HasFilesBelow( const TEntryMap& files, const CORE::CString& directory )
{GUCEF_TRACE;

    const CORE::CString prefix = directory + "/";
    TEntryMap::const_iterator i = files.lower_bound( prefix );
    return i != files.end() && BelowDirectory( (*i).first, prefix );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::DirectoryExistsIn( const TEntryMap& files, const TPathSet& directories, const CORE::CString& path )
{GUCEF_TRACE;

    return directories.find( path ) != directories.end() || HasFilesBelow( files, path );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::MergeBase( TEntryMap& files, TPathSet& directories )
{GUCEF_TRACE;

    const CGupPackIndex& index = m_base->GetIndex();
    for ( UInt32 i = 0; i < index.GetEntryCount(); ++i )
    {
        const SGupPackEntry& entry = index.GetEntry( i );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagTombstone ) )
            continue;
        CORE::CString name;
        if ( !index.GetEntryName( entry, name ) )
            return Fail( "The base pack has entries whose names cannot be listed: it cannot be the base of layers" );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagDirectory ) )
        {
            directories.insert( name );
            continue;
        }
        CGupPackLayerEntry merged;
        merged.SetPath( name );
        merged.SetLayer( 0 );
        merged.SetIndex( i );
        merged.SetSize( entry.size );
        UInt64 ms = 0;
        if ( index.GetEntryModificationTimeMs( entry, ms ) )
        {
            merged.SetHasModificationTime( true );
            merged.SetModificationTimeMs( ms );
        }
        files[ name ] = merged;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::MergeLayer( UInt32 layer, TEntryMap& files, TPathSet& directories )
{GUCEF_TRACE;

    const CGupPackDeltaReader& delta = *m_layers[ layer - 1 ].GetPointerAlways();
    const CORE::CString who = "The delta pack of layer " + CORE::UInt32ToString( layer );
    GUCEF::vector< CORE::CString > deletedDirectories;
    for ( UInt32 i = 0; i < delta.GetEntryCount(); ++i )
    {
        const CGupPackDeltaEntry& instruction = delta.GetEntry( i );
        const CORE::CString& path = instruction.GetName();
        TEntryMap::iterator file = files.find( path );
        const bool isFile = file != files.end();
        const bool isDirectory = !isFile && DirectoryExistsIn( files, directories, path );

        switch ( instruction.GetOperation() )
        {
            case CGupPackDeltaFormat::OpAdd:
            {
                if ( isFile || isDirectory )
                    return Fail( who + " adds a path that the version below it has: " + path );
                if ( instruction.GetDirectory() )
                {
                    if ( instruction.GetExplicitDirectory() )
                        directories.insert( path );
                    break;
                }
                CGupPackLayerEntry merged;
                merged.SetPath( path );
                merged.SetLayer( layer );
                merged.SetIndex( i );
                merged.SetSize( instruction.GetResultSize() );
                UInt64 ms = 0;
                if ( ExtensionModificationTimeMs( instruction.GetExtensions(), ms ) )
                {
                    merged.SetHasModificationTime( true );
                    merged.SetModificationTimeMs( ms );
                }
                files[ path ] = merged;
                break;
            }
            case CGupPackDeltaFormat::OpChange:
            {
                if ( !isFile || instruction.GetDirectory() )
                    return Fail( who + " changes a path that is not a file of the version below it: " + path );
                m_replacedBytes += instruction.GetBaseSize();
                CGupPackLayerEntry merged;
                merged.SetPath( path );
                merged.SetLayer( layer );
                merged.SetIndex( i );
                merged.SetSize( instruction.GetResultSize() );
                UInt64 ms = 0;
                if ( ExtensionModificationTimeMs( instruction.GetExtensions(), ms ) )
                {
                    merged.SetHasModificationTime( true );
                    merged.SetModificationTimeMs( ms );
                }
                (*file).second = merged;
                break;
            }
            case CGupPackDeltaFormat::OpAttributes:
            {
                if ( !isFile || instruction.GetDirectory() )
                    return Fail( who + " changes the attributes of a path that is not a file of the version below it: " + path );
                UInt64 ms = 0;
                if ( ExtensionModificationTimeMs( instruction.GetExtensions(), ms ) )
                {
                    (*file).second.SetHasModificationTime( true );
                    (*file).second.SetModificationTimeMs( ms );
                }
                break;
            }
            case CGupPackDeltaFormat::OpDelete:
            {
                if ( instruction.GetDirectory() )
                {
                    if ( isFile || !isDirectory )
                        return Fail( who + " deletes a directory that the version below it does not have: " + path );
                    deletedDirectories.push_back( path );
                    break;
                }
                if ( !isFile )
                    return Fail( who + " deletes a file that the version below it does not have: " + path );
                m_replacedBytes += (*file).second.GetSize();
                files.erase( file );
                break;
            }
            default:
                return Fail( who + " has an instruction that is not known" );
        }
    }

    // a deleted directory holds nothing afterwards, and is gone
    for ( size_t d = 0; d < deletedDirectories.size(); ++d )
    {
        if ( HasFilesBelow( files, deletedDirectories[ d ] ) )
            return Fail( who + " deletes the directory " + deletedDirectories[ d ] + " and leaves files in it" );
        directories.erase( deletedDirectories[ d ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::Build( void )
{GUCEF_TRACE;

    m_entries.clear();
    m_tree.Clear();
    m_blocks.Unlink();
    m_replacedBytes = 0;
    m_built = false;
    if ( !m_haveBase )
        return Fail( "The chain has no base pack" );

    TEntryMap files;
    TPathSet directories;
    if ( !MergeBase( files, directories ) )
        return false;
    for ( UInt32 layer = 1; layer <= m_layers.size(); ++layer )
        if ( !MergeLayer( layer, files, directories ) )
            return false;

    // a path is a file or a directory, never both
    for ( TEntryMap::const_iterator f = files.begin(); f != files.end(); ++f )
    {
        if ( HasFilesBelow( files, (*f).first ) )
            return Fail( "A file of the merged tree is also a directory: " + (*f).first );
        if ( directories.find( (*f).first ) != directories.end() )
            return Fail( "A path of the merged tree is a file and an empty directory: " + (*f).first );
    }
    m_entries.reserve( files.size() + directories.size() );
    for ( TEntryMap::const_iterator f = files.begin(); f != files.end(); ++f )
        m_entries.push_back( (*f).second );
    for ( TPathSet::const_iterator d = directories.begin(); d != directories.end(); ++d )
    {
        if ( HasFilesBelow( files, *d ) )
            continue;
        CGupPackLayerEntry merged;
        merged.SetPath( *d );
        merged.SetDirectory( true );
        m_entries.push_back( merged );
    }
    std::sort( m_entries.begin(), m_entries.end(), EntryPathLess );

    for ( size_t i = 0; i < m_entries.size(); ++i )
        m_tree.AddPath( m_entries[ i ].GetPath(), m_entries[ i ].GetDirectory(), (UInt32) i );

    m_blocks = CORE::CTSharedPtr< CGupPackLayerBlockSource, MT::CMutex >( GUCEF_NEW CGupPackLayerBlockSource() );
    m_blocks->SetBase( m_base );
    for ( size_t l = 0; l < m_layers.size(); ++l )
        m_blocks->AddLayer( m_layers[ l ] );
    m_blocks->Prepare();
    m_built = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::IsBuilt( void ) const
{GUCEF_TRACE;

    return m_built;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackLayerChain::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const TGupPackReaderPtr&
CGupPackLayerChain::GetBase( void ) const
{GUCEF_TRACE;

    return m_base;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerChain::GetLayerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_layers.size();
}

/*-------------------------------------------------------------------------*/

const TGupPackDeltaReaderPtr&
CGupPackLayerChain::GetLayer( UInt32 index ) const
{GUCEF_TRACE;

    return m_layers[ index ];
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackLayerChain::GetBaseVersion( void ) const
{GUCEF_TRACE;

    return m_baseVersion;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackLayerChain::GetTopVersion( void ) const
{GUCEF_TRACE;

    return m_topVersion;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerChain::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const CGupPackLayerEntry&
CGupPackLayerChain::GetEntry( UInt32 index ) const
{GUCEF_TRACE;

    return m_entries[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::FindEntry( const CORE::CString& canonicalPath, UInt32& index ) const
{GUCEF_TRACE;

    size_t lo = 0, hi = m_entries.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( CGupPackRootVersion::ComparePaths( m_entries[ mid ].GetPath(), canonicalPath ) < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    if ( lo < m_entries.size() && m_entries[ lo ].GetPath() == canonicalPath )
    {
        index = (UInt32) lo;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CGupPackDirectoryTree&
CGupPackLayerChain::GetTree( void ) const
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackLayerChain::OpenFile( UInt32 index, CORE::CString* refusal ) const
{GUCEF_TRACE;

    if ( !m_built || index >= m_entries.size() || m_entries[ index ].GetDirectory() )
    {
        if ( GUCEF_NULL != refusal )
            *refusal = "There is no such file in the merged tree";
        return CORE::IOAccessPtr();
    }
    const CGupPackLayerEntry& entry = m_entries[ index ];
    if ( entry.GetLayer() == 0 )
    {
        CORE::IOAccessPtr access( GUCEF_NEW CGupPackEntryIOAccess( m_base, entry.GetIndex() ) );
        return access;
    }
    CGupPackDeltaContentAccess* content = GUCEF_NEW CGupPackDeltaContentAccess( m_layers[ entry.GetLayer() - 1 ], entry.GetIndex(), TGupPackBlockSourcePtr( m_blocks ) );
    CORE::IOAccessPtr access( content );
    if ( !content->IsResolvable() )
    {
        if ( GUCEF_NULL != refusal )
            *refusal = content->GetRefusalReason();
        return CORE::IOAccessPtr();
    }
    return access;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerChain::FindBlockLayer( const UInt8* blockId32, UInt32& layer ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    return !m_blocks.IsNULL() && m_blocks->GetProvider( blockId32, layer, index );
}

/*-------------------------------------------------------------------------*/

TGupPackBlockSourcePtr
CGupPackLayerChain::GetBlockSource( void ) const
{GUCEF_TRACE;

    return TGupPackBlockSourcePtr( m_blocks );
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerChain::GetMetrics( CGupPackLayerMetrics& metrics ) const
{GUCEF_TRACE;

    metrics = CGupPackLayerMetrics();
    metrics.SetLayerCount( (UInt32) m_layers.size() );
    if ( !m_base.IsNULL() )
    {
        UInt64 baseBytes = m_base->GetSourceSize();
        const CGupPackIndex& index = m_base->GetIndex();
        for ( UInt32 v = 0; index.IsSplit() && v < index.GetVolumeCount(); ++v )
            baseBytes += index.GetVolume( v ).requiredSize;
        metrics.SetBaseBytes( baseBytes );
    }
    UInt64 deltaBytes = 0;
    for ( size_t l = 0; l < m_layers.size(); ++l )
        deltaBytes += m_layers[ l ]->GetSourceSize();
    metrics.SetDeltaBytes( deltaBytes );
    metrics.SetReplacedBytes( m_replacedBytes );

    UInt32 files = 0, changedFiles = 0;
    UInt64 changedBlocks = 0, outside = 0, touched = 0;
    GUCEF::vector< UInt8 > seen( m_layers.size() + 1, 0 );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const CGupPackLayerEntry& entry = m_entries[ i ];
        if ( entry.GetDirectory() )
            continue;
        ++files;
        if ( entry.GetLayer() == 0 || m_blocks.IsNULL() )
            continue;
        ++changedFiles;
        const CGupPackDeltaReader& delta = *m_layers[ entry.GetLayer() - 1 ].GetPointerAlways();
        const CGupPackDeltaEntry& instruction = delta.GetEntry( entry.GetIndex() );
        memset( &seen[ 0 ], 0, seen.size() );
        for ( UInt32 b = 0; b < instruction.GetBlockRefCount(); ++b )
        {
            const SGupPackDeltaBlockRef& ref = delta.GetBlockRef( instruction.GetFirstBlockRef() + b );
            UInt32 layer = 0, at = 0;
            if ( !m_blocks->GetProvider( ref.blockId, layer, at ) )
                continue;
            ++changedBlocks;
            if ( layer != 0 )
                ++outside;
            if ( layer < seen.size() )
                seen[ layer ] = 1;
        }
        for ( size_t s = 0; s < seen.size(); ++s )
            touched += seen[ s ];
    }
    metrics.SetFileCount( files );
    metrics.SetChangedFileCount( changedFiles );
    metrics.SetChangedBlockCount( changedBlocks );
    metrics.SetBlocksOutsideBase( outside );
    metrics.SetLayersTouchedTotal( touched );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
