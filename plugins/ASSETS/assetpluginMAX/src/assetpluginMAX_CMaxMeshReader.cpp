/*
 *  assetpluginMAX: the Editable Mesh of a 3ds Max file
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

#include "assetpluginMAX_CMaxMeshReader.h"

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

static const UInt64 VertexBytes = 12;
static const UInt64 FaceBytes = 20;
static const UInt64 MapFaceBytes = 12;
static const UInt32 CornersOfFace = 3;

}

/*-------------------------------------------------------------------------*/

CMaxMeshReader::CMaxMeshReader( const CMaxScene& scene )
    : m_scene( scene )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshReader::ReadVertices( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    UInt32 count = 0;
    if ( !tree.ReadUInt32( chunk, 0, count ) || 4 + (UInt64) count * VertexBytes > tree.GetDataSize( chunk ) )
    {
        problem = "the vertex list of the Editable Mesh does not fit its chunk";
        return false;
    }
    geometry.positions.resize( (size_t) count * 3 );
    if ( count > 0 )
        tree.ReadFloat32s( chunk, 4, count * 3, &geometry.positions[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshReader::ReadFaces( UInt32 chunk, CMaxGeometry& geometry, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    UInt32 count = 0;
    if ( !tree.ReadUInt32( chunk, 0, count ) || 4 + (UInt64) count * FaceBytes > tree.GetDataSize( chunk ) )
    {
        problem = "the face list of the Editable Mesh does not fit its chunk";
        return false;
    }
    const UInt32 vertexCount = geometry.GetVertexCount();
    geometry.polygons.resize( count );
    for ( UInt32 f=0; f<count; ++f )
    {
        UInt32 fields[ 5 ] = { 0, 0, 0, 0, 0 };
        for ( UInt32 n=0; n<5; ++n )
            tree.ReadUInt32( chunk, 4 + (UInt64) f * FaceBytes + n * 4, fields[ n ] );
        CMaxPolygon& polygon = geometry.polygons[ f ];
        polygon.vertices.resize( CornersOfFace );
        for ( UInt32 c=0; c<CornersOfFace; ++c )
        {
            if ( fields[ c ] >= vertexCount )
            {
                problem = "the face " + CORE::UInt32ToString( f ) + " of the Editable Mesh uses the vertex " + CORE::UInt32ToString( fields[ c ] ) + " of " + CORE::UInt32ToString( vertexCount );
                return false;
            }
            polygon.vertices[ c ] = fields[ c ];
        }
        polygon.smoothingGroups = fields[ 3 ];
        polygon.materialId = (UInt16) ( fields[ 4 ] >> MeshFaceMaterialShift );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshReader::ReadMapFaces( UInt32 chunk, const CMaxGeometry& geometry, CMaxMapChannel& channel, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    UInt32 count = 0;
    if ( !tree.ReadUInt32( chunk, 0, count ) || count != geometry.polygons.size() || 4 + (UInt64) count * MapFaceBytes > tree.GetDataSize( chunk ) )
    {
        problem = "the map faces of the channel " + CORE::Int32ToString( channel.channel ) + " do not match the faces";
        return false;
    }
    const UInt32 mapVertices = channel.GetMapVertexCount();
    channel.faces.resize( count );
    for ( UInt32 f=0; f<count; ++f )
    {
        channel.faces[ f ].resize( CornersOfFace );
        for ( UInt32 c=0; c<CornersOfFace; ++c )
        {
            tree.ReadUInt32( chunk, 4 + (UInt64) f * MapFaceBytes + c * 4, channel.faces[ f ][ c ] );
            if ( channel.faces[ f ][ c ] >= mapVertices )
            {
                problem = "the map faces of the channel " + CORE::Int32ToString( channel.channel ) + " use a map vertex that is not there";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshReader::ReadNormalSpec( UInt32 chunk, const CMaxGeometry& geometry, CMaxNormalSpec& spec, CORE::CString& problem ) const
{GUCEF_TRACE;

    spec = CMaxNormalSpec();
    const CMaxChunkTree& tree = m_scene.GetTree();
    const Int32 normals = tree.FindChild( chunk, ChunkNormalSpecNormals );
    const Int32 faceCount = tree.FindChild( chunk, ChunkNormalSpecFaceCount );
    UInt32 count = 0;
    UInt32 faces = 0;
    if ( normals < 0 || faceCount < 0 || !tree.ReadUInt32( (UInt32) normals, 0, count ) || 4 + (UInt64) count * VertexBytes > tree.GetDataSize( (UInt32) normals ) ||
         !tree.ReadUInt32( (UInt32) faceCount, 0, faces ) || faces != geometry.polygons.size() )
    {
        problem = "the specified normals do not match the faces";
        return false;
    }
    spec.values.resize( (size_t) count * 3 );
    if ( count > 0 )
        tree.ReadFloat32s( (UInt32) normals, 4, count * 3, &spec.values[ 0 ] );

    // a bit per normal in bytes, the first normal in the lowest bit of the first byte: set for an explicit normal
    const Int32 explicitContainer = tree.FindChild( chunk, ChunkNormalSpecExplicit );
    const Int32 bits = explicitContainer >= 0 ? tree.FindChild( (UInt32) explicitContainer, ChunkNormalSpecBits ) : -1;
    UInt32 bitCount = 0;
    if ( bits < 0 || !tree.ReadUInt32( (UInt32) bits, 0, bitCount ) || bitCount != count || 4 + (UInt64) ( ( count + 7 ) / 8 ) > tree.GetDataSize( (UInt32) bits ) )
    {
        problem = "the explicit flags of the specified normals do not match the normals";
        return false;
    }
    const UInt8* bitBytes = tree.GetData( (UInt32) bits ) + 4;
    for ( UInt32 n=0; n<count; ++n )
        if ( 0 != ( ( bitBytes[ n / 8 ] >> ( n % 8 ) ) & 1 ) )
            ++spec.explicitCount;

    // per face the container with the normal of each corner follows the index of the face
    spec.faces.resize( faces );
    GUCEF::vector< bool > isRead( faces, false );
    const CMaxChunk::TChunkIndexVector& children = tree.GetChunk( chunk ).GetChildren();
    UInt32 face = 0;
    bool haveFace = false;
    for ( size_t c=0; c<children.size(); ++c )
    {
        const UInt16 id = tree.GetChunk( children[ c ] ).GetId();
        if ( ChunkNormalSpecFaceIndex == id )
        {
            haveFace = tree.ReadUInt32( children[ c ], 0, face ) && face < faces;
            if ( !haveFace )
            {
                problem = "the specified normals have a face that is not there";
                return false;
            }
        }
        else if ( ChunkNormalSpecFace == id && haveFace )
        {
            haveFace = false;
            const Int32 corners = tree.FindChild( children[ c ], ChunkNormalSpecCorners );
            const size_t cornerCount = geometry.polygons[ face ].vertices.size();
            if ( corners < 0 || tree.GetDataSize( (UInt32) corners ) < cornerCount * 4 )
            {
                problem = "the specified normals of the face " + CORE::UInt32ToString( face ) + " do not have a normal for each corner";
                return false;
            }
            spec.faces[ face ].resize( cornerCount );
            for ( size_t k=0; k<cornerCount; ++k )
            {
                tree.ReadUInt32( (UInt32) corners, k * 4, spec.faces[ face ][ k ] );
                if ( spec.faces[ face ][ k ] >= count )
                {
                    problem = "the specified normals of the face " + CORE::UInt32ToString( face ) + " use a normal that is not there";
                    return false;
                }
            }
            isRead[ face ] = true;
        }
    }
    for ( UInt32 f=0; f<faces; ++f )
    {
        if ( !isRead[ f ] )
        {
            problem = "the specified normals have no corners for the face " + CORE::UInt32ToString( f );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshReader::Read( UInt32 objectIndex, CMaxGeometry& geometry, CORE::CString& problem, CORE::CString::StringVector& notes ) const
{GUCEF_TRACE;

    geometry = CMaxGeometry();
    problem.Clear();
    const CMaxChunkTree& tree = m_scene.GetTree();
    const Int32 mesh = m_scene.FindObjectChunk( objectIndex, ChunkPolyMesh );
    if ( mesh < 0 )
    {
        problem = "the Editable Mesh has no mesh chunk";
        return false;
    }
    const Int32 vertices = tree.FindChild( (UInt32) mesh, ChunkMeshVertices );
    const Int32 faces = tree.FindChild( (UInt32) mesh, ChunkMeshFaces );
    if ( vertices < 0 || faces < 0 )
    {
        problem = "the Editable Mesh has no vertex list or no face list";
        return false;
    }
    if ( !ReadVertices( (UInt32) vertices, geometry, problem ) || !ReadFaces( (UInt32) faces, geometry, problem ) )
        return false;

    // the texture vertices of the first map channel are a count of 4 bytes in the files that were read, the maps are in the chunks of the map channels
    const Int32 legacyVertices = tree.FindChild( (UInt32) mesh, ChunkMeshTextureVertices );
    const Int32 legacyFaces = tree.FindChild( (UInt32) mesh, ChunkMeshTextureFaces );
    if ( ( legacyVertices >= 0 && tree.GetDataSize( (UInt32) legacyVertices ) > 4 ) || ( legacyFaces >= 0 && tree.GetDataSize( (UInt32) legacyFaces ) > 4 ) )
        notes.push_back( "the texture vertices of the Editable Mesh are in a layout that is not read: only the map channels are" );

    // the map channels: the number comes first, its map vertices and its map faces follow
    const CMaxChunk::TChunkIndexVector& children = tree.GetChunk( (UInt32) mesh ).GetChildren();
    CMaxMapChannel channel;
    bool haveChannel = false;
    bool haveVertices = false;
    for ( size_t c=0; c<children.size(); ++c )
    {
        const UInt16 id = tree.GetChunk( children[ c ] ).GetId();
        if ( ChunkMeshMapChannel == id )
        {
            channel = CMaxMapChannel();
            haveChannel = tree.ReadInt32( children[ c ], 0, channel.channel );
            haveVertices = false;
            if ( haveChannel && GUCEF_NULL != geometry.FindChannel( channel.channel ) )
            {
                notes.push_back( "the map channel " + CORE::Int32ToString( channel.channel ) + " of the Editable Mesh is there twice: the second is left out" );
                haveChannel = false;
            }
        }
        else if ( ChunkMeshMapVertices == id && haveChannel )
        {
            UInt32 count = 0;
            if ( !tree.ReadUInt32( children[ c ], 0, count ) || 4 + (UInt64) count * VertexBytes > tree.GetDataSize( children[ c ] ) )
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
        else if ( ChunkMeshMapFaces == id && haveChannel && haveVertices )
        {
            CORE::CString channelProblem;
            if ( ReadMapFaces( children[ c ], geometry, channel, channelProblem ) )
                geometry.channels.push_back( channel );
            else
                notes.push_back( channelProblem );
            haveChannel = false;
        }
        else if ( ( ChunkMeshMapVertices == id || ChunkMeshMapFaces == id ) && !haveChannel )
        {
            notes.push_back( "a map chunk of the Editable Mesh has no usable map channel number before it: it is left out" );
        }
    }

    const Int32 normals = tree.FindChild( (UInt32) mesh, ChunkMeshNormalSpec );
    if ( normals >= 0 )
    {
        CORE::CString normalProblem;
        if ( !ReadNormalSpec( (UInt32) normals, geometry, geometry.normalSpec, normalProblem ) )
        {
            notes.push_back( normalProblem + ": the normals are derived from the smoothing groups" );
            geometry.normalSpec = CMaxNormalSpec();
        }
        else if ( 0 == geometry.normalSpec.explicitCount )
        {
            // no normal is specified: the smoothing groups decide
            geometry.normalSpec = CMaxNormalSpec();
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
