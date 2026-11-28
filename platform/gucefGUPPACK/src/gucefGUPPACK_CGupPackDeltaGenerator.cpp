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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#include "gucefGUPPACK_CGupPackChunker.h"
#define GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCHUNKER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H
#include "gucefGUPPACK_CGupPackNullOutput.h"
#define GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H
#endif /* GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#include "gucefGUPPACK_IGupPackBlockObserver.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#include "gucefGUPPACK_CGupPackDeltaWriter.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#include "gucefGUPPACK_CGupPackDeltaFormat.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#include "gucefGUPPACK_CGupPackDeltaGenerator.h"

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

namespace {

/** a block id as a key of a map */
struct SBlockKey
{
    UInt8 id[ 32 ];
    bool operator<( const SBlockKey& other ) const { return memcmp( id, other.id, 32 ) < 0; }
};

typedef GUCEF::map< SBlockKey, UInt32 > TBlockMap;     /**< block id to the index of the block in the base pack, or NoBlock when the base has no pack */

/** an entry of a root */
struct SItem
{
    CORE::CString path;
    bool directory;
    UInt64 size;
    UInt64 modificationTimeMs;
};

bool
ItemLess( const SItem& a, const SItem& b )
{
    return CGupPackRootVersion::ComparePaths( a.path, b.path ) < 0;
}

/** a block that the sealing builder made, seen by the observer */
struct SSealedRow
{
    UInt8 blockId[ 32 ];
    UInt32 plainSize;
    bool carried;
    UInt32 index;           /**< the row of the new block table when carried, else the index in the base pack or NoBlock */
};

/** what changes about a path */
struct SChange
{
    CORE::CString path;
    CGupPackDeltaFormat::EOperation operation;
    bool directory;
    bool explicitDirectory;
    UInt64 baseSize;
    UInt64 resultSize;
};

enum EPhase
{
    PHASE_NONE = 0,
    PHASE_BASE,             /**< the blocks of the base content are made: only their ids count */
    PHASE_RESULT            /**< the blocks of the result content are made: those that the base lacks are carried */
};

/**
 *  One generation of a delta pack, from the enumeration of the roots to the last byte of the output. It is the observer
 *  of the builders that cut and seal the content of roots that are not packs.
 */
class CDeltaRun : public IGupPackBlockObserver
{
    public:

    CDeltaRun( IGupPackRootSource& base, IGupPackRootSource& result, const CGupPackDeltaSettings& settings, CORE::CIOAccess& output, CGupPackDeltaStatistics& statistics )
        : m_base( base )
        , m_result( result )
        , m_settings( settings )
        , m_output( output )
        , m_stats( statistics )
        , m_baseReader()
        , m_resultReader()
        , m_baseIndex( GUCEF_NULL )
        , m_resultIndex( GUCEF_NULL )
        , m_baseDigester( base, settings.GetUseWorkers() )
        , m_resultDigester( result, settings.GetUseWorkers() )
        , m_writer( GUCEF_NULL )
        , m_baseBlocksReady( false )
        , m_phase( PHASE_NONE )
        , m_builder( GUCEF_NULL )
        , m_blocksEncrypted( false )
        , m_contentDefined( false )
        , m_blockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 )
        , m_cdcMin( 0 )
        , m_cdcMax( 0 )
    {GUCEF_TRACE;

        m_stats = CGupPackDeltaStatistics();
    }

    virtual ~CDeltaRun() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        delete m_writer;
    }

    const CORE::CString& GetError( void ) const { return m_error; }

    bool Run( void );

    virtual bool OnBlock( UInt32 blockIndex, const UInt8* blockId32, const void* storedBytes, UInt32 storedSize, UInt32 plainSize,
                          UInt16 codecIdx, UInt16 cipherIdx, UInt16 keyIdx, UInt32 flags ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< SItem >          TItemVector;
    typedef GUCEF::vector< SChange >        TChangeVector;
    typedef GUCEF::vector< UInt16 >         TCodecMap;

    bool Fail( const CORE::CString& message ) { if ( m_error.IsNULLOrEmpty() ) m_error = message; return false; }

    bool Collect( IGupPackRootSource& root, TItemVector& items, const CORE::CString& which );
    bool ResolveVersions( void );
    bool Compare( TChangeVector& changes );
    bool CollectDirectories( const TItemVector& items, GUCEF::set< CORE::CString >& directories, GUCEF::set< CORE::CString >& empty );
    bool SamePackFile( const CORE::CString& path, bool& same, bool& attributesDiffer );
    bool PrepareSealing( void );
    bool PrepareWriter( void );
    bool EnsureBaseBlocks( void );
    UInt16 MapPackCodec( const CGupPackIndex& index, TCodecMap& map, UInt16 codecIdx );
    UInt16 MapBuildCodec( UInt16 codecIdx );
    bool EmitPackFile( const SChange& change );
    bool BuildPackEntry( const SChange& change, CGupPackDeltaEntry& entry );
    bool EmitSealedFiles( const TChangeVector& changes );
    bool SealBase( const TChangeVector& changes );
    bool EmitEntryForSealed( const SChange& change, const SItem& item, UInt32 firstBlock, UInt32 blockCount, const CGupPackEntrySettings& entrySettings );
    CGupPackEntrySettings DeriveEntrySettings( const CORE::CString& path, UInt64 modified );
    void AddReference( const UInt8* blockId, UInt32 plainSize, UInt32 baseIndex );
    const SItem* FindItem( const TItemVector& items, const CORE::CString& path ) const;
    static void GetChunking( const CGupPackIndex& index, bool& contentDefined, UInt32& blockSizeLog2, UInt32& minSize, UInt32& maxSize );

    private:

    IGupPackRootSource& m_base;
    IGupPackRootSource& m_result;
    const CGupPackDeltaSettings& m_settings;
    CORE::CIOAccess& m_output;
    CGupPackDeltaStatistics& m_stats;
    CORE::CString m_error;

    TGupPackReaderPtr m_baseReader;
    TGupPackReaderPtr m_resultReader;
    const CGupPackIndex* m_baseIndex;
    const CGupPackIndex* m_resultIndex;
    CGupPackContentDigester m_baseDigester;
    CGupPackContentDigester m_resultDigester;
    TItemVector m_baseItems;
    TItemVector m_resultItems;
    CGupPackVersionId m_baseId;
    CGupPackVersionId m_resultId;

    CGupPackDeltaWriter* m_writer;
    CGupPackSecuritySettings m_writerSecurity;
    TBlockMap m_baseBlocks;
    bool m_baseBlocksReady;
    TCodecMap m_resultCodecMap;
    TCodecMap m_baseCodecMap;
    GUCEF::map< CORE::CString, UInt16 > m_archiveTypes;

    // sealing of the content of roots that are not packs
    CGupPackBuilderSettings m_sealing;
    EPhase m_phase;
    CGupPackBuilder* m_builder;
    GUCEF::vector< SSealedRow > m_sealed;
    bool m_blocksEncrypted;
    bool m_contentDefined;
    UInt32 m_blockSizeLog2;
    UInt32 m_cdcMin;
    UInt32 m_cdcMax;
};

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::Collect( IGupPackRootSource& root, TItemVector& items, const CORE::CString& which )
{GUCEF_TRACE;

    IGupPackRootSource::TEntryVector entries;
    if ( !root.Enumerate( entries ) )
        return Fail( "The " + which + " cannot be listed: " + root.GetErrorMessage() );
    items.reserve( entries.size() );
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        if ( !CGupPackFormat::IsCanonicalPath( entries[ i ].GetPath() ) )
            return Fail( "The " + which + " has an entry whose name is not a canonical path: " + entries[ i ].GetPath() );
        SItem item;
        item.path = entries[ i ].GetPath();
        item.directory = entries[ i ].GetDirectory();
        item.size = item.directory ? 0 : entries[ i ].GetSize();
        item.modificationTimeMs = entries[ i ].GetModificationTimeMs();
        items.push_back( item );
    }
    std::sort( items.begin(), items.end(), ItemLess );
    for ( size_t i = 1; i < items.size(); ++i )
        if ( 0 == CGupPackRootVersion::ComparePaths( items[ i - 1 ].path, items[ i ].path ) )
            return Fail( "The " + which + " has two entries with the path " + items[ i ].path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::ResolveVersions( void )
{GUCEF_TRACE;

    // the identity of what the settings name, for the roots that are not packs
    CGupPackVersionId named;
    {
        UInt8 packId[ 16 ];
        memcpy( packId, m_settings.GetBuilder().GetPackId(), 16 );
        bool given = false;
        for ( int i = 0; i < 16; ++i )
            if ( packId[ i ] != 0 )
                given = true;
        if ( !given && !m_settings.GetBuilder().GetPackName().IsNULLOrEmpty() )
        {
            UInt8 digest[ 32 ];
            CORE::CSha256::Hash( m_settings.GetBuilder().GetPackName().C_String(), CGupPackFormat::ByteLength( m_settings.GetBuilder().GetPackName() ), digest );
            memcpy( packId, digest, 16 );
        }
        named.SetPackId( packId );
        named.SetTitleId( m_settings.GetBuilder().GetTitleId() );
    }

    CORE::CString error;
    const bool basePack = !m_baseReader.IsNULL();
    const bool resultPack = !m_resultReader.IsNULL();
    IGupPackRootSource::TEntryVector baseEntries, resultEntries;
    for ( size_t i = 0; i < m_baseItems.size(); ++i )
    {
        CGupPackRootEntry e;
        e.SetPath( m_baseItems[ i ].path );
        e.SetDirectory( m_baseItems[ i ].directory );
        e.SetSize( m_baseItems[ i ].size );
        baseEntries.push_back( e );
    }
    for ( size_t i = 0; i < m_resultItems.size(); ++i )
    {
        CGupPackRootEntry e;
        e.SetPath( m_resultItems[ i ].path );
        e.SetDirectory( m_resultItems[ i ].directory );
        e.SetSize( m_resultItems[ i ].size );
        resultEntries.push_back( e );
    }

    CGupPackVersionId baseFallback = named;
    baseFallback.SetGeneration( m_settings.GetBaseGeneration() != 0 ? m_settings.GetBaseGeneration() : 1 );
    CGupPackVersionId resultFallback = named;
    if ( basePack )
    {
        // the content of the pack is identified by what it holds, the identity of a pack that is not signed is its own
        if ( !CGupPackRootVersion::Resolve( m_base, baseEntries, m_baseDigester, baseFallback, m_baseId, error ) )
            return Fail( "The base cannot be identified: " + error );
        resultFallback.SetPackId( m_baseId.GetPackId() );
        resultFallback.SetTitleId( m_baseId.GetTitleId() );
        resultFallback.SetGeneration( m_settings.GetResultGeneration() != 0 ? m_settings.GetResultGeneration() : m_baseId.GetGeneration() + 1 );
        if ( !CGupPackRootVersion::Resolve( m_result, resultEntries, m_resultDigester, resultFallback, m_resultId, error ) )
            return Fail( "The result cannot be identified: " + error );
    }
    else if ( resultPack )
    {
        if ( !CGupPackRootVersion::Resolve( m_result, resultEntries, m_resultDigester, resultFallback, m_resultId, error ) )
            return Fail( "The result cannot be identified: " + error );
        baseFallback.SetPackId( m_resultId.GetPackId() );
        baseFallback.SetTitleId( m_resultId.GetTitleId() );
        if ( m_settings.GetBaseGeneration() == 0 )
            baseFallback.SetGeneration( m_resultId.GetGeneration() > 0 ? m_resultId.GetGeneration() - 1 : 0 );
        if ( !CGupPackRootVersion::Resolve( m_base, baseEntries, m_baseDigester, baseFallback, m_baseId, error ) )
            return Fail( "The base cannot be identified: " + error );
    }
    else
    {
        if ( !CGupPackRootVersion::Resolve( m_base, baseEntries, m_baseDigester, baseFallback, m_baseId, error ) )
            return Fail( "The base cannot be identified: " + error );
        resultFallback.SetGeneration( m_settings.GetResultGeneration() != 0 ? m_settings.GetResultGeneration() : m_baseId.GetGeneration() + 1 );
        if ( !CGupPackRootVersion::Resolve( m_result, resultEntries, m_resultDigester, resultFallback, m_resultId, error ) )
            return Fail( "The result cannot be identified: " + error );
    }

    if ( !m_baseId.IsSamePack( m_resultId ) )
        return Fail( "The two roots are not versions of the same pack: their pack ids or title ids differ" );
    if ( m_resultId.GetGeneration() <= m_baseId.GetGeneration() )
        return Fail( "The result has to be a later generation than the base: " + CORE::UInt64ToString( m_resultId.GetGeneration() ) + " after " + CORE::UInt64ToString( m_baseId.GetGeneration() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDeltaRun::GetChunking( const CGupPackIndex& index, bool& contentDefined, UInt32& blockSizeLog2, UInt32& minSize, UInt32& maxSize )
{GUCEF_TRACE;

    contentDefined = index.HasVariableBlocks();
    UInt32 log2 = 0;
    while ( log2 < 31 && ( (UInt32) 1 << ( log2 + 1 ) ) <= index.GetNominalBlockSize() )
        ++log2;
    blockSizeLog2 = log2;
    minSize = index.GetCdcMinSize();
    maxSize = index.GetCdcMaxSize();
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::PrepareSealing( void )
{GUCEF_TRACE;

    // the content of a root that is not a pack is cut and stored as the base pack stores its content, so that what did not change gives the same blocks
    m_sealing = m_settings.GetBuilder();
    m_contentDefined = m_sealing.GetChunkingMode() == GUPPACK_CHUNKING_CONTENT_DEFINED;
    m_blockSizeLog2 = m_sealing.GetBlockSizeLog2();
    m_cdcMin = m_sealing.GetCdcMinSize();
    m_cdcMax = m_sealing.GetCdcMaxSize();
    bool encrypt = m_sealing.GetSecurity().GetEncryptBlocks();

    if ( m_baseIndex != GUCEF_NULL && m_settings.GetInheritFromBase() )
    {
        GetChunking( *m_baseIndex, m_contentDefined, m_blockSizeLog2, m_cdcMin, m_cdcMax );
        encrypt = m_baseIndex->HasEncryptedBlocks();
        const SGupPackKeySet* keys = m_baseIndex->GetKeySet( 0 );
        if ( encrypt && GUCEF_NULL != keys )
        {
            m_sealing.GetSecurity().SetKeyId( keys->keyId );
            m_sealing.GetSecurity().SetContentDomainId( keys->contentDomainId );
            m_sealing.GetSecurity().SetKeyGeneration( keys->keyGeneration );
        }
    }
    if ( encrypt )
    {
        bool haveKey = false;
        for ( int i = 0; i < 32; ++i )
            if ( m_sealing.GetSecurity().GetContentKey()[ i ] != 0 )
                haveKey = true;
        if ( !haveKey )
            return Fail( "The blocks of the pack are encrypted: the content key is needed to make blocks for content that is not a pack" );
    }

    if ( m_contentDefined )
    {
        const UInt32 avg = (UInt32) 1 << m_blockSizeLog2;
        if ( m_cdcMin == 0 )
            m_cdcMin = CGupPackChunker::DefaultMinSize( avg );
        if ( m_cdcMax == 0 )
            m_cdcMax = CGupPackChunker::DefaultMaxSize( avg );
    }
    m_sealing.SetChunkingMode( m_contentDefined ? GUPPACK_CHUNKING_CONTENT_DEFINED : GUPPACK_CHUNKING_FIXED );
    m_sealing.SetBlockSizeLog2( m_blockSizeLog2 );
    m_sealing.SetCdcMinSize( m_cdcMin );
    m_sealing.SetCdcMaxSize( m_cdcMax );
    m_sealing.SetPackId( m_resultId.GetPackId() );
    m_sealing.SetTitleId( m_resultId.GetTitleId() );
    m_sealing.SetUseWorkers( m_settings.GetUseWorkers() );
    m_sealing.SetUseSolidBlocks( false );
    m_sealing.SetOverlay( false );
    m_sealing.SetVolumeSink( GUCEF_NULL );
    m_sealing.SetBlockObserver( this );
    m_sealing.GetSecurity().SetSign( false );
    m_sealing.GetSecurity().SetProtectSections( false );
    m_sealing.GetSecurity().SetHiddenNames( false );
    m_sealing.GetSecurity().SetEncryptBlocks( encrypt );
    m_blocksEncrypted = encrypt;
    return true;
}

/*-------------------------------------------------------------------------*/

CGupPackEntrySettings
CDeltaRun::DeriveEntrySettings( const CORE::CString& path, UInt64 modified )
{GUCEF_TRACE;

    CGupPackEntrySettings entry = m_settings.GetEntryDefaults();
    UInt32 baseEntry = 0;
    if ( m_baseIndex != GUCEF_NULL && m_settings.GetInheritFromBase() && m_baseIndex->FindEntry( path, baseEntry ) )
    {
        const SGupPackEntry& e = m_baseIndex->GetEntry( baseEntry );
        if ( 0 != ( e.flags & CGupPackFormat::EntryFlagCompressed ) )
        {
            entry.SetScope( 0 != ( e.flags & CGupPackFormat::EntryFlagStreamCompressed ) ? GUPPACK_SCOPE_STREAM : GUPPACK_SCOPE_BLOCK );
            const CORE::CString* name = m_baseIndex->GetCodecNamePtr( e.codecIdx );
            const CGupPackCodecDescriptor* descriptor = m_baseIndex->GetCodecDescriptorPtr( e.codecIdx );
            if ( GUCEF_NULL != name && GUCEF_NULL != descriptor )
            {
                const Int32 slash = name->HasChar( '/', true );
                if ( slash > 0 )
                {
                    entry.SetCodecFamily( name->SubstrToIndex( (UInt32) slash, true ) );
                    entry.SetCodecType( name->CutChars( (UInt32) slash + 1, true ) );
                }
                CORE::CString::StringMap params;
                for ( CORE::CValueList::TValueMap::const_iterator i = descriptor->params.GetDataBeginIterator(); i != descriptor->params.GetDataEndIterator(); ++i )
                    if ( !(*i).second.empty() )
                        params[ (*i).first.AsString() ] = (*i).second[ 0 ].AsString();
                entry.SetCodecParams( params );
            }
        }
        else
            entry.SetScope( GUPPACK_SCOPE_NONE );
        if ( 0 != ( e.flags & CGupPackFormat::EntryFlagIsArchive ) )
        {
            entry.SetIsArchive( true );
            entry.SetArchiveType( m_baseIndex->GetEntryArchiveType( e ) );
        }
    }
    entry.SetPassthrough( false );
    entry.SetModificationTimeMs( modified );
    return entry;
}

/*-------------------------------------------------------------------------*/

const SItem*
CDeltaRun::FindItem( const TItemVector& items, const CORE::CString& path ) const
{GUCEF_TRACE;

    size_t lo = 0, hi = items.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        const int cmp = CGupPackRootVersion::ComparePaths( items[ mid ].path, path );
        if ( cmp == 0 )
            return &items[ mid ];
        if ( cmp < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::CollectDirectories( const TItemVector& items, GUCEF::set< CORE::CString >& directories, GUCEF::set< CORE::CString >& empty )
{GUCEF_TRACE;

    GUCEF::set< CORE::CString > explicitDirs;
    for ( size_t i = 0; i < items.size(); ++i )
    {
        const CORE::CString& path = items[ i ].path;
        const UInt32 size = CGupPackFormat::ByteLength( path );
        for ( UInt32 c = 0; c < size; ++c )
            if ( path.C_String()[ c ] == '/' )
                directories.insert( CORE::CString( path.C_String(), c ) );
        if ( items[ i ].directory )
        {
            directories.insert( path );
            explicitDirs.insert( path );
        }
    }

    // a directory that nothing is below
    GUCEF::set< CORE::CString > parents;
    for ( size_t i = 0; i < items.size(); ++i )
    {
        const CORE::CString& path = items[ i ].path;
        const UInt32 size = CGupPackFormat::ByteLength( path );
        for ( UInt32 c = 0; c < size; ++c )
            if ( path.C_String()[ c ] == '/' )
                parents.insert( CORE::CString( path.C_String(), c ) );
    }
    for ( GUCEF::set< CORE::CString >::const_iterator i = explicitDirs.begin(); i != explicitDirs.end(); ++i )
        if ( parents.find( *i ) == parents.end() )
            empty.insert( *i );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::SamePackFile( const CORE::CString& path, bool& same, bool& attributesDiffer )
{GUCEF_TRACE;

    IGupPackRootSource::TBlockVector baseBlocks, resultBlocks;
    UInt32 baseOffset = 0, resultOffset = 0;
    if ( !m_base.GetEntryBlocks( path, baseBlocks, baseOffset ) || !m_result.GetEntryBlocks( path, resultBlocks, resultOffset ) )
        return Fail( "The blocks of " + path + " cannot be read from the packs" );
    same = baseBlocks.size() == resultBlocks.size() && baseOffset == resultOffset;
    for ( size_t b = 0; same && b < baseBlocks.size(); ++b )
        if ( baseBlocks[ b ].plainSize != resultBlocks[ b ].plainSize || 0 != memcmp( baseBlocks[ b ].blockId, resultBlocks[ b ].blockId, 32 ) )
            same = false;

    // the attributes of an entry are its flags and its extension items
    UInt32 baseIdx = 0, resultIdx = 0;
    attributesDiffer = false;
    if ( m_baseIndex->FindEntry( path, baseIdx ) && m_resultIndex->FindEntry( path, resultIdx ) )
    {
        const SGupPackEntry& b = m_baseIndex->GetEntry( baseIdx );
        const SGupPackEntry& r = m_resultIndex->GetEntry( resultIdx );
        const UInt8* baseExt = GUCEF_NULL;
        const UInt8* resultExt = GUCEF_NULL;
        UInt32 baseExtSize = 0, resultExtSize = 0;
        m_baseIndex->GetEntryExtensions( b, baseExt, baseExtSize );
        m_resultIndex->GetEntryExtensions( r, resultExt, resultExtSize );
        if ( b.flags != r.flags || m_baseIndex->GetEntryArchiveType( b ) != m_resultIndex->GetEntryArchiveType( r ) ||
             baseExtSize != resultExtSize || ( baseExtSize > 0 && 0 != memcmp( baseExt, resultExt, baseExtSize ) ) )
            attributesDiffer = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::Compare( TChangeVector& changes )
{GUCEF_TRACE;

    GUCEF::set< CORE::CString > baseDirs, baseEmpty, resultDirs, resultEmpty;
    CollectDirectories( m_baseItems, baseDirs, baseEmpty );
    CollectDirectories( m_resultItems, resultDirs, resultEmpty );

    // a path is a file in both roots, or a directory in both: no path changes from one to the other
    for ( size_t i = 0; i < m_baseItems.size(); ++i )
        if ( !m_baseItems[ i ].directory && resultDirs.find( m_baseItems[ i ].path ) != resultDirs.end() )
            return Fail( "The path " + m_baseItems[ i ].path + " is a file in the base and a directory in the result" );
    for ( size_t i = 0; i < m_resultItems.size(); ++i )
        if ( !m_resultItems[ i ].directory && baseDirs.find( m_resultItems[ i ].path ) != baseDirs.end() )
            return Fail( "The path " + m_resultItems[ i ].path + " is a directory in the base and a file in the result" );

    // the files that exist in both roots and might differ: their content digests are needed unless two packs are compared by their blocks
    const bool byBlocks = m_baseIndex != GUCEF_NULL && m_resultIndex != GUCEF_NULL;
    if ( !byBlocks )
    {
        // the files of equal size that exist in both: only their digests can tell whether they are the same
        GUCEF::vector< CORE::CString > common;
        UInt64 bytes = 0;
        for ( size_t i = 0; i < m_resultItems.size(); ++i )
        {
            const SItem* baseItem = m_resultItems[ i ].directory ? GUCEF_NULL : FindItem( m_baseItems, m_resultItems[ i ].path );
            if ( baseItem != GUCEF_NULL && !baseItem->directory && baseItem->size == m_resultItems[ i ].size )
            {
                common.push_back( m_resultItems[ i ].path );
                bytes += m_resultItems[ i ].size;
            }
        }
        if ( !m_baseDigester.Compute( common ) )
            return Fail( m_baseDigester.GetErrorMessage() );
        if ( !m_resultDigester.Compute( common ) )
            return Fail( m_resultDigester.GetErrorMessage() );
        (void) bytes;
    }
    for ( size_t i = 0; i < m_resultItems.size(); ++i )
    {
        if ( m_resultItems[ i ].directory )
            continue;
        const SItem* baseItem = FindItem( m_baseItems, m_resultItems[ i ].path );
        if ( baseItem == GUCEF_NULL || baseItem->directory )
        {
            SChange c;
            c.path = m_resultItems[ i ].path;
            c.operation = CGupPackDeltaFormat::OpAdd;
            c.directory = false;
            c.explicitDirectory = false;
            c.baseSize = 0;
            c.resultSize = m_resultItems[ i ].size;
            changes.push_back( c );
            continue;
        }

        bool same = false;
        bool attributesDiffer = false;
        if ( byBlocks )
        {
            if ( !SamePackFile( m_resultItems[ i ].path, same, attributesDiffer ) )
                return false;
            m_stats.SetFilesComparedByBlocks( m_stats.GetFilesComparedByBlocks() + 1 );
        }
        else
        {
            same = baseItem->size == m_resultItems[ i ].size;
            if ( same )
            {
                UInt8 baseDigest[ 32 ], resultDigest[ 32 ];
                if ( !m_baseDigester.Get( baseItem->path, baseDigest ) || !m_resultDigester.Get( m_resultItems[ i ].path, resultDigest ) )
                    return Fail( "The content digest of " + baseItem->path + " is not known" );
                same = 0 == memcmp( baseDigest, resultDigest, 32 );
            }
            if ( same && m_settings.GetCompareModificationTimes() && baseItem->modificationTimeMs != 0 && m_resultItems[ i ].modificationTimeMs != 0 &&
                 baseItem->modificationTimeMs != m_resultItems[ i ].modificationTimeMs )
                attributesDiffer = true;
            m_stats.SetFilesComparedByContent( m_stats.GetFilesComparedByContent() + 1 );
        }

        if ( !same || attributesDiffer )
        {
            SChange c;
            c.path = m_resultItems[ i ].path;
            c.operation = same ? CGupPackDeltaFormat::OpAttributes : CGupPackDeltaFormat::OpChange;
            c.directory = false;
            c.explicitDirectory = false;
            c.baseSize = baseItem->size;
            c.resultSize = m_resultItems[ i ].size;
            changes.push_back( c );
            if ( same )
                m_stats.SetFilesAttributesOnly( m_stats.GetFilesAttributesOnly() + 1 );
        }
        else
            m_stats.SetFilesUnchanged( m_stats.GetFilesUnchanged() + 1 );
    }
    for ( size_t i = 0; i < m_baseItems.size(); ++i )
    {
        if ( m_baseItems[ i ].directory )
            continue;
        const SItem* resultItem = FindItem( m_resultItems, m_baseItems[ i ].path );
        if ( resultItem == GUCEF_NULL || resultItem->directory )
        {
            SChange c;
            c.path = m_baseItems[ i ].path;
            c.operation = CGupPackDeltaFormat::OpDelete;
            c.directory = false;
            c.explicitDirectory = false;
            c.baseSize = m_baseItems[ i ].size;
            c.resultSize = 0;
            changes.push_back( c );
        }
    }

    // the directories
    for ( GUCEF::set< CORE::CString >::const_iterator i = resultDirs.begin(); i != resultDirs.end(); ++i )
    {
        if ( baseDirs.find( *i ) != baseDirs.end() )
            continue;
        SChange c;
        c.path = *i;
        c.operation = CGupPackDeltaFormat::OpAdd;
        c.directory = true;
        c.explicitDirectory = resultEmpty.find( *i ) != resultEmpty.end();
        c.baseSize = 0;
        c.resultSize = 0;
        changes.push_back( c );
    }
    for ( GUCEF::set< CORE::CString >::const_iterator i = baseDirs.begin(); i != baseDirs.end(); ++i )
    {
        if ( resultDirs.find( *i ) != resultDirs.end() )
            continue;
        SChange c;
        c.path = *i;
        c.operation = CGupPackDeltaFormat::OpDelete;
        c.directory = true;
        c.explicitDirectory = false;
        c.baseSize = 0;
        c.resultSize = 0;
        changes.push_back( c );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::EnsureBaseBlocks( void )
{GUCEF_TRACE;

    if ( m_baseBlocksReady )
        return true;
    m_baseBlocksReady = true;
    if ( m_baseIndex != GUCEF_NULL )
    {
        for ( UInt32 i = 0; i < m_baseIndex->GetBlockCount(); ++i )
        {
            SBlockKey key;
            memcpy( key.id, m_baseIndex->GetBlock( i ).blockId, 32 );
            if ( m_baseBlocks.find( key ) == m_baseBlocks.end() )
                m_baseBlocks[ key ] = i;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CDeltaRun::MapPackCodec( const CGupPackIndex& index, TCodecMap& map, UInt16 codecIdx )
{GUCEF_TRACE;

    if ( codecIdx == CGupPackFormat::NoIndex16 )
        return CGupPackFormat::NoIndex16;
    if ( map.size() <= codecIdx )
        map.resize( (size_t) codecIdx + 1, (UInt16) 0xFFFF );
    if ( map[ codecIdx ] != CGupPackFormat::NoIndex16 )
        return map[ codecIdx ];

    const CORE::CString* name = index.GetCodecNamePtr( codecIdx );
    const CGupPackCodecDescriptor* descriptor = index.GetCodecDescriptorPtr( codecIdx );
    if ( GUCEF_NULL == name || GUCEF_NULL == descriptor )
        return CGupPackFormat::NoIndex16;
    const Int32 slash = name->HasChar( '/', true );
    CORE::CString::StringMap params;
    for ( CORE::CValueList::TValueMap::const_iterator i = descriptor->params.GetDataBeginIterator(); i != descriptor->params.GetDataEndIterator(); ++i )
        if ( !(*i).second.empty() )
            params[ (*i).first.AsString() ] = (*i).second[ 0 ].AsString();
    map[ codecIdx ] = m_writer->AddCodec( name->SubstrToIndex( (UInt32) slash, true ), name->CutChars( (UInt32) slash + 1, true ), params );
    return map[ codecIdx ];
}

/*-------------------------------------------------------------------------*/

UInt16
CDeltaRun::MapBuildCodec( UInt16 codecIdx )
{GUCEF_TRACE;

    if ( codecIdx == CGupPackFormat::NoIndex16 )
        return CGupPackFormat::NoIndex16;
    if ( m_baseCodecMap.size() <= codecIdx )
        m_baseCodecMap.resize( (size_t) codecIdx + 1, (UInt16) 0xFFFF );
    if ( m_baseCodecMap[ codecIdx ] != CGupPackFormat::NoIndex16 )
        return m_baseCodecMap[ codecIdx ];
    const SGupPackBuildCodec* codec = m_builder->GetBuildCodec( codecIdx );
    if ( GUCEF_NULL == codec )
        return CGupPackFormat::NoIndex16;
    m_baseCodecMap[ codecIdx ] = m_writer->AddCodec( codec->family, codec->type, codec->params );
    return m_baseCodecMap[ codecIdx ];
}

/*-------------------------------------------------------------------------*/

void
CDeltaRun::AddReference( const UInt8* blockId, UInt32 plainSize, UInt32 baseIndex )
{GUCEF_TRACE;

    m_writer->AddBlockRef( blockId, plainSize, false, baseIndex );
    m_stats.SetBlocksReused( m_stats.GetBlocksReused() + 1 );
    m_stats.SetBytesReusedPlain( m_stats.GetBytesReusedPlain() + plainSize );
    if ( m_baseIndex != GUCEF_NULL && baseIndex != CGupPackDeltaFormat::NoBlock )
        m_stats.SetBytesReusedStored( m_stats.GetBytesReusedStored() + m_baseIndex->GetBlock( baseIndex ).storedSize );
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::OnBlock( UInt32 blockIndex, const UInt8* blockId32, const void* storedBytes, UInt32 storedSize, UInt32 plainSize,
                    UInt16 codecIdx, UInt16 cipherIdx, UInt16 keyIdx, UInt32 flags )
{GUCEF_TRACE;

    SBlockKey key;
    memcpy( key.id, blockId32, 32 );
    if ( m_phase == PHASE_BASE )
    {
        if ( m_baseBlocks.find( key ) == m_baseBlocks.end() )
            m_baseBlocks[ key ] = CGupPackDeltaFormat::NoBlock;
        return true;
    }
    if ( m_phase != PHASE_RESULT || blockIndex != m_sealed.size() )
        return false;

    SSealedRow row;
    memcpy( row.blockId, blockId32, 32 );
    row.plainSize = plainSize;
    row.carried = false;
    row.index = CGupPackDeltaFormat::NoBlock;
    TBlockMap::const_iterator found = m_baseBlocks.find( key );
    if ( found != m_baseBlocks.end() )
        row.index = (*found).second;
    else
    {
        UInt32 existing = 0;
        const bool had = m_writer->FindNewBlock( blockId32, existing );
        if ( !m_writer->AddNewBlock( blockId32, storedBytes, storedSize, plainSize, MapBuildCodec( codecIdx ),
                                     cipherIdx == CGupPackFormat::NoIndex16 ? CGupPackFormat::NoIndex16 : (UInt16) 0,
                                     keyIdx == CGupPackFormat::NoIndex16 ? CGupPackFormat::NoIndex16 : (UInt16) 0, flags, row.index ) )
            return Fail( "A block cannot be written to the delta pack: " + m_writer->GetError() );
        row.carried = true;
        if ( !had )
        {
            m_stats.SetBlocksNew( m_stats.GetBlocksNew() + 1 );
            m_stats.SetBytesNewStored( m_stats.GetBytesNewStored() + storedSize );
            m_stats.SetBytesNewPlain( m_stats.GetBytesNewPlain() + plainSize );
        }
    }
    m_sealed.push_back( row );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::BuildPackEntry( const SChange& change, CGupPackDeltaEntry& entry )
{GUCEF_TRACE;

    UInt32 idx = 0;
    if ( !m_resultIndex->FindEntry( change.path, idx ) )
        return Fail( "The result pack has no entry " + change.path );
    const SGupPackEntry& e = m_resultIndex->GetEntry( idx );
    entry.SetName( change.path );
    entry.SetOperation( change.operation );
    entry.SetDirectory( false );
    entry.SetResultEntryFlags( e.flags );
    entry.SetOffsetInFirstBlock( e.offsetInFirstBlock );
    entry.SetResultSize( e.size );
    entry.SetBaseSize( change.baseSize );
    const UInt8* ext = GUCEF_NULL;
    UInt32 extSize = 0;
    if ( m_resultIndex->GetEntryExtensions( e, ext, extSize ) )
    {
        CORE::CDynamicBuffer buffer( extSize, true );
        buffer.Append( ext, extSize );
        entry.SetExtensions( buffer );
    }
    entry.SetCodecIdx( MapPackCodec( *m_resultIndex, m_resultCodecMap, e.codecIdx ) );
    const CORE::CString archiveType = m_resultIndex->GetEntryArchiveType( e );
    if ( !archiveType.IsNULLOrEmpty() )
        entry.SetArchiveTypeIdx( m_writer->AddArchiveType( archiveType ) );
    const UInt8* value = GUCEF_NULL;
    UInt32 valueSize = 0;
    if ( m_resultIndex->GetEntryExtension( e, CGupPackFormat::ExtContentDigest, value, valueSize ) && valueSize == 35 && value[ 2 ] == 0 && CGupPackFormat::ReadU16( value ) == 1 )
    {
        entry.SetHasContentDigest( true );
        entry.SetContentDigest( value + 3 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::EmitPackFile( const SChange& change )
{GUCEF_TRACE;

    CGupPackDeltaEntry entry;
    if ( !BuildPackEntry( change, entry ) )
        return false;

    if ( change.operation == CGupPackDeltaFormat::OpAttributes )
        return m_writer->AddEntry( entry ) || Fail( m_writer->GetError() );

    IGupPackRootSource::TBlockVector blocks;
    UInt32 offsetInFirstBlock = 0;
    if ( !m_result.GetEntryBlocks( change.path, blocks, offsetInFirstBlock ) )
        return Fail( "The blocks of " + change.path + " cannot be read from the result pack" );
    entry.SetFirstBlockRef( m_writer->GetBlockRefCount() );
    entry.SetBlockRefCount( (UInt32) blocks.size() );

    CORE::CDynamicBuffer stored( true );
    for ( size_t b = 0; b < blocks.size(); ++b )
    {
        const SGupPackRootBlock& block = blocks[ b ];
        SBlockKey key;
        memcpy( key.id, block.blockId, 32 );
        TBlockMap::const_iterator found = m_baseBlocks.find( key );
        if ( found != m_baseBlocks.end() )
        {
            AddReference( block.blockId, block.plainSize, (*found).second );
            continue;
        }

        UInt32 index = 0;
        const bool had = m_writer->FindNewBlock( block.blockId, index );
        if ( !had )
        {
            if ( !m_result.ReadStoredBlock( block.blockIndex, stored ) )
                return Fail( "A block of the result pack cannot be read: " + m_result.GetErrorMessage() );
            if ( !m_writer->AddNewBlock( block.blockId, stored.GetConstBufferPtr(), block.storedSize, block.plainSize, MapPackCodec( *m_resultIndex, m_resultCodecMap, block.codecIdx ),
                                         block.cipherIdx == CGupPackFormat::NoIndex16 ? CGupPackFormat::NoIndex16 : (UInt16) 0,
                                         block.keyIdx == CGupPackFormat::NoIndex16 ? CGupPackFormat::NoIndex16 : (UInt16) 0, block.flags, index ) )
                return Fail( "A block cannot be written to the delta pack: " + m_writer->GetError() );
            m_stats.SetBlocksNew( m_stats.GetBlocksNew() + 1 );
            m_stats.SetBytesNewStored( m_stats.GetBytesNewStored() + block.storedSize );
            m_stats.SetBytesNewPlain( m_stats.GetBytesNewPlain() + block.plainSize );
            m_stats.SetBytesRead( m_stats.GetBytesRead() + block.storedSize );
        }
        m_writer->AddBlockRef( block.blockId, block.plainSize, true, index );
        m_stats.SetBlockRefsNew( m_stats.GetBlockRefsNew() + 1 );
    }
    return m_writer->AddEntry( entry ) || Fail( m_writer->GetError() );
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::SealBase( const TChangeVector& changes )
{GUCEF_TRACE;

    // the blocks that the base content makes, for the files that changed: they are what the result is compared against
    bool any = false;
    for ( size_t i = 0; i < changes.size() && !any; ++i )
        any = changes[ i ].operation == CGupPackDeltaFormat::OpChange && !changes[ i ].directory;
    if ( !any )
        return true;

    CGupPackNullOutput discard;
    m_phase = PHASE_BASE;
    CGupPackBuilder builder( discard, m_sealing );
    m_builder = &builder;
    for ( size_t i = 0; i < changes.size(); ++i )
    {
        if ( changes[ i ].operation != CGupPackDeltaFormat::OpChange || changes[ i ].directory )
            continue;
        CORE::IOAccessPtr file = m_base.OpenFile( changes[ i ].path );
        if ( file.IsNULL() )
            return Fail( "The base file cannot be read: " + changes[ i ].path + ": " + m_base.GetErrorMessage() );
        const SItem* item = FindItem( m_baseItems, changes[ i ].path );
        if ( !builder.AddEntry( changes[ i ].path, *file, DeriveEntrySettings( changes[ i ].path, GUCEF_NULL != item ? item->modificationTimeMs : 0 ) ) )
            return Fail( "The content of a base file cannot be cut into blocks: " + builder.GetError() + builder.GetRefusal() );
        m_stats.SetBytesRead( m_stats.GetBytesRead() + changes[ i ].baseSize );
    }
    const bool finished = builder.Finish();
    m_builder = GUCEF_NULL;
    m_phase = PHASE_NONE;
    if ( !finished )
        return Fail( "The blocks of the base content cannot be made: " + builder.GetError() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::EmitSealedFiles( const TChangeVector& changes )
{GUCEF_TRACE;

    bool any = false;
    for ( size_t i = 0; i < changes.size() && !any; ++i )
        any = !changes[ i ].directory && ( changes[ i ].operation == CGupPackDeltaFormat::OpAdd || changes[ i ].operation == CGupPackDeltaFormat::OpChange );

    if ( any )
    {
        CGupPackNullOutput discard;
        m_phase = PHASE_RESULT;
        m_sealed.clear();
        CGupPackBuilder builder( discard, m_sealing );
        m_builder = &builder;

        // every file is added in turn, and the blocks that it took are told by the number of blocks that were handed out
        GUCEF::vector< UInt32 > first, count;
        GUCEF::vector< size_t > order;
        GUCEF::vector< CGupPackEntrySettings > entrySettings;
        for ( size_t i = 0; i < changes.size(); ++i )
        {
            if ( changes[ i ].directory || ( changes[ i ].operation != CGupPackDeltaFormat::OpAdd && changes[ i ].operation != CGupPackDeltaFormat::OpChange ) )
                continue;
            const SItem* item = FindItem( m_resultItems, changes[ i ].path );
            CORE::IOAccessPtr file = m_result.OpenFile( changes[ i ].path );
            if ( file.IsNULL() || GUCEF_NULL == item )
                return Fail( "The result file cannot be read: " + changes[ i ].path + ": " + m_result.GetErrorMessage() );
            const CGupPackEntrySettings entrySettings1 = DeriveEntrySettings( changes[ i ].path, item->modificationTimeMs );
            const UInt32 before = builder.GetDispatchedBlockCount();
            if ( !builder.AddEntry( changes[ i ].path, *file, entrySettings1 ) )
                return Fail( "The content of a result file cannot be cut into blocks: " + builder.GetError() + builder.GetRefusal() );
            first.push_back( before );
            count.push_back( builder.GetDispatchedBlockCount() - before );
            order.push_back( i );
            entrySettings.push_back( entrySettings1 );
            m_stats.SetBytesRead( m_stats.GetBytesRead() + changes[ i ].resultSize );
        }
        const bool finished = builder.Finish();
        if ( !finished )
        {
            m_builder = GUCEF_NULL;
            return Fail( "The blocks of the result content cannot be made: " + builder.GetError() );
        }

        // the block references and the instructions, in the order of the paths
        for ( size_t n = 0; n < order.size(); ++n )
        {
            const SChange& change = changes[ order[ n ] ];
            const SItem* item = FindItem( m_resultItems, change.path );
            if ( (UInt64) first[ n ] + count[ n ] > m_sealed.size() )
            {
                m_builder = GUCEF_NULL;
                return Fail( "The blocks that were made do not agree with the blocks that were handed out" );
            }
            if ( !EmitEntryForSealed( change, *item, first[ n ], count[ n ], entrySettings[ n ] ) )
            {
                m_builder = GUCEF_NULL;
                return false;
            }
        }
        m_builder = GUCEF_NULL;
        m_phase = PHASE_NONE;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::EmitEntryForSealed( const SChange& change, const SItem& item, UInt32 firstBlock, UInt32 blockCount, const CGupPackEntrySettings& entrySettings )
{GUCEF_TRACE;

    CGupPackDeltaEntry entry;
    entry.SetName( change.path );
    entry.SetOperation( change.operation );
    entry.SetDirectory( false );
    entry.SetResultSize( item.size );
    entry.SetBaseSize( change.baseSize );
    UInt32 flags = 0;
    if ( entrySettings.GetScope() != GUPPACK_SCOPE_NONE && blockCount > 0 )
    {
        flags |= CGupPackFormat::EntryFlagCompressed;
        if ( entrySettings.GetScope() == GUPPACK_SCOPE_STREAM )
            flags |= CGupPackFormat::EntryFlagStreamCompressed;
        entry.SetCodecIdx( m_writer->AddCodec( entrySettings.GetCodecFamily(), entrySettings.GetCodecType(), entrySettings.GetCodecParams() ) );
    }
    if ( entrySettings.GetIsArchive() )
    {
        flags |= CGupPackFormat::EntryFlagIsArchive;
        entry.SetArchiveTypeIdx( m_writer->AddArchiveType( entrySettings.GetArchiveType() ) );
    }
    entry.SetResultEntryFlags( flags );
    if ( item.modificationTimeMs != 0 )
    {
        UInt8 value[ 12 ];
        CGupPackFormat::WriteU16( value, CGupPackFormat::ExtModificationTime );
        CGupPackFormat::WriteU16( value + 2, 0 );
        CGupPackFormat::WriteU32( value + 4, 8 );
        CORE::CDynamicBuffer ext( 16, true );
        ext.Append( value, 8 );
        UInt8 time[ 8 ];
        CGupPackFormat::WriteU64( time, item.modificationTimeMs );
        ext.Append( time, 8 );
        entry.SetExtensions( ext );
    }
    UInt8 digest[ 32 ];
    if ( m_resultDigester.Get( change.path, digest ) )
    {
        entry.SetHasContentDigest( true );
        entry.SetContentDigest( digest );
    }
    entry.SetFirstBlockRef( m_writer->GetBlockRefCount() );
    entry.SetBlockRefCount( blockCount );
    for ( UInt32 b = 0; b < blockCount; ++b )
    {
        const SSealedRow& row = m_sealed[ firstBlock + b ];
        if ( row.carried )
        {
            m_writer->AddBlockRef( row.blockId, row.plainSize, true, row.index );
            m_stats.SetBlockRefsNew( m_stats.GetBlockRefsNew() + 1 );
        }
        else
            AddReference( row.blockId, row.plainSize, row.index );
    }
    return m_writer->AddEntry( entry ) || Fail( m_writer->GetError() );
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::PrepareWriter( void )
{GUCEF_TRACE;

    m_writerSecurity = m_settings.GetBuilder().GetSecurity();
    bool contentDefined = m_contentDefined;
    UInt32 blockSizeLog2 = m_blockSizeLog2;
    UInt32 minSize = m_cdcMin, maxSize = m_cdcMax;
    if ( m_resultIndex != GUCEF_NULL )
    {
        GetChunking( *m_resultIndex, contentDefined, blockSizeLog2, minSize, maxSize );
        m_blocksEncrypted = m_resultIndex->HasEncryptedBlocks();
        const SGupPackKeySet* keys = m_resultIndex->GetKeySet( 0 );
        if ( m_blocksEncrypted && GUCEF_NULL != keys )
        {
            m_writerSecurity.SetKeyId( keys->keyId );
            m_writerSecurity.SetContentDomainId( keys->contentDomainId );
            m_writerSecurity.SetKeyGeneration( keys->keyGeneration );
        }
    }
    else if ( m_blocksEncrypted )
    {
        m_writerSecurity.SetKeyId( m_sealing.GetSecurity().GetKeyId() );
        m_writerSecurity.SetContentDomainId( m_sealing.GetSecurity().GetContentDomainId() );
        m_writerSecurity.SetKeyGeneration( m_sealing.GetSecurity().GetKeyGeneration() );
    }

    m_writer = GUCEF_NEW CGupPackDeltaWriter( m_output, m_writerSecurity );
    m_writer->SetVersions( m_baseId, m_resultId );
    m_writer->SetChunking( contentDefined, blockSizeLog2, minSize, (UInt32) 1 << blockSizeLog2, maxSize );
    m_writer->SetBlocksEncrypted( m_blocksEncrypted );
    m_writer->SetCreatorTool( m_settings.GetCreatorTool() );
    if ( !m_writer->Begin() )
        return Fail( "The delta pack cannot be started: " + m_writer->GetError() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeltaRun::Run( void )
{GUCEF_TRACE;

    m_baseReader = m_base.GetPackReader();
    m_resultReader = m_result.GetPackReader();
    m_baseIndex = m_baseReader.IsNULL() ? GUCEF_NULL : &m_baseReader->GetIndex();
    m_resultIndex = m_resultReader.IsNULL() ? GUCEF_NULL : &m_resultReader->GetIndex();

    if ( !Collect( m_base, m_baseItems, "base" ) || !Collect( m_result, m_resultItems, "result" ) )
        return false;
    if ( !ResolveVersions() )
        return false;
    if ( m_resultIndex == GUCEF_NULL && !PrepareSealing() )
        return false;

    TChangeVector changes;
    if ( !Compare( changes ) )
        return false;
    if ( !PrepareWriter() )
        return false;

    // the block that the base has: its pack, or the blocks that its changed files make
    if ( m_baseIndex != GUCEF_NULL )
        EnsureBaseBlocks();
    else
    {
        m_baseBlocksReady = true;
        if ( m_resultIndex == GUCEF_NULL && !SealBase( changes ) )
            return false;
    }

    // the files that are added or changed, in the order of their paths
    if ( m_resultIndex != GUCEF_NULL )
    {
        for ( size_t i = 0; i < changes.size(); ++i )
        {
            if ( changes[ i ].directory || changes[ i ].operation == CGupPackDeltaFormat::OpDelete )
                continue;
            if ( !EmitPackFile( changes[ i ] ) )
                return false;
        }
    }
    else
    {
        // the attribute changes of files that are not read again
        for ( size_t i = 0; i < changes.size(); ++i )
        {
            if ( changes[ i ].directory || changes[ i ].operation != CGupPackDeltaFormat::OpAttributes )
                continue;
            const SItem* item = FindItem( m_resultItems, changes[ i ].path );
            CGupPackDeltaEntry entry;
            entry.SetName( changes[ i ].path );
            entry.SetOperation( CGupPackDeltaFormat::OpAttributes );
            entry.SetResultSize( item->size );
            entry.SetBaseSize( changes[ i ].baseSize );
            UInt32 flags = 0;
            if ( item->modificationTimeMs != 0 )
            {
                CORE::CDynamicBuffer ext( 16, true );
                UInt8 header[ 8 ];
                CGupPackFormat::WriteU16( header, CGupPackFormat::ExtModificationTime );
                CGupPackFormat::WriteU16( header + 2, 0 );
                CGupPackFormat::WriteU32( header + 4, 8 );
                ext.Append( header, 8 );
                UInt8 time[ 8 ];
                CGupPackFormat::WriteU64( time, item->modificationTimeMs );
                ext.Append( time, 8 );
                entry.SetExtensions( ext );
            }
            entry.SetResultEntryFlags( flags );
            UInt8 digest[ 32 ];
            if ( m_resultDigester.Get( changes[ i ].path, digest ) )
            {
                entry.SetHasContentDigest( true );
                entry.SetContentDigest( digest );
            }
            if ( !m_writer->AddEntry( entry ) )
                return Fail( m_writer->GetError() );
        }
        if ( !EmitSealedFiles( changes ) )
            return false;
    }

    // deletions and directories
    for ( size_t i = 0; i < changes.size(); ++i )
    {
        const SChange& change = changes[ i ];
        if ( !change.directory && change.operation != CGupPackDeltaFormat::OpDelete )
            continue;
        CGupPackDeltaEntry entry;
        entry.SetName( change.path );
        entry.SetOperation( change.operation );
        entry.SetDirectory( change.directory );
        entry.SetExplicitDirectory( change.explicitDirectory );
        entry.SetBaseSize( change.baseSize );
        if ( !m_writer->AddEntry( entry ) )
            return Fail( m_writer->GetError() );
        if ( change.directory )
        {
            if ( change.operation == CGupPackDeltaFormat::OpAdd )
                m_stats.SetDirectoriesAdded( m_stats.GetDirectoriesAdded() + 1 );
            else
                m_stats.SetDirectoriesDeleted( m_stats.GetDirectoriesDeleted() + 1 );
        }
        else
        {
            m_stats.SetFilesDeleted( m_stats.GetFilesDeleted() + 1 );
            m_stats.SetBytesBasePlain( m_stats.GetBytesBasePlain() + change.baseSize );
        }
    }
    for ( size_t i = 0; i < changes.size(); ++i )
    {
        if ( changes[ i ].directory )
            continue;
        if ( changes[ i ].operation == CGupPackDeltaFormat::OpAdd )
            m_stats.SetFilesAdded( m_stats.GetFilesAdded() + 1 );
        else if ( changes[ i ].operation == CGupPackDeltaFormat::OpChange )
            m_stats.SetFilesChanged( m_stats.GetFilesChanged() + 1 );
        if ( changes[ i ].operation == CGupPackDeltaFormat::OpAdd || changes[ i ].operation == CGupPackDeltaFormat::OpChange )
            m_stats.SetBytesChangedPlain( m_stats.GetBytesChangedPlain() + changes[ i ].resultSize );
        if ( changes[ i ].operation == CGupPackDeltaFormat::OpChange )
            m_stats.SetBytesBasePlain( m_stats.GetBytesBasePlain() + changes[ i ].baseSize );
    }

    UInt64 resultTotal = 0;
    for ( size_t i = 0; i < m_resultItems.size(); ++i )
        resultTotal += m_resultItems[ i ].size;
    m_stats.SetBytesResultPlain( resultTotal );

    // the signed index of the result, when the result is a signed pack
    if ( m_resultIndex != GUCEF_NULL && m_settings.GetEmbedResultIndex() && m_resultIndex->IsVerified() )
    {
        CORE::CDynamicBuffer blob( true );
        CORE::CString error;
        if ( !CGupPackResultIndex::Build( m_resultReader, blob, error ) )
            return Fail( "The index of the result cannot be carried: " + error );
        m_writer->SetResultIndex( blob );
    }

    if ( !m_writer->Finish() )
        return Fail( "The delta pack cannot be finished: " + m_writer->GetError() );
    m_stats.SetDeltaFileSize( m_writer->GetSize() );
    return true;
}

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaGenerator::CGupPackDeltaGenerator( void )
    : m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaGenerator::~CGupPackDeltaGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaGenerator::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    m_error = message;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackDeltaGenerator: " << message );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaGenerator::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaGenerator::Generate( IGupPackRootSource& base                      ,
                                  IGupPackRootSource& result                    ,
                                  const CGupPackDeltaSettings& settings         ,
                                  CORE::CIOAccess& output                       ,
                                  CGupPackDeltaStatistics& statistics           )
{GUCEF_TRACE;

    m_error.Clear();
    CDeltaRun run( base, result, settings, output, statistics );
    if ( !run.Run() )
        return Fail( run.GetError() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaGenerator::Generate( IGupPackRootSource& base                      ,
                                  IGupPackRootSource& result                    ,
                                  const CGupPackDeltaSettings& settings         ,
                                  IGupPackVolumeSink& sink                      ,
                                  CGupPackDeltaStatistics& statistics           )
{GUCEF_TRACE;

    CORE::IOAccessPtr output = sink.CreateVolume( 0 );
    if ( output.IsNULL() )
        return Fail( "The output of the delta pack cannot be created" );
    return Generate( base, result, settings, *output, statistics );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
