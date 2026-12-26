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

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDECODER_H
#include "gucefGUPPACK_CGupPackDecoder.h"
#define GUCEF_GUPPACK_CGUPPACKDECODER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDECODER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackDeltaReader.h"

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

struct SInterval
{
    UInt64 start;
    UInt64 end;
};

bool
IntervalLess( const SInterval& a, const SInterval& b )
{
    return a.start < b.start;
}

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaReader::CGupPackDeltaReader( void )
    : m_source()
    , m_sourceLock()
    , m_sourceSize( 0 )
    , m_status( STATUS_NOT_LOADED )
    , m_errorMessage()
    , m_policy()
    , m_havePolicy( false )
    , m_formatMajor( 0 )
    , m_formatMinor( 0 )
    , m_compat( 0 )
    , m_incompat( 0 )
    , m_baseGeneration( 0 )
    , m_resultGeneration( 0 )
    , m_sectionTableOffset( 0 )
    , m_sectionCount( 0 )
    , m_sectionEntrySize( 0 )
    , m_dataOffset( 0 )
    , m_dataSize( 0 )
    , m_sections()
    , m_signed( false )
    , m_verified( false )
    , m_channel( 0 )
    , m_claimedProfile( 0 )
    , m_rootRows()
    , m_keys()
    , m_keysValid( false )
    , m_keyGeneration( 0 )
    , m_haveKey( false )
    , m_cipherTypeName()
    , m_baseVersion()
    , m_resultVersion()
    , m_creatorTool()
    , m_nominalBlockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 )
    , m_cdcMin( 0 )
    , m_cdcMax( 0 )
    , m_chunkingContentDefined( false )
    , m_archiveTypes()
    , m_codecs()
    , m_entries()
    , m_blockRefs()
    , m_newBlocks()
{GUCEF_TRACE;

    memset( m_packId, 0, sizeof( m_packId ) );
    memset( m_titleId, 0, sizeof( m_titleId ) );
    memset( m_rootDigest, 0, sizeof( m_rootDigest ) );
    memset( m_keyId, 0, sizeof( m_keyId ) );
    memset( m_contentDomainId, 0, sizeof( m_contentDomainId ) );
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaReader::~CGupPackDeltaReader()
{GUCEF_TRACE;

    m_keys.Wipe();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::Fail( EStatus status, const CORE::CString& message )
{GUCEF_TRACE;

    m_status = status;
    m_errorMessage = message;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackDeltaReader: The delta pack cannot be loaded: " << message );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ReadAt( UInt64 offset, void* dest, UInt32 size ) const
{GUCEF_TRACE;

    if ( size == 0 )
        return true;
    if ( offset > m_sourceSize || size > m_sourceSize - offset )
        return false;
    MT::CScopeMutex lock( m_sourceLock );
    if ( 0 != m_source->Setpos( offset ) )
        return false;
    UInt8* bytes = static_cast< UInt8* >( dest );
    UInt32 total = 0;
    while ( total < size )
    {
        const UInt32 got = m_source->Read( bytes + total, 1, size - total );
        if ( got == 0 )
            return false;
        total += got;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaReader::EStatus
CGupPackDeltaReader::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaReader::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_errorMessage;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaReader::GetSourceSize( void ) const
{GUCEF_TRACE;

    return m_sourceSize;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::LoadFromFile( const TGupPackFileAccessPtr& fileAccess, const CORE::CString& path, const CGupPackTrustPolicy* policy )
{GUCEF_TRACE;

    TGupPackFileAccessPtr access = fileAccess.IsNULL() ? CGupPackNativeFileAccess::Make() : fileAccess;
    CORE::IOAccessPtr file = access->OpenForRead( path );
    if ( file.IsNULL() )
        return Fail( STATUS_IO_ERROR, "The delta pack cannot be opened: " + path );
    return Load( file, policy );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::Load( CORE::IOAccessPtr source, const CGupPackTrustPolicy* policy )
{GUCEF_TRACE;

    m_status = STATUS_NOT_LOADED;
    m_errorMessage.Clear();
    m_source = source;
    m_havePolicy = GUCEF_NULL != policy;
    if ( m_havePolicy )
        m_policy = *policy;
    if ( m_source.IsNULL() || !m_source->IsReadable() )
        return Fail( STATUS_IO_ERROR, "The delta pack has no readable source" );
    m_sourceSize = m_source->GetSize();

    if ( !LoadHeader() )
        return false;
    m_signed = 0 != ( m_compat & CGupPackFormat::Bit( CGupPackDeltaFormat::CompatSigned ) );
    if ( !LoadSectionTable() )
        return false;
    if ( m_signed && !VerifySignedRoot() )
        return false;
    if ( !ParseTables() )
        return false;
    if ( !CheckProfile() )
        return false;
    if ( !m_signed && !CheckIdentity() )
        return false;

    m_status = STATUS_OK;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::LoadHeader( void )
{GUCEF_TRACE;

    UInt8 h[ CGupPackDeltaFormat::HeaderSize ];
    if ( m_sourceSize < sizeof( h ) || !ReadAt( 0, h, sizeof( h ) ) )
        return Fail( STATUS_NOT_A_DELTA, "The source is too small to be a delta pack" );
    if ( 0 != memcmp( h, CGupPackDeltaFormat::Magic(), 8 ) )
        return Fail( STATUS_NOT_A_DELTA, "The source is not a delta pack: the magic does not match" );
    if ( CGupPackFormat::ReadU32( h + 16 ) != (UInt32) CGupPackFormat::EndianCheck )
        return Fail( STATUS_NOT_A_DELTA, "The delta pack has another byte order" );

    m_formatMajor = CGupPackFormat::ReadU16( h + 8 );
    m_formatMinor = CGupPackFormat::ReadU16( h + 10 );
    if ( m_formatMajor > (UInt16) CGupPackDeltaFormat::FormatMajor )
        return Fail( STATUS_UNSUPPORTED, "The delta pack has a newer format version than this reader implements" );
    const UInt32 headerSize = CGupPackFormat::ReadU32( h + 12 );
    if ( headerSize != (UInt32) CGupPackDeltaFormat::HeaderSize )
        return Fail( STATUS_DAMAGED, "The header of the delta pack has an unexpected size" );
    UInt8 copy[ CGupPackDeltaFormat::HeaderSize ];
    memcpy( copy, h, sizeof( copy ) );
    CGupPackFormat::WriteU32( copy + 20, 0 );
    if ( CGupPackFormat::Crc32( copy, sizeof( copy ) ) != CGupPackFormat::ReadU32( h + 20 ) )
        return Fail( STATUS_DAMAGED, "The header of the delta pack is damaged: its checksum does not match" );

    m_compat = CGupPackFormat::ReadU64( h + 24 );
    m_incompat = CGupPackFormat::ReadU64( h + 32 );
    const UInt64 knownIncompat = CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatProtectedSections ) |
                                 CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatEncryptedBlocks )   |
                                 CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatVariableBlocks );
    if ( 0 != ( m_incompat & ~knownIncompat ) )
        return Fail( STATUS_UNSUPPORTED, "The delta pack uses a feature that this reader does not implement" );

    memcpy( m_packId, h + 40, 16 );
    memcpy( m_titleId, h + 56, 16 );
    m_baseGeneration = CGupPackFormat::ReadU64( h + 72 );
    m_resultGeneration = CGupPackFormat::ReadU64( h + 80 );
    m_sectionTableOffset = CGupPackFormat::ReadU64( h + 88 );
    m_sectionCount = CGupPackFormat::ReadU32( h + 96 );
    m_sectionEntrySize = CGupPackFormat::ReadU32( h + 100 );
    m_dataOffset = CGupPackFormat::ReadU64( h + 104 );
    m_dataSize = CGupPackFormat::ReadU64( h + 112 );
    if ( m_sectionCount == 0 || m_sectionCount > (UInt32) CGupPackDeltaFormat::MaxSectionCount )
        return Fail( STATUS_DAMAGED, "The delta pack has an invalid number of sections" );
    if ( m_sectionEntrySize < (UInt32) CGupPackFormat::SectionEntryMinSize || m_sectionEntrySize > (UInt32) CGupPackFormat::SectionEntryMaxSize )
        return Fail( STATUS_DAMAGED, "The section table of the delta pack has an invalid entry size" );
    if ( m_dataOffset < (UInt64) CGupPackDeltaFormat::HeaderSize || m_dataOffset > m_sourceSize || m_dataSize > m_sourceSize - m_dataOffset )
        return Fail( STATUS_DAMAGED, "The data region of the delta pack lies outside of the file" );
    return true;
}

/*-------------------------------------------------------------------------*/

const SGupPackSectionEntry*
CGupPackDeltaReader::FindSection( UInt32 typeId ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_sections.size(); ++i )
        if ( m_sections[ i ].typeId == typeId )
            return &m_sections[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::LoadSectionTable( void )
{GUCEF_TRACE;

    const UInt64 tableSize = (UInt64) m_sectionCount * m_sectionEntrySize;
    if ( m_sectionTableOffset > m_sourceSize || tableSize > m_sourceSize - m_sectionTableOffset )
        return Fail( STATUS_DAMAGED, "The section table of the delta pack lies outside of the file" );
    CORE::CDynamicBuffer table( (UInt32) tableSize, true );
    table.SetDataSize( (UInt32) tableSize );
    if ( !ReadAt( m_sectionTableOffset, table.GetBufferPtr(), (UInt32) tableSize ) )
        return Fail( STATUS_IO_ERROR, "The section table of the delta pack cannot be read" );

    GUCEF::vector< SInterval > intervals;
    SInterval header = { 0, (UInt64) CGupPackDeltaFormat::HeaderSize };
    intervals.push_back( header );
    SInterval region = { m_dataOffset, m_dataOffset + m_dataSize };
    intervals.push_back( region );
    SInterval tableInterval = { m_sectionTableOffset, m_sectionTableOffset + tableSize };
    intervals.push_back( tableInterval );

    const UInt8* t = static_cast< const UInt8* >( table.GetConstBufferPtr() );
    for ( UInt32 i = 0; i < m_sectionCount; ++i )
    {
        const UInt8* e = t + (size_t) i * m_sectionEntrySize;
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

        const bool known = s.typeId >= (UInt32) CGupPackDeltaFormat::SectionTypeRoot && s.typeId <= (UInt32) CGupPackDeltaFormat::SectionTypeResultIndex;
        const bool critical = 0 != ( s.flags & CGupPackFormat::SectionFlagCritical );
        if ( !known )
        {
            if ( critical )
                return Fail( STATUS_UNSUPPORTED, "The delta pack has a critical section of a type that this reader does not know" );
            continue;       // skipped; it cannot be part of the signed root, a signed delta is checked against its rows
        }
        if ( 0 != ( s.flags & ~( CGupPackFormat::SectionFlagCritical | CGupPackFormat::SectionFlagSigned | CGupPackFormat::SectionFlagProtected ) ) )
            return Fail( STATUS_DAMAGED, "A section of the delta pack has flags that are not defined" );
        if ( FindSection( s.typeId ) != GUCEF_NULL )
            return Fail( STATUS_DAMAGED, "The delta pack has two sections of the same type" );
        if ( s.offset > m_sourceSize || s.storedSize > m_sourceSize - s.offset )
            return Fail( STATUS_DAMAGED, "A section of the delta pack lies outside of the file" );
        if ( s.plainSize > (UInt64) CGupPackDeltaFormat::MaxResultIndexSize )
            return Fail( STATUS_LIMIT, "A section of the delta pack is larger than the limit" );
        const bool isProtected = 0 != ( s.flags & CGupPackFormat::SectionFlagProtected );
        if ( isProtected != ( s.cipherIdx != CGupPackFormat::NoIndex16 ) )
            return Fail( STATUS_DAMAGED, "A section of the delta pack has a protected flag that does not agree with its cipher" );
        if ( s.codecIdx != CGupPackFormat::NoIndex16 )
            return Fail( STATUS_DAMAGED, "A section of the delta pack is compressed, which the format does not define" );
        if ( s.recordSize > 0 && s.plainSize != (UInt64) s.recordSize * s.recordCount && !isProtected )
            return Fail( STATUS_DAMAGED, "A table of the delta pack has a size that does not fit its records" );
        if ( s.storedSize > 0 )
        {
            SInterval interval = { s.offset, s.offset + s.storedSize };
            intervals.push_back( interval );
        }
        m_sections.push_back( s );
    }

    std::sort( intervals.begin(), intervals.end(), IntervalLess );
    for ( size_t i = 1; i < intervals.size(); ++i )
        if ( intervals[ i ].start < intervals[ i - 1 ].end && intervals[ i ].end > intervals[ i ].start && intervals[ i - 1 ].end > intervals[ i - 1 ].start )
            return Fail( STATUS_DAMAGED, "Two parts of the delta pack overlap" );

    static const UInt32 required[] = { CGupPackDeltaFormat::SectionTypeManifest, CGupPackDeltaFormat::SectionTypeStringTable, CGupPackDeltaFormat::SectionTypeCodecTable,
                                       CGupPackDeltaFormat::SectionTypeCipherTable, CGupPackDeltaFormat::SectionTypeKeyTable, CGupPackDeltaFormat::SectionTypeEntryTable,
                                       CGupPackDeltaFormat::SectionTypeBlockRefTable, CGupPackDeltaFormat::SectionTypeNewBlockTable, CGupPackDeltaFormat::SectionTypeNameTable,
                                       CGupPackDeltaFormat::SectionTypeEntryExtensions };
    for ( size_t i = 0; i < sizeof( required ) / sizeof( required[ 0 ] ); ++i )
        if ( FindSection( required[ i ] ) == GUCEF_NULL )
            return Fail( STATUS_DAMAGED, "The delta pack lacks a section that every delta pack has" );
    if ( ( FindSection( CGupPackDeltaFormat::SectionTypeResultIndex ) != GUCEF_NULL ) != ( 0 != ( m_compat & CGupPackFormat::Bit( CGupPackDeltaFormat::CompatResultIndex ) ) ) )
        return Fail( STATUS_DAMAGED, "The result index feature bit and the sections of the delta pack do not agree" );
    if ( m_signed != ( FindSection( CGupPackDeltaFormat::SectionTypeRoot ) != GUCEF_NULL && FindSection( CGupPackDeltaFormat::SectionTypeSignatureTable ) != GUCEF_NULL ) )
        return Fail( STATUS_DAMAGED, "The signed feature bit and the signed root of the delta pack do not agree" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::CheckIdentity( void )
{GUCEF_TRACE;

    if ( !m_havePolicy )
        return true;
    if ( !m_policy.IsTitleAllowed( m_titleId ) )
        return Fail( STATUS_REFUSED, "The delta pack is of a title that the policy does not accept" );
    if ( !m_policy.IsPackAllowed( m_packId ) )
        return Fail( STATUS_REFUSED, "The delta pack is not of one of the packs that the policy accepts" );
    if ( m_resultGeneration < m_policy.GetMinimumGeneration() )
        return Fail( STATUS_REFUSED, "The generation that the delta pack makes is older than the policy accepts" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::VerifySignedRoot( void )
{GUCEF_TRACE;

    // a delta that is signed needs something to check the signature against
    if ( !m_havePolicy || m_policy.GetTrustAnchorCount() == 0 )
    {
        if ( m_havePolicy && m_policy.GetAcceptUnverified() )
            return CheckIdentity();                // for development: the delta is used as it is, and it is not verified
        return Fail( STATUS_REFUSED, "The delta pack is signed and the policy has no trust anchor to check the signature against" );
    }

    const SGupPackSectionEntry* rootSection = FindSection( CGupPackDeltaFormat::SectionTypeRoot );
    const SGupPackSectionEntry* sigSection = FindSection( CGupPackDeltaFormat::SectionTypeSignatureTable );
    if ( rootSection->storedSize > 1024 * 1024 || sigSection->storedSize > 1024 * 1024 )
        return Fail( STATUS_LIMIT, "The signed root or the signature table of the delta pack is too large" );
    CORE::CDynamicBuffer root( (UInt32) rootSection->storedSize, true );
    root.SetDataSize( (UInt32) rootSection->storedSize );
    CORE::CDynamicBuffer signatures( (UInt32) sigSection->storedSize, true );
    signatures.SetDataSize( (UInt32) sigSection->storedSize );
    if ( !ReadAt( rootSection->offset, root.GetBufferPtr(), (UInt32) rootSection->storedSize ) ||
         !ReadAt( sigSection->offset, signatures.GetBufferPtr(), (UInt32) sigSection->storedSize ) )
        return Fail( STATUS_IO_ERROR, "The signed root of the delta pack cannot be read" );

    const UInt8* r = static_cast< const UInt8* >( root.GetConstBufferPtr() );
    if ( root.GetDataSize() < (UInt32) CGupPackDeltaFormat::RootFixedSize )
        return Fail( STATUS_DAMAGED, "The signed root of the delta pack is too small" );
    if ( sigSection->recordSize < (UInt32) CGupPackFormat::SignatureRecordSize || sigSection->recordCount == 0 || sigSection->recordCount > 8 )
        return Fail( STATUS_DAMAGED, "The signature table of the delta pack is not valid" );

    // the signature is checked before anything else of the root is believed. The channel only chooses which anchors are tried
    const UInt32 claimedChannel = CGupPackFormat::ReadU32( r + 96 );
    UInt8 rootDigest[ 32 ];
    CORE::CSha256::Hash( root.GetConstBufferPtr(), root.GetDataSize(), rootDigest );
    UInt8 signatureInput[ 64 ];
    const UInt32 signatureInputSize = CGupPackDeltaFormat::MakeSignatureInput( rootDigest, signatureInput );
    const UInt8* records = static_cast< const UInt8* >( signatures.GetConstBufferPtr() );
    bool verified = false;
    for ( UInt32 rec = 0; rec < sigSection->recordCount && !verified; ++rec )
    {
        const UInt8* record = records + (size_t) rec * sigSection->recordSize;
        if ( CGupPackFormat::ReadU16( record ) != 1 )
            continue;
        for ( UInt32 a = 0; a < m_policy.GetTrustAnchorCount() && !verified; ++a )
        {
            UInt8 anchorKey[ 32 ];
            UInt32 anchorChannel = 0;
            m_policy.GetTrustAnchor( a, anchorKey, anchorChannel );
            if ( anchorChannel != CGupPackTrustPolicy::AnyChannel && anchorChannel != claimedChannel )
                continue;
            if ( CGupPackCrypto::Verify( anchorKey, signatureInput, signatureInputSize, record + 40 ) )
                verified = true;
        }
    }
    if ( !verified )
        return Fail( STATUS_REFUSED, "No signature of the delta pack verifies against a trust anchor of the policy" );

    // now the root can be read, and it has to agree with the header
    if ( 0 != memcmp( r, CGupPackDeltaFormat::RootLabel(), 16 ) || CGupPackFormat::ReadU32( r + 16 ) != 1 )
        return Fail( STATUS_UNSUPPORTED, "The signed root of the delta pack has an unknown version" );
    const UInt32 rowCount = CGupPackFormat::ReadU32( r + 20 );
    if ( rowCount > (UInt32) CGupPackDeltaFormat::MaxSectionCount ||
         root.GetDataSize() != (UInt64) CGupPackDeltaFormat::RootFixedSize + (UInt64) rowCount * CGupPackFormat::SignedRootRowSize )
        return Fail( STATUS_DAMAGED, "The signed root of the delta pack has a size that does not fit its rows" );
    if ( CGupPackFormat::ReadU16( r + 24 ) != m_formatMajor || CGupPackFormat::ReadU16( r + 26 ) != m_formatMinor ||
         CGupPackFormat::ReadU32( r + 28 ) != (UInt32) CGupPackDeltaFormat::HeaderSize ||
         CGupPackFormat::ReadU64( r + 32 ) != m_compat || CGupPackFormat::ReadU64( r + 40 ) != m_incompat ||
         0 != memcmp( r + 48, m_packId, 16 ) || 0 != memcmp( r + 64, m_titleId, 16 ) ||
         CGupPackFormat::ReadU64( r + 80 ) != m_baseGeneration || CGupPackFormat::ReadU64( r + 88 ) != m_resultGeneration )
        return Fail( STATUS_DAMAGED, "The header of the delta pack does not agree with its signed root" );

    m_channel = claimedChannel;
    m_claimedProfile = CGupPackFormat::ReadU32( r + 100 );
    memcpy( m_rootDigest, rootDigest, 32 );

    // what the policy says about this delta: the pack that it makes has to be one that it accepts
    if ( !CheckIdentity() )
        return false;

    // the rows: one for every section but the root and the signatures, equal to the section table entry
    const UInt8* rows = r + CGupPackDeltaFormat::RootFixedSize;
    UInt32 previousType = 0;
    m_rootRows.clear();
    for ( UInt32 i = 0; i < rowCount; ++i )
    {
        const UInt8* row = rows + (size_t) i * CGupPackFormat::SignedRootRowSize;
        SRootRow rootRow;
        rootRow.typeId = CGupPackFormat::ReadU32( row );
        if ( rootRow.typeId <= (UInt32) CGupPackDeltaFormat::SectionTypeSignatureTable || rootRow.typeId > (UInt32) CGupPackDeltaFormat::SectionTypeResultIndex ||
             ( i > 0 && rootRow.typeId <= previousType ) )
            return Fail( STATUS_DAMAGED, "The rows of the signed root of the delta pack are not sorted, unique and of signed sections" );
        previousType = rootRow.typeId;
        const SGupPackSectionEntry* section = FindSection( rootRow.typeId );
        if ( GUCEF_NULL == section )
            return Fail( STATUS_DAMAGED, "The signed root of the delta pack has a row for a section that it does not have" );
        if ( CGupPackFormat::ReadU16( row + 4 ) != section->sectionVersion || CGupPackFormat::ReadU16( row + 6 ) != section->flags ||
             CGupPackFormat::ReadU32( row + 8 ) != section->recordSize || CGupPackFormat::ReadU32( row + 12 ) != section->recordCount ||
             CGupPackFormat::ReadU64( row + 16 ) != section->storedSize || CGupPackFormat::ReadU64( row + 24 ) != section->plainSize ||
             CGupPackFormat::ReadU16( row + 32 ) != section->codecIdx || CGupPackFormat::ReadU16( row + 34 ) != section->cipherIdx ||
             CGupPackFormat::ReadU16( row + 36 ) != section->keyIdx )
            return Fail( STATUS_DAMAGED, "The section table of the delta pack does not agree with its signed root" );
        memcpy( rootRow.digest, row + 40, 32 );
        m_rootRows.push_back( rootRow );
    }
    for ( size_t i = 0; i < m_sections.size(); ++i )
    {
        const UInt32 typeId = m_sections[ i ].typeId;
        if ( typeId == (UInt32) CGupPackDeltaFormat::SectionTypeRoot || typeId == (UInt32) CGupPackDeltaFormat::SectionTypeSignatureTable )
            continue;
        bool hasRow = false;
        for ( size_t k = 0; k < m_rootRows.size(); ++k )
            if ( m_rootRows[ k ].typeId == typeId )
                hasRow = true;
        if ( !hasRow )
            return Fail( STATUS_DAMAGED, "The delta pack has a signed section that its signed root does not name" );
    }

    m_verified = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::LoadSection( UInt32 typeId, bool required, CORE::CDynamicBuffer& data, bool& present )
{GUCEF_TRACE;

    data.Clear( true );
    present = false;
    const SGupPackSectionEntry* section = FindSection( typeId );
    if ( GUCEF_NULL == section )
        return !required || Fail( STATUS_DAMAGED, "A section of the delta pack is missing" );
    present = true;

    // the stored bytes are copied into memory of ours before anything looks at them
    CORE::CDynamicBuffer stored( (UInt32) section->storedSize, true );
    stored.SetDataSize( (UInt32) section->storedSize );
    if ( section->storedSize > 0 && !ReadAt( section->offset, stored.GetBufferPtr(), (UInt32) section->storedSize ) )
        return Fail( STATUS_IO_ERROR, "A section of the delta pack cannot be read" );

    if ( m_verified && typeId != (UInt32) CGupPackDeltaFormat::SectionTypeRoot && typeId != (UInt32) CGupPackDeltaFormat::SectionTypeSignatureTable )
    {
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( stored.GetConstBufferPtr(), stored.GetDataSize(), digest );
        for ( size_t i = 0; i < m_rootRows.size(); ++i )
            if ( m_rootRows[ i ].typeId == typeId && !CORE::CSha256::ConstantTimeEquals( digest, m_rootRows[ i ].digest, 32 ) )
                return Fail( STATUS_DAMAGED, "A section of the delta pack does not match its digest in the signed root" );
    }

    if ( 0 != ( section->flags & CGupPackFormat::SectionFlagProtected ) )
    {
        if ( !m_keysValid )
            return Fail( STATUS_REFUSED, "A section of the delta pack is protected and there is no key for it" );
        CORE::CDynamicBuffer aad( true );
        CGupPackCrypto::MakeSectionAad( aad, m_keys, m_packId, m_resultGeneration, typeId, section->sectionVersion, section->recordSize );
        if ( !CGupPackCrypto::Open( m_keys.sectionKey, aad.GetConstBufferPtr(), aad.GetDataSize(), stored.GetConstBufferPtr(), stored.GetDataSize(), data ) )
            return Fail( STATUS_REFUSED, "A protected section of the delta pack does not open: wrong key or damaged" );
        if ( data.GetDataSize() != section->plainSize )
            return Fail( STATUS_DAMAGED, "A protected section of the delta pack has another size than it says" );
    }
    else
    {
        if ( stored.GetDataSize() != section->plainSize )
            return Fail( STATUS_DAMAGED, "A section of the delta pack has another size than it says" );
        data = stored;
    }
    if ( section->recordSize > 0 && data.GetDataSize() != (UInt64) section->recordSize * section->recordCount )
        return Fail( STATUS_DAMAGED, "A table of the delta pack has a size that does not fit its records" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::GetString( const CORE::CDynamicBuffer& strings, UInt32 offset, CORE::CString& value ) const
{GUCEF_TRACE;

    const UInt32 size = strings.GetDataSize();
    if ( offset > size || size - offset < 2 )
        return false;
    const UInt8* p = static_cast< const UInt8* >( strings.GetConstBufferPtr() ) + offset;
    const UInt32 length = CGupPackFormat::ReadU16( p );
    if ( length > size - offset - 2 )
        return false;
    value = CORE::CString( reinterpret_cast< const char* >( p + 2 ), length );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ParseParams( const CORE::CDynamicBuffer& strings, UInt32 offset, UInt32 size, CORE::CString::StringMap& params ) const
{GUCEF_TRACE;

    params.clear();
    if ( offset == CGupPackFormat::NoOffset32 )
        return size == 0;
    const UInt32 total = strings.GetDataSize();
    if ( offset > total || size > total - offset || size < 4 )
        return false;
    const UInt8* p = static_cast< const UInt8* >( strings.GetConstBufferPtr() ) + offset;
    const UInt32 count = CGupPackFormat::ReadU32( p );
    if ( count > 64 || (UInt64) count * 6 > size )
        return false;
    UInt32 pos = 4;
    for ( UInt32 i = 0; i < count; ++i )
    {
        if ( size - pos < 2 )
            return false;
        const UInt32 keyLength = CGupPackFormat::ReadU16( p + pos );
        pos += 2;
        if ( keyLength > size - pos || size - pos - keyLength < 4 )
            return false;
        const CORE::CString key( reinterpret_cast< const char* >( p + pos ), keyLength );
        pos += keyLength;
        const UInt32 valueLength = CGupPackFormat::ReadU32( p + pos );
        pos += 4;
        if ( valueLength > size - pos )
            return false;
        params[ key ] = CORE::CString( reinterpret_cast< const char* >( p + pos ), valueLength );
        pos += valueLength;
    }
    return pos == size;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ParseManifest( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    const UInt32 size = data.GetDataSize();
    UInt32 pos = 0;
    bool haveHash = false;
    for ( ;; )
    {
        UInt16 type = 0, flags = 0;
        const UInt8* value = GUCEF_NULL;
        UInt32 length = 0;
        const int result = CGupPackFormat::NextTlv( p, size, pos, type, flags, value, length );
        if ( result < 0 )
            return Fail( STATUS_DAMAGED, "The manifest of the delta pack is not a valid TLV list" );
        if ( result == 0 )
            break;
        const bool critical = 0 != ( flags & 1 );
        switch ( type )
        {
            case CGupPackFormat::ManifestCreatorTool:
                m_creatorTool = CORE::CString( reinterpret_cast< const char* >( value ), length );
                break;
            case CGupPackFormat::ManifestChunkingMode:
                if ( !critical || length != 1 || value[ 0 ] > 1 )
                    return Fail( STATUS_DAMAGED, "The chunking mode item of the manifest of the delta pack is not valid" );
                m_chunkingContentDefined = value[ 0 ] == 1;
                break;
            case CGupPackFormat::ManifestNominalBlockSizeLog2:
                if ( length != 1 || value[ 0 ] < 14 || value[ 0 ] > 20 )
                    return Fail( STATUS_DAMAGED, "The nominal block size item of the manifest of the delta pack is not valid" );
                m_nominalBlockSizeLog2 = value[ 0 ];
                break;
            case CGupPackFormat::ManifestCdcSizes:
                if ( length != 12 )
                    return Fail( STATUS_DAMAGED, "The chunk size item of the manifest of the delta pack is not valid" );
                m_cdcMin = CGupPackFormat::ReadU32( value );
                m_cdcMax = CGupPackFormat::ReadU32( value + 8 );
                if ( m_cdcMin == 0 || m_cdcMin > m_cdcMax || m_cdcMax > (UInt32) CGupPackFormat::MaxBlockPlainSize )
                    return Fail( STATUS_DAMAGED, "The chunk sizes of the manifest of the delta pack are not valid" );
                break;
            case CGupPackFormat::ManifestHashAlgorithm:
                if ( !critical || length != 6 || 0 != memcmp( value, "sha256", 6 ) )
                    return Fail( STATUS_UNSUPPORTED, "The hash algorithm of the delta pack is not sha256" );
                haveHash = true;
                break;
            case CGupPackDeltaFormat::ManifestBaseVersion:
            case CGupPackDeltaFormat::ManifestResultVersion:
            {
                const UInt32 kind = length == 36 ? CGupPackFormat::ReadU32( value ) : 0;
                if ( !critical || length != 36 || kind < (UInt32) GUPPACK_VERSION_SIGNED_ROOT || kind > (UInt32) GUPPACK_VERSION_CONTENT_CATALOG )
                    return Fail( STATUS_DAMAGED, "A version item of the manifest of the delta pack is not valid" );
                CGupPackVersionId& version = type == CGupPackDeltaFormat::ManifestBaseVersion ? m_baseVersion : m_resultVersion;
                version.SetPackId( m_packId );
                version.SetTitleId( m_titleId );
                version.SetGeneration( type == CGupPackDeltaFormat::ManifestBaseVersion ? m_baseGeneration : m_resultGeneration );
                version.SetKind( (EGupPackVersionKind) kind );
                version.SetDigest( value + 4 );
                break;
            }
            case CGupPackFormat::ManifestArchiveType:
                if ( !critical || length == 0 || length > 64 )
                    return Fail( STATUS_DAMAGED, "An archive type item of the manifest of the delta pack is not valid" );
                m_archiveTypes.push_back( CORE::CString( reinterpret_cast< const char* >( value ), length ) );
                break;
            default:
                if ( critical )
                    return Fail( STATUS_UNSUPPORTED, "The manifest of the delta pack has a critical item that this reader does not know" );
                break;
        }
    }
    if ( !haveHash )
        return Fail( STATUS_DAMAGED, "The manifest of the delta pack does not name the hash algorithm" );
    if ( !m_baseVersion.IsKnown() || !m_resultVersion.IsKnown() )
        return Fail( STATUS_DAMAGED, "The manifest of the delta pack does not name the base and the result" );
    if ( m_chunkingContentDefined != ( 0 != ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatVariableBlocks ) ) ) )
        return Fail( STATUS_DAMAGED, "The chunking mode of the manifest and the variable blocks feature bit of the delta pack do not agree" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ParseTables( void )
{GUCEF_TRACE;

    bool present = false;
    CORE::CDynamicBuffer strings( true ), codecs( true ), ciphers( true ), keys( true ), manifest( true );
    CORE::CDynamicBuffer entryTable( true ), blockRefs( true ), newBlocks( true ), names( true ), extensions( true );

    // the tables that are never protected come first: they say which key the rest needs
    if ( !LoadSection( CGupPackDeltaFormat::SectionTypeStringTable, true, strings, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeCodecTable, true, codecs, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeCipherTable, true, ciphers, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeKeyTable, true, keys, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeManifest, true, manifest, present ) )
        return false;
    if ( !ParseManifest( manifest ) )
        return false;

    // the codec rows
    const SGupPackSectionEntry* codecSection = FindSection( CGupPackDeltaFormat::SectionTypeCodecTable );
    if ( codecSection->recordSize < (UInt32) CGupPackFormat::CodecRecordSize || codecSection->recordCount > 4096 )
        return Fail( STATUS_DAMAGED, "The codec table of the delta pack is not valid" );
    for ( UInt32 i = 0; i < codecSection->recordCount; ++i )
    {
        const UInt8* r = static_cast< const UInt8* >( codecs.GetConstBufferPtr() ) + (size_t) i * codecSection->recordSize;
        SCodec codec;
        memset( codec.paramsDigest, 0, sizeof( codec.paramsDigest ) );
        if ( !GetString( strings, CGupPackFormat::ReadU32( r ), codec.family ) || !GetString( strings, CGupPackFormat::ReadU32( r + 4 ), codec.type ) ||
             !ParseParams( strings, CGupPackFormat::ReadU32( r + 8 ), CGupPackFormat::ReadU32( r + 12 ), codec.params ) )
            return Fail( STATUS_DAMAGED, "A row of the codec table of the delta pack does not parse" );
        if ( CGupPackFormat::ReadU32( r + 8 ) != CGupPackFormat::NoOffset32 )
            CORE::CSha256::Hash( static_cast< const UInt8* >( strings.GetConstBufferPtr() ) + CGupPackFormat::ReadU32( r + 8 ), CGupPackFormat::ReadU32( r + 12 ), codec.paramsDigest );
        if ( codec.family != CORE::CoreCodecTypes::CompressionCodec )
            return Fail( STATUS_DAMAGED, "A row of the codec table of the delta pack is not a compression codec" );
        m_codecs.push_back( codec );
    }

    // the cipher and the key
    const SGupPackSectionEntry* cipherSection = FindSection( CGupPackDeltaFormat::SectionTypeCipherTable );
    const SGupPackSectionEntry* keySection = FindSection( CGupPackDeltaFormat::SectionTypeKeyTable );
    if ( cipherSection->recordCount > 1 || keySection->recordCount > 1 || cipherSection->recordCount != keySection->recordCount )
        return Fail( STATUS_DAMAGED, "The delta pack has more than one key or a key without a cipher" );
    if ( cipherSection->recordCount == 1 )
    {
        if ( cipherSection->recordSize < (UInt32) CGupPackFormat::CipherRecordSize || keySection->recordSize < (UInt32) CGupPackFormat::KeyRecordSize )
            return Fail( STATUS_DAMAGED, "The cipher or key table of the delta pack is not valid" );
        const UInt8* c = static_cast< const UInt8* >( ciphers.GetConstBufferPtr() );
        CORE::CString family;
        if ( !GetString( strings, CGupPackFormat::ReadU32( c ), family ) || !GetString( strings, CGupPackFormat::ReadU32( c + 4 ), m_cipherTypeName ) ||
             family != CORE::CoreCodecTypes::EncryptionCodec )
            return Fail( STATUS_DAMAGED, "The cipher table of the delta pack does not parse" );
        const UInt8* k = static_cast< const UInt8* >( keys.GetConstBufferPtr() );
        memcpy( m_keyId, k, 16 );
        memcpy( m_contentDomainId, k + 16, 16 );
        m_keyGeneration = CGupPackFormat::ReadU32( k + 32 );
        if ( CGupPackFormat::ReadU16( k + 36 ) != 0 || CGupPackFormat::ReadU16( k + 38 ) != 0 )
            return Fail( STATUS_UNSUPPORTED, "The key of the delta pack names another cipher or is released online, which this reader does not implement" );
        m_haveKey = true;
    }

    // the key of the sections that are protected
    const bool anyProtected = 0 != ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatProtectedSections ) );
    if ( anyProtected )
    {
        if ( !m_haveKey )
            return Fail( STATUS_DAMAGED, "The delta pack has protected sections and no key" );
        IGupPackKeyProvider* provider = m_havePolicy ? m_policy.GetKeyProvider() : GUCEF_NULL;
        if ( GUCEF_NULL == provider )
            return Fail( STATUS_REFUSED, "The delta pack needs keys and the policy has no key provider" );
        UInt8 contentKey[ 32 ];
        if ( !provider->GetContentKey( m_keyId, m_contentDomainId, m_keyGeneration, contentKey ) )
            return Fail( STATUS_REFUSED, "The key provider has not got the key that the delta pack needs" );
        CORE::SecureWipe( contentKey, sizeof( contentKey ) );
        if ( !DeriveBlockKeys() )
            return Fail( STATUS_REFUSED, "The keys cannot be derived: is there a hkdf implementation?" );
    }

    // the tables of the instructions
    if ( !LoadSection( CGupPackDeltaFormat::SectionTypeEntryTable, true, entryTable, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeBlockRefTable, true, blockRefs, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeNewBlockTable, true, newBlocks, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeNameTable, true, names, present ) ||
         !LoadSection( CGupPackDeltaFormat::SectionTypeEntryExtensions, true, extensions, present ) )
        return false;

    const SGupPackSectionEntry* newSection = FindSection( CGupPackDeltaFormat::SectionTypeNewBlockTable );
    const SGupPackSectionEntry* refSection = FindSection( CGupPackDeltaFormat::SectionTypeBlockRefTable );
    const SGupPackSectionEntry* entrySection = FindSection( CGupPackDeltaFormat::SectionTypeEntryTable );
    if ( newSection->recordSize < (UInt32) CGupPackDeltaFormat::NewBlockRecordSize || refSection->recordSize < (UInt32) CGupPackDeltaFormat::BlockRefRecordSize ||
         entrySection->recordSize < (UInt32) CGupPackDeltaFormat::EntryRecordSize )
        return Fail( STATUS_DAMAGED, "A table of the delta pack has records that are smaller than the format defines" );
    if ( newSection->recordCount > (UInt32) CGupPackDeltaFormat::MaxNewBlockCount || refSection->recordCount > (UInt32) CGupPackDeltaFormat::MaxBlockRefCount ||
         entrySection->recordCount > (UInt32) CGupPackDeltaFormat::MaxEntryCount )
        return Fail( STATUS_LIMIT, "A table of the delta pack has more records than the limit" );

    m_newBlocks.reserve( newSection->recordCount );
    for ( UInt32 i = 0; i < newSection->recordCount; ++i )
    {
        const UInt8* r = static_cast< const UInt8* >( newBlocks.GetConstBufferPtr() ) + (size_t) i * newSection->recordSize;
        SGupPackDeltaNewBlock b;
        memcpy( b.blockId, r, 32 );
        b.storedSize = CGupPackFormat::ReadU32( r + 32 );
        b.plainSize = CGupPackFormat::ReadU32( r + 36 );
        b.codecIdx = CGupPackFormat::ReadU16( r + 40 );
        b.cipherIdx = CGupPackFormat::ReadU16( r + 42 );
        b.keyIdx = CGupPackFormat::ReadU16( r + 44 );
        b.dictIdx = CGupPackFormat::ReadU16( r + 46 );
        b.flags = CGupPackFormat::ReadU32( r + 48 );
        b.dataOffset = CGupPackFormat::ReadU64( r + 56 );
        if ( b.storedSize > (UInt32) CGupPackFormat::MaxBlockStoredSize || b.plainSize > (UInt32) CGupPackFormat::MaxBlockPlainSize )
            return Fail( STATUS_LIMIT, "A block of the delta pack is larger than the limit" );
        if ( b.dataOffset > m_dataSize || b.storedSize > m_dataSize - b.dataOffset )
            return Fail( STATUS_DAMAGED, "A block of the delta pack lies outside of its data region" );
        if ( b.codecIdx != CGupPackFormat::NoIndex16 && b.codecIdx >= m_codecs.size() )
            return Fail( STATUS_DAMAGED, "A block of the delta pack names a codec that does not exist" );
        if ( ( b.cipherIdx != CGupPackFormat::NoIndex16 ) != ( b.keyIdx != CGupPackFormat::NoIndex16 ) || ( b.cipherIdx != CGupPackFormat::NoIndex16 && ( b.cipherIdx != 0 || !m_haveKey ) ) )
            return Fail( STATUS_DAMAGED, "A block of the delta pack names a cipher or a key that does not exist" );
        if ( b.cipherIdx != CGupPackFormat::NoIndex16 && 0 == ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatEncryptedBlocks ) ) )
            return Fail( STATUS_DAMAGED, "A block of the delta pack is sealed and the encrypted blocks feature bit is not set" );
        m_newBlocks.push_back( b );
    }

    m_blockRefs.reserve( refSection->recordCount );
    for ( UInt32 i = 0; i < refSection->recordCount; ++i )
    {
        const UInt8* r = static_cast< const UInt8* >( blockRefs.GetConstBufferPtr() ) + (size_t) i * refSection->recordSize;
        SGupPackDeltaBlockRef b;
        memcpy( b.blockId, r, 32 );
        b.plainSize = CGupPackFormat::ReadU32( r + 32 );
        b.flags = CGupPackFormat::ReadU32( r + 36 );
        b.index = CGupPackFormat::ReadU32( r + 40 );
        if ( 0 != ( b.flags & ~(UInt32) CGupPackDeltaFormat::BlockRefNew ) || b.plainSize > (UInt32) CGupPackFormat::MaxBlockPlainSize )
            return Fail( STATUS_DAMAGED, "A block reference of the delta pack is not valid" );
        if ( 0 != ( b.flags & CGupPackDeltaFormat::BlockRefNew ) )
        {
            if ( b.index >= m_newBlocks.size() || 0 != memcmp( m_newBlocks[ b.index ].blockId, b.blockId, 32 ) || m_newBlocks[ b.index ].plainSize != b.plainSize )
                return Fail( STATUS_DAMAGED, "A block reference of the delta pack names a carried block that is not the one it says" );
        }
        m_blockRefs.push_back( b );
    }

    return ParseEntries( entryTable, names, extensions );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ParseEntries( const CORE::CDynamicBuffer& table, const CORE::CDynamicBuffer& names, const CORE::CDynamicBuffer& extensions )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackDeltaFormat::SectionTypeEntryTable );
    m_entries.reserve( section->recordCount );
    for ( UInt32 i = 0; i < section->recordCount; ++i )
    {
        const UInt8* r = static_cast< const UInt8* >( table.GetConstBufferPtr() ) + (size_t) i * section->recordSize;
        CGupPackDeltaEntry entry;
        CORE::CString name;
        if ( !GetString( names, CGupPackFormat::ReadU32( r ), name ) || !CGupPackFormat::IsCanonicalPath( name ) )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack has a name that is not valid" );
        if ( i > 0 && CGupPackRootVersion::ComparePaths( m_entries[ i - 1 ].GetName(), name ) >= 0 )
            return Fail( STATUS_DAMAGED, "The instructions of the delta pack are not in ascending order of their paths" );
        entry.SetName( name );

        const UInt8 op = r[ 4 ];
        if ( op < (UInt8) CGupPackDeltaFormat::OpAdd || op > (UInt8) CGupPackDeltaFormat::OpAttributes || r[ 5 ] > 1 )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack has an operation that is not defined" );
        entry.SetOperation( (CGupPackDeltaFormat::EOperation) op );
        entry.SetDirectory( r[ 5 ] == 1 );
        const UInt16 flags = CGupPackFormat::ReadU16( r + 6 );
        if ( 0 != ( flags & ~(UInt16) ( CGupPackDeltaFormat::EntryFlagExplicitDirectory | CGupPackDeltaFormat::EntryFlagHasContentDigest ) ) )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack has flags that are not defined" );
        entry.SetExplicitDirectory( 0 != ( flags & CGupPackDeltaFormat::EntryFlagExplicitDirectory ) );
        entry.SetResultEntryFlags( CGupPackFormat::ReadU32( r + 8 ) );
        entry.SetFirstBlockRef( CGupPackFormat::ReadU32( r + 12 ) );
        entry.SetBlockRefCount( CGupPackFormat::ReadU32( r + 16 ) );
        entry.SetOffsetInFirstBlock( CGupPackFormat::ReadU32( r + 20 ) );
        entry.SetResultSize( CGupPackFormat::ReadU64( r + 24 ) );
        entry.SetBaseSize( CGupPackFormat::ReadU64( r + 32 ) );
        const UInt32 extOffset = CGupPackFormat::ReadU32( r + 40 );
        const UInt32 extSize = CGupPackFormat::ReadU32( r + 44 );
        if ( extSize > 0 )
        {
            if ( extOffset > extensions.GetDataSize() || extSize > extensions.GetDataSize() - extOffset )
                return Fail( STATUS_DAMAGED, "An instruction of the delta pack has extensions outside of the extension table" );
            CORE::CDynamicBuffer ext( extSize, true );
            ext.Append( static_cast< const UInt8* >( extensions.GetConstBufferPtr() ) + extOffset, extSize );
            entry.SetExtensions( ext );
        }
        entry.SetCodecIdx( CGupPackFormat::ReadU16( r + 48 ) );
        entry.SetArchiveTypeIdx( CGupPackFormat::ReadU16( r + 50 ) );
        if ( entry.GetCodecIdx() != CGupPackFormat::NoIndex16 && entry.GetCodecIdx() >= m_codecs.size() )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack names a codec that does not exist" );
        if ( entry.GetArchiveTypeIdx() != CGupPackFormat::NoIndex16 && ( entry.GetArchiveTypeIdx() == 0 || entry.GetArchiveTypeIdx() > m_archiveTypes.size() ) )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack names an archive type that does not exist" );
        if ( 0 != ( flags & CGupPackDeltaFormat::EntryFlagHasContentDigest ) )
        {
            entry.SetHasContentDigest( true );
            entry.SetContentDigest( r + 56 );
        }

        // what each operation may hold
        const bool hasBlocks = entry.GetOperation() == CGupPackDeltaFormat::OpAdd || entry.GetOperation() == CGupPackDeltaFormat::OpChange;
        if ( ( entry.GetDirectory() && ( entry.GetOperation() == CGupPackDeltaFormat::OpChange || entry.GetOperation() == CGupPackDeltaFormat::OpAttributes ) ) ||
             ( !hasBlocks && entry.GetBlockRefCount() != 0 ) ||
             ( entry.GetDirectory() && entry.GetBlockRefCount() != 0 ) )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack holds what its operation does not allow" );
        if ( (UInt64) entry.GetFirstBlockRef() + entry.GetBlockRefCount() > m_blockRefs.size() )
            return Fail( STATUS_DAMAGED, "An instruction of the delta pack refers to block references that do not exist" );
        if ( hasBlocks && !entry.GetDirectory() && entry.GetBlockRefCount() > 0 && 0 == ( entry.GetResultEntryFlags() & CGupPackFormat::EntryFlagStreamCompressed ) )
        {
            // the blocks hold the content: all of it when there are several, and at least the entry from its offset when there is one (a block that is shared by solid entries holds more)
            UInt64 sum = 0;
            for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
                sum += m_blockRefs[ entry.GetFirstBlockRef() + b ].plainSize;
            if ( sum < (UInt64) entry.GetOffsetInFirstBlock() + entry.GetResultSize() || ( entry.GetBlockRefCount() > 1 && ( sum != entry.GetResultSize() || entry.GetOffsetInFirstBlock() != 0 ) ) )
                return Fail( STATUS_DAMAGED, "The blocks of an instruction of the delta pack do not add up to the size of the entry" );
        }
        m_entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::CheckProfile( void )
{GUCEF_TRACE;

    const UInt32 profile = m_havePolicy ? m_policy.GetRequiredProfile() : 0;
    if ( profile >= 4 )
        return Fail( STATUS_UNSUPPORTED, "Profile 4 is not supported by this reader yet" );
    if ( profile >= 1 && !m_verified )
        return Fail( STATUS_REFUSED, "The policy requires a delta pack that is signed and verified" );
    if ( profile >= 2 && !m_newBlocks.empty() )
    {
        for ( size_t i = 0; i < m_newBlocks.size(); ++i )
            if ( m_newBlocks[ i ].cipherIdx == CGupPackFormat::NoIndex16 && 0 == ( m_newBlocks[ i ].flags & CGupPackFormat::BlockFlagPassthrough ) )
                return Fail( STATUS_REFUSED, "The policy requires encrypted blocks and the delta pack has a block that is not" );
    }
    if ( profile >= 3 )
    {
        if ( 0 == ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatProtectedSections ) ) )
            return Fail( STATUS_REFUSED, "The policy requires protected sections and the delta pack has none" );
        for ( size_t i = 0; i < m_sections.size(); ++i )
        {
            const UInt32 typeId = m_sections[ i ].typeId;
            const bool mustBeProtected = typeId == (UInt32) CGupPackDeltaFormat::SectionTypeEntryTable || typeId == (UInt32) CGupPackDeltaFormat::SectionTypeNameTable ||
                                         typeId == (UInt32) CGupPackDeltaFormat::SectionTypeEntryExtensions;
            if ( mustBeProtected && 0 == ( m_sections[ i ].flags & CGupPackFormat::SectionFlagProtected ) )
                return Fail( STATUS_REFUSED, "The policy requires protected sections and a section of the delta pack is not" );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackDeltaReader::GetBaseVersion( void ) const
{GUCEF_TRACE;

    return m_baseVersion;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackDeltaReader::GetResultVersion( void ) const
{GUCEF_TRACE;

    return m_resultVersion;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaReader::EBaseCheck
CGupPackDeltaReader::CheckBase( const CGupPackVersionId& base ) const
{GUCEF_TRACE;

    if ( m_status != STATUS_OK || !base.IsKnown() )
        return BASE_UNKNOWN;
    if ( !base.IsSamePack( m_baseVersion ) )
        return BASE_UNRELATED_PACK;
    if ( base.GetGeneration() != m_baseVersion.GetGeneration() )
        return BASE_WRONG_GENERATION;
    if ( !base.IsSameVersion( m_baseVersion ) )
        return BASE_WRONG_DIGEST;
    return BASE_OK;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::CheckBase( const CGupPackVersionId& base, CORE::CString& reason ) const
{GUCEF_TRACE;

    switch ( CheckBase( base ) )
    {
        case BASE_OK:
            reason.Clear();
            return true;
        case BASE_UNKNOWN:
            reason = "The identity of the base is not known";
            break;
        case BASE_UNRELATED_PACK:
            reason = "The base is another pack than the one the delta pack applies to";
            break;
        case BASE_WRONG_GENERATION:
            reason = "The base is generation " + CORE::UInt64ToString( base.GetGeneration() ) + " and the delta pack applies to generation " + CORE::UInt64ToString( m_baseVersion.GetGeneration() );
            break;
        default:
            reason = "The base has other content than the version of generation " + CORE::UInt64ToString( m_baseVersion.GetGeneration() ) + " that the delta pack applies to";
            break;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::IsSigned( void ) const
{GUCEF_TRACE;

    return m_signed;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::IsVerified( void ) const
{GUCEF_TRACE;

    return m_verified;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::IsProtected( void ) const
{GUCEF_TRACE;

    return 0 != ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatProtectedSections ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::HasEncryptedBlocks( void ) const
{GUCEF_TRACE;

    return 0 != ( m_incompat & CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatEncryptedBlocks ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::HasVariableBlocks( void ) const
{GUCEF_TRACE;

    return m_chunkingContentDefined;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::HasResultIndex( void ) const
{GUCEF_TRACE;

    return 0 != ( m_compat & CGupPackFormat::Bit( CGupPackDeltaFormat::CompatResultIndex ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetClaimedProfile( void ) const
{GUCEF_TRACE;

    return m_claimedProfile;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaReader::GetFormatVersion( void ) const
{GUCEF_TRACE;

    return ( (UInt64) m_formatMajor << 16 ) | m_formatMinor;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::GetRootDigest( UInt8* digest32 ) const
{GUCEF_TRACE;

    if ( !m_verified )
        return false;
    memcpy( digest32, m_rootDigest, 32 );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaReader::GetCreatorTool( void ) const
{GUCEF_TRACE;

    return m_creatorTool;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetNominalBlockSizeLog2( void ) const
{GUCEF_TRACE;

    return m_nominalBlockSizeLog2;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetCdcMinSize( void ) const
{GUCEF_TRACE;

    return m_cdcMin;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetCdcMaxSize( void ) const
{GUCEF_TRACE;

    return m_cdcMax;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const CGupPackDeltaEntry&
CGupPackDeltaReader::GetEntry( UInt32 index ) const
{GUCEF_TRACE;

    return m_entries[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::FindEntry( const CORE::CString& name, UInt32& index ) const
{GUCEF_TRACE;

    size_t lo = 0, hi = m_entries.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        const int cmp = CGupPackRootVersion::ComparePaths( m_entries[ mid ].GetName(), name );
        if ( cmp == 0 )
        {
            index = (UInt32) mid;
            return true;
        }
        if ( cmp < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetBlockRefCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_blockRefs.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackDeltaBlockRef&
CGupPackDeltaReader::GetBlockRef( UInt32 index ) const
{GUCEF_TRACE;

    return m_blockRefs[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetNewBlockCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_newBlocks.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackDeltaNewBlock&
CGupPackDeltaReader::GetNewBlock( UInt32 index ) const
{GUCEF_TRACE;

    return m_newBlocks[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::DeriveBlockKeys( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_sourceLock );
    if ( m_keysValid )
        return true;
    IGupPackKeyProvider* provider = m_havePolicy ? m_policy.GetKeyProvider() : GUCEF_NULL;
    if ( !m_haveKey || GUCEF_NULL == provider )
        return false;
    UInt8 contentKey[ 32 ];
    if ( !provider->GetContentKey( m_keyId, m_contentDomainId, m_keyGeneration, contentKey ) )
        return false;
    const bool derived = CGupPackCrypto::DeriveKeys( contentKey, m_titleId, m_keyId, m_contentDomainId, m_keyGeneration, m_cipherTypeName, m_keys );
    CORE::SecureWipe( contentKey, sizeof( contentKey ) );
    m_keysValid = derived;
    return derived;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ReadNewBlockPlain( UInt32 index, CORE::CDynamicBuffer& plain )
{GUCEF_TRACE;

    CORE::CDynamicBuffer stored( true );
    if ( !ReadNewBlock( index, stored ) )
        return false;
    const SGupPackDeltaNewBlock& block = m_newBlocks[ index ];

    // a sealed block is opened with its key; the associated data is the one of the pack format, so a block is the same sealed object in a pack and in a delta
    CORE::CDynamicBuffer opened( true );
    const CORE::CDynamicBuffer* bytes = &stored;
    if ( block.cipherIdx != CGupPackFormat::NoIndex16 )
    {
        if ( !DeriveBlockKeys() )
            return false;
        UInt8 noDigest[ 32 ];
        memset( noDigest, 0, sizeof( noDigest ) );
        CORE::CString codecName;
        const UInt8* paramsDigest = noDigest;
        if ( block.codecIdx != CGupPackFormat::NoIndex16 )
        {
            codecName = GetCodecName( block.codecIdx );
            paramsDigest = m_codecs[ block.codecIdx ].paramsDigest;
        }
        CORE::CDynamicBuffer aad( true );
        CGupPackCrypto::MakeBlockAad( aad, m_keys, codecName, paramsDigest, block.dictIdx, block.plainSize, block.flags );
        if ( !CGupPackCrypto::Open( m_keys.blockKey, aad.GetConstBufferPtr(), aad.GetDataSize(), stored.GetConstBufferPtr(), stored.GetDataSize(), opened ) )
            return false;
        bytes = &opened;
    }

    if ( block.codecIdx == CGupPackFormat::NoIndex16 )
    {
        if ( bytes->GetDataSize() != block.plainSize )
            return false;
        plain = *bytes;
        return true;
    }
    CGupPackCodecDescriptor descriptor;
    descriptor.family = m_codecs[ block.codecIdx ].family;
    descriptor.type = m_codecs[ block.codecIdx ].type;
    for ( CORE::CString::StringMap::const_iterator i = m_codecs[ block.codecIdx ].params.begin(); i != m_codecs[ block.codecIdx ].params.end(); ++i )
        descriptor.params.Set( (*i).first, CORE::CVariant( (*i).second ) );
    memcpy( descriptor.paramsDigest, m_codecs[ block.codecIdx ].paramsDigest, 32 );
    descriptor.isValid = true;
    CORE::CString error;
    plain.Clear( true );
    return CGupPackDecoder::DecodeWhole( descriptor, bytes->GetConstBufferPtr(), bytes->GetDataSize(), block.plainSize, plain, error );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::ReadNewBlock( UInt32 index, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    if ( m_status != STATUS_OK || index >= m_newBlocks.size() )
        return false;
    const SGupPackDeltaNewBlock& block = m_newBlocks[ index ];
    stored.Clear( true );
    stored.SetBufferSize( block.storedSize );
    stored.SetDataSize( block.storedSize );
    if ( block.storedSize > 0 && !ReadAt( m_dataOffset + block.dataOffset, stored.GetBufferPtr(), block.storedSize ) )
        return false;
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( stored.GetConstBufferPtr(), block.storedSize, digest );
    return CORE::CSha256::ConstantTimeEquals( digest, block.blockId, 32 );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaReader::GetCodecCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_codecs.size();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::GetCodec( UInt16 codecIdx, CORE::CString& family, CORE::CString& type, CORE::CString::StringMap& params ) const
{GUCEF_TRACE;

    if ( codecIdx >= m_codecs.size() )
        return false;
    family = m_codecs[ codecIdx ].family;
    type = m_codecs[ codecIdx ].type;
    params = m_codecs[ codecIdx ].params;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaReader::GetCodecName( UInt16 codecIdx ) const
{GUCEF_TRACE;

    if ( codecIdx >= m_codecs.size() )
        return CORE::CString::Empty;
    return m_codecs[ codecIdx ].family + "/" + m_codecs[ codecIdx ].type;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaReader::GetArchiveType( UInt16 archiveTypeIdx ) const
{GUCEF_TRACE;

    if ( archiveTypeIdx == 0 || archiveTypeIdx > m_archiveTypes.size() )
        return CORE::CString::Empty;
    return m_archiveTypes[ archiveTypeIdx - 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::GetKeyInfo( UInt8* keyId16, UInt8* contentDomainId16, UInt32& keyGeneration ) const
{GUCEF_TRACE;

    if ( !m_haveKey )
        return false;
    memcpy( keyId16, m_keyId, 16 );
    memcpy( contentDomainId16, m_contentDomainId, 16 );
    keyGeneration = m_keyGeneration;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::GetResultIndex( CORE::CDynamicBuffer& blob ) const
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackDeltaFormat::SectionTypeResultIndex );
    if ( m_status != STATUS_OK || GUCEF_NULL == section )
        return false;
    blob.Clear( true );
    blob.SetBufferSize( (UInt32) section->storedSize );
    blob.SetDataSize( (UInt32) section->storedSize );
    return ReadAt( section->offset, blob.GetBufferPtr(), (UInt32) section->storedSize );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaReader::VerifyResultIndex( CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer blob( true );
    if ( !GetResultIndex( blob ) )
    {
        reason = "The delta pack carries no index of the result";
        return false;
    }
    CGupPackResultIndex index;
    if ( !index.Parse( blob, reason ) )
        return false;
    return index.Verify( m_resultVersion, m_havePolicy ? m_policy : CGupPackTrustPolicy(), reason );
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaReader::GetStatistics( CGupPackDeltaStatistics& statistics ) const
{GUCEF_TRACE;

    statistics = CGupPackDeltaStatistics();
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const CGupPackDeltaEntry& entry = m_entries[ i ];
        switch ( entry.GetOperation() )
        {
            case CGupPackDeltaFormat::OpAdd:
                if ( entry.GetDirectory() )
                    statistics.SetDirectoriesAdded( statistics.GetDirectoriesAdded() + 1 );
                else
                    statistics.SetFilesAdded( statistics.GetFilesAdded() + 1 );
                break;
            case CGupPackDeltaFormat::OpDelete:
                if ( entry.GetDirectory() )
                    statistics.SetDirectoriesDeleted( statistics.GetDirectoriesDeleted() + 1 );
                else
                    statistics.SetFilesDeleted( statistics.GetFilesDeleted() + 1 );
                break;
            case CGupPackDeltaFormat::OpChange:
                statistics.SetFilesChanged( statistics.GetFilesChanged() + 1 );
                break;
            default:
                statistics.SetFilesAttributesOnly( statistics.GetFilesAttributesOnly() + 1 );
                break;
        }
        if ( entry.GetOperation() == CGupPackDeltaFormat::OpAdd || entry.GetOperation() == CGupPackDeltaFormat::OpChange )
        {
            if ( !entry.GetDirectory() )
                statistics.SetBytesChangedPlain( statistics.GetBytesChangedPlain() + entry.GetResultSize() );
            for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
            {
                const SGupPackDeltaBlockRef& ref = m_blockRefs[ entry.GetFirstBlockRef() + b ];
                if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
                    statistics.SetBlockRefsNew( statistics.GetBlockRefsNew() + 1 );
                else
                {
                    statistics.SetBlocksReused( statistics.GetBlocksReused() + 1 );
                    statistics.SetBytesReusedPlain( statistics.GetBytesReusedPlain() + ref.plainSize );
                }
            }
        }
        if ( entry.GetOperation() == CGupPackDeltaFormat::OpDelete || entry.GetOperation() == CGupPackDeltaFormat::OpChange )
            statistics.SetBytesBasePlain( statistics.GetBytesBasePlain() + entry.GetBaseSize() );
    }
    statistics.SetBlocksNew( (UInt32) m_newBlocks.size() );
    for ( size_t i = 0; i < m_newBlocks.size(); ++i )
    {
        statistics.SetBytesNewStored( statistics.GetBytesNewStored() + m_newBlocks[ i ].storedSize );
        statistics.SetBytesNewPlain( statistics.GetBytesNewPlain() + m_newBlocks[ i ].plainSize );
    }
    statistics.SetDeltaFileSize( m_sourceSize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
