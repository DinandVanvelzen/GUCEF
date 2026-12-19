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

#include "assetpluginMAX_CMaxChunk.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaxChunk::CMaxChunk( void )
    : m_id( 0 )
    , m_isContainer( false )
    , m_dataOffset( 0 )
    , m_dataSize( 0 )
    , m_parent( -1 )
    , m_children()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaxChunk::CMaxChunk( UInt16 id, bool isContainer, UInt64 dataOffset, UInt64 dataSize, Int32 parent )
    : m_id( id )
    , m_isContainer( isContainer )
    , m_dataOffset( dataOffset )
    , m_dataSize( dataSize )
    , m_parent( parent )
    , m_children()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt16
CMaxChunk::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

bool
CMaxChunk::IsContainer( void ) const
{GUCEF_TRACE;

    return m_isContainer;
}

/*-------------------------------------------------------------------------*/

UInt64
CMaxChunk::GetDataOffset( void ) const
{GUCEF_TRACE;

    return m_dataOffset;
}

/*-------------------------------------------------------------------------*/

UInt64
CMaxChunk::GetDataSize( void ) const
{GUCEF_TRACE;

    return m_dataSize;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxChunk::GetParent( void ) const
{GUCEF_TRACE;

    return m_parent;
}

/*-------------------------------------------------------------------------*/

const CMaxChunk::TChunkIndexVector&
CMaxChunk::GetChildren( void ) const
{GUCEF_TRACE;

    return m_children;
}

/*-------------------------------------------------------------------------*/

void
CMaxChunk::AddChild( UInt32 chunkIndex )
{GUCEF_TRACE;

    m_children.push_back( chunkIndex );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
