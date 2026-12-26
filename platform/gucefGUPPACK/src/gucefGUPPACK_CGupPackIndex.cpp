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

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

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

/** The incompat features that this reader implements. A pack that uses another one is refused. */
static UInt64
ImplementedIncompatMask( void )
{GUCEF_TRACE;

    return CGupPackFormat::Bit( CGupPackFormat::IncompatSplitVolumes )      |
           CGupPackFormat::Bit( CGupPackFormat::IncompatOverlay )           |
           CGupPackFormat::Bit( CGupPackFormat::IncompatSolidBlocks )       |
           CGupPackFormat::Bit( CGupPackFormat::IncompatVariableBlocks )    |
           CGupPackFormat::Bit( CGupPackFormat::IncompatNestedBindings )    |
           CGupPackFormat::Bit( CGupPackFormat::IncompatStreamCompression ) |
           CGupPackFormat::Bit( CGupPackFormat::IncompatDirectoryEntries )  |
           CGupPackFormat::Bit( CGupPackFormat::IncompatEncryptedBlocks )   |
           CGupPackFormat::Bit( CGupPackFormat::IncompatProtectedSections ) |
           CGupPackFormat::Bit( CGupPackFormat::IncompatHiddenNames );
}

/*-------------------------------------------------------------------------*/

/** reads the next item of a TLV blob: 1 = item, 0 = end, -1 = damaged */
static int
NextTlv( const UInt8* data, UInt32 size, UInt32& pos, UInt16& type, UInt16& flags, const UInt8*& value, UInt32& length )
{GUCEF_TRACE;

    return CGupPackFormat::NextTlv( data, size, pos, type, flags, value, length );
}

/*-------------------------------------------------------------------------*/

struct SInterval
{
    UInt64 start;
    UInt64 end;
};

static bool
IntervalLess( const SInterval& a, const SInterval& b )
{
    return a.start < b.start;
}

/*-------------------------------------------------------------------------*/

static bool
IsKnownSectionType( UInt32 typeId )
{
    return ( typeId >= 1 && typeId <= 15 ) || typeId == CGupPackFormat::SectionTypeLocalState;
}

/*-------------------------------------------------------------------------*/

static bool
IsCriticalSectionType( UInt32 typeId )
{
    switch ( typeId )
    {
        case CGupPackFormat::SectionTypeNameTable:
        case CGupPackFormat::SectionTypeMetadataTable:
        case CGupPackFormat::SectionTypeLoadGroups:
            return false;
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

/** the sections that are needed to resolve codecs and keys and so can neither be compressed nor protected */
static bool
MustBePlainSectionType( UInt32 typeId )
{
    switch ( typeId )
    {
        case CGupPackFormat::SectionTypeSignedRoot:
        case CGupPackFormat::SectionTypeSignatureTable:
        case CGupPackFormat::SectionTypeStringTable:
        case CGupPackFormat::SectionTypeCodecTable:
        case CGupPackFormat::SectionTypeCipherTable:
        case CGupPackFormat::SectionTypeKeyTable:
            return true;
        default:
            return typeId == CGupPackFormat::SectionTypeLocalState;
    }
}

/*-------------------------------------------------------------------------*/

static UInt32
MinRecordSize( UInt32 typeId )
{
    switch ( typeId )
    {
        case CGupPackFormat::SectionTypeSignatureTable: return CGupPackFormat::SignatureRecordSize;
        case CGupPackFormat::SectionTypeCodecTable:     return CGupPackFormat::CodecRecordSize;
        case CGupPackFormat::SectionTypeCipherTable:    return CGupPackFormat::CipherRecordSize;
        case CGupPackFormat::SectionTypeKeyTable:       return CGupPackFormat::KeyRecordSize;
        case CGupPackFormat::SectionTypeVolumeTable:    return CGupPackFormat::VolumeRecordSize;
        case CGupPackFormat::SectionTypeBlockTable:     return CGupPackFormat::BlockRecordSize;
        case CGupPackFormat::SectionTypeEntryTable:     return CGupPackFormat::EntryRecordSize;
        default:                                        return 0;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackIndex::CGupPackIndex( void )
    : m_limits()
    , m_status( STATUS_NOT_LOADED )
    , m_errorMessage()
    , m_sourceSize( 0 )
    , m_header()
    , m_sections()
    , m_indexMemory( 0 )
    , m_strings()
    , m_names()
    , m_extensions()
    , m_codecs()
    , m_codecNames()
    , m_archiveTypes()
    , m_packName()
    , m_blocks()
    , m_locations()
    , m_volumes()
    , m_blockPlainStart()
    , m_entries()
    , m_nominalBlockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 )
    , m_chunkingMode( 0 )
    , m_cdcMin( 0 )
    , m_cdcMax( 0 )
    , m_cipherCount( 0 )
    , m_keyCount( 0 )
    , m_keysNamedOnly( false )
    , m_policy()
    , m_havePolicy( false )
    , m_signed( false )
    , m_verified( false )
    , m_claimedProfile( 0 )
    , m_channel( 0 )
    , m_rootRows()
    , m_hasBase( false )
    , m_keySets()
    , m_pathTagKeyIdx( CGupPackFormat::NoIndex16 )
{GUCEF_TRACE;

    memset( &m_header, 0, sizeof( m_header ) );
    memset( m_rootDigest, 0, sizeof( m_rootDigest ) );
    memset( m_basePackId, 0, sizeof( m_basePackId ) );
    memset( m_baseRootDigest, 0, sizeof( m_baseRootDigest ) );
}

/*-------------------------------------------------------------------------*/

void
CGupPackIndex::Clear( void )
{GUCEF_TRACE;

    m_status = STATUS_NOT_LOADED;
    m_errorMessage.Clear();
    m_sourceSize = 0;
    memset( &m_header, 0, sizeof( m_header ) );
    m_sections.clear();
    m_indexMemory = 0;
    m_strings.Clear( false );
    m_names.Clear( false );
    m_extensions.Clear( false );
    m_codecs.clear();
    m_codecNames.clear();
    m_archiveTypes.clear();
    m_packName.Clear();
    m_blocks.clear();
    m_locations.clear();
    m_volumes.clear();
    m_blockPlainStart.clear();
    m_entries.clear();
    m_nominalBlockSizeLog2 = CGupPackFormat::DefaultBlockSizeLog2;
    m_chunkingMode = 0;
    m_cdcMin = 0;
    m_cdcMax = 0;
    m_cipherCount = 0;
    m_keyCount = 0;
    m_keysNamedOnly = false;
    m_havePolicy = false;
    m_signed = false;
    m_verified = false;
    m_claimedProfile = 0;
    m_channel = 0;
    m_rootRows.clear();
    memset( m_rootDigest, 0, sizeof( m_rootDigest ) );
    memset( m_basePackId, 0, sizeof( m_basePackId ) );
    memset( m_baseRootDigest, 0, sizeof( m_baseRootDigest ) );
    m_hasBase = false;
    for ( size_t i = 0; i < m_keySets.size(); ++i )
        m_keySets[ i ].Wipe();
    m_keySets.clear();
    m_pathTagKeyIdx = CGupPackFormat::NoIndex16;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::Fail( EStatus status, const CORE::CString& message )
{GUCEF_TRACE;

    m_status = status;
    m_errorMessage = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ReadAt( CORE::CIOAccess& source, UInt64 offset, void* dest, UInt32 size )
{GUCEF_TRACE;

    if ( size == 0 )
        return true;
    if ( offset > m_sourceSize || size > m_sourceSize - offset )
        return false;
    if ( 0 != source.Setpos( offset ) )
        return false;
    return size == source.Read( dest, 1, size );
}

/*-------------------------------------------------------------------------*/

CGupPackIndex::EStatus
CGupPackIndex::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackIndex::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_errorMessage;
}

/*-------------------------------------------------------------------------*/

const SGupPackHeader&
CGupPackIndex::GetHeader( void ) const
{GUCEF_TRACE;

    return m_header;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackIndex::GetSourceSize( void ) const
{GUCEF_TRACE;

    return m_sourceSize;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasIncompat( UInt32 bit ) const
{GUCEF_TRACE;

    return CGupPackFormat::IsBitSet( m_header.incompat, m_header.wordCount, bit );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasCompat( UInt32 bit ) const
{GUCEF_TRACE;

    return CGupPackFormat::IsBitSet( m_header.compat, m_header.wordCount, bit );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasHiddenNames( void ) const
{GUCEF_TRACE;

    return HasIncompat( CGupPackFormat::IncompatHiddenNames );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackEntry&
CGupPackIndex::GetEntry( UInt32 index ) const
{GUCEF_TRACE;

    return m_entries[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetBlockCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_blocks.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackBlock&
CGupPackIndex::GetBlock( UInt32 index ) const
{GUCEF_TRACE;

    return m_blocks[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetRootDigest( UInt8* digest32 ) const
{GUCEF_TRACE;

    if ( !m_verified )
        return false;
    memcpy( digest32, m_rootDigest, 32 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasBase( void ) const
{GUCEF_TRACE;

    return m_hasBase;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackIndex::GetBasePackId( void ) const
{GUCEF_TRACE;

    return m_basePackId;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackIndex::GetBaseRootDigest( void ) const
{GUCEF_TRACE;

    return m_baseRootDigest;
}

/*-------------------------------------------------------------------------*/

const SGupPackBlockLocation&
CGupPackIndex::GetBlockLocation( UInt32 index ) const
{GUCEF_TRACE;

    return m_locations[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::IsSplit( void ) const
{GUCEF_TRACE;

    return m_header.layout == 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetVolumeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_volumes.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackVolume&
CGupPackIndex::GetVolume( UInt32 index ) const
{GUCEF_TRACE;

    return m_volumes[ index ];
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackIndex::GetBlockPlainStart( UInt32 blockIndex ) const
{GUCEF_TRACE;

    return m_blockPlainStart[ blockIndex ];
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetSectionCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sections.size();
}

/*-------------------------------------------------------------------------*/

const SGupPackSectionEntry&
CGupPackIndex::GetSection( UInt32 index ) const
{GUCEF_TRACE;

    return m_sections[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasVariableBlocks( void ) const
{GUCEF_TRACE;

    return m_chunkingMode == 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetCdcMinSize( void ) const
{GUCEF_TRACE;

    return m_cdcMin;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetCdcMaxSize( void ) const
{GUCEF_TRACE;

    return m_cdcMax;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackIndex::GetNominalBlockSize( void ) const
{GUCEF_TRACE;

    return (UInt32) 1 << m_nominalBlockSizeLog2;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetPackName( CORE::CString& name ) const
{GUCEF_TRACE;

    name = m_packName;
    return !m_packName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const SGupPackSectionEntry*
CGupPackIndex::FindSection( UInt32 typeId ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_sections.size(); ++i )
        if ( m_sections[ i ].typeId == typeId )
            return &m_sections[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::Load( CORE::CIOAccess& source, UInt64 sourceSize, const SGupPackLimits& limits, const CGupPackTrustPolicy* policy )
{GUCEF_TRACE;

    Clear();
    m_limits = limits;
    m_sourceSize = sourceSize;
    if ( GUCEF_NULL != policy )
    {
        m_policy = *policy;
        m_havePolicy = true;
    }

    if ( !LoadHeader( source ) )
        return false;
    if ( !LoadSectionTable( source ) )
        return false;
    if ( m_signed && !VerifySignedRoot( source ) )
        return false;

    // a policy that is not satisfied by what the header says needs no more reading
    if ( m_havePolicy && m_policy.GetRequiredProfile() >= 1 && !m_signed )
        return Fail( STATUS_REFUSED, "The policy requires a signed pack" );
    if ( !m_signed && !CheckIdentity() )
        return false;

    CORE::CDynamicBuffer data( true );
    bool present = false;

    // the sections that other sections depend on come first
    if ( !LoadSection( source, CGupPackFormat::SectionTypeStringTable, true, m_strings, present ) )
        return false;
    if ( !LoadSection( source, CGupPackFormat::SectionTypeCodecTable, true, data, present ) )
        return false;
    if ( !ParseCodecTable( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeCipherTable, true, data, present ) )
        return false;
    if ( !ParseCipherTable( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeKeyTable, true, data, present ) )
        return false;
    if ( !ParseKeyTable( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeManifest, true, data, present ) )
        return false;
    if ( !ParseManifest( data ) )
        return false;

    // the volumes are present if and only if the layout is split
    if ( !LoadSection( source, CGupPackFormat::SectionTypeVolumeTable, m_header.layout == 1, data, present ) )
        return false;
    if ( present != ( m_header.layout == 1 ) )
        return Fail( STATUS_DAMAGED, "The volume table is present if and only if the layout is split" );
    if ( present && !ParseVolumes( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeBlockTable, true, data, present ) )
        return false;
    if ( !ParseBlocks( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeNameTable, !HasHiddenNames(), m_names, present ) )
        return false;
    if ( !LoadSection( source, CGupPackFormat::SectionTypeEntryExtensions, false, m_extensions, present ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeEntryTable, true, data, present ) )
        return false;
    if ( !ParseEntries( data ) )
        return false;

    if ( !LoadSection( source, CGupPackFormat::SectionTypeLocalState, true, data, present ) )
        return false;
    if ( !ParseLocalState( data ) )
        return false;

    if ( !ValidateNames() || !ValidateEntries() || !ValidateLocations() )
        return false;
    if ( !CheckProfile() )
        return false;

    m_status = STATUS_OK;

    // a pack that was accepted sets the record that older ones are measured against
    if ( m_verified && m_havePolicy && GUCEF_NULL != m_policy.GetStateStore() )
        m_policy.GetStateStore()->RaiseHighWater( m_header.packId, m_header.generation );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::LoadHeader( CORE::CIOAccess& source )
{GUCEF_TRACE;

    if ( m_sourceSize < (UInt64) CGupPackFormat::HeaderFixedSize )
        return Fail( STATUS_NOT_A_PACK, "The file is too small to be a guppack" );

    UInt8 fixed[ CGupPackFormat::HeaderFixedSize ];
    if ( !ReadAt( source, 0, fixed, sizeof( fixed ) ) )
        return Fail( STATUS_IO_ERROR, "The header cannot be read" );

    if ( 0 != memcmp( fixed, "GUPPACK\0", 8 ) )
        return Fail( STATUS_NOT_A_PACK, "The magic of a guppack is not there" );
    if ( CGupPackFormat::ReadU32( fixed + 16 ) != (UInt32) CGupPackFormat::EndianCheck )
        return Fail( STATUS_NOT_A_PACK, "The endian check does not match" );

    const UInt16 major = CGupPackFormat::ReadU16( fixed + 8 );
    const UInt16 minor = CGupPackFormat::ReadU16( fixed + 10 );
    if ( major == 0 )
        return Fail( STATUS_DAMAGED, "The format major version is 0" );
    if ( major > (UInt16) CGupPackFormat::FormatMajor )
        return Fail( STATUS_UNSUPPORTED, "The format major version " + CORE::ToString( major ) + " is newer than this reader" );

    const UInt32 headerSize = CGupPackFormat::ReadU32( fixed + 12 );
    const UInt8 extWordCount = fixed[ 107 ];
    if ( extWordCount > CGupPackFormat::MaxExtWordCount )
        return Fail( STATUS_DAMAGED, "Too many extended feature words" );
    if ( headerSize > (UInt32) CGupPackFormat::MaxHeaderSize || headerSize < (UInt32) ( CGupPackFormat::HeaderFixedSize + CGupPackFormat::ExtWordTripleSize * extWordCount ) )
        return Fail( STATUS_DAMAGED, "The header size is out of range" );
    if ( headerSize > m_sourceSize )
        return Fail( STATUS_DAMAGED, "The header is larger than the file" );

    // read the whole header into memory that we own, the CRC is over all of it
    CORE::CDynamicBuffer headerBuffer( headerSize, true );
    headerBuffer.SetDataSize( headerSize );
    UInt8* h = static_cast< UInt8* >( headerBuffer.GetBufferPtr() );
    if ( !ReadAt( source, 0, h, headerSize ) )
        return Fail( STATUS_IO_ERROR, "The header cannot be read" );

    const UInt32 storedCrc = CGupPackFormat::ReadU32( h + 20 );
    CGupPackFormat::WriteU32( h + 20, 0 );
    if ( CGupPackFormat::Crc32( h, headerSize ) != storedCrc )
        return Fail( STATUS_DAMAGED, "The header checksum does not match" );

    m_header.formatMajor = major;
    m_header.formatMinor = minor;
    m_header.headerSize = headerSize;
    m_header.extWordCount = extWordCount;
    m_header.wordCount = 1 + (UInt32) extWordCount;
    memset( m_header.compat, 0, sizeof( m_header.compat ) );
    memset( m_header.roCompat, 0, sizeof( m_header.roCompat ) );
    memset( m_header.incompat, 0, sizeof( m_header.incompat ) );
    m_header.compat[ 0 ] = CGupPackFormat::ReadU64( h + 24 );
    m_header.roCompat[ 0 ] = CGupPackFormat::ReadU64( h + 32 );
    m_header.incompat[ 0 ] = CGupPackFormat::ReadU64( h + 40 );
    for ( UInt32 k = 1; k <= extWordCount; ++k )
    {
        const UInt8* triple = h + CGupPackFormat::HeaderFixedSize + (size_t) CGupPackFormat::ExtWordTripleSize * ( k - 1 );
        m_header.compat[ k ] = CGupPackFormat::ReadU64( triple );
        m_header.roCompat[ k ] = CGupPackFormat::ReadU64( triple + 8 );
        m_header.incompat[ k ] = CGupPackFormat::ReadU64( triple + 16 );
    }

    // bit 63 of word k of every set is 1 if and only if another word follows
    for ( UInt32 k = 0; k < m_header.wordCount; ++k )
    {
        const bool shouldFollow = k < extWordCount;
        const UInt64 top = (UInt64) 1 << 63;
        if ( ( 0 != ( m_header.compat[ k ] & top ) ) != shouldFollow ||
             ( 0 != ( m_header.roCompat[ k ] & top ) ) != shouldFollow ||
             ( 0 != ( m_header.incompat[ k ] & top ) ) != shouldFollow )
            return Fail( STATUS_DAMAGED, "The extended feature word bits do not match the extended word count" );
    }

    // the feature gate: an incompat bit that we do not implement means that we refuse
    {
        const UInt64 top = (UInt64) 1 << 63;
        const UInt64 unknown0 = ( m_header.incompat[ 0 ] & ~top ) & ~ImplementedIncompatMask();
        if ( 0 != unknown0 )
        {
            for ( UInt32 bit = 0; bit < 63; ++bit )
                if ( 0 != ( unknown0 & CGupPackFormat::Bit( bit ) ) )
                    return Fail( STATUS_UNSUPPORTED, "The pack uses the incompat feature bit " + CORE::ToString( bit ) + ", which this reader does not implement" );
        }
        for ( UInt32 k = 1; k < m_header.wordCount; ++k )
            if ( 0 != ( m_header.incompat[ k ] & ~top ) )
                return Fail( STATUS_UNSUPPORTED, "The pack uses incompat feature bits of an extended word, which this reader does not implement" );
    }
    m_signed = HasCompat( CGupPackFormat::CompatSigned );

    memcpy( m_header.packId, h + 48, 16 );
    memcpy( m_header.titleId, h + 64, 16 );
    m_header.generation = CGupPackFormat::ReadU64( h + 80 );
    m_header.sectionTableOffset = CGupPackFormat::ReadU64( h + 88 );
    m_header.sectionCount = CGupPackFormat::ReadU32( h + 96 );
    m_header.sectionEntrySize = CGupPackFormat::ReadU32( h + 100 );
    m_header.blockAlignmentLog2 = h[ 104 ];
    m_header.viewGranularityLog2 = h[ 105 ];
    m_header.layout = h[ 106 ];
    m_header.localStateOffset = CGupPackFormat::ReadU64( h + 112 );
    m_header.localStateSize = CGupPackFormat::ReadU64( h + 120 );

    if ( m_header.sectionCount == 0 || m_header.sectionCount > (UInt32) CGupPackFormat::MaxSectionCount )
        return Fail( STATUS_DAMAGED, "The section count is out of range" );
    if ( m_header.sectionEntrySize < (UInt32) CGupPackFormat::SectionEntryMinSize || m_header.sectionEntrySize > (UInt32) CGupPackFormat::SectionEntryMaxSize )
        return Fail( STATUS_DAMAGED, "The section entry size is out of range" );
    if ( m_header.blockAlignmentLog2 < 9 || m_header.blockAlignmentLog2 > 21 )
        return Fail( STATUS_DAMAGED, "The block alignment is out of range" );
    if ( m_header.viewGranularityLog2 < m_header.blockAlignmentLog2 || m_header.viewGranularityLog2 > 30 )
        return Fail( STATUS_DAMAGED, "The view granularity is out of range" );
    if ( m_header.layout > 1 )
        return Fail( STATUS_DAMAGED, "The layout is unknown" );
    if ( ( m_header.layout == 1 ) != HasIncompat( CGupPackFormat::IncompatSplitVolumes ) )
        return Fail( STATUS_DAMAGED, "The layout does not match the split volumes feature bit" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::LoadSectionTable( CORE::CIOAccess& source )
{GUCEF_TRACE;

    const UInt64 tableSize = (UInt64) m_header.sectionCount * m_header.sectionEntrySize;
    if ( m_header.sectionTableOffset > m_sourceSize || tableSize > m_sourceSize - m_header.sectionTableOffset )
        return Fail( STATUS_DAMAGED, "The section table lies outside of the file" );

    CORE::CDynamicBuffer tableBuffer( (UInt32) tableSize, true );
    tableBuffer.SetDataSize( (UInt32) tableSize );
    const UInt8* table = static_cast< const UInt8* >( tableBuffer.GetBufferPtr() );
    if ( !ReadAt( source, m_header.sectionTableOffset, tableBuffer.GetBufferPtr(), (UInt32) tableSize ) )
        return Fail( STATUS_IO_ERROR, "The section table cannot be read" );

    GUCEF::vector< SInterval > intervals;
    SInterval headerInterval;
    headerInterval.start = 0;
    headerInterval.end = m_header.headerSize;
    intervals.push_back( headerInterval );
    SInterval tableInterval;
    tableInterval.start = m_header.sectionTableOffset;
    tableInterval.end = m_header.sectionTableOffset + tableSize;
    intervals.push_back( tableInterval );

    for ( UInt32 i = 0; i < m_header.sectionCount; ++i )
    {
        const UInt8* e = table + (size_t) i * m_header.sectionEntrySize;
        SGupPackSectionEntry entry;
        entry.typeId = CGupPackFormat::ReadU32( e );
        entry.sectionVersion = CGupPackFormat::ReadU16( e + 4 );
        entry.flags = CGupPackFormat::ReadU16( e + 6 );
        entry.recordSize = CGupPackFormat::ReadU32( e + 8 );
        entry.recordCount = CGupPackFormat::ReadU32( e + 12 );
        entry.offset = CGupPackFormat::ReadU64( e + 16 );
        entry.storedSize = CGupPackFormat::ReadU64( e + 24 );
        entry.plainSize = CGupPackFormat::ReadU64( e + 32 );
        entry.codecIdx = CGupPackFormat::ReadU16( e + 40 );
        entry.cipherIdx = CGupPackFormat::ReadU16( e + 42 );
        entry.keyIdx = CGupPackFormat::ReadU16( e + 44 );

        if ( FindSection( entry.typeId ) != GUCEF_NULL )
            return Fail( STATUS_DAMAGED, "The section table has two sections of type " + CORE::ToString( entry.typeId ) );
        if ( 0 != ( entry.flags & ~( CGupPackFormat::SectionFlagCritical | CGupPackFormat::SectionFlagSigned | CGupPackFormat::SectionFlagProtected |
                                     CGupPackFormat::SectionFlagCompressed | CGupPackFormat::SectionFlagRandomNonce ) ) )
            return Fail( STATUS_DAMAGED, "A section has undefined flag bits" );

        const bool critical = 0 != ( entry.flags & CGupPackFormat::SectionFlagCritical );
        if ( IsKnownSectionType( entry.typeId ) )
        {
            if ( critical != IsCriticalSectionType( entry.typeId ) )
                return Fail( STATUS_DAMAGED, "The critical flag of section type " + CORE::ToString( entry.typeId ) + " does not match the specification" );
        }
        else
        {
            if ( critical )
                return Fail( STATUS_UNSUPPORTED, "The pack has a critical section of the unknown type " + CORE::ToString( entry.typeId ) );
        }

        const bool isProtected = 0 != ( entry.flags & CGupPackFormat::SectionFlagProtected );
        if ( isProtected != ( entry.cipherIdx != CGupPackFormat::NoIndex16 ) || isProtected != ( entry.keyIdx != CGupPackFormat::NoIndex16 ) )
            return Fail( STATUS_DAMAGED, "The protected flag of a section does not match its cipher and key" );
        if ( isProtected && !( entry.typeId == CGupPackFormat::SectionTypeEntryTable || entry.typeId == CGupPackFormat::SectionTypeNameTable ||
                               entry.typeId == CGupPackFormat::SectionTypeMetadataTable || entry.typeId == CGupPackFormat::SectionTypeEntryExtensions ||
                               entry.typeId == CGupPackFormat::SectionTypeLoadGroups ) )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( entry.typeId ) + " may not be protected" );
        if ( 0 != ( entry.flags & CGupPackFormat::SectionFlagRandomNonce ) )
            return Fail( STATUS_UNSUPPORTED, "Random nonces are not supported by this reader yet" );
        const bool compressed = 0 != ( entry.flags & CGupPackFormat::SectionFlagCompressed );
        if ( compressed != ( entry.codecIdx != CGupPackFormat::NoIndex16 ) )
            return Fail( STATUS_DAMAGED, "The compressed flag of a section does not match its codec index" );
        if ( compressed && IsKnownSectionType( entry.typeId ) && MustBePlainSectionType( entry.typeId ) )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( entry.typeId ) + " may not be compressed" );

        if ( entry.typeId == CGupPackFormat::SectionTypeSignedRoot || entry.typeId == CGupPackFormat::SectionTypeSignatureTable )
        {
            if ( !m_signed )
                return Fail( STATUS_DAMAGED, "A signature section is present in a pack that is not marked as signed" );
            // read before anything is verified: plain, and nothing but critical
            if ( entry.flags != CGupPackFormat::SectionFlagCritical || compressed || isProtected )
                return Fail( STATUS_DAMAGED, "The signed root and the signature table have to be plain sections" );
        }

        const UInt64 limit = ( entry.typeId == CGupPackFormat::SectionTypeSignedRoot || entry.typeId == CGupPackFormat::SectionTypeSignatureTable ) ?
                             (UInt64) m_limits.maxSmallSectionSize : m_limits.maxSectionPlainSize;
        if ( entry.plainSize > limit || entry.storedSize > limit )
            return Fail( STATUS_LIMIT, "Section type " + CORE::ToString( entry.typeId ) + " is larger than the limit" );
        if ( !compressed && !isProtected && entry.plainSize != entry.storedSize )
            return Fail( STATUS_DAMAGED, "A section that is neither compressed nor protected has different stored and plain sizes" );
        if ( !compressed && isProtected && entry.storedSize != entry.plainSize + CGupPackCrypto::NonceSize + CGupPackCrypto::TagSize )
            return Fail( STATUS_DAMAGED, "A protected section has a stored size that is not its plain size plus nonce and tag" );

        if ( entry.recordSize != 0 )
        {
            if ( entry.recordSize < MinRecordSize( entry.typeId ) || entry.recordSize > m_limits.maxRecordSize )
                return Fail( STATUS_DAMAGED, "The record size of section type " + CORE::ToString( entry.typeId ) + " is out of range" );
            if ( (UInt64) entry.recordSize * entry.recordCount != entry.plainSize )
                return Fail( STATUS_DAMAGED, "The plain size of section type " + CORE::ToString( entry.typeId ) + " is not record size times record count" );
        }
        else
        {
            if ( entry.recordCount != 0 || MinRecordSize( entry.typeId ) != 0 )
                return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( entry.typeId ) + " needs a record size" );
        }

        if ( entry.offset > m_sourceSize || entry.storedSize > m_sourceSize - entry.offset )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( entry.typeId ) + " lies outside of the file" );
        if ( entry.storedSize > 0 )
        {
            SInterval interval;
            interval.start = entry.offset;
            interval.end = entry.offset + entry.storedSize;
            intervals.push_back( interval );
        }

        m_indexMemory += entry.plainSize;
        if ( m_indexMemory > m_limits.maxIndexMemory )
            return Fail( STATUS_LIMIT, "The decoded index is larger than the limit" );

        m_sections.push_back( entry );
    }

    // no overlap between the header, the section table and the sections
    std::sort( intervals.begin(), intervals.end(), IntervalLess );
    for ( size_t i = 1; i < intervals.size(); ++i )
        if ( intervals[ i ].start < intervals[ i - 1 ].end )
            return Fail( STATUS_DAMAGED, "Sections overlap each other or the header" );

    if ( m_signed && ( FindSection( CGupPackFormat::SectionTypeSignedRoot ) == GUCEF_NULL || FindSection( CGupPackFormat::SectionTypeSignatureTable ) == GUCEF_NULL ) )
        return Fail( STATUS_DAMAGED, "The pack is marked as signed but has no signed root or no signature table" );

    // the local state is described twice and the two have to agree
    const SGupPackSectionEntry* local = FindSection( CGupPackFormat::SectionTypeLocalState );
    if ( local == GUCEF_NULL )
        return Fail( STATUS_DAMAGED, "The pack has no local state section" );
    if ( local->offset != m_header.localStateOffset || local->storedSize != m_header.localStateSize )
        return Fail( STATUS_DAMAGED, "The local state of the header and of the section table differ" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::LoadSection( CORE::CIOAccess& source, UInt32 typeId, bool required, CORE::CDynamicBuffer& data, bool& present )
{GUCEF_TRACE;

    data.Clear( false );
    present = false;
    const SGupPackSectionEntry* section = FindSection( typeId );
    if ( section == GUCEF_NULL )
    {
        if ( required )
            return Fail( STATUS_DAMAGED, "The required section type " + CORE::ToString( typeId ) + " is missing" );
        return true;
    }
    present = true;

    // the stored bytes go into memory that we own before anything looks at them
    CORE::CDynamicBuffer stored( (UInt32) section->storedSize, true );
    stored.SetDataSize( (UInt32) section->storedSize );
    if ( !ReadAt( source, section->offset, stored.GetBufferPtr(), (UInt32) section->storedSize ) )
        return Fail( STATUS_IO_ERROR, "Section type " + CORE::ToString( typeId ) + " cannot be read" );

    // in a pack that is signed every section is checked against the digest of the signed root before it is used
    if ( m_verified && section->typeId >= (UInt32) CGupPackFormat::SectionTypeManifest && section->typeId <= (UInt32) CGupPackFormat::SectionTypeDictionaries )
    {
        const SRootRow* row = GUCEF_NULL;
        for ( size_t i = 0; i < m_rootRows.size(); ++i )
            if ( m_rootRows[ i ].typeId == section->typeId )
                row = &m_rootRows[ i ];
        UInt8 digest[ CORE::CSha256::DigestSize ];
        CORE::CSha256::Hash( stored.GetConstBufferPtr(), stored.GetDataSize(), digest );
        if ( GUCEF_NULL == row || !CORE::CSha256::ConstantTimeEquals( digest, row->digest, CORE::CSha256::DigestSize ) )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( typeId ) + " does not match the digest of the signed root" );
    }

    // a protected section is opened with the keys and its own identity
    CORE::CDynamicBuffer opened( true );
    const CORE::CDynamicBuffer* input = &stored;
    if ( 0 != ( section->flags & CGupPackFormat::SectionFlagProtected ) )
    {
        const SGupPackKeySet* keys = GetKeySet( section->keyIdx );
        if ( GUCEF_NULL == keys )
            return Fail( STATUS_REFUSED, "Section type " + CORE::ToString( typeId ) + " needs a key that is not available" );
        CORE::CDynamicBuffer aad( true );
        CGupPackCrypto::MakeSectionAad( aad, *keys, m_header.packId, m_header.generation, section->typeId, section->sectionVersion, section->recordSize );
        if ( !CGupPackCrypto::Open( keys->sectionKey, aad.GetConstBufferPtr(), aad.GetDataSize(), stored.GetConstBufferPtr(), stored.GetDataSize(), opened ) )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( typeId ) + " does not authenticate with its key" );
        input = &opened;
    }

    if ( 0 == ( section->flags & CGupPackFormat::SectionFlagCompressed ) )
    {
        if ( input->GetDataSize() != section->plainSize )
            return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( typeId ) + " has another size than its section entry says" );
        if ( input->GetDataSize() > 0 )
            data.Append( input->GetConstBufferPtr(), input->GetDataSize() );
        return true;
    }

    if ( section->codecIdx >= m_codecs.size() )
        return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( typeId ) + " names a codec that does not exist" );
    const CGupPackCodecDescriptor& codec = m_codecs[ section->codecIdx ];
    if ( codec.family != CORE::CoreCodecTypes::CompressionCodec )
        return Fail( STATUS_DAMAGED, "A section is compressed with a codec that is not a compression codec" );

    CORE::CString error;
    if ( !CGupPackDecoder::DecodeWhole( codec, input->GetConstBufferPtr(), input->GetDataSize(), (UInt32) section->plainSize, data, error ) )
        return Fail( STATUS_DAMAGED, "Section type " + CORE::ToString( typeId ) + " cannot be decompressed: " + error );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetString( UInt32 offset, CORE::CString& value ) const
{GUCEF_TRACE;

    const UInt32 size = m_strings.GetDataSize();
    if ( offset > size || size - offset < 2 )
        return false;
    const UInt8* p = static_cast< const UInt8* >( m_strings.GetConstBufferPtr() );
    const UInt32 length = CGupPackFormat::ReadU16( p + offset );
    if ( length > (UInt32) CGupPackFormat::MaxNameLength || length > size - offset - 2 )
        return false;
    value = CORE::CString( reinterpret_cast< const char* >( p + offset + 2 ), length );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseParams( UInt32 offset, UInt32 size, CORE::CValueList& params ) const
{GUCEF_TRACE;

    params.Clear();
    if ( offset == CGupPackFormat::NoOffset32 )
        return size == 0;

    const UInt32 total = m_strings.GetDataSize();
    if ( offset > total || size > total - offset || size < 4 )
        return false;
    const UInt8* p = static_cast< const UInt8* >( m_strings.GetConstBufferPtr() ) + offset;
    const UInt32 count = CGupPackFormat::ReadU32( p );
    if ( count > 64 || (UInt64) count * 6 > size - 4 )
        return false;

    UInt32 pos = 4;
    CORE::CString previousKey;
    for ( UInt32 i = 0; i < count; ++i )
    {
        if ( size - pos < 2 )
            return false;
        const UInt32 keyLength = CGupPackFormat::ReadU16( p + pos );
        pos += 2;
        if ( keyLength > size - pos )
            return false;
        const CORE::CString key( reinterpret_cast< const char* >( p + pos ), keyLength );
        pos += keyLength;
        if ( i > 0 && !( previousKey < key ) )
            return false;       // keys are sorted in ascending order and unique
        previousKey = key;

        if ( size - pos < 4 )
            return false;
        const UInt32 valueLength = CGupPackFormat::ReadU32( p + pos );
        pos += 4;
        if ( valueLength > size - pos || valueLength > (UInt32) CGupPackFormat::MaxNameLength )
            return false;
        const CORE::CString value( reinterpret_cast< const char* >( p + pos ), valueLength );
        pos += valueLength;
        params.Set( key, CORE::CVariant( value ) );
    }
    return pos == size;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseCodecTable( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeCodecTable );
    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_codecs.clear();
    for ( UInt32 i = 0; i < section->recordCount; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        CGupPackCodecDescriptor descriptor;
        if ( !GetString( CGupPackFormat::ReadU32( r ), descriptor.family ) || !GetString( CGupPackFormat::ReadU32( r + 4 ), descriptor.type ) )
            return Fail( STATUS_DAMAGED, "A codec table row names a string that is not in the string table" );
        if ( !ParseParams( CGupPackFormat::ReadU32( r + 8 ), CGupPackFormat::ReadU32( r + 12 ), descriptor.params ) )
            return Fail( STATUS_DAMAGED, "A codec table row has a parameter block that is not valid" );
        if ( CGupPackFormat::ReadU32( r + 8 ) != CGupPackFormat::NoOffset32 )
            CORE::CSha256::Hash( static_cast< const UInt8* >( m_strings.GetConstBufferPtr() ) + CGupPackFormat::ReadU32( r + 8 ), CGupPackFormat::ReadU32( r + 12 ), descriptor.paramsDigest );
        descriptor.isValid = true;
        m_codecs.push_back( descriptor );
    }
    if ( m_codecs.size() >= 0xFFFF )
        return Fail( STATUS_LIMIT, "The codec table has too many rows" );
    m_codecNames.clear();
    m_codecNames.reserve( m_codecs.size() );
    for ( size_t c = 0; c < m_codecs.size(); ++c )
        m_codecNames.push_back( m_codecs[ c ].family + "/" + m_codecs[ c ].type );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetCodecDescriptor( UInt16 codecIdx, CGupPackCodecDescriptor& descriptor ) const
{GUCEF_TRACE;

    if ( codecIdx >= m_codecs.size() )
        return false;
    descriptor = m_codecs[ codecIdx ];
    return true;
}

/*-------------------------------------------------------------------------*/

const CGupPackCodecDescriptor*
CGupPackIndex::GetCodecDescriptorPtr( UInt16 codecIdx ) const
{GUCEF_TRACE;

    if ( codecIdx >= m_codecs.size() )
        return GUCEF_NULL;
    return &m_codecs[ codecIdx ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseManifest( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    const UInt32 size = data.GetDataSize();
    UInt32 pos = 0;
    bool haveHashAlgorithm = false;

    for ( ;; )
    {
        UInt16 type = 0, flags = 0;
        const UInt8* value = GUCEF_NULL;
        UInt32 length = 0;
        const int result = NextTlv( p, size, pos, type, flags, value, length );
        if ( result < 0 )
            return Fail( STATUS_DAMAGED, "The manifest is not a valid TLV list" );
        if ( result == 0 )
            break;

        const bool critical = 0 != ( flags & 1 );
        switch ( type )
        {
            case CGupPackFormat::ManifestPackName:
            {
                m_packName = CORE::CString( reinterpret_cast< const char* >( value ), length );
                break;
            }
            case CGupPackFormat::ManifestChunkingMode:
            {
                if ( !critical || length != 1 || value[ 0 ] > 1 )
                    return Fail( STATUS_DAMAGED, "The chunking mode item of the manifest is not valid" );
                m_chunkingMode = value[ 0 ];
                break;
            }
            case CGupPackFormat::ManifestNominalBlockSizeLog2:
            {
                if ( length != 1 || value[ 0 ] < 14 || value[ 0 ] > 20 )
                    return Fail( STATUS_DAMAGED, "The nominal block size item of the manifest is not valid" );
                m_nominalBlockSizeLog2 = value[ 0 ];
                break;
            }
            case CGupPackFormat::ManifestHashAlgorithm:
            {
                if ( !critical || length != 6 || 0 != memcmp( value, "sha256", 6 ) )
                    return Fail( STATUS_UNSUPPORTED, "The hash algorithm of the pack is not sha256" );
                haveHashAlgorithm = true;
                break;
            }
            case CGupPackFormat::ManifestArchiveType:
            {
                if ( !critical || length == 0 || length > 64 )
                    return Fail( STATUS_DAMAGED, "An archive type item of the manifest is not valid" );
                m_archiveTypes.push_back( CORE::CString( reinterpret_cast< const char* >( value ), length ) );
                break;
            }
            case CGupPackFormat::ManifestPathTagKeyIdx:
            {
                if ( !critical || length != 2 )
                    return Fail( STATUS_DAMAGED, "The path tag key item of the manifest is not valid" );
                m_pathTagKeyIdx = CGupPackFormat::ReadU16( value );
                break;
            }
            case CGupPackFormat::ManifestDigestKeyIdx:
            {
                return Fail( STATUS_UNSUPPORTED, "Keyed content digests are not supported by this reader yet" );
            }
            case CGupPackFormat::ManifestCdcSizes:
            {
                if ( length != 12 )
                    return Fail( STATUS_DAMAGED, "The chunk size item of the manifest is not valid" );
                const UInt32 minSize = CGupPackFormat::ReadU32( value );
                const UInt32 avgSize = CGupPackFormat::ReadU32( value + 4 );
                const UInt32 maxSize = CGupPackFormat::ReadU32( value + 8 );
                if ( minSize == 0 || minSize > avgSize || avgSize > maxSize || maxSize > (UInt32) CGupPackFormat::MaxBlockPlainSize )
                    return Fail( STATUS_DAMAGED, "The chunk sizes of the manifest are not valid" );
                m_cdcMin = minSize;
                m_cdcMax = maxSize;
                break;
            }
            case CGupPackFormat::ManifestBuildVersion:
            case CGupPackFormat::ManifestCreatorTool:
            case CGupPackFormat::ManifestContentDomainName:
            {
                break;
            }
            default:
            {
                if ( critical )
                    return Fail( STATUS_UNSUPPORTED, "The manifest has a critical item of the unknown type " + CORE::ToString( type ) );
                break;
            }
        }
    }

    if ( !haveHashAlgorithm )
        return Fail( STATUS_DAMAGED, "The manifest does not name the hash algorithm" );
    if ( ( m_chunkingMode == 1 ) != HasIncompat( CGupPackFormat::IncompatVariableBlocks ) )
        return Fail( STATUS_DAMAGED, "The chunking mode of the manifest and the variable blocks feature bit do not agree" );
    if ( m_chunkingMode == 1 && m_cdcMax == 0 )
        return Fail( STATUS_DAMAGED, "Content defined chunking needs the chunk sizes in the manifest" );
    if ( m_archiveTypes.size() >= 0xFFFF )
        return Fail( STATUS_LIMIT, "The manifest has too many archive types" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseBlocks( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeBlockTable );
    if ( section->recordCount > m_limits.maxBlocks )
        return Fail( STATUS_LIMIT, "The pack has more blocks than the limit" );

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_blocks.clear();
    m_blocks.reserve( section->recordCount );
    m_blockPlainStart.clear();
    m_blockPlainStart.reserve( (size_t) section->recordCount + 1 );

    UInt64 plainTotal = 0;
    for ( UInt32 i = 0; i < section->recordCount; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        SGupPackBlock block;
        memcpy( block.blockId, r, 32 );
        block.storedSize = CGupPackFormat::ReadU32( r + 32 );
        block.plainSize = CGupPackFormat::ReadU32( r + 36 );
        block.codecIdx = CGupPackFormat::ReadU16( r + 40 );
        block.cipherIdx = CGupPackFormat::ReadU16( r + 42 );
        block.keyIdx = CGupPackFormat::ReadU16( r + 44 );
        block.dictIdx = CGupPackFormat::ReadU16( r + 46 );
        block.flags = CGupPackFormat::ReadU32( r + 48 );

        if ( block.flags & ( CGupPackFormat::BlockFlagPadded | CGupPackFormat::BlockFlagRandomNonce ) )
            return Fail( STATUS_UNSUPPORTED, "Padded blocks and random nonces are not supported by this reader yet" );
        if ( 0 != ( block.flags & ~( CGupPackFormat::BlockFlagPassthrough | CGupPackFormat::BlockFlagSolid ) ) )
            return Fail( STATUS_DAMAGED, "A block has undefined flag bits" );
        const bool encrypted = block.cipherIdx != CGupPackFormat::NoIndex16;
        if ( encrypted != ( block.keyIdx != CGupPackFormat::NoIndex16 ) )
            return Fail( STATUS_DAMAGED, "A block names a cipher without a key or the other way around" );
        if ( encrypted )
        {
            const SGupPackKeySet* keys = GetKeySet( block.keyIdx );
            const bool keyNamed = m_keysNamedOnly && block.keyIdx < m_keyCount;
            if ( ( GUCEF_NULL == keys && !keyNamed ) || block.cipherIdx >= m_cipherCount || block.cipherIdx != 0 )
                return Fail( STATUS_DAMAGED, "A block names a cipher or a key that does not exist" );
            if ( 0 != ( block.flags & CGupPackFormat::BlockFlagPassthrough ) )
                return Fail( STATUS_DAMAGED, "A passthrough block is encrypted" );
        }
        if ( block.dictIdx != CGupPackFormat::NoIndex16 )
            return Fail( STATUS_UNSUPPORTED, "Dictionaries are not supported by this reader yet" );
        if ( block.plainSize == 0 || block.plainSize > (UInt32) CGupPackFormat::MaxBlockPlainSize ||
             block.storedSize == 0 || block.storedSize > (UInt32) CGupPackFormat::MaxBlockStoredSize )
            return Fail( STATUS_DAMAGED, "A block has a size that is out of range" );
        const UInt32 overhead = encrypted ? (UInt32) ( CGupPackCrypto::NonceSize + CGupPackCrypto::TagSize ) : 0;
        if ( block.storedSize <= overhead )
            return Fail( STATUS_DAMAGED, "A block is smaller than its nonce and tag" );
        if ( block.codecIdx == CGupPackFormat::NoIndex16 )
        {
            if ( block.storedSize != block.plainSize + overhead )
                return Fail( STATUS_DAMAGED, "A raw block has another stored size than its plain size plus the overhead of its cipher" );
        }
        else
        {
            if ( block.codecIdx >= m_codecs.size() || m_codecs[ block.codecIdx ].family != CORE::CoreCodecTypes::CompressionCodec )
                return Fail( STATUS_DAMAGED, "A block names a codec that is not a compression codec" );
        }
        if ( 0 != ( block.flags & CGupPackFormat::BlockFlagSolid ) && !HasIncompat( CGupPackFormat::IncompatSolidBlocks ) )
            return Fail( STATUS_DAMAGED, "A solid block is used without the solid blocks feature bit" );

        m_blockPlainStart.push_back( plainTotal );
        plainTotal += block.plainSize;
        m_blocks.push_back( block );
    }
    m_blockPlainStart.push_back( plainTotal );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseEntries( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeEntryTable );
    if ( section->recordCount > m_limits.maxEntries )
        return Fail( STATUS_LIMIT, "The pack has more entries than the limit" );

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_entries.clear();
    m_entries.reserve( section->recordCount );
    for ( UInt32 i = 0; i < section->recordCount; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        SGupPackEntry entry;
        memcpy( entry.pathTag, r, 16 );
        entry.firstBlock = CGupPackFormat::ReadU32( r + 16 );
        entry.blockCount = CGupPackFormat::ReadU32( r + 20 );
        entry.offsetInFirstBlock = CGupPackFormat::ReadU32( r + 24 );
        entry.flags = CGupPackFormat::ReadU32( r + 28 );
        entry.size = CGupPackFormat::ReadU64( r + 32 );
        entry.nameOffset = CGupPackFormat::ReadU32( r + 40 );
        entry.metadataIdx = CGupPackFormat::ReadU32( r + 44 );
        entry.extOffset = CGupPackFormat::ReadU32( r + 48 );
        entry.extSize = CGupPackFormat::ReadU32( r + 52 );
        entry.archiveTypeIdx = CGupPackFormat::ReadU16( r + 56 );
        entry.codecIdx = CGupPackFormat::ReadU16( r + 58 );
        m_entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseLocalState( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    const UInt32 size = data.GetDataSize();
    if ( size < 56 || 0 != memcmp( p, "GUPLOCAL", 8 ) )
        return Fail( STATUS_DAMAGED, "The local state is not valid" );
    if ( CGupPackFormat::ReadU32( p + 8 ) != 1 )
        return Fail( STATUS_UNSUPPORTED, "The local state has an unknown version" );
    if ( CGupPackFormat::ReadU32( p + 12 ) != m_blocks.size() )
        return Fail( STATUS_DAMAGED, "The local state block count does not match the block table" );

    const UInt64 mapOffset = CGupPackFormat::ReadU64( p + 16 );
    const UInt64 mapSize = (UInt64) m_blocks.size() * CGupPackFormat::LocationRecordSize;
    if ( mapOffset > size || mapSize > size - mapOffset )
        return Fail( STATUS_DAMAGED, "The location map lies outside of the local state" );

    const UInt64 freeOffset = CGupPackFormat::ReadU64( p + 24 );
    const UInt32 freeCount = CGupPackFormat::ReadU32( p + 32 );
    if ( freeCount > 1048576 || ( freeCount > 0 && ( freeOffset > size || (UInt64) freeCount * CGupPackFormat::FreeExtentRecordSize > size - freeOffset ) ) )
        return Fail( STATUS_DAMAGED, "The free extents lie outside of the local state" );
    const UInt64 journalOffset = CGupPackFormat::ReadU64( p + 40 );
    const UInt32 journalSize = CGupPackFormat::ReadU32( p + 48 );
    if ( journalSize > 1048576 || journalSize % CGupPackFormat::JournalRecordSize != 0 || ( journalSize > 0 && ( journalOffset > size || journalSize > size - journalOffset ) ) )
        return Fail( STATUS_DAMAGED, "The journal lies outside of the local state" );

    m_locations.clear();
    m_locations.reserve( m_blocks.size() );
    for ( size_t i = 0; i < m_blocks.size(); ++i )
    {
        const UInt8* r = p + mapOffset + i * CGupPackFormat::LocationRecordSize;
        SGupPackBlockLocation location;
        location.volumeIndex = CGupPackFormat::ReadU32( r );
        location.offset = CGupPackFormat::ReadU64( r + 8 );
        m_locations.push_back( location );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetEntryName( const SGupPackEntry& entry, CORE::CString& name ) const
{GUCEF_TRACE;

    if ( entry.nameOffset == CGupPackFormat::NoOffset32 )
        return false;
    const UInt32 size = m_names.GetDataSize();
    if ( entry.nameOffset > size || size - entry.nameOffset < 2 )
        return false;
    const UInt8* p = static_cast< const UInt8* >( m_names.GetConstBufferPtr() );
    const UInt32 length = CGupPackFormat::ReadU16( p + entry.nameOffset );
    if ( length > (UInt32) CGupPackFormat::MaxNameLength || length > size - entry.nameOffset - 2 )
        return false;
    name = CORE::CString( reinterpret_cast< const char* >( p + entry.nameOffset + 2 ), length );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ValidateNames( void )
{GUCEF_TRACE;

    typedef CORE::CString::StringSet TNameSet;
    TNameSet names;
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const SGupPackEntry& entry = m_entries[ i ];
        CORE::CString name;
        if ( !GetEntryName( entry, name ) )
        {
            // a pack with hidden names that is not listable has no names: the tags are all there is
            if ( HasHiddenNames() )
                continue;
            return Fail( STATUS_DAMAGED, "An entry has no valid name in a pack with open names" );
        }
        if ( !CGupPackFormat::IsCanonicalPath( name ) )
            return Fail( STATUS_DAMAGED, "An entry has a name that is not a canonical path" );

        UInt8 expectedTag[ 16 ];
        ComputePathTag( name, expectedTag );
        if ( 0 != memcmp( expectedTag, entry.pathTag, 16 ) )
            return Fail( STATUS_DAMAGED, "The path tag of an entry does not match its name" );

        if ( !names.insert( name ).second )
            return Fail( STATUS_DAMAGED, "The pack has two entries with the same name" );
    }

    // a file cannot be a directory of other entries too (for an archive the mount paths would collide)
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        if ( 0 != ( m_entries[ i ].flags & CGupPackFormat::EntryFlagDirectory ) )
            continue;
        CORE::CString name;
        if ( !GetEntryName( m_entries[ i ], name ) )
            continue;
        const CORE::CString prefix = name + "/";
        TNameSet::const_iterator n = names.lower_bound( prefix );
        if ( n != names.end() && 0 == strncmp( (*n).C_String(), prefix.C_String(), CGupPackFormat::ByteLength( prefix ) ) )
            return Fail( STATUS_DAMAGED, "The path of an entry that is not a directory is the directory of another entry" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ValidateEntries( void )
{GUCEF_TRACE;

    const UInt32 blockCount = (UInt32) m_blocks.size();
    UInt64 totalBlockRefs = 0;
    bool anyStream = false;
    UInt32 equalTagRun = 0;

    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const SGupPackEntry& e = m_entries[ i ];

        // order and equal tag runs
        if ( i > 0 )
        {
            const int cmp = memcmp( m_entries[ i - 1 ].pathTag, e.pathTag, 16 );
            if ( cmp > 0 )
                return Fail( STATUS_DAMAGED, "The entry table is not sorted by path tag" );
            if ( cmp == 0 )
            {
                ++equalTagRun;
                if ( HasHiddenNames() )
                    return Fail( STATUS_DAMAGED, "Two entries of a pack with hidden names have the same path tag" );
                if ( equalTagRun >= 8 )
                    return Fail( STATUS_DAMAGED, "The entry table has a run of more than 8 equal path tags" );
                CORE::CString previousName, name;
                GetEntryName( m_entries[ i - 1 ], previousName );
                GetEntryName( e, name );
                if ( !( previousName < name ) )
                    return Fail( STATUS_DAMAGED, "Entries with equal path tags are not ordered by name" );
            }
            else
            {
                equalTagRun = 0;
            }
        }

        if ( 0 != ( e.flags & ~( CGupPackFormat::EntryFlagTombstone | CGupPackFormat::EntryFlagIsArchive | CGupPackFormat::EntryFlagPassthrough |
                                 CGupPackFormat::EntryFlagCompressed | CGupPackFormat::EntryFlagStreamCompressed | CGupPackFormat::EntryFlagDirectory ) ) )
            return Fail( STATUS_DAMAGED, "An entry has undefined flag bits" );
        if ( 0 != ( e.flags & CGupPackFormat::EntryFlagDirectory ) )
        {
            // an empty directory: nothing but a name
            if ( e.flags != CGupPackFormat::EntryFlagDirectory || e.blockCount != 0 || e.size != 0 || e.offsetInFirstBlock != 0 ||
                 e.codecIdx != CGupPackFormat::NoIndex16 || e.archiveTypeIdx != CGupPackFormat::NoIndex16 )
                return Fail( STATUS_DAMAGED, "A directory entry has content or flags that a directory cannot have" );
            if ( !HasIncompat( CGupPackFormat::IncompatDirectoryEntries ) )
                return Fail( STATUS_DAMAGED, "A directory entry is used without the directory entries feature bit" );
            continue;
        }
        if ( 0 != ( e.flags & CGupPackFormat::EntryFlagTombstone ) )
        {
            // a tombstone hides the entry of the base that has its path: it is a name and nothing else
            if ( !m_hasBase )
                return Fail( STATUS_DAMAGED, "An entry is a tombstone in a pack without a base binding" );
            if ( e.flags != CGupPackFormat::EntryFlagTombstone || e.blockCount != 0 || e.size != 0 || e.offsetInFirstBlock != 0 ||
                 e.codecIdx != CGupPackFormat::NoIndex16 || e.archiveTypeIdx != CGupPackFormat::NoIndex16 )
                return Fail( STATUS_DAMAGED, "A tombstone has content or flags that a tombstone cannot have" );
            continue;
        }

        const bool compressed = 0 != ( e.flags & CGupPackFormat::EntryFlagCompressed );
        const bool stream = 0 != ( e.flags & CGupPackFormat::EntryFlagStreamCompressed );
        const bool passthrough = 0 != ( e.flags & CGupPackFormat::EntryFlagPassthrough );
        if ( stream && !compressed )
            return Fail( STATUS_DAMAGED, "An entry is stream compressed but not compressed" );
        if ( compressed != ( e.codecIdx != CGupPackFormat::NoIndex16 ) )
            return Fail( STATUS_DAMAGED, "The compressed flag of an entry does not match its codec index" );
        if ( compressed && ( e.codecIdx >= m_codecs.size() || m_codecs[ e.codecIdx ].family != CORE::CoreCodecTypes::CompressionCodec ) )
            return Fail( STATUS_DAMAGED, "An entry names a codec that is not a compression codec" );
        if ( passthrough && compressed )
            return Fail( STATUS_DAMAGED, "A passthrough entry is compressed" );
        if ( stream )
        {
            anyStream = true;
            if ( e.size > m_limits.maxStreamEntrySize )
                return Fail( STATUS_LIMIT, "A stream compressed entry is larger than the limit" );
        }

        if ( e.archiveTypeIdx != CGupPackFormat::NoIndex16 && ( e.archiveTypeIdx == 0 || e.archiveTypeIdx > m_archiveTypes.size() ) )
            return Fail( STATUS_DAMAGED, "An entry names an archive type that is not in the manifest" );

        // extensions
        if ( e.extSize == 0 )
        {
            if ( e.extOffset != 0 )
                return Fail( STATUS_DAMAGED, "An entry without extensions has an extension offset" );
        }
        else if ( e.extOffset > m_extensions.GetDataSize() || e.extSize > m_extensions.GetDataSize() - e.extOffset )
            return Fail( STATUS_DAMAGED, "The extensions of an entry lie outside of the extension section" );

        // blocks
        if ( e.blockCount == 0 )
        {
            if ( e.size != 0 || e.offsetInFirstBlock != 0 )
                return Fail( STATUS_DAMAGED, "An entry without blocks has a size" );
            continue;
        }
        if ( e.firstBlock >= blockCount || e.blockCount > blockCount - e.firstBlock )
            return Fail( STATUS_DAMAGED, "An entry refers to blocks that do not exist" );
        totalBlockRefs += e.blockCount;
        if ( totalBlockRefs > (UInt64) m_limits.maxBlocks * 4 )
            return Fail( STATUS_LIMIT, "The entries refer to more blocks than the limit" );

        const UInt64 plainSum = m_blockPlainStart[ (size_t) e.firstBlock + e.blockCount ] - m_blockPlainStart[ e.firstBlock ];
        const SGupPackBlock& first = m_blocks[ e.firstBlock ];
        const bool solid = 0 != ( first.flags & CGupPackFormat::BlockFlagSolid );

        if ( solid )
        {
            if ( e.blockCount != 1 || stream || passthrough )
                return Fail( STATUS_DAMAGED, "An entry in a solid block does not follow the rules of solid blocks" );
            if ( first.codecIdx != CGupPackFormat::NoIndex16 && first.codecIdx != e.codecIdx )
                return Fail( STATUS_DAMAGED, "An entry in a solid block uses another codec than the block" );
            if ( (UInt64) e.offsetInFirstBlock + e.size > first.plainSize )
                return Fail( STATUS_DAMAGED, "An entry in a solid block lies outside of the block" );
            continue;
        }

        if ( e.offsetInFirstBlock != 0 )
            return Fail( STATUS_DAMAGED, "An entry that is not in a solid block has an offset in its first block" );

        for ( UInt32 b = 0; b < e.blockCount; ++b )
        {
            const SGupPackBlock& block = m_blocks[ e.firstBlock + b ];
            if ( 0 != ( block.flags & CGupPackFormat::BlockFlagSolid ) )
                return Fail( STATUS_DAMAGED, "An entry mixes solid and other blocks" );
            if ( stream || !compressed )
            {
                if ( block.codecIdx != CGupPackFormat::NoIndex16 )
                    return Fail( STATUS_DAMAGED, "An entry that is not block compressed has a compressed block" );
            }
            else if ( block.codecIdx != CGupPackFormat::NoIndex16 && block.codecIdx != e.codecIdx )
                return Fail( STATUS_DAMAGED, "A block of an entry uses another codec than the entry" );
            if ( passthrough && 0 == ( block.flags & CGupPackFormat::BlockFlagPassthrough ) )
                return Fail( STATUS_DAMAGED, "A block of a passthrough entry is not marked as passthrough" );
        }

        if ( !stream && plainSum != e.size )
            return Fail( STATUS_DAMAGED, "The size of an entry does not follow from its blocks" );
        if ( stream && plainSum == 0 )
            return Fail( STATUS_DAMAGED, "A stream compressed entry has no data" );
    }

    if ( anyStream && !HasIncompat( CGupPackFormat::IncompatStreamCompression ) )
        return Fail( STATUS_DAMAGED, "A stream compressed entry is used without the stream compression feature bit" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ValidateLocations( void )
{GUCEF_TRACE;

    // the blocks that follow the first block of a passthrough entry are not aligned
    GUCEF::vector< UInt8 > followsInRun( m_blocks.size(), 0 );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const SGupPackEntry& e = m_entries[ i ];
        if ( 0 == ( e.flags & CGupPackFormat::EntryFlagPassthrough ) || e.blockCount == 0 )
            continue;
        for ( UInt32 b = 1; b < e.blockCount; ++b )
        {
            const UInt32 index = e.firstBlock + b;
            const SGupPackBlockLocation& previous = m_locations[ index - 1 ];
            const SGupPackBlockLocation& current = m_locations[ index ];
            if ( previous.volumeIndex != current.volumeIndex || current.offset != previous.offset + m_blocks[ index - 1 ].storedSize )
                return Fail( STATUS_DAMAGED, "The blocks of a passthrough entry are not contiguous" );
            followsInRun[ index ] = 1;
        }
    }

    // the occupied regions of the index, sorted, to find blocks that overlap them
    GUCEF::vector< SInterval > intervals;
    SInterval header;
    header.start = 0;
    header.end = m_header.headerSize;
    intervals.push_back( header );
    SInterval table;
    table.start = m_header.sectionTableOffset;
    table.end = m_header.sectionTableOffset + (UInt64) m_header.sectionCount * m_header.sectionEntrySize;
    intervals.push_back( table );
    for ( size_t i = 0; i < m_sections.size(); ++i )
    {
        if ( m_sections[ i ].storedSize == 0 )
            continue;
        SInterval s;
        s.start = m_sections[ i ].offset;
        s.end = m_sections[ i ].offset + m_sections[ i ].storedSize;
        intervals.push_back( s );
    }
    std::sort( intervals.begin(), intervals.end(), IntervalLess );

    const UInt64 alignment = (UInt64) 1 << m_header.blockAlignmentLog2;
    for ( size_t i = 0; i < m_blocks.size(); ++i )
    {
        const SGupPackBlockLocation& location = m_locations[ i ];
        if ( m_header.layout == 1 )
        {
            // the blocks of a split pack are in volumes: the index file holds none, and the size of a volume is checked when it is opened
            if ( location.volumeIndex >= m_volumes.size() )
                return Fail( STATUS_DAMAGED, "A block is in a volume that does not exist" );
            if ( location.offset < (UInt64) CGupPackFormat::VolumeHeaderSize )
                return Fail( STATUS_DAMAGED, "A block overlaps the header of a volume" );
            if ( location.offset > ~(UInt64) 0 - m_blocks[ i ].storedSize )
                return Fail( STATUS_DAMAGED, "A block lies outside of its volume" );
            if ( !followsInRun[ i ] && 0 != ( location.offset % alignment ) )
                return Fail( STATUS_DAMAGED, "A block is not aligned" );
            const UInt64 blockEnd = location.offset + m_blocks[ i ].storedSize;
            if ( blockEnd > m_volumes[ location.volumeIndex ].requiredSize )
                m_volumes[ location.volumeIndex ].requiredSize = blockEnd;
            continue;
        }
        if ( location.volumeIndex != 0 )
            return Fail( STATUS_DAMAGED, "A block of a pack in the single file layout is in another volume" );
        if ( location.offset > m_sourceSize || m_blocks[ i ].storedSize > m_sourceSize - location.offset )
            return Fail( STATUS_DAMAGED, "A block lies outside of the file" );
        if ( !followsInRun[ i ] && 0 != ( location.offset % alignment ) )
            return Fail( STATUS_DAMAGED, "A block is not aligned" );

        const UInt64 start = location.offset;
        const UInt64 end = start + m_blocks[ i ].storedSize;
        // the first interval that ends after the block starts
        size_t lo = 0, hi = intervals.size();
        while ( lo < hi )
        {
            const size_t mid = lo + ( hi - lo ) / 2;
            if ( intervals[ mid ].end > start )
                hi = mid;
            else
                lo = mid + 1;
        }
        if ( lo < intervals.size() && intervals[ lo ].start < end )
            return Fail( STATUS_DAMAGED, "A block overlaps the header or a section" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackIndex::ComputePathTag( const CORE::CString& canonicalPath, UInt8* tag16 ) const
{GUCEF_TRACE;

    if ( HasHiddenNames() )
    {
        const SGupPackKeySet* keys = GetKeySet( m_pathTagKeyIdx );
        if ( GUCEF_NULL != keys )
        {
            UInt8 mac[ 32 ];
            CORE::CHmacSha256::Mac( keys->pathTagKey, 32, canonicalPath.C_String(), CGupPackFormat::ByteLength( canonicalPath ), mac );
            memcpy( tag16, mac, 16 );
            return;
        }
        // without the key no name can be found: a tag that no entry has
        memset( tag16, 0xFF, 16 );
        return;
    }
    CGupPackFormat::MakeOpenPathTag( canonicalPath, m_header.packId, tag16 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::IsVerified( void ) const
{GUCEF_TRACE;

    return m_verified;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::HasEncryptedBlocks( void ) const
{GUCEF_TRACE;

    return HasIncompat( CGupPackFormat::IncompatEncryptedBlocks );
}

/*-------------------------------------------------------------------------*/

const SGupPackKeySet*
CGupPackIndex::GetKeySet( UInt16 keyIdx ) const
{GUCEF_TRACE;

    if ( keyIdx >= m_keySets.size() || !m_keySets[ keyIdx ].valid )
        return GUCEF_NULL;
    return &m_keySets[ keyIdx ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetCodecName( UInt16 codecIdx, CORE::CString& name ) const
{GUCEF_TRACE;

    if ( codecIdx >= m_codecNames.size() )
        return false;
    name = m_codecNames[ codecIdx ];
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CGupPackIndex::GetCodecNamePtr( UInt16 codecIdx ) const
{GUCEF_TRACE;

    return codecIdx < m_codecNames.size() ? &m_codecNames[ codecIdx ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32 CGupPackIndex::GetClaimedProfile( void ) const { return m_claimedProfile; }
UInt32 CGupPackIndex::GetChannel( void ) const { return m_channel; }

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseCipherTable( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeCipherTable );
    m_cipherCount = section->recordCount;
    if ( m_cipherCount > 1 )
        return Fail( STATUS_UNSUPPORTED, "A pack with more than one cipher is not supported by this reader yet" );
    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    for ( UInt32 i = 0; i < m_cipherCount; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        CORE::CString family, type;
        if ( !GetString( CGupPackFormat::ReadU32( r ), family ) || !GetString( CGupPackFormat::ReadU32( r + 4 ), type ) )
            return Fail( STATUS_DAMAGED, "A cipher table row names a string that is not in the string table" );
        if ( family != CORE::CoreCodecTypes::EncryptionCodec || type != CGupPackCrypto::CipherTypeName() )
            return Fail( STATUS_UNSUPPORTED, "The cipher " + family + "/" + type + " is not supported by this reader" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseVolumes( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeVolumeTable );
    const UInt32 count = section->recordCount;
    if ( count == 0 )
        return Fail( STATUS_DAMAGED, "A split pack has no volumes" );
    if ( count > m_limits.maxVolumes )
        return Fail( STATUS_LIMIT, "The pack has too many volumes" );
    if ( data.GetDataSize() < (UInt64) count * section->recordSize )
        return Fail( STATUS_DAMAGED, "The volume table is shorter than its records" );

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_volumes.clear();
    m_volumes.reserve( count );
    for ( UInt32 i = 0; i < count; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        if ( CGupPackFormat::ReadU32( r ) != i )
            return Fail( STATUS_DAMAGED, "A volume record is not at the position of its volume index" );
        SGupPackVolume volume;
        volume.flags = CGupPackFormat::ReadU32( r + 4 );
        if ( 0 != volume.flags )
            return Fail( STATUS_DAMAGED, "A volume has undefined flag bits" );
        volume.maxSize = CGupPackFormat::ReadU64( r + 8 );
        memcpy( volume.volumeId, r + 16, 16 );
        volume.requiredSize = 0;
        for ( UInt32 other = 0; other < i; ++other )
            if ( 0 == memcmp( m_volumes[ other ].volumeId, volume.volumeId, 16 ) )
                return Fail( STATUS_DAMAGED, "Two volumes have the same volume id" );
        m_volumes.push_back( volume );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::ParseKeyTable( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const SGupPackSectionEntry* section = FindSection( CGupPackFormat::SectionTypeKeyTable );
    m_keyCount = section->recordCount;
    if ( m_keyCount > 16 )
        return Fail( STATUS_LIMIT, "The pack has too many keys" );
    if ( m_keyCount == 0 )
        return true;
    if ( m_cipherCount == 0 )
        return Fail( STATUS_DAMAGED, "The pack has keys but no cipher" );

    // the keys are made available by the application, nothing in the pack is a key
    IGupPackKeyProvider* provider = m_havePolicy ? m_policy.GetKeyProvider() : GUCEF_NULL;
    if ( GUCEF_NULL == provider )
    {
        if ( !m_havePolicy || !m_policy.GetAllowKeylessAccess() )
            return Fail( STATUS_REFUSED, "The pack needs keys and the policy has no key provider" );

        // work that only moves sealed bytes: the keys are named and not derived, a block cannot be opened and a section that is protected is refused
        m_keySets.clear();
        for ( UInt32 i = 0; i < m_keyCount; ++i )
        {
            SGupPackKeySet unavailable;
            unavailable.valid = false;
            m_keySets.push_back( unavailable );
        }
        m_keysNamedOnly = true;
        return true;
    }

    const UInt8* p = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_keySets.clear();
    m_keySets.reserve( m_keyCount );
    for ( UInt32 i = 0; i < m_keyCount; ++i )
    {
        const UInt8* r = p + (size_t) i * section->recordSize;
        const UInt32 generation = CGupPackFormat::ReadU32( r + 32 );
        const UInt16 cipherIdx = CGupPackFormat::ReadU16( r + 36 );
        const UInt16 releaseMode = CGupPackFormat::ReadU16( r + 38 );
        if ( cipherIdx >= m_cipherCount )
            return Fail( STATUS_DAMAGED, "A key names a cipher that does not exist" );
        if ( releaseMode != 0 )
            return Fail( STATUS_UNSUPPORTED, "Keys that are released online are not supported by this reader yet" );

        UInt8 contentKey[ 32 ];
        if ( !provider->GetContentKey( r, r + 16, generation, contentKey ) )
            return Fail( STATUS_REFUSED, "The key provider has not got the key that the pack needs" );
        SGupPackKeySet keys;
        const bool derived = CGupPackCrypto::DeriveKeys( contentKey, m_header.titleId, r, r + 16, generation, CGupPackCrypto::CipherTypeName(), keys );
        CORE::SecureWipe( contentKey, sizeof( contentKey ) );
        if ( !derived )
            return Fail( STATUS_REFUSED, "The keys cannot be derived: is there a hkdf implementation?" );
        m_keySets.push_back( keys );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::CheckIdentity( void )
{GUCEF_TRACE;

    if ( !m_havePolicy )
        return true;
    if ( !m_policy.IsTitleAllowed( m_header.titleId ) )
        return Fail( STATUS_REFUSED, "The pack is of a title that the policy does not accept" );
    if ( !m_policy.IsPackAllowed( m_header.packId ) )
        return Fail( STATUS_REFUSED, "The pack is not one of the packs that the policy accepts" );
    if ( m_header.generation < m_policy.GetMinimumGeneration() )
        return Fail( STATUS_REFUSED, "The generation of the pack is older than the policy accepts" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::VerifySignedRoot( CORE::CIOAccess& source )
{GUCEF_TRACE;

    // a pack that is signed needs something to check the signature against
    if ( !m_havePolicy || m_policy.GetTrustAnchorCount() == 0 )
    {
        if ( m_havePolicy && m_policy.GetAcceptUnverified() )
            return CheckIdentity();                // for development: the pack is used as it is, and it is not verified
        return Fail( STATUS_REFUSED, "The pack is signed and the policy has no trust anchor to check the signature against" );
    }

    const SGupPackSectionEntry* rootSection = FindSection( CGupPackFormat::SectionTypeSignedRoot );
    const SGupPackSectionEntry* sigSection = FindSection( CGupPackFormat::SectionTypeSignatureTable );
    CORE::CDynamicBuffer root( (UInt32) rootSection->storedSize, true );
    root.SetDataSize( (UInt32) rootSection->storedSize );
    CORE::CDynamicBuffer signatures( (UInt32) sigSection->storedSize, true );
    signatures.SetDataSize( (UInt32) sigSection->storedSize );
    if ( !ReadAt( source, rootSection->offset, root.GetBufferPtr(), (UInt32) rootSection->storedSize ) ||
         !ReadAt( source, sigSection->offset, signatures.GetBufferPtr(), (UInt32) sigSection->storedSize ) )
        return Fail( STATUS_IO_ERROR, "The signed root cannot be read" );

    const UInt32 wordCount = m_header.wordCount;
    const UInt32 fixedSize = (UInt32) CGupPackFormat::SignedRootFixedSize + 24 * wordCount;
    const UInt8* r = static_cast< const UInt8* >( root.GetConstBufferPtr() );
    if ( root.GetDataSize() < fixedSize )
        return Fail( STATUS_DAMAGED, "The signed root is too small" );
    if ( sigSection->recordSize < (UInt32) CGupPackFormat::SignatureRecordSize || sigSection->recordCount == 0 || sigSection->recordCount > 8 )
        return Fail( STATUS_DAMAGED, "The signature table is not valid" );

    // the signature is checked before anything else of the root is believed. The channel only chooses which anchors are tried
    const UInt32 claimedChannel = CGupPackFormat::ReadU32( r + 40 );
    UInt8 signatureInput[ 64 ];
    UInt32 signatureInputSize = 0;
    CGupPackCrypto::MakeSignatureInput( root.GetConstBufferPtr(), root.GetDataSize(), signatureInput, signatureInputSize );
    const UInt8* records = static_cast< const UInt8* >( signatures.GetConstBufferPtr() );
    bool verified = false;
    for ( UInt32 rec = 0; rec < sigSection->recordCount && !verified; ++rec )
    {
        const UInt8* record = records + (size_t) rec * sigSection->recordSize;
        if ( CGupPackFormat::ReadU16( record ) != 1 )
            continue;               // an algorithm that this reader does not know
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
        return Fail( STATUS_REFUSED, "No signature of the pack verifies against a trust anchor of the policy" );

    // now the root can be read, and it has to agree with the header
    if ( 0 != memcmp( r, "GUPPACK1/root\0\0\0", 16 ) || CGupPackFormat::ReadU32( r + 16 ) != 1 )
        return Fail( STATUS_UNSUPPORTED, "The signed root has an unknown version" );
    const UInt32 rowCount = CGupPackFormat::ReadU32( r + 20 );
    if ( rowCount > (UInt32) CGupPackFormat::MaxSectionCount || root.GetDataSize() != fixedSize + (UInt64) rowCount * CGupPackFormat::SignedRootRowSize )
        return Fail( STATUS_DAMAGED, "The signed root has a size that does not fit its rows" );

    if ( CGupPackFormat::ReadU16( r + 24 ) != m_header.formatMajor || CGupPackFormat::ReadU16( r + 26 ) != m_header.formatMinor ||
         CGupPackFormat::ReadU32( r + 28 ) != m_header.headerSize || r[ 32 ] != m_header.blockAlignmentLog2 || r[ 33 ] != m_header.viewGranularityLog2 ||
         r[ 34 ] != m_header.layout || r[ 35 ] != m_header.extWordCount ||
         0 != memcmp( r + 48, m_header.packId, 16 ) || 0 != memcmp( r + 64, m_header.titleId, 16 ) || CGupPackFormat::ReadU64( r + 80 ) != m_header.generation )
        return Fail( STATUS_DAMAGED, "The header does not agree with the signed root" );
    for ( UInt32 k = 0; k < wordCount; ++k )
    {
        const UInt8* triple = r + CGupPackFormat::SignedRootFixedSize + 24 * k;
        // the bits of the roCompat set that describe the local state are not signed
        const UInt64 ro = k == 0 ? ( m_header.roCompat[ 0 ] & ~( CGupPackFormat::Bit( CGupPackFormat::RoCompatFreeExtents ) | CGupPackFormat::Bit( CGupPackFormat::RoCompatUpdateJournal ) ) ) : m_header.roCompat[ k ];
        if ( CGupPackFormat::ReadU64( triple ) != m_header.compat[ k ] || CGupPackFormat::ReadU64( triple + 8 ) != ro || CGupPackFormat::ReadU64( triple + 16 ) != m_header.incompat[ k ] )
            return Fail( STATUS_DAMAGED, "The feature words of the header do not agree with the signed root" );
    }

    // what the policy says about this pack
    m_claimedProfile = CGupPackFormat::ReadU32( r + 36 );
    m_channel = claimedChannel;

    // the base that a patch pack binds, and the digest that a patch of this pack binds in turn
    memcpy( m_basePackId, r + 88, 16 );
    memcpy( m_baseRootDigest, r + 104, 32 );
    m_hasBase = false;
    for ( UInt32 b = 0; b < 48; ++b )
        if ( 0 != r[ 88 + b ] )
            m_hasBase = true;
    if ( m_hasBase != HasIncompat( CGupPackFormat::IncompatOverlay ) )
        return Fail( STATUS_DAMAGED, "The overlay feature bit and the base binding of the signed root do not agree" );
    CORE::CSha256::Hash( root.GetConstBufferPtr(), root.GetDataSize(), m_rootDigest );
    if ( !CheckIdentity() )
        return false;

    // the application's own record of what it accepted before: an old signed pack is not accepted again
    IGupPackStateStore* stateStore = m_policy.GetStateStore();
    UInt64 highWater = 0;
    if ( GUCEF_NULL != stateStore && stateStore->GetHighWater( m_header.packId, highWater ) && m_header.generation < highWater )
        return Fail( STATUS_REFUSED, "The generation of the pack is older than a generation that was accepted before" );

    // the release catalog: the pack has to be one that it lists, in a generation that it still accepts
    const TGupPackCatalogPtr& catalog = m_policy.GetCatalog();
    if ( !catalog.IsNULL() )
    {
        const SGupPackCatalogEntry* listed = catalog->Find( m_header.packId );
        if ( GUCEF_NULL == listed )
            return Fail( STATUS_REFUSED, "The release catalog does not list the pack" );
        if ( 0 != ( listed->flags & CGupPackCatalog::FlagRevoked ) )
            return Fail( STATUS_REFUSED, "The release catalog has revoked the pack" );
        if ( m_header.generation < listed->minGeneration )
            return Fail( STATUS_REFUSED, "The generation of the pack is older than the release catalog accepts" );
        if ( m_header.generation > listed->generation )
            return Fail( STATUS_REFUSED, "The pack is newer than the release catalog knows" );
        if ( m_header.generation == listed->generation && !CORE::CSha256::ConstantTimeEquals( m_rootDigest, listed->rootDigest, 32 ) )
            return Fail( STATUS_REFUSED, "The pack is not the one that the release catalog lists for its generation" );
    }

    // the rows: one for every signed section, equal to the section table entry
    const UInt8* rows = r + fixedSize;
    UInt32 previousType = 0;
    for ( UInt32 i = 0; i < rowCount; ++i )
    {
        const UInt8* row = rows + (size_t) i * CGupPackFormat::SignedRootRowSize;
        SRootRow rootRow;
        rootRow.typeId = CGupPackFormat::ReadU32( row );
        if ( rootRow.typeId < (UInt32) CGupPackFormat::SectionTypeManifest || rootRow.typeId > (UInt32) CGupPackFormat::SectionTypeDictionaries || ( i > 0 && rootRow.typeId <= previousType ) )
            return Fail( STATUS_DAMAGED, "The rows of the signed root are not sorted, unique and of signed sections" );
        previousType = rootRow.typeId;
        const SGupPackSectionEntry* section = FindSection( rootRow.typeId );
        if ( GUCEF_NULL == section )
            return Fail( STATUS_DAMAGED, "The signed root has a row for a section that the pack does not have" );
        if ( CGupPackFormat::ReadU16( row + 4 ) != section->sectionVersion || CGupPackFormat::ReadU16( row + 6 ) != section->flags ||
             CGupPackFormat::ReadU32( row + 8 ) != section->recordSize || CGupPackFormat::ReadU32( row + 12 ) != section->recordCount ||
             CGupPackFormat::ReadU64( row + 16 ) != section->storedSize || CGupPackFormat::ReadU64( row + 24 ) != section->plainSize ||
             CGupPackFormat::ReadU16( row + 32 ) != section->codecIdx || CGupPackFormat::ReadU16( row + 34 ) != section->cipherIdx ||
             CGupPackFormat::ReadU16( row + 36 ) != section->keyIdx )
            return Fail( STATUS_DAMAGED, "The section table does not agree with the signed root" );
        memcpy( rootRow.digest, row + 40, 32 );
        m_rootRows.push_back( rootRow );
    }
    for ( size_t i = 0; i < m_sections.size(); ++i )
    {
        const UInt32 typeId = m_sections[ i ].typeId;
        if ( typeId < (UInt32) CGupPackFormat::SectionTypeManifest || typeId > (UInt32) CGupPackFormat::SectionTypeDictionaries )
            continue;
        bool hasRow = false;
        for ( size_t k = 0; k < m_rootRows.size(); ++k )
            if ( m_rootRows[ k ].typeId == typeId )
                hasRow = true;
        if ( !hasRow )
            return Fail( STATUS_DAMAGED, "The pack has a signed section that the signed root does not name" );
    }
    m_verified = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::CheckProfile( void )
{GUCEF_TRACE;

    const UInt32 profile = m_havePolicy ? m_policy.GetRequiredProfile() : 0;
    if ( profile >= 4 )
        return Fail( STATUS_UNSUPPORTED, "Profile 4 is not supported by this reader yet" );
    if ( profile >= 1 && !m_verified )
        return Fail( STATUS_REFUSED, "The policy requires a pack that is signed and verified" );
    if ( profile >= 2 )
    {
        for ( size_t i = 0; i < m_blocks.size(); ++i )
            if ( m_blocks[ i ].cipherIdx == CGupPackFormat::NoIndex16 && 0 == ( m_blocks[ i ].flags & CGupPackFormat::BlockFlagPassthrough ) )
                return Fail( STATUS_REFUSED, "The policy requires encrypted blocks and the pack has a block that is not" );
    }
    if ( profile >= 3 )
    {
        if ( !HasHiddenNames() || !HasIncompat( CGupPackFormat::IncompatProtectedSections ) )
            return Fail( STATUS_REFUSED, "The policy requires hidden names and protected sections" );
        for ( size_t i = 0; i < m_sections.size(); ++i )
        {
            const UInt32 typeId = m_sections[ i ].typeId;
            const bool mustBeProtected = typeId == (UInt32) CGupPackFormat::SectionTypeEntryTable || typeId == (UInt32) CGupPackFormat::SectionTypeNameTable ||
                                         typeId == (UInt32) CGupPackFormat::SectionTypeMetadataTable || typeId == (UInt32) CGupPackFormat::SectionTypeEntryExtensions ||
                                         typeId == (UInt32) CGupPackFormat::SectionTypeLoadGroups;
            if ( mustBeProtected && 0 == ( m_sections[ i ].flags & CGupPackFormat::SectionFlagProtected ) )
                return Fail( STATUS_REFUSED, "The policy requires protected sections and a section of the pack is not" );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::FindEntry( const CORE::CString& canonicalPath, UInt32& entryIndex ) const
{GUCEF_TRACE;

    UInt8 tag[ 16 ];
    ComputePathTag( canonicalPath, tag );

    size_t lo = 0, hi = m_entries.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( memcmp( m_entries[ mid ].pathTag, tag, 16 ) < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    for ( size_t i = lo; i < m_entries.size() && 0 == memcmp( m_entries[ i ].pathTag, tag, 16 ); ++i )
    {
        // in a pack with hidden names the keyed tag is what identifies an entry (there are no equal tags)
        CORE::CString name;
        if ( HasHiddenNames() || ( GetEntryName( m_entries[ i ], name ) && name == canonicalPath ) )
        {
            entryIndex = (UInt32) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetEntryExtensions( const SGupPackEntry& entry, const UInt8*& data, UInt32& size ) const
{GUCEF_TRACE;

    if ( entry.extSize == 0 )
        return false;
    data = static_cast< const UInt8* >( m_extensions.GetConstBufferPtr() ) + entry.extOffset;
    size = entry.extSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetEntryModificationTimeMs( const SGupPackEntry& entry, UInt64& unixMilliseconds ) const
{GUCEF_TRACE;

    const UInt8* value = GUCEF_NULL;
    UInt32 size = 0;
    if ( !GetEntryExtension( entry, CGupPackFormat::ExtModificationTime, value, size ) || size != 8 )
        return false;
    unixMilliseconds = CGupPackFormat::ReadU64( value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackIndex::GetEntryExtension( const SGupPackEntry& entry, UInt16 itemType, const UInt8*& value, UInt32& valueSize ) const
{GUCEF_TRACE;

    if ( entry.extSize == 0 )
        return false;
    const UInt8* base = static_cast< const UInt8* >( m_extensions.GetConstBufferPtr() ) + entry.extOffset;
    UInt32 pos = 0;
    for ( ;; )
    {
        UInt16 type = 0, flags = 0;
        const UInt8* v = GUCEF_NULL;
        UInt32 length = 0;
        const int result = NextTlv( base, entry.extSize, pos, type, flags, v, length );
        if ( result <= 0 )
            return false;
        if ( type == itemType )
        {
            value = v;
            valueSize = length;
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackIndex::GetEntryArchiveType( const SGupPackEntry& entry ) const
{GUCEF_TRACE;

    if ( entry.archiveTypeIdx != CGupPackFormat::NoIndex16 && entry.archiveTypeIdx >= 1 && entry.archiveTypeIdx <= m_archiveTypes.size() )
        return m_archiveTypes[ entry.archiveTypeIdx - 1 ];
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
