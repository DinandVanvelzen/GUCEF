/*
 *  assetpluginMAX_TestApp: a compound file writer for the synthetic 3ds Max files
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

#include <string.h>

#include "TestMaxCfbWriter.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

static const UInt32 NoStreamId = 0xFFFFFFFF;
static const UInt32 FreeSector = 0xFFFFFFFF;
static const UInt32 EndOfChainSector = 0xFFFFFFFE;
static const UInt32 FatSectorMark = 0xFFFFFFFD;
static const UInt32 DifatSectorMark = 0xFFFFFFFC;
static const UInt32 MiniSectorSize = 64;
static const UInt32 DirEntrySize = 128;
static const UInt32 HeaderDifatCount = 109;

/*-------------------------------------------------------------------------*/

static void
PutLE16( UInt8* p, UInt16 v )
{
    p[ 0 ] = (UInt8) ( v & 0xFF );
    p[ 1 ] = (UInt8) ( v >> 8 );
}

/*-------------------------------------------------------------------------*/

static void
PutLE32( UInt8* p, UInt32 v )
{
    PutLE16( p, (UInt16) ( v & 0xFFFF ) );
    PutLE16( p + 2, (UInt16) ( v >> 16 ) );
}

/*-------------------------------------------------------------------------*/

static void
PutLE64( UInt8* p, UInt64 v )
{
    PutLE32( p, (UInt32) ( v & 0xFFFFFFFF ) );
    PutLE32( p + 4, (UInt32) ( v >> 32 ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
CeilDiv32( UInt64 value, UInt32 divisor )
{
    return (UInt32) ( ( value + divisor - 1 ) / divisor );
}

/*-------------------------------------------------------------------------*/

CTestMaxCfbWriter::CTestMaxCfbWriter( UInt16 majorVersion )
    : m_majorVersion( majorVersion )
    , m_cutoff( 4096 )
    , m_fragmentation( FRAGMENTATION_NONE )
    , m_extraFatSectors( 0 )
    , m_nodes()
    , m_sectorSize( 0 )
    , m_dirSectors()
    , m_miniFatSectors()
    , m_fatSectors()
    , m_difatSectors()
{
    SNode root;
    root.name = "Root Entry";
    root.isStorage = true;
    m_nodes.push_back( root );
}

/*-------------------------------------------------------------------------*/

void
CTestMaxCfbWriter::SetMiniStreamCutoff( UInt32 cutoff )
{
    m_cutoff = cutoff;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxCfbWriter::SetFragmentation( EFragmentation fragmentation )
{
    m_fragmentation = fragmentation;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxCfbWriter::SetExtraFatSectors( UInt32 count )
{
    m_extraFatSectors = count;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMaxCfbWriter::AddStorage( UInt32 parentIndex, const CORE::CString& name )
{
    SNode node;
    node.name = name;
    node.isStorage = true;
    node.parent = parentIndex;
    m_nodes.push_back( node );
    return (UInt32) m_nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMaxCfbWriter::AddStream( UInt32 parentIndex, const CORE::CString& name, const CORE::CDynamicBuffer& data )
{
    SNode node;
    node.name = name;
    node.isStorage = false;
    node.parent = parentIndex;
    node.data = data;
    m_nodes.push_back( node );
    return (UInt32) m_nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxCfbWriter::NameToUtf16( const CORE::CString& name, vector< UInt16 >& units )
{
    units.clear();
    const UInt8* p = reinterpret_cast< const UInt8* >( name.C_String() );
    const UInt32 length = (UInt32) strlen( name.C_String() );
    UInt32 i = 0;
    while ( i < length )
    {
        UInt32 cp = p[ i ];
        UInt32 extra = 0;
        if ( cp >= 0xF0 ) { cp &= 0x07; extra = 3; }
        else if ( cp >= 0xE0 ) { cp &= 0x0F; extra = 2; }
        else if ( cp >= 0xC0 ) { cp &= 0x1F; extra = 1; }
        ++i;
        while ( extra > 0 && i < length )
        {
            cp = ( cp << 6 ) | ( p[ i ] & 0x3F );
            ++i;
            --extra;
        }
        if ( cp >= 0x10000 )
        {
            cp -= 0x10000;
            units.push_back( (UInt16) ( 0xD800 + ( cp >> 10 ) ) );
            units.push_back( (UInt16) ( 0xDC00 + ( cp & 0x3FF ) ) );
        }
        else
        {
            units.push_back( (UInt16) cp );
        }
    }
    return units.size() <= 31;
}

/*-------------------------------------------------------------------------*/

int
CTestMaxCfbWriter::CompareNames( const vector< UInt16 >& a, const vector< UInt16 >& b )
{
    // [MS-CFB] 2.6.4: shorter names are less, equal lengths compare the upper cased units
    if ( a.size() != b.size() )
        return a.size() < b.size() ? -1 : 1;
    for ( size_t i=0; i<a.size(); ++i )
    {
        UInt16 ua = a[ i ] >= 'a' && a[ i ] <= 'z' ? (UInt16) ( a[ i ] - 32 ) : a[ i ];
        UInt16 ub = b[ i ] >= 'a' && b[ i ] <= 'z' ? (UInt16) ( b[ i ] - 32 ) : b[ i ];
        if ( ua != ub )
            return ua < ub ? -1 : 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMaxCfbWriter::BuildSiblingTree( const vector< UInt32 >& sorted, Int32 low, Int32 high, UInt32 depth, UInt32& maxDepth, vector< UInt32 >& depths )
{
    if ( low > high )
        return NoStreamId;

    const Int32 mid = low + ( high - low ) / 2;
    const UInt32 node = sorted[ mid ];
    depths[ node ] = depth;
    if ( depth > maxDepth )
        maxDepth = depth;
    m_nodes[ node ].left = BuildSiblingTree( sorted, low, mid - 1, depth + 1, maxDepth, depths );
    m_nodes[ node ].right = BuildSiblingTree( sorted, mid + 1, high, depth + 1, maxDepth, depths );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CTestMaxCfbWriter::AssignSectors( const vector< UInt32 >& streamNodes, bool mini, UInt32 firstSector )
{
    // the owners of the sectors in the order the sectors are handed out
    vector< UInt32 > slots;
    if ( FRAGMENTATION_INTERLEAVED == m_fragmentation )
    {
        vector< UInt32 > left( streamNodes.size() );
        bool any = true;
        for ( size_t i=0; i<streamNodes.size(); ++i )
            left[ i ] = CeilDiv32( m_nodes[ streamNodes[ i ] ].data.GetDataSize(), mini ? MiniSectorSize : m_sectorSize );
        while ( any )
        {
            any = false;
            for ( size_t i=0; i<streamNodes.size(); ++i )
            {
                if ( left[ i ] > 0 )
                {
                    slots.push_back( streamNodes[ i ] );
                    --left[ i ];
                    any = true;
                }
            }
        }
    }
    else
    {
        for ( size_t i=0; i<streamNodes.size(); ++i )
        {
            const UInt32 count = CeilDiv32( m_nodes[ streamNodes[ i ] ].data.GetDataSize(), mini ? MiniSectorSize : m_sectorSize );
            for ( UInt32 s=0; s<count; ++s )
                slots.push_back( streamNodes[ i ] );
        }
    }

    vector< UInt32 > order( slots.size() );
    for ( size_t k=0; k<order.size(); ++k )
        order[ k ] = (UInt32) k;
    if ( FRAGMENTATION_SHUFFLED == m_fragmentation )
    {
        // Fisher-Yates with a fixed generator, so the layout is the same on every run
        UInt32 state = 12345;
        for ( size_t k = order.size(); k > 1; --k )
        {
            state = state * 1103515245u + 12345u;
            const size_t j = ( state >> 8 ) % k;
            UInt32 t = order[ k-1 ]; order[ k-1 ] = order[ j ]; order[ j ] = t;
        }
    }
    for ( size_t k=0; k<slots.size(); ++k )
        m_nodes[ slots[ k ] ].chain.push_back( firstSector + order[ k ] );
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxCfbWriter::Build( CORE::CDynamicBuffer& image )
{
    m_sectorSize = 3 == m_majorVersion ? 512 : 4096;
    const UInt32 ss = m_sectorSize;
    const UInt32 perFat = ss / 4;

    m_dirSectors.clear();
    m_miniFatSectors.clear();
    m_fatSectors.clear();
    m_difatSectors.clear();
    for ( size_t i=0; i<m_nodes.size(); ++i )
    {
        m_nodes[ i ].left = NoStreamId;
        m_nodes[ i ].right = NoStreamId;
        m_nodes[ i ].child = NoStreamId;
        m_nodes[ i ].color = 1;
        m_nodes[ i ].isMini = false;
        m_nodes[ i ].chain.clear();
    }

    // names and the sibling trees
    vector< vector< UInt16 > > names( m_nodes.size() );
    for ( size_t i=1; i<m_nodes.size(); ++i )
    {
        if ( !NameToUtf16( m_nodes[ i ].name, names[ i ] ) )
            return false;
        if ( m_nodes[ i ].parent >= m_nodes.size() || !m_nodes[ m_nodes[ i ].parent ].isStorage )
            return false;
    }
    NameToUtf16( m_nodes[ 0 ].name, names[ 0 ] );

    vector< UInt32 > depths( m_nodes.size(), 0 );
    for ( size_t s=0; s<m_nodes.size(); ++s )
    {
        if ( !m_nodes[ s ].isStorage )
            continue;
        vector< UInt32 > sorted;
        for ( size_t i=1; i<m_nodes.size(); ++i )
        {
            if ( m_nodes[ i ].parent == s )
            {
                size_t at = sorted.size();
                sorted.push_back( (UInt32) i );
                while ( at > 0 && CompareNames( names[ sorted[ at-1 ] ], names[ sorted[ at ] ] ) > 0 )
                {
                    UInt32 t = sorted[ at-1 ]; sorted[ at-1 ] = sorted[ at ]; sorted[ at ] = t;
                    --at;
                }
            }
        }
        if ( sorted.empty() )
            continue;

        UInt32 maxDepth = 0;
        m_nodes[ s ].child = BuildSiblingTree( sorted, 0, (Int32) sorted.size() - 1, 0, maxDepth, depths );

        // red-black: the nodes of an incomplete last level are red, the others black
        const UInt32 count = (UInt32) sorted.size();
        const bool perfect = 0 == ( ( count + 1 ) & count );
        for ( size_t i=0; i<sorted.size(); ++i )
            m_nodes[ sorted[ i ] ].color = ( !perfect && depths[ sorted[ i ] ] == maxDepth ) ? 0 : 1;
    }

    // what goes where
    vector< UInt32 > miniStreams, regularStreams;
    UInt32 miniSectorTotal = 0;
    UInt32 regularSectorTotal = 0;
    for ( size_t i=1; i<m_nodes.size(); ++i )
    {
        if ( m_nodes[ i ].isStorage || 0 == m_nodes[ i ].data.GetDataSize() )
            continue;
        if ( m_nodes[ i ].data.GetDataSize() < m_cutoff )
        {
            m_nodes[ i ].isMini = true;
            miniStreams.push_back( (UInt32) i );
            miniSectorTotal += CeilDiv32( m_nodes[ i ].data.GetDataSize(), MiniSectorSize );
        }
        else
        {
            regularStreams.push_back( (UInt32) i );
            regularSectorTotal += CeilDiv32( m_nodes[ i ].data.GetDataSize(), ss );
        }
    }

    const UInt32 dirSectorCount = CeilDiv32( (UInt64) m_nodes.size() * DirEntrySize, ss );
    const UInt32 miniFatSectorCount = CeilDiv32( (UInt64) miniSectorTotal * 4, ss );
    const UInt32 miniStreamSectorCount = CeilDiv32( (UInt64) miniSectorTotal * MiniSectorSize, ss );
    const UInt32 base = dirSectorCount + miniFatSectorCount + miniStreamSectorCount + regularSectorTotal;

    UInt32 fatCount = 1;
    UInt32 difatCount = 0;
    for ( int round=0; round<32; ++round )
    {
        UInt32 needed = CeilDiv32( (UInt64) base + fatCount + difatCount, perFat ) + m_extraFatSectors;
        UInt32 difatNeeded = needed > HeaderDifatCount ? CeilDiv32( needed - HeaderDifatCount, perFat - 1 ) : 0;
        if ( needed == fatCount && difatNeeded == difatCount )
            break;
        fatCount = needed;
        difatCount = difatNeeded;
    }
    const UInt32 totalSectors = base + fatCount + difatCount;

    // sector numbers: directory, mini FAT, mini stream, data, FAT, DIFAT
    UInt32 next = 0;
    for ( UInt32 i=0; i<dirSectorCount; ++i ) m_dirSectors.push_back( next++ );
    for ( UInt32 i=0; i<miniFatSectorCount; ++i ) m_miniFatSectors.push_back( next++ );
    const UInt32 miniStreamFirst = next;
    for ( UInt32 i=0; i<miniStreamSectorCount; ++i ) m_nodes[ 0 ].chain.push_back( next++ );
    const UInt32 dataFirst = next;
    next += regularSectorTotal;
    for ( UInt32 i=0; i<fatCount; ++i ) m_fatSectors.push_back( next++ );
    for ( UInt32 i=0; i<difatCount; ++i ) m_difatSectors.push_back( next++ );

    AssignSectors( regularStreams, false, dataFirst );
    AssignSectors( miniStreams, true, 0 );

    // the FAT and the mini FAT
    vector< UInt32 > fat( (size_t) fatCount * perFat, FreeSector );
    vector< UInt32 > miniFat( (size_t) miniFatSectorCount * perFat, FreeSector );
    {
        vector< const vector< UInt32 >* > chains;
        chains.push_back( &m_dirSectors );
        chains.push_back( &m_miniFatSectors );
        chains.push_back( &m_nodes[ 0 ].chain );
        for ( size_t i=0; i<regularStreams.size(); ++i )
            chains.push_back( &m_nodes[ regularStreams[ i ] ].chain );
        for ( size_t c=0; c<chains.size(); ++c )
        {
            const vector< UInt32 >& chain = *chains[ c ];
            for ( size_t i=0; i<chain.size(); ++i )
                fat[ chain[ i ] ] = i + 1 < chain.size() ? chain[ i+1 ] : EndOfChainSector;
        }
        for ( size_t i=0; i<miniStreams.size(); ++i )
        {
            const vector< UInt32 >& chain = m_nodes[ miniStreams[ i ] ].chain;
            for ( size_t k=0; k<chain.size(); ++k )
                miniFat[ chain[ k ] ] = k + 1 < chain.size() ? chain[ k+1 ] : EndOfChainSector;
        }
        for ( size_t i=0; i<m_fatSectors.size(); ++i ) fat[ m_fatSectors[ i ] ] = FatSectorMark;
        for ( size_t i=0; i<m_difatSectors.size(); ++i ) fat[ m_difatSectors[ i ] ] = DifatSectorMark;
    }

    // the image
    vector< UInt8 > bytes( (size_t) ( (UInt64) totalSectors + 1 ) * ss, 0 );

    // header
    {
        UInt8* h = &bytes[ 0 ];
        static const UInt8 signature[ 8 ] = { 0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1 };
        memcpy( h, signature, 8 );
        PutLE16( h + 24, 0x003E );
        PutLE16( h + 26, m_majorVersion );
        PutLE16( h + 28, 0xFFFE );
        PutLE16( h + 30, 3 == m_majorVersion ? 9 : 12 );
        PutLE16( h + 32, 6 );
        PutLE32( h + 40, 3 == m_majorVersion ? 0 : dirSectorCount );
        PutLE32( h + 44, fatCount );
        PutLE32( h + 48, m_dirSectors[ 0 ] );
        PutLE32( h + 56, m_cutoff );
        PutLE32( h + 60, miniFatSectorCount > 0 ? m_miniFatSectors[ 0 ] : EndOfChainSector );
        PutLE32( h + 64, miniFatSectorCount );
        PutLE32( h + 68, difatCount > 0 ? m_difatSectors[ 0 ] : EndOfChainSector );
        PutLE32( h + 72, difatCount );
        for ( UInt32 i=0; i<HeaderDifatCount; ++i )
            PutLE32( h + 76 + i * 4, i < fatCount ? m_fatSectors[ i ] : FreeSector );
    }

    // DIFAT sectors
    for ( UInt32 d=0; d<difatCount; ++d )
    {
        UInt8* sector = &bytes[ (size_t) GetSectorOffset( m_difatSectors[ d ] ) ];
        for ( UInt32 i=0; i<perFat-1; ++i )
        {
            const UInt64 fatIndex = (UInt64) HeaderDifatCount + (UInt64) d * ( perFat - 1 ) + i;
            PutLE32( sector + i * 4, fatIndex < fatCount ? m_fatSectors[ (size_t) fatIndex ] : FreeSector );
        }
        PutLE32( sector + ( perFat - 1 ) * 4, d + 1 < difatCount ? m_difatSectors[ d+1 ] : EndOfChainSector );
    }

    // FAT and mini FAT sectors
    for ( UInt32 f=0; f<fatCount; ++f )
        for ( UInt32 i=0; i<perFat; ++i )
            PutLE32( &bytes[ (size_t) GetSectorOffset( m_fatSectors[ f ] ) + i * 4 ], fat[ (size_t) f * perFat + i ] );
    for ( UInt32 f=0; f<miniFatSectorCount; ++f )
        for ( UInt32 i=0; i<perFat; ++i )
            PutLE32( &bytes[ (size_t) GetSectorOffset( m_miniFatSectors[ f ] ) + i * 4 ], miniFat[ (size_t) f * perFat + i ] );

    // stream data
    for ( size_t i=0; i<regularStreams.size(); ++i )
    {
        const SNode& node = m_nodes[ regularStreams[ i ] ];
        const UInt32 size = node.data.GetDataSize();
        for ( size_t k=0; k<node.chain.size(); ++k )
        {
            const UInt32 offset = (UInt32) k * ss;
            const UInt32 count = size - offset < ss ? size - offset : ss;
            memcpy( &bytes[ (size_t) GetSectorOffset( node.chain[ k ] ) ], node.data.GetConstBufferPtr( offset ), count );
        }
    }
    {
        vector< UInt8 > miniStream( (size_t) miniSectorTotal * MiniSectorSize, 0 );
        for ( size_t i=0; i<miniStreams.size(); ++i )
        {
            const SNode& node = m_nodes[ miniStreams[ i ] ];
            const UInt32 size = node.data.GetDataSize();
            for ( size_t k=0; k<node.chain.size(); ++k )
            {
                const UInt32 offset = (UInt32) k * MiniSectorSize;
                const UInt32 count = size - offset < MiniSectorSize ? size - offset : MiniSectorSize;
                memcpy( &miniStream[ (size_t) node.chain[ k ] * MiniSectorSize ], node.data.GetConstBufferPtr( offset ), count );
            }
        }
        for ( size_t k=0; k<m_nodes[ 0 ].chain.size(); ++k )
        {
            const size_t offset = k * ss;
            const size_t count = miniStream.size() - offset < ss ? miniStream.size() - offset : ss;
            memcpy( &bytes[ (size_t) GetSectorOffset( m_nodes[ 0 ].chain[ k ] ) ], &miniStream[ offset ], count );
        }
    }
    (void) miniStreamFirst;

    // directory: one fixed modification time for all entries
    const CORE::CDateTime modified( 2021, 6, 15, 12, 34, 56, 0, 0 );
    const UInt64 filetimeIn100NanosecsSince1601Epoch = ( (UInt64) modified.ToWallClockSecondsSinceUnixEpoch() + 11644473600ULL ) * 10000000ULL;
    for ( size_t i=0; i<(size_t) dirSectorCount * ( ss / DirEntrySize ); ++i )
    {
        UInt8* e = &bytes[ (size_t) GetDirEntryOffset( (UInt32) i ) ];
        if ( i >= m_nodes.size() )
        {
            // unallocated
            PutLE32( e + 68, NoStreamId );
            PutLE32( e + 72, NoStreamId );
            PutLE32( e + 76, NoStreamId );
            continue;
        }

        const SNode& node = m_nodes[ i ];
        for ( size_t u=0; u<names[ i ].size(); ++u )
            PutLE16( e + u * 2, names[ i ][ u ] );
        PutLE16( e + 64, (UInt16) ( ( names[ i ].size() + 1 ) * 2 ) );
        e[ 66 ] = 0 == i ? 5 : ( node.isStorage ? 1 : 2 );
        e[ 67 ] = node.color;
        PutLE32( e + 68, node.left );
        PutLE32( e + 72, node.right );
        PutLE32( e + 76, node.child );
        PutLE64( e + 108, filetimeIn100NanosecsSince1601Epoch );

        UInt32 start = EndOfChainSector;
        UInt64 size = 0;
        if ( 0 == i )
        {
            start = miniSectorTotal > 0 ? m_nodes[ 0 ].chain[ 0 ] : EndOfChainSector;
            size = (UInt64) miniSectorTotal * MiniSectorSize;
        }
        else
        if ( node.isStorage )
        {
            start = 0;
        }
        else
        if ( !node.chain.empty() )
        {
            start = node.chain[ 0 ];
            size = node.data.GetDataSize();
        }
        PutLE32( e + 116, start );
        PutLE32( e + 120, (UInt32) ( size & 0xFFFFFFFF ) );
        PutLE32( e + 124, 3 == m_majorVersion ? 0 : (UInt32) ( size >> 32 ) );
    }

    image.Clear();
    image.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxCfbWriter::BuildToFile( const CORE::CString& path )
{
    CORE::CDynamicBuffer image;
    if ( !Build( image ) )
        return false;
    CORE::CFileAccess output( path, "wb" );
    if ( !output.IsValid() )
        return false;
    return image.GetDataSize() == output.Write( image.GetConstBufferPtr(), 1, image.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMaxCfbWriter::GetSectorSize( void ) const
{
    return m_sectorSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestMaxCfbWriter::GetSectorOffset( UInt32 sector ) const
{
    return ( (UInt64) sector + 1 ) * m_sectorSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestMaxCfbWriter::GetFatEntryOffset( UInt32 sector ) const
{
    const UInt32 perFat = m_sectorSize / 4;
    return GetSectorOffset( m_fatSectors[ sector / perFat ] ) + (UInt64) ( sector % perFat ) * 4;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestMaxCfbWriter::GetMiniFatEntryOffset( UInt32 miniSector ) const
{
    const UInt32 perFat = m_sectorSize / 4;
    return GetSectorOffset( m_miniFatSectors[ miniSector / perFat ] ) + (UInt64) ( miniSector % perFat ) * 4;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestMaxCfbWriter::GetDirEntryOffset( UInt32 entryIndex ) const
{
    const UInt64 position = (UInt64) entryIndex * DirEntrySize;
    return GetSectorOffset( m_dirSectors[ (size_t) ( position / m_sectorSize ) ] ) + position % m_sectorSize;
}

/*-------------------------------------------------------------------------*/

const vector< UInt32 >&
CTestMaxCfbWriter::GetChain( UInt32 entryIndex ) const
{
    return m_nodes[ entryIndex ].chain;
}

/*-------------------------------------------------------------------------*/

bool
CTestMaxCfbWriter::IsInMiniStream( UInt32 entryIndex ) const
{
    return m_nodes[ entryIndex ].isMini;
}

/*-------------------------------------------------------------------------*/

const vector< UInt32 >&
CTestMaxCfbWriter::GetFatSectors( void ) const
{
    return m_fatSectors;
}

/*-------------------------------------------------------------------------*/

const vector< UInt32 >&
CTestMaxCfbWriter::GetDifatSectors( void ) const
{
    return m_difatSectors;
}

/*-------------------------------------------------------------------------*/

const vector< UInt32 >&
CTestMaxCfbWriter::GetDirectorySectors( void ) const
{
    return m_dirSectors;
}
