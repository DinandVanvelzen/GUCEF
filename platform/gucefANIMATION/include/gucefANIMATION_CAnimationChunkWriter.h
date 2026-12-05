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

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#define GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  Builds a chunked binary file, all values little endian:
 *
 *      header (32 bytes)       magic (8 bytes), UInt16 major version, UInt16 minor version, UInt32 flags,
 *                              UInt32 chunk count, UInt32 header CRC-32, UInt64 file size
 *      chunk table             per chunk (24 bytes): UInt32 fourCC, UInt32 flags, UInt64 offset, UInt32 size,
 *                              UInt32 CRC-32 of the chunk
 *      chunks                  in the order of the table, each starting at a multiple of 16 bytes, padded with zeroes
 *
 *  The header CRC covers the header (with the CRC field as zero) and the chunk table. A chunk with the flag
 *  CHUNKFLAG_REQUIRED may not be ignored by a reader that does not know it. CAnimationChunkReader reads the form.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationChunkWriter
{
    public:

    static const UInt32 MagicSize = 8;
    static const UInt32 HeaderSize = 32;
    static const UInt32 ChunkEntrySize = 24;
    static const UInt32 ChunkAlignment = 16;
    static const UInt32 HeaderCrcOffset = 20;

    enum EChunkFlag
    {
        CHUNKFLAG_REQUIRED = 0x01
    };

    /** The code of four characters, the first one in the lowest byte, so a file shows them in order */
    static UInt32 MakeFourCC( const char* four );

    CAnimationChunkWriter( void );

    /** Adds a copy of the data as a chunk */
    void AddChunk( UInt32 fourCC, UInt32 flags, const void* data, UInt32 size );

    void Clear( void );

    /**
     *  Writes the file into 'out', replacing its content.
     *
     *  @param magic  MagicSize bytes
     *  @return false when the file would not fit 32 bits
     */
    bool Write( const char* magic, UInt16 versionMajor, UInt16 versionMinor, UInt32 fileFlags, CORE::CDynamicBuffer& out ) const;

    private:

    struct SChunk
    {
        UInt32 fourCC;
        UInt32 flags;
        CORE::CDynamicBuffer data;

        SChunk( void ) : fourCC( 0 ), flags( 0 ), data() {}
    };
    typedef GUCEF::vector< SChunk > TChunkVector;

    TChunkVector m_chunks;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H ? */
