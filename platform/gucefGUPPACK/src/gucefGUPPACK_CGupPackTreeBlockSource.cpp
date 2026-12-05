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

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H
#include "gucefGUPPACK_CGupPackNullOutput.h"
#define GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H
#endif /* GUCEF_GUPPACK_CGUPPACKNULLOUTPUT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#include "gucefGUPPACK_CGupPackChunker.h"
#define GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCHUNKER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#include "gucefGUPPACK_CGupPackEntrySettings.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H ? */

#include "gucefGUPPACK_CGupPackTreeBlockSource.h"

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

CGupPackTreeBlockSource::CGupPackTreeBlockSource( IGupPackRootSource& base, const TGupPackDeltaReaderPtr& delta, const CGupPackTrustPolicy* policy )
    : IGupPackBlockSource()
    , IGupPackBlockObserver()
    , m_base( base )
    , m_delta( delta )
    , m_policy()
    , m_files()
    , m_fileUnsupported()
    , m_made()
    , m_places()
    , m_carried()
    , m_bytesRead( 0 )
    , m_prepared( false )
    , m_error()
{GUCEF_TRACE;

    if ( GUCEF_NULL != policy )
        m_policy = *policy;
}

/*-------------------------------------------------------------------------*/

CGupPackTreeBlockSource::~CGupPackTreeBlockSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::PlaceLess( const SPlace& a, const SPlace& b )
{GUCEF_TRACE;

    return memcmp( a.id, b.id, 32 ) < 0;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::CarriedLess( const SCarried& a, const SCarried& b )
{GUCEF_TRACE;

    return memcmp( a.id, b.id, 32 ) < 0;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::OnBlock( UInt32 blockIndex       ,
                                  const UInt8* blockId32  ,
                                  const void* storedBytes ,
                                  UInt32 storedSize       ,
                                  UInt32 plainSize        ,
                                  UInt16 codecIdx         ,
                                  UInt16 cipherIdx        ,
                                  UInt16 keyIdx           ,
                                  UInt32 flags            )
{GUCEF_TRACE;

    if ( blockIndex != m_made.size() )
        return false;
    SMade made;
    memcpy( made.id, blockId32, 32 );
    made.plainSize = plainSize;
    m_made.push_back( made );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::Prepare( bool useWorkers )
{GUCEF_TRACE;

    m_error.Clear();
    m_made.clear();
    m_places.clear();
    m_files.clear();
    m_fileUnsupported.clear();
    m_carried.clear();
    m_prepared = false;

    for ( UInt32 i = 0; i < m_delta->GetNewBlockCount(); ++i )
    {
        SCarried carried;
        memcpy( carried.id, m_delta->GetNewBlock( i ).blockId, 32 );
        carried.index = i;
        m_carried.push_back( carried );
    }
    std::sort( m_carried.begin(), m_carried.end(), CarriedLess );

    // the files of the base that the delta changes: the blocks that the delta refers to are blocks of their content
    GUCEF::vector< UInt32 > changed;
    for ( UInt32 i = 0; i < m_delta->GetEntryCount(); ++i )
    {
        const CGupPackDeltaEntry& entry = m_delta->GetEntry( i );
        if ( !entry.GetDirectory() && entry.GetOperation() == CGupPackDeltaFormat::OpChange )
            changed.push_back( i );
    }
    bool anyReference = false;
    for ( UInt32 i = 0; i < m_delta->GetBlockRefCount() && !anyReference; ++i )
        anyReference = 0 == ( m_delta->GetBlockRef( i ).flags & CGupPackDeltaFormat::BlockRefNew );
    if ( !anyReference || changed.empty() )
    {
        m_prepared = true;
        return true;
    }

    // cut and store the content as the generator did: the chunking, the block size and the key of the delta
    CGupPackBuilderSettings settings;
    const bool contentDefined = m_delta->HasVariableBlocks();
    UInt32 blockSizeLog2 = m_delta->GetNominalBlockSizeLog2();
    UInt32 cdcMin = m_delta->GetCdcMinSize();
    UInt32 cdcMax = m_delta->GetCdcMaxSize();
    if ( contentDefined )
    {
        const UInt32 avg = (UInt32) 1 << blockSizeLog2;
        if ( cdcMin == 0 )
            cdcMin = CGupPackChunker::DefaultMinSize( avg );
        if ( cdcMax == 0 )
            cdcMax = CGupPackChunker::DefaultMaxSize( avg );
    }
    settings.SetChunkingMode( contentDefined ? GUPPACK_CHUNKING_CONTENT_DEFINED : GUPPACK_CHUNKING_FIXED );
    settings.SetBlockSizeLog2( blockSizeLog2 );
    settings.SetCdcMinSize( cdcMin );
    settings.SetCdcMaxSize( cdcMax );
    settings.SetPackId( m_delta->GetBaseVersion().GetPackId() );
    settings.SetTitleId( m_delta->GetBaseVersion().GetTitleId() );
    settings.SetUseWorkers( useWorkers );
    settings.SetUseSolidBlocks( false );
    settings.SetOverlay( false );
    settings.SetVolumeSink( GUCEF_NULL );
    settings.SetBlockObserver( this );
    settings.GetSecurity().SetSign( false );
    settings.GetSecurity().SetProtectSections( false );
    settings.GetSecurity().SetHiddenNames( false );
    if ( m_delta->HasEncryptedBlocks() )
    {
        UInt8 keyId[ 16 ], domainId[ 16 ], contentKey[ 32 ];
        UInt32 keyGeneration = 0;
        if ( !m_delta->GetKeyInfo( keyId, domainId, keyGeneration ) || GUCEF_NULL == m_policy.GetKeyProvider() ||
             !m_policy.GetKeyProvider()->GetContentKey( keyId, domainId, keyGeneration, contentKey ) )
        {
            m_error = "The blocks of the delta pack are sealed and the key provider of the policy has no content key for them: the blocks of the files of the base cannot be made";
            return false;
        }
        settings.GetSecurity().SetKeyId( keyId );
        settings.GetSecurity().SetContentDomainId( domainId );
        settings.GetSecurity().SetKeyGeneration( keyGeneration );
        settings.GetSecurity().SetContentKey( contentKey );
        settings.GetSecurity().SetEncryptBlocks( true );
    }

    CGupPackNullOutput discard;
    CGupPackBuilder builder( discard, settings );
    GUCEF::vector< UInt32 > first, count;
    for ( size_t c = 0; c < changed.size(); ++c )
    {
        const CGupPackDeltaEntry& entry = m_delta->GetEntry( changed[ c ] );
        CGupPackEntrySettings entrySettings;
        const UInt32 flags = entry.GetResultEntryFlags();
        bool unsupported = false;
        if ( 0 != ( flags & CGupPackFormat::EntryFlagCompressed ) )
        {
            unsupported = 0 != ( flags & CGupPackFormat::EntryFlagStreamCompressed );
            entrySettings.SetScope( unsupported ? GUPPACK_SCOPE_STREAM : GUPPACK_SCOPE_BLOCK );
            CORE::CString family, type;
            CORE::CString::StringMap params;
            if ( entry.GetCodecIdx() != CGupPackFormat::NoIndex16 && m_delta->GetCodec( entry.GetCodecIdx(), family, type, params ) )
            {
                entrySettings.SetCodecFamily( family );
                entrySettings.SetCodecType( type );
                entrySettings.SetCodecParams( params );
            }
        }
        else
            entrySettings.SetScope( GUPPACK_SCOPE_NONE );
        entrySettings.SetPassthrough( false );

        CORE::IOAccessPtr file = m_base.OpenFile( entry.GetName() );
        if ( file.IsNULL() )
        {
            m_error = "The base file cannot be read: " + entry.GetName() + ": " + m_base.GetErrorMessage();
            return false;
        }
        const UInt32 before = builder.GetDispatchedBlockCount();
        if ( !builder.AddEntry( entry.GetName(), *file, entrySettings ) )
        {
            m_error = "The content of a base file cannot be cut into blocks: " + builder.GetError() + builder.GetRefusal();
            return false;
        }
        m_bytesRead += file->GetSize();
        first.push_back( before );
        count.push_back( builder.GetDispatchedBlockCount() - before );
        m_files.push_back( entry.GetName() );
        m_fileUnsupported.push_back( unsupported ? 1 : 0 );
    }
    if ( !builder.Finish() )
    {
        m_error = "The blocks of the base content cannot be made: " + builder.GetError();
        return false;
    }

    for ( size_t f = 0; f < m_files.size(); ++f )
    {
        if ( (UInt64) first[ f ] + count[ f ] > m_made.size() )
        {
            m_error = "The blocks that were made do not agree with the blocks that were handed out";
            return false;
        }
        UInt64 offset = 0;
        for ( UInt32 b = 0; b < count[ f ]; ++b )
        {
            const SMade& made = m_made[ first[ f ] + b ];
            SPlace place;
            memcpy( place.id, made.id, 32 );
            place.file = (UInt32) f;
            place.offset = offset;
            place.plainSize = made.plainSize;
            m_places.push_back( place );
            offset += made.plainSize;
        }
    }
    m_made.clear();
    std::stable_sort( m_places.begin(), m_places.end(), PlaceLess );
    m_prepared = true;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackTreeBlockSource::GetBytesRead( void ) const
{GUCEF_TRACE;

    return m_bytesRead;
}

/*-------------------------------------------------------------------------*/

const CGupPackTreeBlockSource::SPlace*
CGupPackTreeBlockSource::FindPlace( const UInt8* blockId32 ) const
{GUCEF_TRACE;

    size_t lo = 0, hi = m_places.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( memcmp( m_places[ mid ].id, blockId32, 32 ) < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    if ( lo < m_places.size() && 0 == memcmp( m_places[ lo ].id, blockId32, 32 ) )
        return &m_places[ lo ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CGupPackTreeBlockSource::SCarried*
CGupPackTreeBlockSource::FindCarried( const UInt8* blockId32 ) const
{GUCEF_TRACE;

    size_t lo = 0, hi = m_carried.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( memcmp( m_carried[ mid ].id, blockId32, 32 ) < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    if ( lo < m_carried.size() && 0 == memcmp( m_carried[ lo ].id, blockId32, 32 ) )
        return &m_carried[ lo ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::HasBlock( const UInt8* blockId32 ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindCarried( blockId32 ) )
        return true;
    const SPlace* place = FindPlace( blockId32 );
    return GUCEF_NULL != place && 0 == m_fileUnsupported[ place->file ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::ReadStored( const UInt8* blockId32, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    const SCarried* carried = FindCarried( blockId32 );
    if ( GUCEF_NULL == carried )
    {
        m_error = "Only the blocks that the delta pack carries are available as stored bytes for a base that is not a pack";
        return false;
    }
    return m_delta->ReadNewBlock( carried->index, stored );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTreeBlockSource::ReadPlain( const UInt8* blockId32, CORE::CDynamicBuffer& plain )
{GUCEF_TRACE;

    const SCarried* carried = FindCarried( blockId32 );
    if ( GUCEF_NULL != carried )
        return m_delta->ReadNewBlockPlain( carried->index, plain );
    const SPlace* place = FindPlace( blockId32 );
    if ( GUCEF_NULL == place )
    {
        m_error = "The block is neither carried by the delta pack nor a block of a file of the base";
        return false;
    }
    if ( 0 != m_fileUnsupported[ place->file ] )
    {
        m_error = "The block belongs to a stream compressed entry of the base: its content cannot be taken from a base that is not a pack";
        return false;
    }
    CORE::IOAccessPtr file = m_base.OpenFile( m_files[ place->file ] );
    if ( file.IsNULL() || 0 != file->Setpos( place->offset ) )
    {
        m_error = "The base file cannot be read: " + m_files[ place->file ];
        return false;
    }
    plain.Clear( true );
    CORE::CDynamicBuffer chunk( place->plainSize, true );
    chunk.SetDataSize( place->plainSize );
    if ( place->plainSize != file->Read( chunk.GetBufferPtr(), 1, place->plainSize ) )
    {
        m_error = "The base file is shorter than its blocks: " + m_files[ place->file ];
        return false;
    }
    plain.Append( chunk.GetConstBufferPtr(), place->plainSize );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackTreeBlockSource::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
