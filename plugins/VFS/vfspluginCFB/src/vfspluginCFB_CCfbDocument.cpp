/*
 *  vfspluginCFB: Generic GUCEF VFS plugin for Microsoft Compound File Binary containers
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "vfspluginCFB_CCfbDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace CFB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 HeaderSize = 512;
static const UInt32 DirectoryEntrySize = 128;
static const UInt32 HeaderDifatEntries = 109;
static const UInt64 MaxSingleRead = 0x40000000;

/** seconds between 1601-01-01 and 1970-01-01 */
static const UInt64 FiletimeEpochDifferenceInSecs = 11644473600ULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt16
ReadLE16( const UInt8* p )
{
    return (UInt16) ( (UInt16) p[ 0 ] | ( (UInt16) p[ 1 ] << 8 ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
ReadLE32( const UInt8* p )
{
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

static UInt64
ReadLE64( const UInt8* p )
{
    return (UInt64) ReadLE32( p ) | ( (UInt64) ReadLE32( p + 4 ) << 32 );
}

/*-------------------------------------------------------------------------*/

static UInt64
CeilDiv( UInt64 value, UInt64 divisor )
{
    return value / divisor + ( ( value % divisor ) != 0 ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

static CORE::CDateTime
FiletimeToDateTime( UInt64 ticksIn100NanosecsSince1601Epoch )
{
    // 100 nanosecond units since 1601-01-01 UTC, 0 means not set
    const UInt64 secs = ticksIn100NanosecsSince1601Epoch / 10000000ULL;
    if ( 0 == ticksIn100NanosecsSince1601Epoch || secs < FiletimeEpochDifferenceInSecs )
        return CORE::CDateTime();

    CORE::CDateTime result;
    result.FromWallClockSecondsSinceUnixEpoch( (Int64) ( secs - FiletimeEpochDifferenceInSecs ) );
    return result;
}

/*-------------------------------------------------------------------------*/

CCfbDocument::CCfbDocument( void )
    : m_image()
    , m_imageSize( 0 )
    , m_majorVersion( 0 )
    , m_minorVersion( 0 )
    , m_sectorSize( 0 )
    , m_miniSectorSize( 0 )
    , m_miniStreamCutoff( 0 )
    , m_fat()
    , m_miniFat()
    , m_entries()
    , m_childIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCfbDocument::~CCfbDocument()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

void
CCfbDocument::Unload( void )
{GUCEF_TRACE;

    m_image.Unlink();
    m_imageSize = 0;
    m_majorVersion = 0;
    m_minorVersion = 0;
    m_sectorSize = 0;
    m_miniSectorSize = 0;
    m_miniStreamCutoff = 0;
    m_fat.clear();
    m_miniFat.clear();
    m_entries.clear();
    m_childIndex.clear();
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::IsLoaded( void ) const
{GUCEF_TRACE;

    return !m_image.IsNULL() && !m_entries.empty();
}

/*-------------------------------------------------------------------------*/

UInt16
CCfbDocument::GetMajorVersion( void ) const
{GUCEF_TRACE;

    return m_majorVersion;
}

/*-------------------------------------------------------------------------*/

UInt16
CCfbDocument::GetMinorVersion( void ) const
{GUCEF_TRACE;

    return m_minorVersion;
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbDocument::GetSectorSize( void ) const
{GUCEF_TRACE;

    return m_sectorSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbDocument::GetMiniSectorSize( void ) const
{GUCEF_TRACE;

    return m_miniSectorSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbDocument::GetMiniStreamCutoff( void ) const
{GUCEF_TRACE;

    return m_miniStreamCutoff;
}

/*-------------------------------------------------------------------------*/

UInt32
CCfbDocument::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const CCfbEntry&
CCfbDocument::GetEntry( UInt32 index ) const
{GUCEF_TRACE;

    return m_entries[ index ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCfbDocument::MakeChildKey( UInt32 parentIndex, const CORE::CString& name )
{GUCEF_TRACE;

    return CORE::UInt32ToString( parentIndex ) + ":" + name.Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::FindEntry( const CORE::CString& path, UInt32& index ) const
{GUCEF_TRACE;

    if ( m_entries.empty() )
        return false;

    // names are compared ignoring case, and both kinds of separator are accepted
    const CORE::CString::StringVector segments = path.ReplaceChar( '\\', '/' ).ParseElements( '/', false );
    UInt32 current = 0;
    for ( CORE::CString::StringVector::const_iterator s = segments.begin(); s != segments.end(); ++s )
    {
        TChildIndexMap::const_iterator i = m_childIndex.find( MakeChildKey( current, *s ) );
        if ( i == m_childIndex.end() )
            return false;
        current = (*i).second;
    }
    index = current;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCfbDocument::GetEntryPath( UInt32 index ) const
{GUCEF_TRACE;

    CORE::CString path;
    while ( index > 0 && index < m_entries.size() )
    {
        const CCfbEntry& entry = m_entries[ index ];
        path = path.IsNULLOrEmpty() ? entry.name : entry.name + "/" + path;
        index = entry.parentIndex;
    }
    return path;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadImageBytes( UInt64 offset, void* dest, UInt64 byteCount ) const
{GUCEF_TRACE;

    if ( 0 == byteCount )
        return true;
    if ( m_image.IsNULL() || offset > m_imageSize || byteCount > m_imageSize - offset )
        return false;

    // The image can be shared with other users: positioning and reading are one step for as long as it is locked
    MT::CObjectScopeLock imageLock( m_image );
    if ( 0 != m_image->Setpos( offset ) )
        return false;

    UInt8* out = static_cast< UInt8* >( dest );
    UInt64 done = 0;
    while ( done < byteCount )
    {
        const UInt64 left = byteCount - done;
        const UInt32 chunk = (UInt32) ( left < MaxSingleRead ? left : MaxSingleRead );
        if ( chunk != m_image->Read( out + done, 1, chunk ) )
            return false;
        done += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CCfbDocument::GetSectorOffset( UInt32 sector ) const
{GUCEF_TRACE;

    // the header takes the place of sector -1
    return ( (UInt64) sector + 1 ) * m_sectorSize;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::Load( CORE::IOAccessPtr image, CORE::CString& error )
{GUCEF_TRACE;

    Unload();
    error.Clear();

    if ( image.IsNULL() || !image->IsReadable() )
    {
        error = "No readable image given";
        return false;
    }

    m_image = image;
    m_imageSize = image->GetSize();

    TSectorVector difatInHeader;
    UInt32 firstDifatSector = SectorEndOfChain;
    UInt32 difatSectorCount = 0;
    UInt32 firstDirSector = SectorEndOfChain;
    UInt32 firstMiniFatSector = SectorEndOfChain;

    if ( !ReadHeader( difatInHeader, firstDifatSector, difatSectorCount, firstDirSector, firstMiniFatSector, error ) ||
         !ReadFat( difatInHeader, firstDifatSector, difatSectorCount, error ) )
    {
        Unload();
        return false;
    }

    // every sector can be part of only one chain
    TByteVector claimed( m_fat.size(), 0 );

    if ( !ReadMiniFat( firstMiniFatSector, claimed, error ) ||
         !ReadDirectory( firstDirSector, claimed, error )   ||
         !BuildTree( error )                                ||
         !ResolveStreams( claimed, error )                  )
    {
        Unload();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadHeader( TSectorVector& difatInHeader   ,
                          UInt32& firstDifatSector       ,
                          UInt32& difatSectorCount       ,
                          UInt32& firstDirSector         ,
                          UInt32& firstMiniFatSector     ,
                          CORE::CString& error           )
{GUCEF_TRACE;

    UInt8 header[ HeaderSize ];
    if ( m_imageSize < HeaderSize || !ReadImageBytes( 0, header, HeaderSize ) )
    {
        error = "Image is too small to hold a compound file header";
        return false;
    }

    static const UInt8 signature[ 8 ] = { 0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1 };
    if ( 0 != memcmp( header, signature, 8 ) )
    {
        error = "Image does not start with the compound file signature";
        return false;
    }

    m_minorVersion = ReadLE16( header + 24 );
    m_majorVersion = ReadLE16( header + 26 );
    const UInt16 byteOrder = ReadLE16( header + 28 );
    const UInt16 sectorShift = ReadLE16( header + 30 );
    const UInt16 miniSectorShift = ReadLE16( header + 32 );

    if ( 3 != m_majorVersion && 4 != m_majorVersion )
    {
        error = "Unsupported compound file major version " + CORE::UInt32ToString( m_majorVersion );
        return false;
    }
    if ( 0xFFFE != byteOrder )
    {
        error = "Unsupported compound file byte order mark " + CORE::UInt32ToString( byteOrder );
        return false;
    }
    if ( 9 != sectorShift && 12 != sectorShift )
    {
        error = "Unsupported compound file sector shift " + CORE::UInt32ToString( sectorShift );
        return false;
    }
    if ( miniSectorShift < 2 || miniSectorShift > sectorShift )
    {
        error = "Unsupported compound file mini sector shift " + CORE::UInt32ToString( miniSectorShift );
        return false;
    }

    m_sectorSize = (UInt32) 1 << sectorShift;
    m_miniSectorSize = (UInt32) 1 << miniSectorShift;
    m_miniStreamCutoff = ReadLE32( header + 56 );

    // the header takes the first sector, which is 4096 bytes in version 4 files
    if ( m_imageSize < m_sectorSize )
    {
        error = "Image is smaller than the first sector of the compound file";
        return false;
    }

    firstDirSector = ReadLE32( header + 48 );
    firstMiniFatSector = ReadLE32( header + 60 );
    firstDifatSector = ReadLE32( header + 68 );
    difatSectorCount = ReadLE32( header + 72 );

    difatInHeader.clear();
    for ( UInt32 i=0; i<HeaderDifatEntries; ++i )
        difatInHeader.push_back( ReadLE32( header + 76 + i * 4 ) );

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadSectorAsUInt32s( UInt32 sector, TSectorVector& dest, CORE::CString& error ) const
{GUCEF_TRACE;

    if ( sector > SectorMaxRegular || GetSectorOffset( sector ) + m_sectorSize > m_imageSize )
    {
        error = "Sector " + CORE::UInt32ToString( sector ) + " lies outside of the image";
        return false;
    }

    TByteVector bytes( m_sectorSize );
    if ( !ReadImageBytes( GetSectorOffset( sector ), &bytes[ 0 ], m_sectorSize ) )
    {
        error = "Failed to read sector " + CORE::UInt32ToString( sector );
        return false;
    }
    for ( UInt32 i=0; i<m_sectorSize; i+=4 )
        dest.push_back( ReadLE32( &bytes[ i ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadFat( const TSectorVector& difatInHeader ,
                       UInt32 firstDifatSector            ,
                       UInt32 difatSectorCount            ,
                       CORE::CString& error               )
{GUCEF_TRACE;

    // every FAT sector is listed once, and so is every DIFAT sector
    TSectorVector fatSectors;
    GUCEF::set< UInt32 > listedFatSectors;
    for ( TSectorVector::const_iterator i = difatInHeader.begin(); i != difatInHeader.end(); ++i )
    {
        if ( SectorFree == (*i) )
            continue;
        if ( !listedFatSectors.insert( *i ).second )
        {
            error = "FAT sector " + CORE::UInt32ToString( *i ) + " is listed twice in the DIFAT";
            return false;
        }
        fatSectors.push_back( *i );
    }

    // Sectors of the DIFAT: each holds FAT sector numbers and, as its last value, the next DIFAT sector
    GUCEF::set< UInt32 > visitedDifatSectors;
    UInt32 difatSteps = 0;
    UInt32 difatSector = firstDifatSector;
    while ( SectorEndOfChain != difatSector && SectorFree != difatSector )
    {
        if ( !visitedDifatSectors.insert( difatSector ).second )
        {
            error = "The DIFAT sector chain loops";
            return false;
        }
        ++difatSteps;

        TSectorVector values;
        if ( !ReadSectorAsUInt32s( difatSector, values, error ) )
            return false;
        for ( UInt32 i=0; i+1 < (UInt32) values.size(); ++i )
        {
            if ( SectorFree == values[ i ] )
                continue;
            if ( !listedFatSectors.insert( values[ i ] ).second )
            {
                error = "FAT sector " + CORE::UInt32ToString( values[ i ] ) + " is listed twice in the DIFAT";
                return false;
            }
            fatSectors.push_back( values[ i ] );
        }
        difatSector = values[ values.size()-1 ];
    }
    if ( difatSteps < difatSectorCount )
    {
        error = "The DIFAT sector chain has " + CORE::UInt32ToString( difatSteps ) + " sectors while the header counts " + CORE::UInt32ToString( difatSectorCount );
        return false;
    }

    if ( fatSectors.empty() )
    {
        error = "The compound file has no FAT sectors";
        return false;
    }

    m_fat.clear();
    m_fat.reserve( fatSectors.size() * ( m_sectorSize / 4 ) );
    for ( TSectorVector::const_iterator i = fatSectors.begin(); i != fatSectors.end(); ++i )
    {
        if ( !ReadSectorAsUInt32s( *i, m_fat, error ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::WalkFatChain( UInt32 startSector       ,
                            UInt64 sectorsWanted     ,
                            bool stopAtWanted        ,
                            TByteVector& claimed     ,
                            TSectorVector& chain     ,
                            const CORE::CString& what,
                            CORE::CString& error     ) const
{GUCEF_TRACE;

    chain.clear();
    UInt32 sector = startSector;
    while ( true )
    {
        if ( stopAtWanted && chain.size() >= sectorsWanted )
            break;
        if ( SectorEndOfChain == sector )
            break;

        if ( sector > SectorMaxRegular || sector >= m_fat.size() )
        {
            error = what + ": sector " + CORE::UInt32ToString( sector ) + " is not a sector of the file";
            return false;
        }
        if ( GetSectorOffset( sector ) >= m_imageSize )
        {
            error = what + ": sector " + CORE::UInt32ToString( sector ) + " lies beyond the end of the image";
            return false;
        }
        if ( 0 != claimed[ sector ] )
        {
            error = what + ": sector " + CORE::UInt32ToString( sector ) + " is reached twice, the chain loops or shares sectors with another chain";
            return false;
        }

        const UInt32 next = m_fat[ sector ];
        if ( SectorFree == next || SectorFat == next || SectorDifat == next )
        {
            error = what + ": sector " + CORE::UInt32ToString( sector ) + " is marked as free or as a FAT structure sector";
            return false;
        }

        claimed[ sector ] = 1;
        chain.push_back( sector );
        sector = next;
    }

    if ( stopAtWanted && chain.size() < sectorsWanted )
    {
        error = what + ": the chain has " + CORE::UInt64ToString( chain.size() ) + " sectors while the size needs " + CORE::UInt64ToString( sectorsWanted );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::WalkMiniFatChain( UInt32 startSector       ,
                                UInt64 sectorsWanted     ,
                                TByteVector& claimed     ,
                                TSectorVector& chain     ,
                                const CORE::CString& what,
                                CORE::CString& error     ) const
{GUCEF_TRACE;

    chain.clear();
    UInt32 sector = startSector;
    while ( chain.size() < sectorsWanted )
    {
        if ( sector > SectorMaxRegular || sector >= m_miniFat.size() )
        {
            error = what + ": mini sector " + CORE::UInt32ToString( sector ) + " is not a sector of the mini stream";
            return false;
        }
        if ( 0 != claimed[ sector ] )
        {
            error = what + ": mini sector " + CORE::UInt32ToString( sector ) + " is reached twice, the chain loops or shares sectors with another chain";
            return false;
        }

        const UInt32 next = m_miniFat[ sector ];
        if ( SectorFree == next )
        {
            error = what + ": mini sector " + CORE::UInt32ToString( sector ) + " is marked as free";
            return false;
        }

        claimed[ sector ] = 1;
        chain.push_back( sector );
        sector = next;
        if ( SectorEndOfChain == sector && chain.size() < sectorsWanted )
        {
            error = what + ": the mini chain has " + CORE::UInt64ToString( chain.size() ) + " sectors while the size needs " + CORE::UInt64ToString( sectorsWanted );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadMiniFat( UInt32 firstMiniFatSector, TByteVector& claimed, CORE::CString& error )
{GUCEF_TRACE;

    m_miniFat.clear();
    if ( SectorEndOfChain == firstMiniFatSector || SectorFree == firstMiniFatSector )
        return true;

    TSectorVector chain;
    if ( !WalkFatChain( firstMiniFatSector, 0, false, claimed, chain, "Mini FAT", error ) )
        return false;
    for ( TSectorVector::const_iterator i = chain.begin(); i != chain.end(); ++i )
    {
        if ( !ReadSectorAsUInt32s( *i, m_miniFat, error ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCfbDocument::DecodeEntryName( const UInt8* nameBytes, UInt32 nameByteCount )
{GUCEF_TRACE;

    // UTF-16 little endian ending at the terminator. Control characters are kept, the path separators are escaped
    // since a name can contain them and they would split the name into path elements
    CORE::CUtf8String utf8;
    UInt32 i = 0;
    while ( i + 1 < nameByteCount )
    {
        UInt32 unit = ReadLE16( nameBytes + i );
        i += 2;
        if ( 0 == unit )
            break;

        if ( unit >= 0xD800 && unit <= 0xDBFF && i + 1 < nameByteCount )
        {
            const UInt32 low = ReadLE16( nameBytes + i );
            if ( low >= 0xDC00 && low <= 0xDFFF )
            {
                i += 2;
                unit = 0x10000 + ( ( unit - 0xD800 ) << 10 ) + ( low - 0xDC00 );
            }
        }
        if ( unit >= 0xD800 && unit <= 0xDFFF )
            unit = 0xFFFD;   // unpaired surrogate

        if ( '/' == unit )
        {
            utf8.Append( '%' ); utf8.Append( '2' ); utf8.Append( 'F' );
        }
        else
        if ( '\\' == unit )
        {
            utf8.Append( '%' ); utf8.Append( '5' ); utf8.Append( 'C' );
        }
        else
        {
            utf8.Append( unit );
        }
    }
    return CORE::ToString( utf8 );
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ReadDirectory( UInt32 firstDirSector, TByteVector& claimed, CORE::CString& error )
{GUCEF_TRACE;

    TSectorVector chain;
    if ( !WalkFatChain( firstDirSector, 0, false, claimed, chain, "Directory", error ) )
        return false;
    if ( chain.empty() )
    {
        error = "The compound file has no directory";
        return false;
    }

    m_entries.clear();
    TByteVector sectorBytes( m_sectorSize );
    for ( TSectorVector::const_iterator s = chain.begin(); s != chain.end(); ++s )
    {
        if ( GetSectorOffset( *s ) + m_sectorSize > m_imageSize || !ReadImageBytes( GetSectorOffset( *s ), &sectorBytes[ 0 ], m_sectorSize ) )
        {
            error = "Directory sector " + CORE::UInt32ToString( *s ) + " cannot be read";
            return false;
        }

        for ( UInt32 offset = 0; offset + DirectoryEntrySize <= m_sectorSize; offset += DirectoryEntrySize )
        {
            const UInt8* raw = &sectorBytes[ offset ];
            const UInt32 index = (UInt32) m_entries.size();

            CCfbEntry entry;
            const UInt8 objectType = raw[ 66 ];
            if ( 0 == objectType )
            {
                m_entries.push_back( entry );
                continue;
            }
            if ( CCfbEntry::OBJECT_STORAGE != objectType && CCfbEntry::OBJECT_STREAM != objectType && CCfbEntry::OBJECT_ROOT_STORAGE != objectType )
            {
                error = "Directory entry " + CORE::UInt32ToString( index ) + " has unknown object type " + CORE::UInt32ToString( objectType );
                return false;
            }
            if ( ( 0 == index ) != ( CCfbEntry::OBJECT_ROOT_STORAGE == objectType ) )
            {
                error = "Directory entry " + CORE::UInt32ToString( index ) + " has object type " + CORE::UInt32ToString( objectType ) + " but only entry 0 is the root storage";
                return false;
            }

            const UInt16 nameByteCount = ReadLE16( raw + 64 );
            if ( nameByteCount > 64 )
            {
                error = "Directory entry " + CORE::UInt32ToString( index ) + " has a name length of " + CORE::UInt32ToString( nameByteCount ) + " bytes";
                return false;
            }

            entry.objectType = (CCfbEntry::EObjectType) objectType;
            entry.name = DecodeEntryName( raw, nameByteCount );
            if ( entry.name.IsNULLOrEmpty() && 0 != index )
            {
                error = "Directory entry " + CORE::UInt32ToString( index ) + " has no name";
                return false;
            }
            entry.leftSiblingId = ReadLE32( raw + 68 );
            entry.rightSiblingId = ReadLE32( raw + 72 );
            entry.childId = ReadLE32( raw + 76 );
            entry.modifiedTime = FiletimeToDateTime( ReadLE64( raw + 108 ) );
            entry.startSector = ReadLE32( raw + 116 );

            // version 3 files have only 32 bits of size, the others bits can hold anything
            entry.size = ReadLE32( raw + 120 );
            if ( 4 == m_majorVersion )
                entry.size |= (UInt64) ReadLE32( raw + 124 ) << 32;

            m_entries.push_back( entry );
        }
    }

    if ( m_entries.empty() || CCfbEntry::OBJECT_ROOT_STORAGE != m_entries[ 0 ].objectType )
    {
        error = "The first directory entry is not the root storage";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::BuildTree( CORE::CString& error )
{GUCEF_TRACE;

    const UInt32 entryCount = (UInt32) m_entries.size();

    m_entries[ 0 ].isInTree = true;
    m_childIndex.clear();

    // storages whose children have yet to be found, parents come before their children
    TSectorVector storages;
    storages.push_back( 0 );

    for ( size_t storageNr = 0; storageNr < storages.size(); ++storageNr )
    {
        const UInt32 storageIndex = storages[ storageNr ];

        // in-order walk of the sibling tree, which is the order of the names
        TSectorVector pending;
        UInt32 current = m_entries[ storageIndex ].childId;
        while ( NoStream != current || !pending.empty() )
        {
            while ( NoStream != current )
            {
                if ( current >= entryCount )
                {
                    error = "Directory entry " + CORE::UInt32ToString( storageIndex ) + " refers to entry " + CORE::UInt32ToString( current ) + " which does not exist";
                    return false;
                }
                CCfbEntry& found = m_entries[ current ];
                if ( found.isInTree )
                {
                    error = "Directory entry " + CORE::UInt32ToString( current ) + " is reached twice, the directory tree loops or shares entries";
                    return false;
                }
                if ( CCfbEntry::OBJECT_STORAGE != found.objectType && CCfbEntry::OBJECT_STREAM != found.objectType )
                {
                    error = "Directory entry " + CORE::UInt32ToString( current ) + " is in the directory tree but is not a storage or a stream";
                    return false;
                }
                found.isInTree = true;
                pending.push_back( current );
                current = found.leftSiblingId;
            }

            const UInt32 index = pending.back();
            pending.pop_back();

            CCfbEntry& entry = m_entries[ index ];
            entry.parentIndex = storageIndex;
            m_entries[ storageIndex ].children.push_back( index );
            if ( entry.IsStorage() )
                storages.push_back( index );

            const CORE::CString key = MakeChildKey( storageIndex, entry.name );
            if ( m_childIndex.find( key ) != m_childIndex.end() )
            {
                error = "Directory entry " + CORE::UInt32ToString( index ) + " has the same name as another entry in its storage: " + entry.name;
                return false;
            }
            m_childIndex[ key ] = index;

            current = entry.rightSiblingId;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCfbDocument::ResolveStreams( TByteVector& claimed, CORE::CString& error )
{GUCEF_TRACE;

    // The root entry holds the mini stream: its data is a chain of sectors in the FAT
    CCfbEntry& root = m_entries[ 0 ];
    const UInt64 miniStreamSize = root.size;
    {
        const UInt64 sectorsNeeded = CeilDiv( miniStreamSize, m_sectorSize );
        if ( sectorsNeeded > m_fat.size() )
        {
            error = "The mini stream of " + CORE::UInt64ToString( miniStreamSize ) + " bytes does not fit in the file";
            return false;
        }
        if ( !WalkFatChain( root.startSector, sectorsNeeded, true, claimed, root.sectorChain, "Mini stream", error ) )
            return false;
        for ( size_t i=0; i<root.sectorChain.size(); ++i )
        {
            const UInt64 used = ( i + 1 == root.sectorChain.size() ) ? miniStreamSize - (UInt64) i * m_sectorSize : m_sectorSize;
            if ( GetSectorOffset( root.sectorChain[ i ] ) + used > m_imageSize )
            {
                error = "Mini stream: sector " + CORE::UInt32ToString( root.sectorChain[ i ] ) + " lies beyond the end of the image";
                return false;
            }
        }
    }

    TByteVector miniClaimed( m_miniFat.size(), 0 );

    for ( size_t e=1; e<m_entries.size(); ++e )
    {
        CCfbEntry& entry = m_entries[ e ];
        if ( !entry.isInTree || !entry.IsStream() || 0 == entry.size )
            continue;

        const CORE::CString what = "Stream \"" + entry.name + "\" (entry " + CORE::UInt32ToString( (UInt32) e ) + ")";

        if ( entry.size < m_miniStreamCutoff )
        {
            entry.isInMiniStream = true;
            const UInt64 sectorsNeeded = CeilDiv( entry.size, m_miniSectorSize );
            if ( sectorsNeeded > m_miniFat.size() )
            {
                error = what + ": the size needs " + CORE::UInt64ToString( sectorsNeeded ) + " mini sectors while the file has " + CORE::UInt64ToString( m_miniFat.size() );
                return false;
            }
            if ( !WalkMiniFatChain( entry.startSector, sectorsNeeded, miniClaimed, entry.sectorChain, what, error ) )
                return false;
            for ( size_t i=0; i<entry.sectorChain.size(); ++i )
            {
                const UInt64 used = ( i + 1 == entry.sectorChain.size() ) ? entry.size - (UInt64) i * m_miniSectorSize : m_miniSectorSize;
                if ( (UInt64) entry.sectorChain[ i ] * m_miniSectorSize + used > miniStreamSize )
                {
                    error = what + ": mini sector " + CORE::UInt32ToString( entry.sectorChain[ i ] ) + " lies beyond the end of the mini stream";
                    return false;
                }
            }
        }
        else
        {
            const UInt64 sectorsNeeded = CeilDiv( entry.size, m_sectorSize );
            if ( sectorsNeeded > m_fat.size() )
            {
                error = what + ": the size of " + CORE::UInt64ToString( entry.size ) + " bytes does not fit in the file";
                return false;
            }
            if ( !WalkFatChain( entry.startSector, sectorsNeeded, true, claimed, entry.sectorChain, what, error ) )
                return false;
            for ( size_t i=0; i<entry.sectorChain.size(); ++i )
            {
                const UInt64 used = ( i + 1 == entry.sectorChain.size() ) ? entry.size - (UInt64) i * m_sectorSize : m_sectorSize;
                if ( GetSectorOffset( entry.sectorChain[ i ] ) + used > m_imageSize )
                {
                    error = what + ": sector " + CORE::UInt32ToString( entry.sectorChain[ i ] ) + " lies beyond the end of the image";
                    return false;
                }
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CCfbDocument::ReadFromChain( const TSectorVector& chain ,
                             bool isMini                ,
                             UInt64 position            ,
                             void* dest                 ,
                             UInt64 byteCount           ) const
{GUCEF_TRACE;

    const UInt64 unitSize = isMini ? m_miniSectorSize : m_sectorSize;
    UInt8* out = static_cast< UInt8* >( dest );
    UInt64 done = 0;

    while ( done < byteCount )
    {
        const UInt64 at = position + done;
        const UInt64 first = at / unitSize;
        const UInt64 within = at % unitSize;
        if ( first >= chain.size() )
            break;

        // sectors that follow each other in the image are read in one go
        const UInt64 bytesWanted = byteCount - done + within;
        UInt64 last = first;
        while ( last + 1 < chain.size() && chain[ last + 1 ] == chain[ last ] + 1 && ( last - first + 1 ) * unitSize < bytesWanted )
            ++last;

        const UInt64 runBytes = ( last - first + 1 ) * unitSize - within;
        const UInt64 count = runBytes < byteCount - done ? runBytes : byteCount - done;

        if ( isMini )
        {
            // the mini stream is the data of the root entry
            const UInt64 miniOffset = (UInt64) chain[ first ] * m_miniSectorSize + within;
            if ( count != ReadFromChain( m_entries[ 0 ].sectorChain, false, miniOffset, out + done, count ) )
                break;
        }
        else
        {
            if ( !ReadImageBytes( GetSectorOffset( chain[ first ] ) + within, out + done, count ) )
                break;
        }
        done += count;
    }
    return done;
}

/*-------------------------------------------------------------------------*/

UInt64
CCfbDocument::ReadStream( UInt32 entryIndex, UInt64 position, void* dest, UInt64 byteCount ) const
{GUCEF_TRACE;

    if ( entryIndex >= m_entries.size() )
        return 0;
    const CCfbEntry& entry = m_entries[ entryIndex ];
    if ( !entry.isInTree || !entry.IsStream() || position >= entry.size )
        return 0;

    if ( byteCount > entry.size - position )
        byteCount = entry.size - position;
    return ReadFromChain( entry.sectorChain, entry.isInMiniStream, position, dest, byteCount );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
