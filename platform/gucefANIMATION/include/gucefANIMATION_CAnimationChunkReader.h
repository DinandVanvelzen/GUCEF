/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
 *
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

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#define GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the chunked binary form of CAnimationChunkWriter from memory it does not own. Open() checks everything
 *  before a chunk is handed out: the magic, the major version, the file size, the header CRC, and per chunk the
 *  offset, size, alignment and CRC; chunks follow each other in the order of the table without overlapping. Nothing outside the given memory is read, whatever the data holds. The values
 *  are assembled byte by byte, so the byte order of the host does not matter.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationChunkReader
{
    public:

    struct SChunk
    {
        UInt32 fourCC;
        UInt32 flags;
        const UInt8* data;      /**< into the memory given to Open() */
        UInt32 size;

        SChunk( void ) : fourCC( 0 ), flags( 0 ), data( GUCEF_NULL ), size( 0 ) {}
    };

    /** A chunk as the chunk table names it */
    struct SEntry
    {
        UInt32 fourCC;
        UInt32 flags;
        UInt64 offset;          /**< from the start of the file */
        UInt32 size;
        UInt32 crc;

        SEntry( void ) : fourCC( 0 ), flags( 0 ), offset( 0 ), size( 0 ), crc( 0 ) {}
    };

    typedef GUCEF::vector< SEntry > TEntryVector;

    CAnimationChunkReader( void );

    /**
     *  For a reader that takes chunks one by one instead of the whole file: checks the fixed size header
     *  (CAnimationChunkWriter::HeaderSize bytes) of a file of 'fileSize' bytes and says how many bytes the header and
     *  the chunk table take together
     */
    static bool ReadTableSize( const void* header, UInt32 headerSize, UInt64 fileSize, const char* magic, UInt16 versionMajor,
                               UInt32& tableEnd, CORE::CString& reason );

    /**
     *  Checks the header and the chunk table ('data' holds at least the bytes ReadTableSize() names) as Open() does,
     *  including the header CRC and every offset and size against 'fileSize', and gives the entries. The CRC of a chunk
     *  is the caller's to check once it has the bytes of the chunk
     */
    static bool ReadTable( const void* data, UInt32 size, UInt64 fileSize, const char* magic, UInt16 versionMajor,
                           TEntryVector& entries, UInt16& versionMinor, UInt32& fileFlags, CORE::CString& reason );

    /** Whether the bytes of a chunk are those its entry was written for */
    static bool IsChunkIntact( const SEntry& entry, const void* data );

    /** Whether the data starts with the magic (CAnimationChunkWriter::MagicSize bytes) */
    static bool HasMagic( const void* data, UInt32 size, const char* magic );

    /**
     *  @param data          the whole file; it must stay while chunks are used
     *  @param versionMajor  the only major version that is accepted; any minor version is
     *  @param reason        receives why the data was refused
     */
    bool Open( const void* data, UInt32 size, const char* magic, UInt16 versionMajor, CORE::CString& reason );

    UInt16 GetVersionMajor( void ) const;

    UInt16 GetVersionMinor( void ) const;

    UInt32 GetFileFlags( void ) const;

    UInt32 GetChunkCount( void ) const;

    /** 'index' must be below GetChunkCount() */
    const SChunk& GetChunk( UInt32 index ) const;

    /** The first chunk with the code, NULL when there is none */
    const SChunk* FindChunk( UInt32 fourCC ) const;

    private:

    typedef GUCEF::vector< SChunk > TChunkVector;

    bool Refuse( CORE::CString& reason, const char* why );

    TChunkVector m_chunks;
    UInt16 m_versionMajor;
    UInt16 m_versionMinor;
    UInt32 m_fileFlags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H ? */
