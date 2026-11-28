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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#include "gucefGUPPACK_CGupPackPackAssembler.h"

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

CGupPackPackAssembler::CGupPackPackAssembler( const TGupPackFileAccessPtr& fileAccess )
    : m_fileAccess( fileAccess.IsNULL() ? CGupPackNativeFileAccess::Make() : fileAccess )
    , m_files()
    , m_fileSizes()
    , m_blockCount( 0 )
    , m_bytesWritten( 0 )
    , m_error()
    , m_cancelled( false )
    , m_stopped( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackPackAssembler::~CGupPackPackAssembler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::WriteAll( CORE::CIOAccess& output, const void* data, UInt64 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    while ( size > 0 )
    {
        const UInt32 chunk = size > 0x40000000u ? 0x40000000u : (UInt32) size;
        if ( chunk != output.Write( bytes, 1, chunk ) )
            return Fail( "A file of the new pack cannot be written" );
        bytes += chunk;
        size -= chunk;
        m_bytesWritten += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::WritePadding( CORE::CIOAccess& output, UInt64 count )
{GUCEF_TRACE;

    UInt8 zeros[ 4096 ];
    memset( zeros, 0, sizeof( zeros ) );
    while ( count > 0 )
    {
        const UInt32 chunk = count > sizeof( zeros ) ? (UInt32) sizeof( zeros ) : (UInt32) count;
        if ( !WriteAll( output, zeros, chunk ) )
            return false;
        count -= chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::BeginFile( const CORE::CString& path, CORE::IOAccessPtr& output, CGupPackUpdateJournal* journal )
{GUCEF_TRACE;

    if ( GUCEF_NULL != journal && !journal->Step( "a file of the new pack is made in the stage: " + path ) )
    {
        m_stopped = true;
        return Fail( "The update was ended at a step of its journal" );
    }
    output = m_fileAccess->Create( path );
    if ( output.IsNULL() )
        return Fail( "A file of the new pack cannot be made: " + path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::CheckBlocks( const CGupPackResultIndex& index, const IGupPackBlockSource& blocks, CORE::CString& error )
{GUCEF_TRACE;

    UInt32 table = 0;
    if ( !index.FindSectionIndex( CGupPackFormat::SectionTypeBlockTable, table ) )
    {
        error = "The signed index has no block table";
        return false;
    }
    const SGupPackSectionEntry& section = index.GetSection( table );
    if ( section.recordSize != (UInt32) CGupPackFormat::BlockRecordSize || section.storedSize != (UInt64) section.recordSize * section.recordCount || 0 != ( section.flags & ( CGupPackFormat::SectionFlagProtected | CGupPackFormat::SectionFlagCompressed ) ) )
    {
        error = "The block table of the signed index is not in the form that the specification gives";
        return false;
    }
    const UInt8* rows = index.GetSectionBytes( table );
    for ( UInt32 i = 0; i < section.recordCount; ++i )
    {
        if ( !blocks.HasBlock( rows + (size_t) i * section.recordSize ) )
        {
            error = "Block " + CORE::UInt32ToString( i ) + " of the new version is neither in the installed pack nor carried by the delta pack";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::Assemble( const CGupPackResultIndex& index        ,
                                 IGupPackBlockSource& blocks             ,
                                 const CORE::CString& indexFilePath      ,
                                 IGupPackUpdateObserver* observer        ,
                                 CGupPackUpdateJournal* journal          )
{GUCEF_TRACE;

    m_files.clear();
    m_fileSizes.clear();
    m_blockCount = 0;
    m_bytesWritten = 0;
    m_error.Clear();
    m_cancelled = false;
    m_stopped = false;

    const UInt32 headerSize = index.GetHeaderSize();
    CORE::CDynamicBuffer header( headerSize, true );
    header.Append( index.GetHeaderBytes(), headerSize );
    UInt8* h = static_cast< UInt8* >( header.GetBufferPtr() );
    const bool split = h[ 106 ] == 1;
    const UInt32 alignmentLog2 = h[ 104 ];
    const UInt32 entrySize = CGupPackFormat::ReadU32( h + 100 );
    if ( alignmentLog2 < 9 || alignmentLog2 > 21 || entrySize < (UInt32) CGupPackFormat::SectionEntryMinSize || entrySize > 256 )
        return Fail( "The header of the signed index has values that are not valid" );
    const UInt64 alignment = (UInt64) 1 << alignmentLog2;

    // the block table
    UInt32 blockTable = 0;
    CORE::CString error;
    if ( !CheckBlocks( index, blocks, error ) || !index.FindSectionIndex( CGupPackFormat::SectionTypeBlockTable, blockTable ) )
        return Fail( error );
    const SGupPackSectionEntry& blockSection = index.GetSection( blockTable );
    const UInt8* blockRows = index.GetSectionBytes( blockTable );
    GUCEF::vector< SBlockRow > rows( blockSection.recordCount );
    bool anyPassthrough = false;
    for ( UInt32 i = 0; i < blockSection.recordCount; ++i )
    {
        const UInt8* r = blockRows + (size_t) i * blockSection.recordSize;
        memcpy( rows[ i ].id, r, 32 );
        rows[ i ].storedSize = CGupPackFormat::ReadU32( r + 32 );
        rows[ i ].flags = CGupPackFormat::ReadU32( r + 48 );
        rows[ i ].followsInRun = false;
        if ( 0 != ( rows[ i ].flags & CGupPackFormat::BlockFlagPassthrough ) )
            anyPassthrough = true;
    }

    // the blocks of a passthrough entry after its first one follow the one before it without padding: the entry table says which
    UInt32 entryTable = 0;
    if ( anyPassthrough )
    {
        if ( !index.FindSectionIndex( CGupPackFormat::SectionTypeEntryTable, entryTable ) )
            return Fail( "The signed index has passthrough blocks and no entry table" );
        const SGupPackSectionEntry& entrySection = index.GetSection( entryTable );
        if ( 0 != ( entrySection.flags & ( CGupPackFormat::SectionFlagProtected | CGupPackFormat::SectionFlagCompressed ) ) ||
             entrySection.recordSize != (UInt32) CGupPackFormat::EntryRecordSize || entrySection.storedSize != (UInt64) entrySection.recordSize * entrySection.recordCount )
            return Fail( "The entry table of the signed index is protected and the pack has passthrough blocks: the places of the blocks of a passthrough entry cannot be found without the content key" );
        const UInt8* entryRows = index.GetSectionBytes( entryTable );
        for ( UInt32 e = 0; e < entrySection.recordCount; ++e )
        {
            const UInt8* r = entryRows + (size_t) e * entrySection.recordSize;
            const UInt32 first = CGupPackFormat::ReadU32( r + 16 );
            const UInt32 count = CGupPackFormat::ReadU32( r + 20 );
            const UInt32 flags = CGupPackFormat::ReadU32( r + 28 );
            if ( 0 == ( flags & CGupPackFormat::EntryFlagPassthrough ) || count < 2 )
                continue;
            if ( first > rows.size() || count > rows.size() - first )
                return Fail( "An entry of the signed index lies outside of its block table" );
            for ( UInt32 b = 1; b < count; ++b )
                rows[ first + b ].followsInRun = true;
        }
    }

    // the volumes of a pack in the split layout
    UInt32 volumeTable = 0;
    UInt32 volumeCount = 0;
    GUCEF::vector< UInt64 > volumeMax;
    GUCEF::vector< UInt8 > volumeIds;
    if ( split )
    {
        if ( !index.FindSectionIndex( CGupPackFormat::SectionTypeVolumeTable, volumeTable ) )
            return Fail( "The signed index is of a split pack and has no volume table" );
        const SGupPackSectionEntry& volumeSection = index.GetSection( volumeTable );
        if ( volumeSection.recordSize != 32 || volumeSection.recordCount == 0 || volumeSection.recordCount > 65536 || volumeSection.storedSize != (UInt64) 32 * volumeSection.recordCount )
            return Fail( "The volume table of the signed index is not valid" );
        volumeCount = volumeSection.recordCount;
        const UInt8* volumeRows = index.GetSectionBytes( volumeTable );
        for ( UInt32 v = 0; v < volumeCount; ++v )
        {
            volumeMax.push_back( CGupPackFormat::ReadU64( volumeRows + (size_t) v * 32 + 8 ) );
            volumeIds.insert( volumeIds.end(), volumeRows + (size_t) v * 32 + 16, volumeRows + (size_t) v * 32 + 32 );
        }
    }

    UInt64 totalBytes = 0;
    for ( size_t i = 0; i < rows.size(); ++i )
        totalBytes += rows[ i ].storedSize;
    CGupPackFileVolumeOpener volumePaths( indexFilePath, m_fileAccess );

    CORE::IOAccessPtr indexFile;
    if ( !BeginFile( indexFilePath, indexFile, journal ) )
        return false;
    m_files.push_back( indexFilePath );
    UInt64 position = 0;
    if ( !WritePadding( *indexFile, headerSize ) )
        return false;
    position = headerSize;

    // the blocks, in the order of the block table, and where each of them lies
    CORE::CDynamicBuffer locationMap( true );
    CORE::CDynamicBuffer stored( true );
    CORE::IOAccessPtr volume;
    UInt32 volumeIndex = 0;
    UInt64 volumePosition = 0;
    GUCEF::vector< UInt64 > volumeSizes;
    UInt64 done = 0;
    if ( !split )
    {
        const UInt64 start = CGupPackFormat::AlignUp( position, alignment );
        if ( !WritePadding( *indexFile, start - position ) )
            return false;
        position = start;
    }
    else
    {
        // the first volume is made now, the others when the blocks reach them
        if ( !BeginFile( volumePaths.GetVolumePath( 0 ), volume, journal ) )
            return false;
        m_files.push_back( volumePaths.GetVolumePath( 0 ) );
        UInt8 volumeHeader[ CGupPackFormat::VolumeHeaderSize ];
        memset( volumeHeader, 0, sizeof( volumeHeader ) );
        memcpy( volumeHeader, "GUPVOL\0\0", 8 );
        CGupPackFormat::WriteU16( volumeHeader + 8, CGupPackFormat::FormatMajor );
        CGupPackFormat::WriteU16( volumeHeader + 10, CGupPackFormat::FormatMinor );
        CGupPackFormat::WriteU32( volumeHeader + 12, CGupPackFormat::VolumeHeaderSize );
        memcpy( volumeHeader + 16, h + 48, 16 );
        memcpy( volumeHeader + 32, &volumeIds[ 0 ], 16 );
        CGupPackFormat::WriteU32( volumeHeader + 48, 0 );
        CGupPackFormat::WriteU32( volumeHeader + 52, CGupPackFormat::Crc32( volumeHeader, sizeof( volumeHeader ) ) );
        if ( !WriteAll( *volume, volumeHeader, sizeof( volumeHeader ) ) )
            return false;
        volumePosition = sizeof( volumeHeader );
    }

    for ( size_t b = 0; b < rows.size(); ++b )
    {
        const SBlockRow& row = rows[ b ];
        if ( !blocks.HasBlock( row.id ) )
            return Fail( "A block of the new version is not available any more" );
        if ( !blocks.ReadStored( row.id, stored ) )
            return Fail( "A block of the new version cannot be read: " + blocks.GetErrorMessage() );
        if ( stored.GetDataSize() != row.storedSize )
            return Fail( "A block has another size than the signed block table says" );

        UInt32 placeVolume = 0;
        UInt64 placeOffset = 0;
        if ( !split )
        {
            if ( !row.followsInRun )
            {
                const UInt64 start = CGupPackFormat::AlignUp( position, alignment );
                if ( !WritePadding( *indexFile, start - position ) )
                    return false;
                position = start;
            }
            placeOffset = position;
            if ( !WriteAll( *indexFile, stored.GetConstBufferPtr(), row.storedSize ) )
                return false;
            position += row.storedSize;
        }
        else
        {
            if ( !row.followsInRun )
            {
                const UInt64 start = CGupPackFormat::AlignUp( volumePosition, alignment );
                if ( volumePosition > (UInt64) CGupPackFormat::VolumeHeaderSize && volumeMax[ volumeIndex ] != 0 && start + row.storedSize > volumeMax[ volumeIndex ] )
                {
                    // the next volume
                    volume->Flush();
                    volumeSizes.push_back( volumePosition );
                    volume.Unlink();
                    ++volumeIndex;
                    if ( volumeIndex >= volumeCount )
                        return Fail( "The blocks need more volumes than the volume table of the signed index lists" );
                    if ( !BeginFile( volumePaths.GetVolumePath( volumeIndex ), volume, journal ) )
                        return false;
                    m_files.push_back( volumePaths.GetVolumePath( volumeIndex ) );
                    UInt8 volumeHeader[ CGupPackFormat::VolumeHeaderSize ];
                    memset( volumeHeader, 0, sizeof( volumeHeader ) );
                    memcpy( volumeHeader, "GUPVOL\0\0", 8 );
                    CGupPackFormat::WriteU16( volumeHeader + 8, CGupPackFormat::FormatMajor );
                    CGupPackFormat::WriteU16( volumeHeader + 10, CGupPackFormat::FormatMinor );
                    CGupPackFormat::WriteU32( volumeHeader + 12, CGupPackFormat::VolumeHeaderSize );
                    memcpy( volumeHeader + 16, h + 48, 16 );
                    memcpy( volumeHeader + 32, &volumeIds[ (size_t) volumeIndex * 16 ], 16 );
                    CGupPackFormat::WriteU32( volumeHeader + 48, volumeIndex );
                    CGupPackFormat::WriteU32( volumeHeader + 52, CGupPackFormat::Crc32( volumeHeader, sizeof( volumeHeader ) ) );
                    if ( !WriteAll( *volume, volumeHeader, sizeof( volumeHeader ) ) )
                        return false;
                    volumePosition = sizeof( volumeHeader );
                }
                const UInt64 aligned = CGupPackFormat::AlignUp( volumePosition, alignment );
                if ( !WritePadding( *volume, aligned - volumePosition ) )
                    return false;
                volumePosition = aligned;
            }
            placeVolume = volumeIndex;
            placeOffset = volumePosition;
            if ( !WriteAll( *volume, stored.GetConstBufferPtr(), row.storedSize ) )
                return false;
            volumePosition += row.storedSize;
        }
        CGupPackFormat::PutU32( locationMap, placeVolume );
        CGupPackFormat::PutU32( locationMap, 0 );
        CGupPackFormat::PutU64( locationMap, placeOffset );
        ++m_blockCount;
        done += row.storedSize;
        if ( GUCEF_NULL != observer && !observer->OnProgress( GUPPACK_UPDATE_STAGING, done, totalBytes ) )
        {
            m_cancelled = true;
            return Fail( "The update was cancelled" );
        }
    }
    if ( split )
    {
        volume->Flush();
        volumeSizes.push_back( volumePosition );
        volume.Unlink();
        // volumes that no block reached are still volumes of the pack, with their header
        for ( ++volumeIndex; volumeIndex < volumeCount; ++volumeIndex )
        {
            if ( !BeginFile( volumePaths.GetVolumePath( volumeIndex ), volume, journal ) )
                return false;
            m_files.push_back( volumePaths.GetVolumePath( volumeIndex ) );
            UInt8 volumeHeader[ CGupPackFormat::VolumeHeaderSize ];
            memset( volumeHeader, 0, sizeof( volumeHeader ) );
            memcpy( volumeHeader, "GUPVOL\0\0", 8 );
            CGupPackFormat::WriteU16( volumeHeader + 8, CGupPackFormat::FormatMajor );
            CGupPackFormat::WriteU16( volumeHeader + 10, CGupPackFormat::FormatMinor );
            CGupPackFormat::WriteU32( volumeHeader + 12, CGupPackFormat::VolumeHeaderSize );
            memcpy( volumeHeader + 16, h + 48, 16 );
            memcpy( volumeHeader + 32, &volumeIds[ (size_t) volumeIndex * 16 ], 16 );
            CGupPackFormat::WriteU32( volumeHeader + 48, volumeIndex );
            CGupPackFormat::WriteU32( volumeHeader + 52, CGupPackFormat::Crc32( volumeHeader, sizeof( volumeHeader ) ) );
            if ( !WriteAll( *volume, volumeHeader, sizeof( volumeHeader ) ) )
                return false;
            volume->Flush();
            volumeSizes.push_back( sizeof( volumeHeader ) );
            volume.Unlink();
        }
    }

    // the sections as they were signed, then the local state, then the table of the sections
    GUCEF::vector< SPlaced > placed;
    for ( UInt32 s = 0; s < index.GetSectionCount(); ++s )
    {
        const SGupPackSectionEntry& section = index.GetSection( s );
        if ( section.typeId == CGupPackFormat::SectionTypeLocalState )
            continue;
        const UInt64 start = CGupPackFormat::AlignUp( position, 8 );
        if ( !WritePadding( *indexFile, start - position ) )
            return false;
        position = start;
        if ( section.storedSize > 0 && !WriteAll( *indexFile, index.GetSectionBytes( s ), section.storedSize ) )
            return false;
        SPlaced item;
        item.entry = section;
        item.offset = position;
        placed.push_back( item );
        position += section.storedSize;
    }

    CORE::CDynamicBuffer localState( true );
    CGupPackFormat::PutBytes( localState, "GUPLOCAL", 8 );
    CGupPackFormat::PutU32( localState, 1 );
    CGupPackFormat::PutU32( localState, m_blockCount );
    CGupPackFormat::PutU64( localState, 56 );
    CGupPackFormat::PutU64( localState, 56 + locationMap.GetDataSize() );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU64( localState, 56 + locationMap.GetDataSize() );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutU32( localState, 0 );
    CGupPackFormat::PutBytes( localState, locationMap.GetConstBufferPtr(), locationMap.GetDataSize() );
    {
        const UInt64 start = CGupPackFormat::AlignUp( position, 8 );
        if ( !WritePadding( *indexFile, start - position ) )
            return false;
        position = start;
    }
    const UInt64 localOffset = position;
    if ( !WriteAll( *indexFile, localState.GetConstBufferPtr(), localState.GetDataSize() ) )
        return false;
    position += localState.GetDataSize();

    {
        const UInt64 start = CGupPackFormat::AlignUp( position, 8 );
        if ( !WritePadding( *indexFile, start - position ) )
            return false;
        position = start;
    }
    const UInt64 tableOffset = position;
    CORE::CDynamicBuffer table( true );
    for ( size_t i = 0; i < placed.size(); ++i )
    {
        const SGupPackSectionEntry& s = placed[ i ].entry;
        const UInt32 before = table.GetDataSize();
        CGupPackFormat::PutU32( table, s.typeId );
        CGupPackFormat::PutU16( table, s.sectionVersion );
        CGupPackFormat::PutU16( table, s.flags );
        CGupPackFormat::PutU32( table, s.recordSize );
        CGupPackFormat::PutU32( table, s.recordCount );
        CGupPackFormat::PutU64( table, placed[ i ].offset );
        CGupPackFormat::PutU64( table, s.storedSize );
        CGupPackFormat::PutU64( table, s.plainSize );
        CGupPackFormat::PutU16( table, s.codecIdx );
        CGupPackFormat::PutU16( table, s.cipherIdx );
        CGupPackFormat::PutU16( table, s.keyIdx );
        CGupPackFormat::PutU16( table, 0 );
        CGupPackFormat::PutZeros( table, entrySize - ( table.GetDataSize() - before ) );
    }
    {
        const UInt32 before = table.GetDataSize();
        CGupPackFormat::PutU32( table, CGupPackFormat::SectionTypeLocalState );
        CGupPackFormat::PutU16( table, 1 );
        CGupPackFormat::PutU16( table, (UInt16) CGupPackFormat::SectionFlagCritical );
        CGupPackFormat::PutU32( table, 0 );
        CGupPackFormat::PutU32( table, 0 );
        CGupPackFormat::PutU64( table, localOffset );
        CGupPackFormat::PutU64( table, localState.GetDataSize() );
        CGupPackFormat::PutU64( table, localState.GetDataSize() );
        CGupPackFormat::PutU16( table, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU16( table, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU16( table, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU16( table, 0 );
        CGupPackFormat::PutZeros( table, entrySize - ( table.GetDataSize() - before ) );
    }
    if ( !WriteAll( *indexFile, table.GetConstBufferPtr(), table.GetDataSize() ) )
        return false;
    position += table.GetDataSize();

    // the header: the signed fields as they were signed, the places of the parts as they are now
    CGupPackFormat::WriteU64( h + 32, CGupPackFormat::ReadU64( h + 32 ) & ~( (UInt64) 3 ) );
    CGupPackFormat::WriteU64( h + 88, tableOffset );
    CGupPackFormat::WriteU32( h + 96, (UInt32) placed.size() + 1 );
    CGupPackFormat::WriteU64( h + 112, localOffset );
    CGupPackFormat::WriteU64( h + 120, localState.GetDataSize() );
    CGupPackFormat::WriteU32( h + 20, 0 );
    CGupPackFormat::WriteU32( h + 20, CGupPackFormat::Crc32( h, headerSize ) );
    if ( 0 != indexFile->Setpos( 0 ) )
        return Fail( "The index file of the new pack cannot be positioned" );
    m_bytesWritten -= headerSize;
    if ( !WriteAll( *indexFile, h, headerSize ) )
        return false;
    indexFile->Flush();
    indexFile.Unlink();

    m_fileSizes.push_back( position );
    for ( size_t v = 0; v < volumeSizes.size(); ++v )
        m_fileSizes.push_back( volumeSizes[ v ] );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackPackAssembler::GetStagedFileCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_files.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackPackAssembler::GetStagedFilePath( UInt32 index ) const
{GUCEF_TRACE;

    return m_files[ index ];
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackPackAssembler::GetStagedFileSize( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_fileSizes.size() ? m_fileSizes[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackPackAssembler::GetBlockCount( void ) const
{GUCEF_TRACE;

    return m_blockCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackPackAssembler::GetBytesWritten( void ) const
{GUCEF_TRACE;

    return m_bytesWritten;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackPackAssembler::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::WasCancelled( void ) const
{GUCEF_TRACE;

    return m_cancelled;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackAssembler::WasStopped( void ) const
{GUCEF_TRACE;

    return m_stopped;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
