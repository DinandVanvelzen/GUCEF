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

#ifndef GUCEF_VFSPLUGIN_CFB_CCFBDOCUMENT_H
#define GUCEF_VFSPLUGIN_CFB_CCFBDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H
#include "vfspluginCFB_CCfbEntry.h"
#define GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H
#endif /* GUCEF_VFSPLUGIN_CFB_CCFBENTRY_H ? */

#ifndef GUCEF_VFSPLUGIN_CFB_MACROS_H
#include "vfspluginCFB_macros.h"
#define GUCEF_VFSPLUGIN_CFB_MACROS_H
#endif /* GUCEF_VFSPLUGIN_CFB_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The structure of a Microsoft Compound File Binary file ([MS-CFB], major versions 3 and 4): header, DIFAT,
 *  FAT, mini FAT, mini stream and the directory with its red-black sibling trees flattened to paths.
 *
 *  Load() reads and checks every structure and the sector chain of every stream, so a loaded document has no
 *  chains that loop, leave the file, end early or share sectors. Reading stream data afterwards only
 *  touches the image. The image is read through its access object, which is locked for each read, so one
 *  document can be read from several threads.
 */
class CCfbDocument
{
    public:

    static const UInt32 SectorMaxRegular = 0xFFFFFFFA;
    static const UInt32 SectorDifat = 0xFFFFFFFC;
    static const UInt32 SectorFat = 0xFFFFFFFD;
    static const UInt32 SectorEndOfChain = 0xFFFFFFFE;
    static const UInt32 SectorFree = 0xFFFFFFFF;
    static const UInt32 NoStream = 0xFFFFFFFF;

    CCfbDocument( void );

    ~CCfbDocument();

    /**
     *  Reads and checks the container in the image. Returns false with a description in error if the
     *  image is not a compound file or is damaged. The image stays in use for reading stream data.
     */
    bool Load( CORE::IOAccessPtr image, CORE::CString& error );

    /** Forgets everything and releases the image */
    void Unload( void );

    bool IsLoaded( void ) const;

    UInt16 GetMajorVersion( void ) const;

    UInt16 GetMinorVersion( void ) const;

    UInt32 GetSectorSize( void ) const;

    UInt32 GetMiniSectorSize( void ) const;

    UInt32 GetMiniStreamCutoff( void ) const;

    /** Number of entries in the directory stream including unallocated ones; index 0 is the root storage */
    UInt32 GetEntryCount( void ) const;

    const CCfbEntry& GetEntry( UInt32 index ) const;

    /** Looks an entry up by its path, ignoring case and a leading or trailing separator. The empty path is the root */
    bool FindEntry( const CORE::CString& path, UInt32& index ) const;

    /** The path of an entry from the root storage: the names joined with '/'. Empty for the root */
    CORE::CString GetEntryPath( UInt32 index ) const;

    /**
     *  Reads bytes of a stream from the given position. Returns the number of bytes read,
     *  which is less than asked only at the end of the stream or if the image fails.
     */
    UInt64 ReadStream( UInt32 entryIndex, UInt64 position, void* dest, UInt64 byteCount ) const;

    private:

    CCfbDocument( const CCfbDocument& src );
    CCfbDocument& operator=( const CCfbDocument& src );

    typedef GUCEF::vector< UInt32 > TSectorVector;
    typedef GUCEF::vector< UInt8 > TByteVector;
    typedef GUCEF::map< CORE::CString, UInt32 > TChildIndexMap;     /**< key: parent entry index and lower case name */

    bool ReadImageBytes( UInt64 offset, void* dest, UInt64 byteCount ) const;

    UInt64 GetSectorOffset( UInt32 sector ) const;

    bool ReadHeader( TSectorVector& difatInHeader, UInt32& firstDifatSector, UInt32& difatSectorCount, UInt32& firstDirSector, UInt32& firstMiniFatSector, CORE::CString& error );

    bool ReadFat( const TSectorVector& difatInHeader, UInt32 firstDifatSector, UInt32 difatSectorCount, CORE::CString& error );

    bool ReadSectorAsUInt32s( UInt32 sector, TSectorVector& dest, CORE::CString& error ) const;

    /** Follows a chain in the FAT to its end. Sectors are marked in the claim map */
    bool WalkFatChain( UInt32 startSector, UInt64 sectorsWanted, bool stopAtWanted, TByteVector& claimed, TSectorVector& chain, const CORE::CString& what, CORE::CString& error ) const;

    /** Follows a chain in the mini FAT */
    bool WalkMiniFatChain( UInt32 startSector, UInt64 sectorsWanted, TByteVector& claimed, TSectorVector& chain, const CORE::CString& what, CORE::CString& error ) const;

    bool ReadMiniFat( UInt32 firstMiniFatSector, TByteVector& claimed, CORE::CString& error );

    bool ReadDirectory( UInt32 firstDirSector, TByteVector& claimed, CORE::CString& error );

    bool BuildTree( CORE::CString& error );

    bool ResolveStreams( TByteVector& claimed, CORE::CString& error );

    static CORE::CString MakeChildKey( UInt32 parentIndex, const CORE::CString& name );

    static CORE::CString DecodeEntryName( const UInt8* nameBytes, UInt32 nameByteCount );

    /** Reads from a chain of sectors, or of mini sectors if isMini, at a position in the data of the chain */
    UInt64 ReadFromChain( const TSectorVector& chain, bool isMini, UInt64 position, void* dest, UInt64 byteCount ) const;

    private:

    mutable CORE::IOAccessPtr m_image;   /**< mutable: reading moves the position of the image */
    UInt64 m_imageSize;
    UInt16 m_majorVersion;
    UInt16 m_minorVersion;
    UInt32 m_sectorSize;
    UInt32 m_miniSectorSize;
    UInt32 m_miniStreamCutoff;
    TSectorVector m_fat;
    TSectorVector m_miniFat;
    GUCEF::vector< CCfbEntry > m_entries;
    TChildIndexMap m_childIndex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CFB */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_CFB_CCFBDOCUMENT_H ? */
