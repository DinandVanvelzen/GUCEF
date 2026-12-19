/*
 *  assetpluginMAX: the chunk tree of a stream of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H
#include "assetpluginMAX_CMaxChunk.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The chunks of one stream of a 3ds Max file. A chunk is a uint16 identifier and a uint32 size that includes the 6 byte
 *  header; the highest bit of the size says the chunk holds chunks. A size of 0 says a uint64 size follows (a 14 byte header),
 *  again with the highest bit for a container. The tree does not copy the stream: the buffer given to Parse() has to outlive
 *  it. A stream that does not parse completely (a size that leaves the stream or its container) is refused as a whole.
 *
 *  The typed readers check that the value lies inside the data of the chunk and return false otherwise.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxChunkTree
{
    public:

    typedef GUCEF::vector< CMaxChunk > TChunkVector;
    typedef GUCEF::vector< UInt32 > TChunkIndexVector;

    CMaxChunkTree( void );

    void Clear( void );

    /** Builds the tree of the stream; false with the reason in 'error' when the chunk structure is damaged */
    bool Parse( const CORE::CDynamicBuffer& stream, CORE::CString& error );

    UInt32 GetChunkCount( void ) const;

    const CMaxChunk& GetChunk( UInt32 index ) const;

    /** The chunks at the top of the stream, in order */
    const TChunkIndexVector& GetRoots( void ) const;

    /** The first child of the container with the identifier; -1 when there is none */
    Int32 FindChild( UInt32 container, UInt16 id ) const;

    /** Every child of the container with the identifier, in order */
    void FindChildren( UInt32 container, UInt16 id, TChunkIndexVector& chunks ) const;

    /** The first chunk with the identifier below the container, at any depth; -1 when there is none */
    Int32 FindDescendant( UInt32 container, UInt16 id ) const;

    /** The bytes of the data of the chunk; GUCEF_NULL for an index outside the tree */
    const UInt8* GetData( UInt32 chunk ) const;

    UInt64 GetDataSize( UInt32 chunk ) const;

    bool ReadUInt16( UInt32 chunk, UInt64 offset, UInt16& value ) const;

    bool ReadUInt32( UInt32 chunk, UInt64 offset, UInt32& value ) const;

    bool ReadInt32( UInt32 chunk, UInt64 offset, Int32& value ) const;

    bool ReadFloat32( UInt32 chunk, UInt64 offset, Float32& value ) const;

    /** Reads 'count' float32 values; false when they do not fit in the data */
    bool ReadFloat32s( UInt32 chunk, UInt64 offset, UInt32 count, Float32* values ) const;

    /** The data of the chunk as UTF-16 text (without the terminating NUL), converted to UTF-8 */
    CORE::CString ReadUtf16String( UInt32 chunk ) const;

    /** The text of 'characters' UTF-16 units at the offset in the chunk, converted to UTF-8; false when they do not fit */
    bool ReadUtf16Units( UInt32 chunk, UInt64 offset, UInt32 characters, CORE::CString& text ) const;

    private:

    CMaxChunkTree( const CMaxChunkTree& src );              /**< not implemented */
    CMaxChunkTree& operator=( const CMaxChunkTree& src );   /**< not implemented */

    private:

    const UInt8* m_data;
    UInt64 m_size;
    TChunkVector m_chunks;
    TChunkIndexVector m_roots;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCHUNKTREE_H ? */
