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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#include "gucefGUPPACK_CGupPackDeltaFormat.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */

#include "gucefGUPPACK_CGupPackResultIndex.h"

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

CGupPackResultIndex::CGupPackResultIndex( void )
    : m_blob( true )
    , m_headerSize( 0 )
    , m_sections()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackResultIndex::~CGupPackResultIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackResultIndex::Build( const TGupPackReaderPtr& reader, CORE::CDynamicBuffer& blob, CORE::CString& error )
{GUCEF_TRACE;

    blob.Clear( true );
    if ( reader.IsNULL() || !reader->GetIndex().IsVerified() )
    {
        error = "Only the index of a pack that is signed and verified can be carried";
        return false;
    }
    TGupPackReaderPtr handle( reader );
    CGupPackReader* source = handle.GetPointerAlways();
    const CGupPackIndex& index = source->GetIndex();
    const UInt32 headerSize = index.GetHeader().headerSize;
    if ( headerSize < (UInt32) CGupPackFormat::HeaderFixedSize || headerSize > (UInt32) CGupPackFormat::MaxHeaderSize )
    {
        error = "The header of the pack has an unexpected size";
        return false;
    }

    CORE::CDynamicBuffer header( headerSize, true );
    header.SetDataSize( headerSize );
    if ( !source->ReadSource( 0, header.GetBufferPtr(), headerSize ) )
    {
        error = "The header of the pack cannot be read";
        return false;
    }

    GUCEF::vector< UInt32 > carried;
    for ( UInt32 i = 0; i < index.GetSectionCount(); ++i )
        if ( index.GetSection( i ).typeId != CGupPackFormat::SectionTypeLocalState )
            carried.push_back( i );

    CGupPackFormat::PutU32( blob, headerSize );
    CGupPackFormat::PutBytes( blob, header.GetConstBufferPtr(), headerSize );
    CGupPackFormat::PutU32( blob, (UInt32) carried.size() );
    const UInt32 tableStart = blob.GetDataSize();
    CGupPackFormat::PutZeros( blob, (UInt32) carried.size() * CGupPackFormat::SectionEntryMinSize );

    GUCEF::vector< UInt64 > offsets;
    for ( size_t i = 0; i < carried.size(); ++i )
    {
        const SGupPackSectionEntry& section = index.GetSection( carried[ i ] );
        if ( section.storedSize > (UInt64) CGupPackDeltaFormat::MaxResultIndexSize )
        {
            error = "A section of the pack is too large to be carried";
            return false;
        }
        const UInt32 padding = (UInt32) ( CGupPackFormat::AlignUp( blob.GetDataSize(), 8 ) - blob.GetDataSize() );
        CGupPackFormat::PutZeros( blob, padding );
        offsets.push_back( blob.GetDataSize() );
        const UInt32 at = blob.GetDataSize();
        CGupPackFormat::PutZeros( blob, (UInt32) section.storedSize );
        if ( section.storedSize > 0 && !source->ReadSource( section.offset, static_cast< UInt8* >( blob.GetBufferPtr() ) + at, (UInt32) section.storedSize ) )
        {
            error = "A section of the pack cannot be read";
            return false;
        }
    }

    UInt8* table = static_cast< UInt8* >( blob.GetBufferPtr() ) + tableStart;
    for ( size_t i = 0; i < carried.size(); ++i )
    {
        const SGupPackSectionEntry& s = index.GetSection( carried[ i ] );
        UInt8* e = table + i * CGupPackFormat::SectionEntryMinSize;
        CGupPackFormat::WriteU32( e, s.typeId );
        CGupPackFormat::WriteU16( e + 4, s.sectionVersion );
        CGupPackFormat::WriteU16( e + 6, s.flags );
        CGupPackFormat::WriteU32( e + 8, s.recordSize );
        CGupPackFormat::WriteU32( e + 12, s.recordCount );
        CGupPackFormat::WriteU64( e + 16, offsets[ i ] );
        CGupPackFormat::WriteU64( e + 24, s.storedSize );
        CGupPackFormat::WriteU64( e + 32, s.plainSize );
        CGupPackFormat::WriteU16( e + 40, s.codecIdx );
        CGupPackFormat::WriteU16( e + 42, s.cipherIdx );
        CGupPackFormat::WriteU16( e + 44, s.keyIdx );
        CGupPackFormat::WriteU16( e + 46, 0 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackResultIndex::Parse( const CORE::CDynamicBuffer& blob, CORE::CString& error )
{GUCEF_TRACE;

    m_blob = blob;
    m_sections.clear();
    m_headerSize = 0;
    const UInt8* p = static_cast< const UInt8* >( m_blob.GetConstBufferPtr() );
    const UInt64 size = m_blob.GetDataSize();
    if ( size < 8 )
    {
        error = "The carried index is too small";
        return false;
    }
    const UInt32 headerSize = CGupPackFormat::ReadU32( p );
    if ( headerSize < (UInt32) CGupPackFormat::HeaderFixedSize || headerSize > (UInt32) CGupPackFormat::MaxHeaderSize || (UInt64) 8 + headerSize > size )
    {
        error = "The carried index has a header of an impossible size";
        return false;
    }
    if ( 0 != memcmp( p + 4, "GUPPACK\0", 8 ) )
    {
        error = "The carried index does not start with the header of a pack";
        return false;
    }
    const UInt32 count = CGupPackFormat::ReadU32( p + 4 + headerSize );
    if ( count > (UInt32) CGupPackFormat::MaxSectionCount )
    {
        error = "The carried index has too many sections";
        return false;
    }
    const UInt64 tableStart = (UInt64) 8 + headerSize;
    if ( tableStart + (UInt64) count * CGupPackFormat::SectionEntryMinSize > size )
    {
        error = "The carried index is cut short";
        return false;
    }
    for ( UInt32 i = 0; i < count; ++i )
    {
        const UInt8* e = p + tableStart + (UInt64) i * CGupPackFormat::SectionEntryMinSize;
        SGupPackSectionEntry s;
        s.typeId = CGupPackFormat::ReadU32( e );
        s.sectionVersion = CGupPackFormat::ReadU16( e + 4 );
        s.flags = CGupPackFormat::ReadU16( e + 6 );
        s.recordSize = CGupPackFormat::ReadU32( e + 8 );
        s.recordCount = CGupPackFormat::ReadU32( e + 12 );
        s.offset = CGupPackFormat::ReadU64( e + 16 );
        s.storedSize = CGupPackFormat::ReadU64( e + 24 );
        s.plainSize = CGupPackFormat::ReadU64( e + 32 );
        s.codecIdx = CGupPackFormat::ReadU16( e + 40 );
        s.cipherIdx = CGupPackFormat::ReadU16( e + 42 );
        s.keyIdx = CGupPackFormat::ReadU16( e + 44 );
        if ( s.offset > size || s.storedSize > size - s.offset || s.offset < tableStart + (UInt64) count * CGupPackFormat::SectionEntryMinSize )
        {
            error = "A section of the carried index lies outside of it";
            return false;
        }
        for ( size_t other = 0; other < m_sections.size(); ++other )
        {
            if ( m_sections[ other ].typeId == s.typeId )
            {
                error = "The carried index has two sections of the same type";
                return false;
            }
        }
        m_sections.push_back( s );
    }
    m_headerSize = headerSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackResultIndex::FindSectionIndex( UInt32 typeId, UInt32& index ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_sections.size(); ++i )
    {
        if ( m_sections[ i ].typeId == typeId )
        {
            index = (UInt32) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const SGupPackSectionEntry*
CGupPackResultIndex::Find( UInt32 typeId ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_sections.size(); ++i )
        if ( m_sections[ i ].typeId == typeId )
            return &m_sections[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackResultIndex::Verify( const CGupPackVersionId& expected, const CGupPackTrustPolicy& policy, CORE::CString& error ) const
{GUCEF_TRACE;

    if ( expected.GetKind() != GUPPACK_VERSION_SIGNED_ROOT )
    {
        error = "The result of the delta is not identified by a signed root";
        return false;
    }
    const SGupPackSectionEntry* rootSection = Find( CGupPackFormat::SectionTypeSignedRoot );
    const SGupPackSectionEntry* sigSection = Find( CGupPackFormat::SectionTypeSignatureTable );
    if ( GUCEF_NULL == rootSection || GUCEF_NULL == sigSection )
    {
        error = "The carried index has no signed root or no signature";
        return false;
    }
    const UInt8* blob = static_cast< const UInt8* >( m_blob.GetConstBufferPtr() );
    const UInt8* r = blob + rootSection->offset;
    const UInt32 rootSize = (UInt32) rootSection->storedSize;
    const UInt32 wordCount = rootSize > 35 + 1 ? 1u + r[ 35 ] : 1u;
    const UInt32 fixedSize = (UInt32) CGupPackFormat::SignedRootFixedSize + 24 * wordCount;
    if ( rootSize < fixedSize || sigSection->recordSize < (UInt32) CGupPackFormat::SignatureRecordSize || sigSection->recordCount == 0 || sigSection->recordCount > 8 ||
         sigSection->storedSize != (UInt64) sigSection->recordSize * sigSection->recordCount )
    {
        error = "The signed root or the signature table of the carried index is not valid";
        return false;
    }

    // the digest of the root is the identity of the version that the delta makes
    UInt8 rootDigest[ 32 ];
    CORE::CSha256::Hash( r, rootSize, rootDigest );
    if ( !CORE::CSha256::ConstantTimeEquals( rootDigest, expected.GetDigest(), 32 ) )
    {
        error = "The signed root of the carried index is not the one of the result version";
        return false;
    }

    if ( policy.GetTrustAnchorCount() == 0 )
    {
        if ( !policy.GetAcceptUnverified() )
        {
            error = "The policy has no trust anchor to check the signature of the carried index against";
            return false;
        }
    }
    else
    {
        const UInt32 channel = CGupPackFormat::ReadU32( r + 40 );
        UInt8 signatureInput[ 64 ];
        UInt32 signatureInputSize = 0;
        CGupPackCrypto::MakeSignatureInput( r, rootSize, signatureInput, signatureInputSize );
        const UInt8* records = blob + sigSection->offset;
        bool verified = false;
        for ( UInt32 rec = 0; rec < sigSection->recordCount && !verified; ++rec )
        {
            const UInt8* record = records + (size_t) rec * sigSection->recordSize;
            if ( CGupPackFormat::ReadU16( record ) != 1 )
                continue;
            for ( UInt32 a = 0; a < policy.GetTrustAnchorCount() && !verified; ++a )
            {
                UInt8 anchorKey[ 32 ];
                UInt32 anchorChannel = 0;
                policy.GetTrustAnchor( a, anchorKey, anchorChannel );
                if ( anchorChannel != CGupPackTrustPolicy::AnyChannel && anchorChannel != channel )
                    continue;
                if ( CGupPackCrypto::Verify( anchorKey, signatureInput, signatureInputSize, record + 40 ) )
                    verified = true;
            }
        }
        if ( !verified )
        {
            error = "No signature of the carried index verifies against a trust anchor of the policy";
            return false;
        }
    }

    // the root names the pack of the result
    if ( 0 != memcmp( r + 48, expected.GetPackId(), 16 ) || 0 != memcmp( r + 64, expected.GetTitleId(), 16 ) || CGupPackFormat::ReadU64( r + 80 ) != expected.GetGeneration() )
    {
        error = "The signed root of the carried index is of another pack or generation than the result";
        return false;
    }
    const UInt8* header = blob + 4;
    if ( 0 != memcmp( header + 48, expected.GetPackId(), 16 ) || 0 != memcmp( header + 64, expected.GetTitleId(), 16 ) || CGupPackFormat::ReadU64( header + 80 ) != expected.GetGeneration() )
    {
        error = "The header of the carried index is of another pack or generation than the result";
        return false;
    }

    // every row of the signed root against the section it names
    const UInt32 rowCount = CGupPackFormat::ReadU32( r + 20 );
    if ( rowCount > (UInt32) CGupPackFormat::MaxSectionCount || rootSize != fixedSize + (UInt64) rowCount * CGupPackFormat::SignedRootRowSize )
    {
        error = "The signed root of the carried index has a size that does not fit its rows";
        return false;
    }
    const UInt8* rows = r + fixedSize;
    for ( UInt32 i = 0; i < rowCount; ++i )
    {
        const UInt8* row = rows + (size_t) i * CGupPackFormat::SignedRootRowSize;
        const SGupPackSectionEntry* section = Find( CGupPackFormat::ReadU32( row ) );
        if ( GUCEF_NULL == section )
        {
            error = "The signed root of the carried index names a section that the index does not have";
            return false;
        }
        if ( CGupPackFormat::ReadU64( row + 16 ) != section->storedSize || CGupPackFormat::ReadU32( row + 8 ) != section->recordSize || CGupPackFormat::ReadU32( row + 12 ) != section->recordCount )
        {
            error = "A section of the carried index does not agree with the signed root";
            return false;
        }
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( blob + section->offset, (UInt32) section->storedSize, digest );
        if ( !CORE::CSha256::ConstantTimeEquals( digest, row + 40, 32 ) )
        {
            error = "A section of the carried index does not match its digest in the signed root";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackResultIndex::GetHeaderBytes( void ) const
{GUCEF_TRACE;

    return static_cast< const UInt8* >( m_blob.GetConstBufferPtr() ) + 4;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackResultIndex::GetHeaderSize( void ) const
{GUCEF_TRACE;

    return m_headerSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackResultIndex::GetSectionCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sections.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackSectionEntry&
CGupPackResultIndex::GetSection( UInt32 index ) const
{GUCEF_TRACE;

    return m_sections[ index ];
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackResultIndex::GetSectionBytes( UInt32 index ) const
{GUCEF_TRACE;

    return static_cast< const UInt8* >( m_blob.GetConstBufferPtr() ) + m_sections[ index ].offset;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
