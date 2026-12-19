/*
 *  assetpluginMAX: the parameters of a parameter block object of a 3ds Max file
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginMAX_Ids.h"

#include "assetpluginMAX_CMaxParamBlock.h"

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

namespace {

static const UInt64 ParamBlock2ValueOffset = 15;

}

/*-------------------------------------------------------------------------*/

CMaxParamBlock::CMaxParamBlock( void )
    : m_scene( GUCEF_NULL )
    , m_chunks()
    , m_offsets()
    , m_descriptorId( 0xFFFFFFFF )
    , m_blockIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::Load( const CMaxScene& scene, Int32 objectIndex )
{GUCEF_TRACE;

    m_scene = GUCEF_NULL;
    m_chunks.clear();
    m_offsets.clear();
    m_descriptorId = 0xFFFFFFFF;
    m_blockIndex = -1;

    if ( objectIndex < 0 )
        return false;
    const CMaxClass* blockClass = scene.GetObjectClass( (UInt32) objectIndex );
    const Int32 objectChunk = scene.GetObjectChunk( (UInt32) objectIndex );
    if ( GUCEF_NULL == blockClass || objectChunk < 0 )
        return false;
    const CMaxChunkTree& tree = scene.GetTree();

    if ( blockClass->IsOfFamily( SuperClassParamBlock2, 0x82 ) )
    {
        const Int32 header = tree.FindChild( (UInt32) objectChunk, ChunkParamBlock2Header );
        UInt16 block = 0;
        if ( header >= 0 )
        {
            tree.ReadUInt32( (UInt32) header, 0, m_descriptorId );
            if ( tree.ReadUInt16( (UInt32) header, 4, block ) )
                m_blockIndex = (Int32) block;
        }
        CMaxChunkTree::TChunkIndexVector params;
        tree.FindChildren( (UInt32) objectChunk, ChunkParamBlock2Param, params );
        for ( size_t p=0; p<params.size(); ++p )
        {
            UInt16 id = 0;
            if ( tree.ReadUInt16( params[ p ], 0, id ) && tree.GetDataSize( params[ p ] ) >= ParamBlock2ValueOffset )
            {
                m_chunks[ id ] = params[ p ];
                m_offsets[ id ] = (UInt32) ParamBlock2ValueOffset;
            }
        }
    }
    else if ( blockClass->IsOfFamily( SuperClassParamBlock, 0x8 ) )
    {
        CMaxChunkTree::TChunkIndexVector params;
        tree.FindChildren( (UInt32) objectChunk, ChunkParamBlock1Param, params );
        for ( size_t p=0; p<params.size(); ++p )
        {
            UInt32 id = 0;
            const Int32 index = tree.FindChild( params[ p ], ChunkParamBlock1Index );
            if ( index < 0 || !tree.ReadUInt32( (UInt32) index, 0, id ) )
                continue;
            const CMaxChunk::TChunkIndexVector& children = tree.GetChunk( params[ p ] ).GetChildren();
            for ( size_t c=0; c<children.size(); ++c )
            {
                const UInt16 childId = tree.GetChunk( children[ c ] ).GetId();
                if ( ChunkParamBlock1ValueFloat == childId || ChunkParamBlock1ValueInt == childId || ChunkParamBlock1ValueReference == childId )
                {
                    m_chunks[ id ] = children[ c ];
                    m_offsets[ id ] = 0;
                    break;
                }
            }
        }
    }
    else
    {
        return false;
    }
    m_scene = &scene;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxParamBlock::GetDescriptorId( void ) const
{GUCEF_TRACE;

    return m_descriptorId;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxParamBlock::GetBlockIndex( void ) const
{GUCEF_TRACE;

    return m_blockIndex;
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::HasParameter( UInt32 parameterId ) const
{GUCEF_TRACE;

    return m_chunks.find( parameterId ) != m_chunks.end();
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::GetFloat( UInt32 parameterId, Float32& value ) const
{GUCEF_TRACE;

    return GetFloats( parameterId, 1, &value );
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::GetInt( UInt32 parameterId, Int32& value ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator chunk = m_chunks.find( parameterId );
    if ( GUCEF_NULL == m_scene || chunk == m_chunks.end() )
        return false;
    return m_scene->GetTree().ReadInt32( (*chunk).second, m_offsets.find( parameterId )->second, value );
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::GetFloats( UInt32 parameterId, UInt32 count, Float32* values ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator chunk = m_chunks.find( parameterId );
    if ( GUCEF_NULL == m_scene || chunk == m_chunks.end() )
        return false;
    return m_scene->GetTree().ReadFloat32s( (*chunk).second, m_offsets.find( parameterId )->second, count, values );
}

/*-------------------------------------------------------------------------*/

bool
CMaxParamBlock::GetIntArray( UInt32 parameterId, TInt32Vector& values ) const
{GUCEF_TRACE;

    values.clear();
    TIndexMap::const_iterator chunk = m_chunks.find( parameterId );
    if ( GUCEF_NULL == m_scene || chunk == m_chunks.end() )
        return false;
    const CMaxChunkTree& tree = m_scene->GetTree();
    const UInt64 offset = m_offsets.find( parameterId )->second;
    UInt32 count = 0;
    if ( !tree.ReadUInt32( (*chunk).second, offset, count ) || offset + 4 + (UInt64) count * 5 > tree.GetDataSize( (*chunk).second ) )
        return false;
    for ( UInt32 e=0; e<count; ++e )
    {
        Int32 value = 0;
        tree.ReadInt32( (*chunk).second, offset + 4 + (UInt64) e * 5 + 1, value );
        values.push_back( value );
    }
    return true;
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
