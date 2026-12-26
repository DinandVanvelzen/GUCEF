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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#include "gucefGUPPACK_CGupPackWorkers.h"
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SSortKey
{
    UInt8 tag[ 16 ];
    CORE::CString name;
    UInt32 index;
};

static bool
SortKeyLess( const SSortKey& a, const SSortKey& b )
{
    const int cmp = memcmp( a.tag, b.tag, 16 );
    if ( cmp != 0 )
        return cmp < 0;
    return a.name < b.name;
}

/*-------------------------------------------------------------------------*/

static void
AppendTlv( CORE::CDynamicBuffer& buffer, UInt16 type, bool critical, const void* value, UInt32 length )
{
    CGupPackFormat::PutU16( buffer, type );
    CGupPackFormat::PutU16( buffer, critical ? 1 : 0 );
    CGupPackFormat::PutU32( buffer, length );
    CGupPackFormat::PutBytes( buffer, value, length );
}

/*-------------------------------------------------------------------------*/

/** reads until the buffer is full or the source has no more */
static UInt32
ReadFill( CORE::CIOAccess& source, void* dest, UInt32 size )
{
    UInt8* bytes = static_cast< UInt8* >( dest );
    UInt32 total = 0;
    while ( total < size )
    {
        const UInt32 got = source.Read( bytes + total, 1, size - total );
        if ( got == 0 )
            break;
        total += got;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
CodecKey( const CGupPackEntrySettings& settings )
{
    if ( settings.GetScope() == GUPPACK_SCOPE_NONE )
        return "none";
    CORE::CString key = settings.GetCodecFamily() + "/" + settings.GetCodecType() + "|";
    for ( CORE::CString::StringMap::const_iterator i = settings.GetCodecParams().begin(); i != settings.GetCodecParams().end(); ++i )
        key += (*i).first + "=" + (*i).second + ";";
    return key;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackBuilder::CGupPackBuilder( CORE::CIOAccess& output, const CGupPackBuilderSettings& settings )
    : m_output( output )
    , m_settings( settings )
    , m_finished( false )
    , m_error()
    , m_refusal()
    , m_pos( 0 )
    , m_blocks()
    , m_entries()
    , m_archiveTypes()
    , m_names()
    , m_collisionKeys()
    , m_strings()
    , m_codecTable( true )
    , m_codecCount( 0 )
    , m_codecKeys()
    , m_anySolid( false )
    , m_anyStream( false )
    , m_anyDirectory( false )
    , m_dataStart( 0 )
    , m_haveRootDigest( false )
    , m_anyTombstone( false )
    , m_volume()
    , m_volumePos( 0 )
    , m_volumeIds()
    , m_volumeCount( 0 )
    , m_solidBuffer( true )
    , m_solidMembers()
    , m_solidSettings()
    , m_solidOpen( false )
    , m_written()
    , m_keys()
    , m_cipherCountUsed( 0 )
    , m_buildCodecs()
    , m_shared()
    , m_contexts( GUCEF_NULL )
    , m_tasks( GUCEF_NULL )
    , m_inflight()
    , m_inflightHead( 0 )
    , m_inflightCount( 0 )
    , m_window( 1 )
    , m_nextBlockIndex( 0 )
    , m_useWorkers( false )
    , m_workersResolved( false )
    , m_inlineContext()
    , m_chunker( GUCEF_NULL )
    , m_chunkBuffer( true )
{GUCEF_TRACE;

    if ( m_settings.GetBlockSizeLog2() < 14 || m_settings.GetBlockSizeLog2() > 20 )
        m_settings.SetBlockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 );
    if ( m_settings.GetAlignmentLog2() < 9 || m_settings.GetAlignmentLog2() > 21 )
        m_settings.SetAlignmentLog2( CGupPackFormat::DefaultAlignmentLog2 );
    if ( m_settings.GetViewGranularityLog2() < m_settings.GetAlignmentLog2() || m_settings.GetViewGranularityLog2() > 30 )
        m_settings.SetViewGranularityLog2( m_settings.GetAlignmentLog2() > CGupPackFormat::DefaultViewGranularityLog2 ? m_settings.GetAlignmentLog2() : CGupPackFormat::DefaultViewGranularityLog2 );
    if ( m_settings.GetSolidMaxEntrySize() == 0 )
        m_settings.SetSolidMaxEntrySize( ( (UInt32) 1 << m_settings.GetBlockSizeLog2() ) / 4 );

    if ( m_settings.GetChunkingMode() == GUPPACK_CHUNKING_CONTENT_DEFINED )
    {
        const UInt32 avg = (UInt32) 1 << m_settings.GetBlockSizeLog2();
        const UInt32 minSize = m_settings.GetCdcMinSize() != 0 ? m_settings.GetCdcMinSize() : CGupPackChunker::DefaultMinSize( avg );
        const UInt32 maxSize = m_settings.GetCdcMaxSize() != 0 ? m_settings.GetCdcMaxSize() : CGupPackChunker::DefaultMaxSize( avg );
        m_settings.SetCdcMinSize( minSize );
        m_settings.SetCdcMaxSize( maxSize );
        m_chunker = GUCEF_NEW CGupPackChunker( minSize, avg, maxSize );
        if ( !m_chunker->IsValid() )
            Fail( "The sizes of content defined chunking are not valid: the minimum has to be below the average and the average below the maximum, at most 4 MiB" );
    }

    // a pack id that is not given is derived from the name, so that a build is reproducible
    bool idGiven = false;
    for ( int i = 0; i < 16; ++i )
        if ( m_settings.GetPackId()[ i ] != 0 )
            idGiven = true;
    if ( !idGiven )
    {
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( m_settings.GetPackName().C_String(), CGupPackFormat::ByteLength( m_settings.GetPackName() ), digest );
        m_settings.SetPackId( digest );
    }

    // the keys of a pack that is protected
    if ( m_settings.GetSecurity().GetEncryptBlocks() || m_settings.GetSecurity().GetProtectSections() || m_settings.GetSecurity().GetHiddenNames() )
    {
        if ( !CGupPackCrypto::DeriveKeys( m_settings.GetSecurity().GetContentKey(), m_settings.GetTitleId(), m_settings.GetSecurity().GetKeyId(), m_settings.GetSecurity().GetContentDomainId(),
                                          m_settings.GetSecurity().GetKeyGeneration(), CGupPackCrypto::CipherTypeName(), m_keys ) )
            Fail( "The keys of the pack cannot be derived: is there a hkdf and an xchacha20-poly1305 implementation?" );
        else
        {
            m_cipherCountUsed = 1;
            CGupPackCipher probe;
            if ( !probe.Init( m_keys.blockKey ) )
                Fail( "The cipher of the pack is not available" );
        }
        m_settings.GetSecurity().WipeContentKey();
    }
    if ( m_settings.GetSecurity().GetHiddenNames() && !m_keys.valid )
        Fail( "Hidden names need a key" );

    memset( m_rootDigest, 0, sizeof( m_rootDigest ) );
    if ( m_settings.GetOverlay() )
    {
        bool baseGiven = false;
        for ( UInt32 b = 0; b < 48; ++b )
            if ( 0 != ( b < 16 ? m_settings.GetBasePackId()[ b ] : m_settings.GetBaseRootDigest()[ b - 16 ] ) )
                baseGiven = true;
        if ( !m_settings.GetSecurity().GetSign() )
            Fail( "A patch pack has to be signed: its base binding is part of the signed root" );
        else if ( !baseGiven )
            Fail( "A patch pack has to name its base" );
    }

    // the blocks are made ahead of the one that is written, by the workers once there is work that is worth it
    m_contexts = TGupPackBuildContextPool::Make( MaxWindow + 1 );
    m_tasks = TGupPackBuildTaskPool::Make( MaxWindow + 1 );
    m_inflight.resize( MaxWindow );
    m_shared.keys = ( m_keys.valid && m_settings.GetSecurity().GetEncryptBlocks() ) ? &m_keys : GUCEF_NULL;
    m_shared.contexts = m_contexts;

    // the blocks start after the header, at the first aligned offset
    const UInt64 alignment = (UInt64) 1 << m_settings.GetAlignmentLog2();
    m_dataStart = GUCEF_NULL != m_settings.GetVolumeSink() ? (UInt64) CGupPackFormat::HeaderFixedSize : CGupPackFormat::AlignUp( CGupPackFormat::HeaderFixedSize, alignment );
    if ( !WriteZeros( m_dataStart ) )
        Fail( "The output cannot be written" );
}

/*-------------------------------------------------------------------------*/

CGupPackBuilder::~CGupPackBuilder()
{GUCEF_TRACE;

    // the tasks point to what the builder holds: none may be running or be started when it is gone
    m_error = "The builder is gone";
    DrainTasks();
    m_inflight.clear();
    m_contexts->Release();
    m_tasks->Release();
    for ( size_t i = 0; i < m_buildCodecs.size(); ++i )
        delete m_buildCodecs[ i ];
    delete m_chunker;

    m_settings.GetSecurity().Wipe();
    m_keys.Wipe();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::Secured( void ) const
{GUCEF_TRACE;

    return m_keys.valid;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilder::MakePathTag( const CORE::CString& canonicalPath, UInt8* tag16 ) const
{GUCEF_TRACE;

    if ( m_settings.GetSecurity().GetHiddenNames() && m_keys.valid )
    {
        // a keyed tag: without the key a name cannot be confirmed
        UInt8 mac[ 32 ];
        CORE::CHmacSha256::Mac( m_keys.pathTagKey, 32, canonicalPath.C_String(), CGupPackFormat::ByteLength( canonicalPath ), mac );
        memcpy( tag16, mac, 16 );
        return;
    }
    CGupPackFormat::MakeOpenPathTag( canonicalPath, m_settings.GetPackId(), tag16 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    if ( m_error.IsNULLOrEmpty() )
        m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackBuilder::GetError( void ) const
{GUCEF_TRACE;

    return m_error.IsNULLOrEmpty() ? m_refusal : m_error;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilder::GetDispatchedBlockCount( void ) const
{GUCEF_TRACE;

    return m_nextBlockIndex;
}

/*-------------------------------------------------------------------------*/

const SGupPackBuildCodec*
CGupPackBuilder::GetBuildCodec( UInt16 codecIdx ) const
{GUCEF_TRACE;

    return codecIdx < m_buildCodecs.size() ? m_buildCodecs[ codecIdx ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const SGupPackKeySet&
CGupPackBuilder::GetKeySet( void ) const
{GUCEF_TRACE;

    return m_keys;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilder::GetNominalBlockSize( void ) const
{GUCEF_TRACE;

    return (UInt32) 1 << m_settings.GetBlockSizeLog2();
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilder::GetCdcMinSize( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_chunker ? m_chunker->GetMinSize() : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilder::GetCdcMaxSize( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_chunker ? m_chunker->GetMaxSize() : 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackBuilder::GetRefusal( void ) const
{GUCEF_TRACE;

    return m_refusal;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::IsFinished( void ) const
{GUCEF_TRACE;

    return m_finished;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilder::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::Refuse( const CORE::CString& message )
{GUCEF_TRACE;

    m_refusal = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::WriteBytes( const void* data, UInt64 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    while ( size > 0 )
    {
        const UInt32 chunk = size > 0x40000000u ? 0x40000000u : (UInt32) size;
        if ( chunk != m_output.Write( bytes, 1, chunk ) )
            return Fail( "The output cannot be written" );
        bytes += chunk;
        size -= chunk;
        m_pos += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::WriteZeros( UInt64 size )
{GUCEF_TRACE;

    UInt8 zeros[ 4096 ];
    memset( zeros, 0, sizeof( zeros ) );
    while ( size > 0 )
    {
        const UInt32 chunk = size > sizeof( zeros ) ? (UInt32) sizeof( zeros ) : (UInt32) size;
        if ( !WriteBytes( zeros, chunk ) )
            return false;
        size -= chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::PadToAlignment( UInt64 alignment )
{GUCEF_TRACE;

    const UInt64 target = CGupPackFormat::AlignUp( m_pos, alignment );
    return WriteZeros( target - m_pos );
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackBuilder::GetCodecIndex( const CGupPackEntrySettings& settings )
{GUCEF_TRACE;

    const CORE::CString key = CodecKey( settings );
    GUCEF::map< CORE::CString, UInt16 >::const_iterator i = m_codecKeys.find( key );
    if ( i != m_codecKeys.end() )
        return (*i).second;

    const UInt32 family = m_strings.AddString( settings.GetCodecFamily() );
    const UInt32 type = m_strings.AddString( settings.GetCodecType() );
    UInt32 paramsSize = 0;
    const UInt32 paramsOffset = m_strings.AddParams( settings.GetCodecParams(), paramsSize );

    CGupPackFormat::PutU32( m_codecTable, family );
    CGupPackFormat::PutU32( m_codecTable, type );
    CGupPackFormat::PutU32( m_codecTable, paramsOffset );
    CGupPackFormat::PutU32( m_codecTable, paramsSize );
    CGupPackFormat::PutU32( m_codecTable, 1 );      // flags: the codec works per block
    CGupPackFormat::PutU32( m_codecTable, 0 );

    // what the tasks that make blocks need to know about the codec, and what the associated data of a sealed block has of it
    SGupPackBuildCodec* row = new SGupPackBuildCodec();
    row->family = settings.GetCodecFamily();
    row->type = settings.GetCodecType();
    row->params = settings.GetCodecParams();
    row->name = settings.GetCodecFamily() + "/" + settings.GetCodecType();
    if ( paramsSize > 0 )
        CORE::CSha256::Hash( static_cast< const UInt8* >( m_strings.GetBuffer().GetConstBufferPtr() ) + paramsOffset, paramsSize, row->paramsDigest );
    m_buildCodecs.push_back( row );

    const UInt16 index = (UInt16) m_codecCount;
    ++m_codecCount;
    m_codecKeys[ key ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackBuilder::GetArchiveTypeOrdinal( const CORE::CString& archiveType )
{GUCEF_TRACE;

    if ( archiveType.IsNULLOrEmpty() )
        return CGupPackFormat::NoIndex16;
    for ( size_t i = 0; i < m_archiveTypes.size(); ++i )
        if ( m_archiveTypes[ i ] == archiveType )
            return (UInt16) ( i + 1 );
    m_archiveTypes.push_back( archiveType );
    return (UInt16) m_archiveTypes.size();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AcquireTask( TGupPackBuildTaskRef& task )
{GUCEF_TRACE;

    // a task is made when there is room for it: the one that was dispatched first is written for that
    while ( m_inflightCount >= m_window )
    {
        if ( !CommitOldest() )
            return false;
    }
    task = m_tasks->Acquire();
    task->Prepare();
    task->shared = &m_shared;
    task->compressWith = GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::DispatchTask( TGupPackBuildTaskRef& task, UInt32 flags, bool aligned, const SGupPackBuildCodec* compressWith, UInt16 codecIdx )
{GUCEF_TRACE;

    task->flags = flags;
    task->aligned = aligned;
    task->compressWith = compressWith;
    task->codecIdx = codecIdx;

    // the workers are there for work that costs something: compressing and sealing, and hashing blocks that are not small.
    // They are looked up when the first such block comes
    const bool worthIt = GUCEF_NULL != compressWith || GUCEF_NULL != m_shared.keys || task->plain.GetDataSize() >= 16384;
    if ( worthIt && !m_workersResolved )
    {
        m_workersResolved = true;
        if ( m_settings.GetUseWorkers() )
        {
            const UInt32 workerCount = CGupPackWorkers::Instance().GetWorkerCount();
            m_useWorkers = workerCount > 0;
            if ( m_useWorkers )
            {
                m_window = workerCount * 2 + 2;
                if ( m_window > (UInt32) MaxWindow )
                    m_window = MaxWindow;
            }
        }
    }

    m_inflight[ ( m_inflightHead + m_inflightCount ) % MaxWindow ] = task;
    ++m_inflightCount;
    ++m_nextBlockIndex;

    // a task that is not submitted is made by the thread that writes, when it is its turn
    if ( worthIt && m_useWorkers )
        CGupPackWorkers::Instance().SubmitBuild( task );
    task.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::CommitOldest( void )
{GUCEF_TRACE;

    if ( m_inflightCount == 0 )
        return true;
    TGupPackBuildTaskRef task = m_inflight[ m_inflightHead ];
    m_inflight[ m_inflightHead ].Unlink();
    m_inflightHead = ( m_inflightHead + 1 ) % MaxWindow;
    --m_inflightCount;

    const bool discard = !m_error.IsNULLOrEmpty();
    if ( task->TryClaim() )
    {
        // nobody has started it: it is made here, unless the pack failed already
        if ( !discard )
            task->Execute();
    }
    else
        task->WaitForWorker();
    if ( discard )
        return false;

    if ( !task->ok )
        return Fail( task->error );

    // in the split layout the volume that a block goes to is chosen when its stored size is known
    if ( task->aligned && GUCEF_NULL == m_settings.GetVolumeSink() && !PadToAlignment( (UInt64) 1 << m_settings.GetAlignmentLog2() ) )
        return false;

    if ( GUCEF_NULL != m_settings.GetBlockObserver() &&
         !m_settings.GetBlockObserver()->OnBlock( (UInt32) m_blocks.size(), task->blockId, task->outData, task->outSize, task->plain.GetDataSize(),
                                                  task->outCodecIdx, task->cipherIdx, task->keyIdx, task->flags ) )
        return Fail( "The block observer ended the build" );

    SBuiltBlock block;
    block.volume = 0;
    block.cipherIdx = task->cipherIdx;
    block.keyIdx = task->keyIdx;
    block.storedSize = task->outSize;
    block.plainSize = task->plain.GetDataSize();
    block.codecIdx = task->outCodecIdx;
    block.flags = task->flags;
    memcpy( block.blockId, task->blockId, 32 );
    if ( GUCEF_NULL != m_settings.GetVolumeSink() )
    {
        if ( !PlaceInVolume( task->outSize, task->aligned, block.volume, block.offset ) || !WriteVolumeBytes( task->outData, task->outSize ) )
            return false;
    }
    else
    {
        block.offset = m_pos;
        if ( !WriteBytes( task->outData, task->outSize ) )
            return false;
    }
    m_blocks.push_back( block );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::DrainTasks( void )
{GUCEF_TRACE;

    bool ok = true;
    while ( m_inflightCount > 0 )
        ok = CommitOldest() && ok;
    return ok && m_error.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::CloseVolume( void )
{GUCEF_TRACE;

    if ( m_volume.IsNULL() )
        return true;
    m_volume->Flush();
    m_volume.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::BeginVolume( void )
{GUCEF_TRACE;

    CloseVolume();
    if ( m_volumeCount >= 65536 )
        return Fail( "The pack needs more volumes than a pack may have" );
    CORE::IOAccessPtr volume = m_settings.GetVolumeSink()->CreateVolume( m_volumeCount );
    if ( volume.IsNULL() )
        return Fail( "The volume " + CORE::ToString( m_volumeCount ) + " cannot be created" );

    // the id of a volume is derived: a pack that is built again gets the same volumes
    UInt8 volumeId[ 16 ];
    {
        CORE::CDynamicBuffer input( true );
        CGupPackFormat::PutBytes( input, "GUPPACK1/volume", 16 );
        CGupPackFormat::PutBytes( input, m_settings.GetPackId(), 16 );
        CGupPackFormat::PutU32( input, m_volumeCount );
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( input.GetConstBufferPtr(), input.GetDataSize(), digest );
        memcpy( volumeId, digest, 16 );
    }

    UInt8 header[ CGupPackFormat::VolumeHeaderSize ];
    memset( header, 0, sizeof( header ) );
    memcpy( header, "GUPVOL\0\0", 8 );
    CGupPackFormat::WriteU16( header + 8, CGupPackFormat::FormatMajor );
    CGupPackFormat::WriteU16( header + 10, CGupPackFormat::FormatMinor );
    CGupPackFormat::WriteU32( header + 12, CGupPackFormat::VolumeHeaderSize );
    memcpy( header + 16, m_settings.GetPackId(), 16 );
    memcpy( header + 32, volumeId, 16 );
    CGupPackFormat::WriteU32( header + 48, m_volumeCount );
    CGupPackFormat::WriteU32( header + 52, CGupPackFormat::Crc32( header, sizeof( header ) ) );
    if ( sizeof( header ) != volume->Write( header, 1, sizeof( header ) ) )
        return Fail( "The header of a volume cannot be written" );

    m_volume = volume;
    m_volumePos = sizeof( header );
    m_volumeIds.insert( m_volumeIds.end(), volumeId, volumeId + 16 );
    ++m_volumeCount;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::WriteVolumeBytes( const void* data, UInt64 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    while ( size > 0 )
    {
        const UInt32 chunk = size > 0x40000000u ? 0x40000000u : (UInt32) size;
        if ( chunk != m_volume->Write( bytes, 1, chunk ) )
            return Fail( "A volume cannot be written" );
        bytes += chunk;
        size -= chunk;
        m_volumePos += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::PlaceInVolume( UInt32 storedSize, bool aligned, UInt32& volume, UInt64& offset )
{GUCEF_TRACE;

    const UInt64 alignment = (UInt64) 1 << m_settings.GetAlignmentLog2();
    if ( m_volume.IsNULL() )
    {
        if ( !BeginVolume() )
            return false;
    }
    else if ( aligned && m_settings.GetMaxVolumeSize() != 0 )
    {
        // a volume that holds a block already is not made to hold more than its limit: a volume holds at least one block
        const UInt64 start = CGupPackFormat::AlignUp( m_volumePos, alignment );
        if ( m_volumePos > (UInt64) CGupPackFormat::VolumeHeaderSize && start + storedSize > m_settings.GetMaxVolumeSize() )
        {
            if ( !BeginVolume() )
                return false;
        }
    }

    if ( aligned )
    {
        UInt8 zeros[ 4096 ];
        memset( zeros, 0, sizeof( zeros ) );
        UInt64 padding = CGupPackFormat::AlignUp( m_volumePos, alignment ) - m_volumePos;
        while ( padding > 0 )
        {
            const UInt32 chunk = padding > sizeof( zeros ) ? (UInt32) sizeof( zeros ) : (UInt32) padding;
            if ( !WriteVolumeBytes( zeros, chunk ) )
                return false;
            padding -= chunk;
        }
    }
    volume = m_volumeCount - 1;
    offset = m_volumePos;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::BeginEntry( const CORE::CString& name, const CGupPackEntrySettings& settings, UInt32& entryIndex )
{GUCEF_TRACE;

    if ( m_finished )
        return Fail( "The pack is finished" );
    if ( !m_error.IsNULLOrEmpty() )
        return false;

    // an entry that is refused leaves the builder as it was: only the entries that are accepted count
    CORE::CString canonical;
    if ( !CGupPackFormat::ToCanonicalPath( name, canonical ) )
        return Refuse( "The name is not a valid canonical path: " + name );
    if ( m_names.find( canonical ) != m_names.end() )
        return Refuse( "The pack already has an entry named " + canonical );
    const CORE::CString collisionKey = CGupPackFormat::MakeCollisionKey( canonical );
    if ( m_collisionKeys.find( collisionKey ) != m_collisionKeys.end() )
        return Refuse( "The entry " + canonical + " differs from another entry only in the case of ASCII letters" );
    if ( settings.GetPassthrough() && settings.GetScope() != GUPPACK_SCOPE_NONE )
        return Refuse( "A passthrough entry cannot be compressed" );
    if ( settings.GetScope() != GUPPACK_SCOPE_NONE )
    {
        CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( settings.GetCodecFamily(), settings.GetCodecType() );
        if ( codec.IsNULL() )
            return Refuse( "The codec " + settings.GetCodecFamily() + "/" + settings.GetCodecType() + " is not available" );
    }
    m_names.insert( canonical );
    m_collisionKeys.insert( collisionKey );

    SBuiltEntry entry;
    entry.name = canonical;
    MakePathTag( canonical, entry.pathTag );
    if ( settings.GetScope() != GUPPACK_SCOPE_NONE )
    {
        entry.flags |= CGupPackFormat::EntryFlagCompressed;
        entry.codecIdx = GetCodecIndex( settings );
        if ( settings.GetScope() == GUPPACK_SCOPE_STREAM )
            entry.flags |= CGupPackFormat::EntryFlagStreamCompressed;
    }
    if ( settings.GetPassthrough() )
        entry.flags |= CGupPackFormat::EntryFlagPassthrough;
    if ( settings.GetIsArchive() )
    {
        entry.flags |= CGupPackFormat::EntryFlagIsArchive;
        entry.archiveTypeIdx = GetArchiveTypeOrdinal( settings.GetArchiveType() );
    }
    if ( settings.GetModificationTimeMs() != 0 )
    {
        UInt8 value[ 8 ];
        CGupPackFormat::WriteU64( value, settings.GetModificationTimeMs() );
        AppendTlv( entry.extensions, CGupPackFormat::ExtModificationTime, false, value, 8 );
    }

    entryIndex = (UInt32) m_entries.size();
    m_entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddEntryData( UInt32 entryIndex, TGupPackBuildTaskRef& task, bool wasFirst, const CGupPackEntrySettings& settings )
{GUCEF_TRACE;

    SBuiltEntry& entry = m_entries[ entryIndex ];
    if ( wasFirst )
        entry.firstBlock = m_nextBlockIndex;

    const UInt32 size = task->plain.GetDataSize();
    const UInt32 flags = settings.GetPassthrough() ? CGupPackFormat::BlockFlagPassthrough : 0;

    // the blocks of a passthrough entry follow each other without padding
    const bool aligned = !settings.GetPassthrough() || wasFirst;
    const SGupPackBuildCodec* codec = settings.GetScope() == GUPPACK_SCOPE_BLOCK ? m_buildCodecs[ entry.codecIdx ] : GUCEF_NULL;
    if ( !DispatchTask( task, flags, aligned, codec, entry.codecIdx ) )
        return false;
    ++entry.blockCount;
    entry.size += size;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddStreamEntry( UInt32 entryIndex, const void* data, UInt32 size, const CGupPackEntrySettings& settings )
{GUCEF_TRACE;

    SBuiltEntry& entry = m_entries[ entryIndex ];
    CORE::CDynamicBuffer compressed( true );
    CORE::CString error;
    if ( !SGupPackBuildTask::Compress( m_inlineContext, *m_buildCodecs[ entry.codecIdx ], data, size, compressed, error ) )
        return Fail( error );

    const UInt32 blockSize = (UInt32) 1 << m_settings.GetBlockSizeLog2();
    const UInt8* bytes = static_cast< const UInt8* >( compressed.GetBufferPtr() );
    UInt32 offset = 0;
    entry.firstBlock = m_nextBlockIndex;
    while ( offset < compressed.GetDataSize() )
    {
        const UInt32 chunk = compressed.GetDataSize() - offset > blockSize ? blockSize : compressed.GetDataSize() - offset;
        TGupPackBuildTaskRef task;
        if ( !AcquireTask( task ) )
            return false;
        task->plain.Clear( true );
        task->plain.Append( bytes + offset, chunk );
        if ( !DispatchTask( task, 0, true, GUCEF_NULL, CGupPackFormat::NoIndex16 ) )
            return false;
        ++entry.blockCount;
        offset += chunk;
    }
    entry.size = size;
    m_anyStream = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::FlushSolid( void )
{GUCEF_TRACE;

    if ( !m_solidOpen )
        return true;
    m_solidOpen = false;
    if ( m_solidBuffer.GetDataSize() == 0 )
        return true;

    TGupPackBuildTaskRef task;
    if ( !AcquireTask( task ) )
        return false;
    task->plain.Clear( true );
    task->plain.Append( m_solidBuffer.GetConstBufferPtr(), m_solidBuffer.GetDataSize() );

    const UInt32 blockIndex = m_nextBlockIndex;
    UInt16 codecIdx = CGupPackFormat::NoIndex16;
    const SGupPackBuildCodec* codec = GUCEF_NULL;
    if ( m_solidSettings.GetScope() == GUPPACK_SCOPE_BLOCK )
    {
        codecIdx = GetCodecIndex( m_solidSettings );
        codec = m_buildCodecs[ codecIdx ];
    }
    if ( !DispatchTask( task, CGupPackFormat::BlockFlagSolid, true, codec, codecIdx ) )
        return false;

    for ( size_t i = 0; i < m_solidMembers.size(); ++i )
    {
        SBuiltEntry& entry = m_entries[ m_solidMembers[ i ].entryIndex ];
        entry.firstBlock = blockIndex;
        entry.blockCount = 1;
        entry.offsetInFirstBlock = m_solidMembers[ i ].offset;
    }
    m_solidMembers.clear();
    m_solidBuffer.Clear( false );
    m_anySolid = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddToSolid( UInt32 entryIndex, const void* data, UInt32 size, const CGupPackEntrySettings& settings )
{GUCEF_TRACE;

    const UInt32 blockSize = (UInt32) 1 << m_settings.GetBlockSizeLog2();
    if ( m_solidOpen && ( CodecKey( settings ) != CodecKey( m_solidSettings ) || m_solidBuffer.GetDataSize() + size > blockSize ) )
    {
        if ( !FlushSolid() )
            return false;
    }
    if ( !m_solidOpen )
    {
        m_solidOpen = true;
        m_solidSettings = settings;
        m_solidBuffer.Clear( false );
        m_solidMembers.clear();
    }

    SSolidMember member;
    member.entryIndex = entryIndex;
    member.offset = m_solidBuffer.GetDataSize();
    m_solidMembers.push_back( member );
    m_solidBuffer.Append( data, size );
    m_entries[ entryIndex ].size = size;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddEntry( const CORE::CString& name              ,
                           const void* data                       ,
                           UInt64 size                            ,
                           const CGupPackEntrySettings& settings  )
{GUCEF_TRACE;

    if ( size > 0xFFFFFFFFu )
        return Fail( "An entry from memory cannot be larger than 4 GiB" );
    CORE::CMFileAccess source( data, (UInt32) size );
    return AddEntry( name, source, settings );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddEntry( const CORE::CString& name              ,
                           CORE::CIOAccess& source                ,
                           const CGupPackEntrySettings& settings  )
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !BeginEntry( name, settings, entryIndex ) )
        return false;

    const UInt32 blockSize = (UInt32) 1 << m_settings.GetBlockSizeLog2();

    // a stream compressed entry is compressed as a whole, so it is read as a whole
    if ( settings.GetScope() == GUPPACK_SCOPE_STREAM )
    {
        CORE::CDynamicBuffer buffer( blockSize, true );
        buffer.SetDataSize( blockSize );
        CORE::CDynamicBuffer all( true );
        for ( ;; )
        {
            const UInt32 got = ReadFill( source, buffer.GetBufferPtr(), blockSize );
            if ( got == 0 )
                break;
            all.Append( buffer.GetBufferPtr(), got );
            if ( all.GetDataSize() > (UInt32) 0x7FFFFFFF - blockSize )
                return Fail( "A stream compressed entry is too large" );
        }
        if ( all.GetDataSize() == 0 )
        {
            // an empty entry is stored without compression
            m_entries[ entryIndex ].flags &= ~( CGupPackFormat::EntryFlagCompressed | CGupPackFormat::EntryFlagStreamCompressed );
            m_entries[ entryIndex ].codecIdx = CGupPackFormat::NoIndex16;
            return true;
        }
        return AddStreamEntry( entryIndex, all.GetBufferPtr(), all.GetDataSize(), settings );
    }

    // with content defined chunking the blocks follow the content. Passthrough entries are opaque and stay fixed
    if ( GUCEF_NULL != m_chunker && !settings.GetPassthrough() )
        return AddChunkedEntry( entryIndex, source, settings );

    // every block is read straight into the buffer of a task
    bool first = true;
    for ( ;; )
    {
        TGupPackBuildTaskRef task;
        if ( !AcquireTask( task ) )
            return false;
        if ( task->plain.GetBufferSize() < blockSize )
            task->plain.SetBufferSize( blockSize );
        task->plain.SetDataSize( blockSize );
        const UInt32 got = ReadFill( source, task->plain.GetBufferPtr(), blockSize );
        if ( got == 0 )
            break;
        task->plain.SetDataSize( got );

        if ( first && got < blockSize && m_settings.GetUseSolidBlocks() && settings.GetAllowSolid() && !settings.GetPassthrough() && got <= m_settings.GetSolidMaxEntrySize() )
            return AddToSolid( entryIndex, task->plain.GetBufferPtr(), got, settings );

        if ( !AddEntryData( entryIndex, task, first, settings ) )
            return false;
        first = false;
        if ( got < blockSize )
            break;
    }

    if ( m_entries[ entryIndex ].blockCount == 0 )
    {
        // an empty entry is stored without compression
        m_entries[ entryIndex ].flags &= ~( CGupPackFormat::EntryFlagCompressed | CGupPackFormat::EntryFlagPassthrough );
        m_entries[ entryIndex ].codecIdx = CGupPackFormat::NoIndex16;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddChunkedEntry( UInt32 entryIndex, CORE::CIOAccess& source, const CGupPackEntrySettings& settings )
{GUCEF_TRACE;

    const UInt32 maxSize = m_chunker->GetMaxSize();
    if ( m_chunkBuffer.GetBufferSize() < maxSize )
        m_chunkBuffer.SetBufferSize( maxSize );
    UInt8* buffer = static_cast< UInt8* >( m_chunkBuffer.GetBufferPtr() );

    UInt32 have = 0;
    bool atEnd = false;
    bool first = true;
    for ( ;; )
    {
        if ( !atEnd && have < maxSize )
        {
            const UInt32 want = maxSize - have;
            const UInt32 got = ReadFill( source, buffer + have, want );
            have += got;
            if ( got < want )
                atEnd = true;
        }
        if ( have == 0 )
            break;

        const UInt32 cut = m_chunker->NextCut( buffer, have );
        if ( first && atEnd && cut == have && m_settings.GetUseSolidBlocks() && settings.GetAllowSolid() && cut <= m_settings.GetSolidMaxEntrySize() )
            return AddToSolid( entryIndex, buffer, cut, settings );

        TGupPackBuildTaskRef task;
        if ( !AcquireTask( task ) )
            return false;
        task->plain.Clear( true );
        task->plain.Append( buffer, cut );
        if ( !AddEntryData( entryIndex, task, first, settings ) )
            return false;
        first = false;

        have -= cut;
        if ( have > 0 )
            memmove( buffer, buffer + cut, have );
    }

    if ( m_entries[ entryIndex ].blockCount == 0 )
    {
        // an empty entry is stored without compression
        m_entries[ entryIndex ].flags &= ~( CGupPackFormat::EntryFlagCompressed | CGupPackFormat::EntryFlagPassthrough );
        m_entries[ entryIndex ].codecIdx = CGupPackFormat::NoIndex16;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddDirectory( const CORE::CString& name )
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !BeginEntry( name, CGupPackEntrySettings(), entryIndex ) )
        return false;
    SBuiltEntry& entry = m_entries[ entryIndex ];
    entry.flags = CGupPackFormat::EntryFlagDirectory;
    entry.codecIdx = CGupPackFormat::NoIndex16;
    entry.archiveTypeIdx = CGupPackFormat::NoIndex16;
    entry.extensions.Clear( false );
    m_anyDirectory = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::AddTombstone( const CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_settings.GetOverlay() )
        return Refuse( "A tombstone needs a pack that binds a base" );
    UInt32 entryIndex = 0;
    if ( !BeginEntry( name, CGupPackEntrySettings(), entryIndex ) )
        return false;
    SBuiltEntry& entry = m_entries[ entryIndex ];
    entry.flags = CGupPackFormat::EntryFlagTombstone;
    entry.codecIdx = CGupPackFormat::NoIndex16;
    entry.archiveTypeIdx = CGupPackFormat::NoIndex16;
    entry.extensions.Clear( false );
    m_anyTombstone = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::GetRootDigest( UInt8* digest32 ) const
{GUCEF_TRACE;

    if ( !m_haveRootDigest )
        return false;
    memcpy( digest32, m_rootDigest, 32 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::WriteSection( UInt32 typeId, const CORE::CDynamicBuffer& content, UInt32 recordSize, UInt32 recordCount, bool protect )
{GUCEF_TRACE;

    if ( !PadToAlignment( 8 ) )
        return false;
    SWrittenSection section;
    section.typeId = typeId;
    section.recordSize = recordSize;
    section.recordCount = recordCount;
    section.offset = m_pos;
    section.plainSize = content.GetDataSize();
    section.flags = 0;
    section.cipherIdx = CGupPackFormat::NoIndex16;
    section.keyIdx = CGupPackFormat::NoIndex16;

    // a protected section is sealed with its identity as associated data, so that it cannot be moved to another pack
    CORE::CDynamicBuffer sealed( true );
    const CORE::CDynamicBuffer* stored = &content;
    if ( protect && m_keys.valid )
    {
        CORE::CDynamicBuffer aad( true );
        CGupPackCrypto::MakeSectionAad( aad, m_keys, m_settings.GetPackId(), m_settings.GetGeneration(), typeId, 1, recordSize );
        if ( !CGupPackCrypto::Seal( m_keys.sectionKey, m_keys.blockSivKey, aad.GetConstBufferPtr(), aad.GetDataSize(),
                                    content.GetConstBufferPtr(), content.GetDataSize(), sealed ) )
            return Fail( "A section cannot be sealed" );
        stored = &sealed;
        section.flags |= CGupPackFormat::SectionFlagProtected;
        section.cipherIdx = 0;
        section.keyIdx = 0;
    }
    section.size = stored->GetDataSize();
    CORE::CSha256::Hash( stored->GetConstBufferPtr(), stored->GetDataSize(), section.digest );
    if ( stored->GetDataSize() > 0 && !WriteBytes( stored->GetConstBufferPtr(), stored->GetDataSize() ) )
        return false;
    m_written.push_back( section );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilder::Finish( void )
{GUCEF_TRACE;

    if ( m_finished )
        return Fail( "The pack is finished" );
    if ( !m_error.IsNULLOrEmpty() )
        return false;
    if ( !FlushSolid() || !DrainTasks() )
        return false;

    // a file cannot also be the directory of other entries
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        if ( 0 != ( m_entries[ i ].flags & CGupPackFormat::EntryFlagDirectory ) )
            continue;
        const CORE::CString prefix = m_entries[ i ].name + "/";
        CORE::CString::StringSet::const_iterator n = m_names.lower_bound( prefix );
        if ( n != m_names.end() && 0 == strncmp( (*n).C_String(), prefix.C_String(), CGupPackFormat::ByteLength( prefix ) ) )
            return Fail( "The entry " + m_entries[ i ].name + " is a file and also the directory of " + (*n) );
    }
    m_finished = true;

    // the last volume is done: a split pack has at least one volume
    if ( GUCEF_NULL != m_settings.GetVolumeSink() )
    {
        if ( m_volumeCount == 0 && !BeginVolume() )
            return false;
        CloseVolume();
    }

    // the entries in the order of the table: by tag, then by name
    GUCEF::vector< SSortKey > order;
    order.reserve( m_entries.size() );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        SSortKey key;
        memcpy( key.tag, m_entries[ i ].pathTag, 16 );
        key.name = m_entries[ i ].name;
        key.index = (UInt32) i;
        order.push_back( key );
    }
    std::sort( order.begin(), order.end(), SortKeyLess );

    // runs of equal tags are limited by the specification
    UInt32 run = 0;
    for ( size_t i = 1; i < order.size(); ++i )
    {
        run = ( 0 == memcmp( order[ i - 1 ].tag, order[ i ].tag, 16 ) ) ? run + 1 : 0;
        if ( run >= ( m_settings.GetSecurity().GetHiddenNames() ? 1u : 8u ) )
            return Fail( "Too many entries have the same path tag" );
    }

    const bool writeNames = !( m_settings.GetSecurity().GetHiddenNames() && !m_settings.GetSecurity().GetListable() );
    CORE::CDynamicBuffer names( true );
    CORE::CDynamicBuffer extensions( true );
    CORE::CDynamicBuffer entryTable( true );
    for ( size_t i = 0; i < order.size(); ++i )
    {
        const SBuiltEntry& entry = m_entries[ order[ i ].index ];
        UInt32 nameOffset = CGupPackFormat::NoOffset32;
        if ( writeNames )
        {
            nameOffset = names.GetDataSize();
            CGupPackFormat::PutU16( names, (UInt16) CGupPackFormat::ByteLength( entry.name ) );
            CGupPackFormat::PutBytes( names, entry.name.C_String(), CGupPackFormat::ByteLength( entry.name ) );
        }

        UInt32 extOffset = 0;
        UInt32 extSize = entry.extensions.GetDataSize();
        if ( extSize > 0 )
        {
            extOffset = extensions.GetDataSize();
            CGupPackFormat::PutBytes( extensions, entry.extensions.GetConstBufferPtr(), extSize );
        }

        CGupPackFormat::PutBytes( entryTable, entry.pathTag, 16 );
        CGupPackFormat::PutU32( entryTable, entry.firstBlock );
        CGupPackFormat::PutU32( entryTable, entry.blockCount );
        CGupPackFormat::PutU32( entryTable, entry.offsetInFirstBlock );
        CGupPackFormat::PutU32( entryTable, entry.flags );
        CGupPackFormat::PutU64( entryTable, entry.size );
        CGupPackFormat::PutU32( entryTable, nameOffset );
        CGupPackFormat::PutU32( entryTable, CGupPackFormat::NoOffset32 );
        CGupPackFormat::PutU32( entryTable, extOffset );
        CGupPackFormat::PutU32( entryTable, extSize );
        CGupPackFormat::PutU16( entryTable, entry.archiveTypeIdx );
        CGupPackFormat::PutU16( entryTable, entry.codecIdx );
        CGupPackFormat::PutU32( entryTable, 0 );
    }

    CORE::CDynamicBuffer blockTable( true );
    CORE::CDynamicBuffer locationMap( true );
    for ( size_t i = 0; i < m_blocks.size(); ++i )
    {
        const SBuiltBlock& block = m_blocks[ i ];
        CGupPackFormat::PutBytes( blockTable, block.blockId, 32 );
        CGupPackFormat::PutU32( blockTable, block.storedSize );
        CGupPackFormat::PutU32( blockTable, block.plainSize );
        CGupPackFormat::PutU16( blockTable, block.codecIdx );
        CGupPackFormat::PutU16( blockTable, block.cipherIdx );
        CGupPackFormat::PutU16( blockTable, block.keyIdx );
        CGupPackFormat::PutU16( blockTable, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU32( blockTable, block.flags );
        CGupPackFormat::PutU32( blockTable, 0 );

        CGupPackFormat::PutU32( locationMap, block.volume );
        CGupPackFormat::PutU32( locationMap, 0 );
        CGupPackFormat::PutU64( locationMap, block.offset );
    }

    CORE::CDynamicBuffer volumeTable( true );
    for ( UInt32 v = 0; v < m_volumeCount; ++v )
    {
        CGupPackFormat::PutU32( volumeTable, v );
        CGupPackFormat::PutU32( volumeTable, 0 );
        CGupPackFormat::PutU64( volumeTable, m_settings.GetMaxVolumeSize() );
        CGupPackFormat::PutBytes( volumeTable, &m_volumeIds[ (size_t) v * 16 ], 16 );
    }

    // the local state: the header, then the location map. No free extents and no journal
    CORE::CDynamicBuffer localState( true );
    CGupPackFormat::PutBytes( localState, "GUPLOCAL", 8 );
    CGupPackFormat::PutU32( localState, 1 );
    CGupPackFormat::PutU32( localState, (UInt32) m_blocks.size() );
    CGupPackFormat::PutU64( localState, 56 );
    CGupPackFormat::PutU64( localState, 56 + locationMap.GetDataSize() );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU64( localState, 56 + locationMap.GetDataSize() );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutBytes( localState, locationMap.GetConstBufferPtr(), locationMap.GetDataSize() );

    CORE::CDynamicBuffer manifest( true );
    if ( !m_settings.GetPackName().IsNULLOrEmpty() )
        AppendTlv( manifest, CGupPackFormat::ManifestPackName, false, m_settings.GetPackName().C_String(), CGupPackFormat::ByteLength( m_settings.GetPackName() ) );
    if ( !m_settings.GetCreatorTool().IsNULLOrEmpty() )
        AppendTlv( manifest, CGupPackFormat::ManifestCreatorTool, false, m_settings.GetCreatorTool().C_String(), CGupPackFormat::ByteLength( m_settings.GetCreatorTool() ) );
    {
        const UInt8 mode = GUCEF_NULL != m_chunker ? 1 : 0;
        AppendTlv( manifest, CGupPackFormat::ManifestChunkingMode, true, &mode, 1 );
        const UInt8 log2 = (UInt8) m_settings.GetBlockSizeLog2();
        AppendTlv( manifest, CGupPackFormat::ManifestNominalBlockSizeLog2, false, &log2, 1 );
        if ( GUCEF_NULL != m_chunker )
        {
            UInt8 sizes[ 12 ];
            CGupPackFormat::WriteU32( sizes, m_chunker->GetMinSize() );
            CGupPackFormat::WriteU32( sizes + 4, m_chunker->GetAvgSize() );
            CGupPackFormat::WriteU32( sizes + 8, m_chunker->GetMaxSize() );
            AppendTlv( manifest, CGupPackFormat::ManifestCdcSizes, false, sizes, 12 );
        }
        AppendTlv( manifest, CGupPackFormat::ManifestHashAlgorithm, true, "sha256", 6 );
        if ( m_settings.GetSecurity().GetHiddenNames() )
        {
            UInt8 keyIdx[ 2 ];
            CGupPackFormat::WriteU16( keyIdx, 0 );
            AppendTlv( manifest, CGupPackFormat::ManifestPathTagKeyIdx, true, keyIdx, 2 );
        }
        for ( size_t i = 0; i < m_archiveTypes.size(); ++i )
            AppendTlv( manifest, CGupPackFormat::ManifestArchiveType, true, m_archiveTypes[ i ].C_String(), CGupPackFormat::ByteLength( m_archiveTypes[ i ] ) );
    }

    // the cipher and the key of a protected pack. The strings are added before the string table is written
    CORE::CDynamicBuffer cipherTable( true );
    CORE::CDynamicBuffer keyTable( true );
    if ( m_keys.valid )
    {
        CGupPackFormat::PutU32( cipherTable, m_strings.AddString( CORE::CoreCodecTypes::EncryptionCodec ) );
        CGupPackFormat::PutU32( cipherTable, m_strings.AddString( CGupPackCrypto::CipherTypeName() ) );
        CGupPackFormat::PutU32( cipherTable, CGupPackFormat::NoOffset32 );
        CGupPackFormat::PutU32( cipherTable, 0 );
        CGupPackFormat::PutU32( cipherTable, 0 );
        CGupPackFormat::PutU32( cipherTable, 0 );

        CGupPackFormat::PutBytes( keyTable, m_keys.keyId, 16 );
        CGupPackFormat::PutBytes( keyTable, m_keys.contentDomainId, 16 );
        CGupPackFormat::PutU32( keyTable, m_keys.keyGeneration );
        CGupPackFormat::PutU16( keyTable, 0 );          // the cipher
        CGupPackFormat::PutU16( keyTable, 0 );          // released by the key provider
        CGupPackFormat::PutU32( keyTable, 0 );
        CGupPackFormat::PutU32( keyTable, 0 );
    }

    const bool protectSections = m_keys.valid && m_settings.GetSecurity().GetProtectSections();
    if ( GUCEF_NULL != m_settings.GetVolumeSink() && !WriteSection( CGupPackFormat::SectionTypeVolumeTable, volumeTable, CGupPackFormat::VolumeRecordSize, m_volumeCount ) )
        return false;
    if ( !WriteSection( CGupPackFormat::SectionTypeStringTable, m_strings.GetBuffer(), 0, 0 ) ||
         !WriteSection( CGupPackFormat::SectionTypeCodecTable, m_codecTable, CGupPackFormat::CodecRecordSize, m_codecCount ) ||
         !WriteSection( CGupPackFormat::SectionTypeCipherTable, cipherTable, CGupPackFormat::CipherRecordSize, m_keys.valid ? 1 : 0 ) ||
         !WriteSection( CGupPackFormat::SectionTypeKeyTable, keyTable, CGupPackFormat::KeyRecordSize, m_keys.valid ? 1 : 0 ) ||
         !WriteSection( CGupPackFormat::SectionTypeManifest, manifest, 0, 0 ) ||
         !WriteSection( CGupPackFormat::SectionTypeBlockTable, blockTable, CGupPackFormat::BlockRecordSize, (UInt32) m_blocks.size() ) ||
         !WriteSection( CGupPackFormat::SectionTypeEntryTable, entryTable, CGupPackFormat::EntryRecordSize, (UInt32) m_entries.size(), protectSections ) )
        return false;
    if ( writeNames && !WriteSection( CGupPackFormat::SectionTypeNameTable, names, 0, 0, protectSections ) )
        return false;
    if ( extensions.GetDataSize() > 0 && !WriteSection( CGupPackFormat::SectionTypeEntryExtensions, extensions, 0, 0, protectSections ) )
        return false;
    if ( !WriteSection( CGupPackFormat::SectionTypeLocalState, localState, 0, 0 ) )
        return false;
    // the local state has to be described by a section of its own type: fix up its type id
    m_written.back().typeId = CGupPackFormat::SectionTypeLocalState;
    const UInt64 localOffset = m_written.back().offset;
    const UInt64 localSize = m_written.back().size;

    // the features of the pack, which the signed root also holds
    UInt64 compat = 0;
    UInt64 incompat = 0;
    if ( m_anySolid )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatSolidBlocks );
    if ( m_anyStream )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatStreamCompression );
    if ( m_anyDirectory )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatDirectoryEntries );
    if ( GUCEF_NULL != m_chunker )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatVariableBlocks );
    bool anyEncrypted = false;
    for ( size_t i = 0; i < m_blocks.size(); ++i )
        if ( m_blocks[ i ].cipherIdx != CGupPackFormat::NoIndex16 )
            anyEncrypted = true;
    if ( GUCEF_NULL != m_settings.GetVolumeSink() )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatSplitVolumes );
    if ( m_settings.GetOverlay() )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatOverlay );
    if ( anyEncrypted )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatEncryptedBlocks );
    if ( protectSections )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatProtectedSections );
    if ( m_settings.GetSecurity().GetHiddenNames() )
        incompat |= CGupPackFormat::Bit( CGupPackFormat::IncompatHiddenNames );
    if ( m_settings.GetSecurity().GetSign() )
        compat |= CGupPackFormat::Bit( CGupPackFormat::CompatSigned );

    // the signed root binds the sections, and the signature binds the root (spec section 4.3)
    if ( m_settings.GetSecurity().GetSign() )
    {
        CORE::CDynamicBuffer root( true );
        static const char label[ 16 ] = { 'G','U','P','P','A','C','K','1','/','r','o','o','t','\0','\0','\0' };
        CGupPackFormat::PutBytes( root, label, 16 );
        CGupPackFormat::PutU32( root, 1 );
        UInt32 rowCount = 0;
        for ( size_t i = 0; i < m_written.size(); ++i )
            if ( m_written[ i ].typeId >= CGupPackFormat::SectionTypeManifest && m_written[ i ].typeId <= CGupPackFormat::SectionTypeDictionaries )
                ++rowCount;
        CGupPackFormat::PutU32( root, rowCount );
        CGupPackFormat::PutU16( root, CGupPackFormat::FormatMajor );
        CGupPackFormat::PutU16( root, CGupPackFormat::FormatMinor );
        CGupPackFormat::PutU32( root, CGupPackFormat::HeaderFixedSize );
        CGupPackFormat::PutU8( root, (UInt8) m_settings.GetAlignmentLog2() );
        CGupPackFormat::PutU8( root, (UInt8) m_settings.GetViewGranularityLog2() );
        CGupPackFormat::PutU8( root, GUCEF_NULL != m_settings.GetVolumeSink() ? 1 : 0 );
        CGupPackFormat::PutU8( root, 0 );
        CGupPackFormat::PutU32( root, m_settings.GetSecurity().GetClaimedProfile() );
        CGupPackFormat::PutU32( root, m_settings.GetSecurity().GetChannel() );
        CGupPackFormat::PutU32( root, 0 );
        CGupPackFormat::PutBytes( root, m_settings.GetPackId(), 16 );
        CGupPackFormat::PutBytes( root, m_settings.GetTitleId(), 16 );
        CGupPackFormat::PutU64( root, m_settings.GetGeneration() );
        if ( m_settings.GetOverlay() )
        {
            CGupPackFormat::PutBytes( root, m_settings.GetBasePackId(), 16 );
            CGupPackFormat::PutBytes( root, m_settings.GetBaseRootDigest(), 32 );
        }
        else
        {
            CGupPackFormat::PutZeros( root, 16 );       // no base pack
            CGupPackFormat::PutZeros( root, 32 );
        }
        CGupPackFormat::PutU64( root, compat );
        CGupPackFormat::PutU64( root, 0 );              // roCompat: the bits of the local state are not compared
        CGupPackFormat::PutU64( root, incompat );
        // the rows are sorted by type id, whatever the order in which the sections were written
        GUCEF::vector< size_t > rowOrder;
        for ( size_t i = 0; i < m_written.size(); ++i )
        {
            const UInt32 typeId = m_written[ i ].typeId;
            if ( typeId < CGupPackFormat::SectionTypeManifest || typeId > CGupPackFormat::SectionTypeDictionaries )
                continue;
            size_t at = rowOrder.size();
            while ( at > 0 && m_written[ rowOrder[ at - 1 ] ].typeId > typeId )
                --at;
            rowOrder.insert( rowOrder.begin() + at, i );
        }
        for ( size_t r = 0; r < rowOrder.size(); ++r )
        {
            const SWrittenSection& w = m_written[ rowOrder[ r ] ];
            const bool critical = w.typeId != CGupPackFormat::SectionTypeNameTable && w.typeId != CGupPackFormat::SectionTypeMetadataTable && w.typeId != CGupPackFormat::SectionTypeLoadGroups;
            const UInt16 flags = (UInt16) ( ( critical ? CGupPackFormat::SectionFlagCritical : 0 ) | CGupPackFormat::SectionFlagSigned | w.flags );
            CGupPackFormat::PutU32( root, w.typeId );
            CGupPackFormat::PutU16( root, 1 );
            CGupPackFormat::PutU16( root, flags );
            CGupPackFormat::PutU32( root, w.recordSize );
            CGupPackFormat::PutU32( root, w.recordCount );
            CGupPackFormat::PutU64( root, w.size );
            CGupPackFormat::PutU64( root, w.plainSize );
            CGupPackFormat::PutU16( root, CGupPackFormat::NoIndex16 );
            CGupPackFormat::PutU16( root, w.cipherIdx );
            CGupPackFormat::PutU16( root, w.keyIdx );
            CGupPackFormat::PutU16( root, 0 );
            CGupPackFormat::PutBytes( root, w.digest, 32 );
        }

        CORE::CSha256::Hash( root.GetConstBufferPtr(), root.GetDataSize(), m_rootDigest );
        m_haveRootDigest = true;

        UInt8 signatureInput[ 64 ];
        UInt32 signatureInputSize = 0;
        CGupPackCrypto::MakeSignatureInput( root.GetConstBufferPtr(), root.GetDataSize(), signatureInput, signatureInputSize );
        UInt8 signature[ 64 ];
        UInt8 publicKey[ 32 ];
        if ( GUCEF_NULL != m_settings.GetSecurity().GetSigner() )
        {
            if ( !m_settings.GetSecurity().GetSigner()->Sign( signatureInput, signatureInputSize, signature, publicKey ) )
                return Fail( "The signer did not sign the index" );
        }
        else
        {
            if ( !CGupPackCrypto::SignaturePublicKey( m_settings.GetSecurity().GetSigningSeed(), publicKey ) ||
                 !CGupPackCrypto::Sign( m_settings.GetSecurity().GetSigningSeed(), signatureInput, signatureInputSize, signature ) )
                return Fail( "The index cannot be signed: is there an ed25519 codec?" );
        }

        CORE::CDynamicBuffer signatureTable( true );
        CGupPackFormat::PutU16( signatureTable, 1 );    // Ed25519
        CGupPackFormat::PutU16( signatureTable, 0 );
        CGupPackFormat::PutU32( signatureTable, 0 );
        UInt8 keyHint[ 32 ];
        CORE::CSha256::Hash( publicKey, 32, keyHint );
        CGupPackFormat::PutBytes( signatureTable, keyHint, 32 );
        CGupPackFormat::PutBytes( signatureTable, signature, 64 );
        CGupPackFormat::PutZeros( signatureTable, 8 );

        if ( !WriteSection( CGupPackFormat::SectionTypeSignedRoot, root, 0, 0 ) ||
             !WriteSection( CGupPackFormat::SectionTypeSignatureTable, signatureTable, CGupPackFormat::SignatureRecordSize, 1 ) )
            return false;
    }

    // the section table
    if ( !PadToAlignment( 8 ) )
        return false;
    const UInt64 tableOffset = m_pos;
    CORE::CDynamicBuffer table( true );
    for ( size_t i = 0; i < m_written.size(); ++i )
    {
        const SWrittenSection& s = m_written[ i ];
        const bool critical = s.typeId != CGupPackFormat::SectionTypeNameTable &&
                              s.typeId != CGupPackFormat::SectionTypeMetadataTable &&
                              s.typeId != CGupPackFormat::SectionTypeLoadGroups;
        const bool signedSection = m_settings.GetSecurity().GetSign() && s.typeId >= CGupPackFormat::SectionTypeManifest && s.typeId <= CGupPackFormat::SectionTypeDictionaries;
        CGupPackFormat::PutU32( table, s.typeId );
        CGupPackFormat::PutU16( table, 1 );
        CGupPackFormat::PutU16( table, (UInt16) ( ( critical ? CGupPackFormat::SectionFlagCritical : 0 ) | ( signedSection ? CGupPackFormat::SectionFlagSigned : 0 ) | s.flags ) );
        CGupPackFormat::PutU32( table, s.recordSize );
        CGupPackFormat::PutU32( table, s.recordCount );
        CGupPackFormat::PutU64( table, s.offset );
        CGupPackFormat::PutU64( table, s.size );
        CGupPackFormat::PutU64( table, s.plainSize );
        CGupPackFormat::PutU16( table, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU16( table, s.cipherIdx );
        CGupPackFormat::PutU16( table, s.keyIdx );
        CGupPackFormat::PutU16( table, 0 );
    }
    if ( !WriteBytes( table.GetConstBufferPtr(), table.GetDataSize() ) )
        return false;

    // the header goes at the start
    UInt8 header[ CGupPackFormat::HeaderFixedSize ];
    memset( header, 0, sizeof( header ) );
    memcpy( header, "GUPPACK\0", 8 );
    CGupPackFormat::WriteU16( header + 8, CGupPackFormat::FormatMajor );
    CGupPackFormat::WriteU16( header + 10, CGupPackFormat::FormatMinor );
    CGupPackFormat::WriteU32( header + 12, CGupPackFormat::HeaderFixedSize );
    CGupPackFormat::WriteU32( header + 16, (UInt32) CGupPackFormat::EndianCheck );
    CGupPackFormat::WriteU64( header + 24, compat );
    CGupPackFormat::WriteU64( header + 32, 0 );
    CGupPackFormat::WriteU64( header + 40, incompat );
    memcpy( header + 48, m_settings.GetPackId(), 16 );
    memcpy( header + 64, m_settings.GetTitleId(), 16 );
    CGupPackFormat::WriteU64( header + 80, m_settings.GetGeneration() );
    CGupPackFormat::WriteU64( header + 88, tableOffset );
    CGupPackFormat::WriteU32( header + 96, (UInt32) m_written.size() );
    CGupPackFormat::WriteU32( header + 100, CGupPackFormat::SectionEntryMinSize );
    header[ 104 ] = (UInt8) m_settings.GetAlignmentLog2();
    header[ 105 ] = (UInt8) m_settings.GetViewGranularityLog2();
    header[ 106 ] = GUCEF_NULL != m_settings.GetVolumeSink() ? 1 : 0;
    header[ 107 ] = 0;
    CGupPackFormat::WriteU64( header + 112, localOffset );
    CGupPackFormat::WriteU64( header + 120, localSize );
    CGupPackFormat::WriteU32( header + 20, 0 );
    CGupPackFormat::WriteU32( header + 20, CGupPackFormat::Crc32( header, sizeof( header ) ) );

    if ( 0 != m_output.Setpos( 0 ) || sizeof( header ) != m_output.Write( header, 1, sizeof( header ) ) )
        return Fail( "The header cannot be written" );
    m_output.Flush();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
