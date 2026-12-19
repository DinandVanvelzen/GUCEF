/*
 *  assetpluginMAX: a chunk of the chunk tree of a 3ds Max stream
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_MACROS_H
#include "assetpluginMAX_macros.h"
#define GUCEF_ASSETPLUGIN_MAX_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAX_MACROS_H ? */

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
 *  A chunk of a stream of a 3ds Max file: an identifier, whether it holds chunks itself (a container) and where its
 *  data is in the stream. The children are indices into the chunk list of the CMaxChunkTree that holds the chunk.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxChunk
{
    public:

    typedef GUCEF::vector< UInt32 > TChunkIndexVector;

    CMaxChunk( void );

    CMaxChunk( UInt16 id, bool isContainer, UInt64 dataOffset, UInt64 dataSize, Int32 parent );

    UInt16 GetId( void ) const;

    bool IsContainer( void ) const;

    /** The offset in the stream of the data of the chunk, after its header */
    UInt64 GetDataOffset( void ) const;

    UInt64 GetDataSize( void ) const;

    /** The index of the container this chunk is in; -1 for a chunk at the top of the stream */
    Int32 GetParent( void ) const;

    const TChunkIndexVector& GetChildren( void ) const;

    void AddChild( UInt32 chunkIndex );

    private:

    UInt16 m_id;
    bool m_isContainer;
    UInt64 m_dataOffset;
    UInt64 m_dataSize;
    Int32 m_parent;
    TChunkIndexVector m_children;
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

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCHUNK_H ? */
