/*
 *  assetpluginMAX: the Editable Poly of a 3ds Max file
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

#include "assetpluginMAX_CMaxPolyReader.h"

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

CMaxPolyReader::CMaxPolyReader( const CMaxScene& scene )
    : m_scene( scene )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxPolyReader::ReadVertices( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    UInt32 count = 0;
    if ( !tree.ReadUInt32( chunk, 0, count ) || 4 + (UInt64) count * 16 > tree.GetDataSize( chunk ) )
    {
        problem = "the vertex list of the Editable Poly does not fit its chunk";
        return false;
    }
    geometry.positions.resize( (size_t) count * 3 );
    for ( UInt32 v=0; v<count; ++v )
        tree.ReadFloat32s( chunk, 4 + (UInt64) v * 16 + 4, 3, &geometry.positions[ (size_t) v * 3 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxPolyReader::ReadPolygons( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    const UInt64 size = tree.GetDataSize( chunk );
    UInt32 count = 0;
    if ( !tree.ReadUInt32( chunk, 0, count ) )
    {
        problem = "the polygon list of the Editable Poly has no count";
        return false;
    }
    const UInt32 vertexCount = geometry.GetVertexCount();
    UInt64 position = 4;
    geometry.polygons.resize( count );
    for ( UInt32 p=0; p<count; ++p )
    {
        CMaxPolygon& polygon = geometry.polygons[ p ];
        UInt32 corners = 0;
        UInt16 flags = 0;
        if ( !tree.ReadUInt32( chunk, position, corners ) || corners < 3 || position + 4 + (UInt64) corners * 4 + 2 > size )
        {
            problem = "the polygon " + CORE::UInt32ToString( p ) + " of the Editable Poly does not fit its chunk";
            return false;
        }
        position += 4;
        polygon.vertices.resize( corners );
        for ( UInt32 c=0; c<corners; ++c )
        {
            tree.ReadUInt32( chunk, position + (UInt64) c * 4, polygon.vertices[ c ] );
            if ( polygon.vertices[ c ] >= vertexCount )
            {
                problem = "the polygon " + CORE::UInt32ToString( p ) + " of the Editable Poly uses the vertex " + CORE::UInt32ToString( polygon.vertices[ c ] ) + " of " + CORE::UInt32ToString( vertexCount );
                return false;
            }
        }
        position += (UInt64) corners * 4;
        tree.ReadUInt16( chunk, position, flags );
        position += 2;

        if ( 0 != ( flags & PolyFlagSmoothingGroups ) )
        {
            if ( !tree.ReadUInt32( chunk, position, polygon.smoothingGroups ) )
                flags = 0xFFFF;
            position += 4;
        }
        if ( 0 != ( flags & PolyFlagMaterialId ) )
        {
            if ( !tree.ReadUInt16( chunk, position, polygon.materialId ) )
                flags = 0xFFFF;
            position += 2;
        }
        if ( 0 != ( flags & PolyFlagUnknownWord ) )
            position += 4;
        if ( 0 != ( flags & PolyFlagDiagonals ) )
        {
            const UInt32 diagonals = 2 * ( corners - 3 );
            if ( position + (UInt64) diagonals * 4 > size )
                flags = 0xFFFF;
            else
            {
                polygon.diagonals.resize( diagonals );
                for ( UInt32 d=0; d<diagonals; ++d )
                {
                    tree.ReadUInt32( chunk, position + (UInt64) d * 4, polygon.diagonals[ d ] );
                    if ( polygon.diagonals[ d ] >= corners )
                        flags = 0xFFFF;
                }
            }
            position += (UInt64) diagonals * 4;
        }
        if ( 0xFFFF == flags || position > size )
        {
            problem = "the polygon " + CORE::UInt32ToString( p ) + " of the Editable Poly has fields that do not fit its chunk";
            return false;
        }
    }
    if ( position != size )
        problem = "the polygon list of the Editable Poly has " + CORE::UInt64ToString( size - position ) + " bytes after the last polygon";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxPolyReader::ReadMapFaces( UInt32 chunk, const CMaxGeometry& geometry, CMaxMapChannel& channel, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    const UInt64 size = tree.GetDataSize( chunk );
    const UInt32 mapVertices = channel.GetMapVertexCount();
    UInt64 position = 0;
    channel.faces.resize( geometry.polygons.size() );
    for ( size_t p=0; p<geometry.polygons.size(); ++p )
    {
        UInt32 corners = 0;
        if ( !tree.ReadUInt32( chunk, position, corners ) || corners != geometry.polygons[ p ].vertices.size() || position + 4 + (UInt64) corners * 4 > size )
        {
            problem = "the map faces of the channel " + CORE::Int32ToString( channel.channel ) + " do not match the polygons";
            return false;
        }
        position += 4;
        channel.faces[ p ].resize( corners );
        for ( UInt32 c=0; c<corners; ++c )
        {
            tree.ReadUInt32( chunk, position + (UInt64) c * 4, channel.faces[ p ][ c ] );
            if ( channel.faces[ p ][ c ] >= mapVertices )
            {
                problem = "the map faces of the channel " + CORE::Int32ToString( channel.channel ) + " use a map vertex that is not there";
                return false;
            }
        }
        position += (UInt64) corners * 4;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxPolyReader::Read( UInt32 objectIndex, CMaxGeometry& geometry, CORE::CString& problem, CORE::CString::StringVector& notes ) const
{GUCEF_TRACE;

    geometry = CMaxGeometry();
    problem.Clear();
    const CMaxChunkTree& tree = m_scene.GetTree();
    const Int32 mesh = m_scene.FindObjectChunk( objectIndex, ChunkPolyMesh );
    if ( mesh < 0 )
    {
        problem = "the Editable Poly has no mesh chunk";
        return false;
    }
    const Int32 vertices = tree.FindChild( (UInt32) mesh, ChunkPolyVertices );
    const Int32 polygons = tree.FindChild( (UInt32) mesh, ChunkPolyPolygons );
    if ( vertices < 0 || polygons < 0 )
    {
        problem = "the Editable Poly has no vertex list or no polygon list";
        return false;
    }
    if ( !ReadVertices( (UInt32) vertices, geometry, problem ) || !ReadPolygons( (UInt32) polygons, geometry, problem ) )
        return false;
    if ( !problem.IsNULLOrEmpty() )
    {
        notes.push_back( problem );
        problem.Clear();
    }

    // the map channels: the number comes first, its map vertices and its map faces follow
    const CMaxChunk::TChunkIndexVector& children = tree.GetChunk( (UInt32) mesh ).GetChildren();
    CMaxMapChannel channel;
    bool haveChannel = false;
    bool haveVertices = false;
    for ( size_t c=0; c<children.size(); ++c )
    {
        const UInt16 id = tree.GetChunk( children[ c ] ).GetId();
        if ( ChunkPolyMapChannelIndex == id )
        {
            // a new channel starts
            channel = CMaxMapChannel();
            haveChannel = tree.ReadInt32( children[ c ], 0, channel.channel );
            haveVertices = false;
        }
        else if ( ChunkPolyMapVertices == id && haveChannel )
        {
            UInt32 count = 0;
            if ( !tree.ReadUInt32( children[ c ], 0, count ) || 4 + (UInt64) count * 12 > tree.GetDataSize( children[ c ] ) )
            {
                notes.push_back( "the map vertices of the channel " + CORE::Int32ToString( channel.channel ) + " do not fit their chunk" );
                haveChannel = false;
                continue;
            }
            channel.values.resize( (size_t) count * 3 );
            if ( count > 0 )
                tree.ReadFloat32s( children[ c ], 4, count * 3, &channel.values[ 0 ] );
            haveVertices = true;
        }
        else if ( ChunkPolyMapFaces == id && haveChannel && haveVertices )
        {
            CORE::CString channelProblem;
            if ( ReadMapFaces( children[ c ], geometry, channel, channelProblem ) )
                geometry.channels.push_back( channel );
            else
                notes.push_back( channelProblem );
            haveChannel = false;
        }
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
