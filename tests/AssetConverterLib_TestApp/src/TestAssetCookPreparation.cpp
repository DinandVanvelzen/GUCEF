/*
 *  AssetConverterLib_TestApp: tests of what a cooker uses before it writes the format of its target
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

#include <math.h>
#include <string.h>

#include <algorithm>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#include "AssetConverterLib_CBoneSubsetSplitter.h"
#define ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#endif /* ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H ? */

#ifndef ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#include "AssetConverterLib_CCollisionWriter.h"
#define ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#endif /* ASSETCONVERTERLIB_CCOLLISIONWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKEDFILENAMES_H
#include "AssetConverterLib_CCookedFileNames.h"
#define ASSETCONVERTERLIB_CCOOKEDFILENAMES_H
#endif /* ASSETCONVERTERLIB_CCOOKEDFILENAMES_H ? */

#ifndef ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#include "AssetConverterLib_CLevelTextureFitter.h"
#define ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#endif /* ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetCookPreparation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** A quad of two triangles in the XY plane that looks along +Z, with its texture upright (v = 0 at the top) */
CAssetSubMesh
MakeQuad( Float32 left, Int32 material )
{GUCEF_TRACE;

    static const Float32 corners[ 4 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    static const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    CAssetSubMesh quad;
    quad.m_materialIndex = material;
    for ( UInt32 v=0; v<4; ++v )
    {
        quad.m_positions.push_back( left + corners[ v ][ 0 ] );
        quad.m_positions.push_back( corners[ v ][ 1 ] );
        quad.m_positions.push_back( 0.0f );
        quad.m_normals.push_back( 0.0f );
        quad.m_normals.push_back( 0.0f );
        quad.m_normals.push_back( 1.0f );
        quad.m_uvSets[ 0 ].push_back( corners[ v ][ 0 ] );
        quad.m_uvSets[ 0 ].push_back( 1.0f - corners[ v ][ 1 ] );
    }
    quad.m_indices.assign( indices, indices + 6 );
    return quad;
}

/** Gives every vertex of the submesh the influences (joint, weight pairs) */
void
SetInfluences( CAssetSubMesh& subMesh, const UInt32* joints, const Float32* weights, UInt32 count )
{GUCEF_TRACE;

    subMesh.m_influencesPerVertex = count;
    subMesh.m_joints.clear();
    subMesh.m_weights.clear();
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        subMesh.m_joints.insert( subMesh.m_joints.end(), joints, joints + count );
        subMesh.m_weights.insert( subMesh.m_weights.end(), weights, weights + count );
    }
}

/** A weights channel with one key */
CAssetAnimationChannel
MakeWeightsChannel( UInt32 node, Float32 weight )
{GUCEF_TRACE;

    CAssetAnimationChannel channel;
    channel.path = ANIMATIONPATH_WEIGHTS;
    channel.targetNode = node;
    channel.times.push_back( 0.0f );
    channel.values.push_back( weight );
    return channel;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetCookPreparationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.CookPreparation" );

    GUCEF_TESTFW_TESTCASE( "Mesh preparation: submeshes of one material and the same streams are merged, others stay" )
    try
    {
        CAssetMesh mesh;
        mesh.name = "mesh";
        mesh.subMeshes.push_back( MakeQuad( 0.0f, 3 ) );
        mesh.subMeshes.push_back( MakeQuad( 2.0f, 3 ) );
        mesh.subMeshes.push_back( MakeQuad( 4.0f, 1 ) );
        mesh.subMeshes.push_back( MakeQuad( 6.0f, 3 ) );
        mesh.subMeshes[ 3 ].m_hiddenBy = 1;
        mesh.subMeshes.push_back( MakeQuad( 8.0f, 3 ) );
        mesh.subMeshes[ 4 ].m_uvSets[ 0 ].clear();
        CAssetMesh merged;
        ASSERT_TRUE( 1 == CMeshPreparation::MergeSubMeshesByMaterial( mesh, merged ) );
        ASSERT_TRUE( 4 == merged.subMeshes.size() && merged.name == "mesh" );
        ASSERT_TRUE( 8 == merged.subMeshes[ 0 ].GetVertexCount() && 4 == merged.subMeshes[ 0 ].GetTriangleCount() );
        ASSERT_TRUE( 4 == merged.subMeshes[ 0 ].m_indices[ 6 ] && 7 == merged.subMeshes[ 0 ].m_indices[ 11 ] );
        ASSERT_TRUE( 2.0f == merged.subMeshes[ 0 ].m_positions[ 12 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh preparation: the influences are reduced to the number asked for, the strongest first, and the lost weight is counted" )
    try
    {
        static const UInt32 joints[ 6 ] = { 9, 2, 7, 4, 1, 5 };
        static const Float32 weights[ 6 ] = { 0.1f, 0.3f, 0.1f, 0.4f, 0.0f, 0.1f };
        CAssetSubMesh subMesh = MakeQuad( 0.0f, 0 );
        SetInfluences( subMesh, joints, weights, 6 );

        CMeshPreparation::TSkinInfluenceVector influences;
        ASSERT_TRUE( Near( 1.0f, CMeshPreparation::GatherInfluences( subMesh, 2, influences ) ) );
        ASSERT_TRUE( 5 == influences.size() && 4 == influences[ 0 ].GetJoint() && 2 == influences[ 1 ].GetJoint() );
        ASSERT_TRUE( 5 == influences[ 2 ].GetJoint() && 7 == influences[ 3 ].GetJoint() && 9 == influences[ 4 ].GetJoint() );

        CInfluenceReduction reduction;
        CAssetSubMesh same( subMesh );
        CMeshPreparation::ReduceInfluences( same, 6, reduction );
        ASSERT_TRUE( same.m_joints == subMesh.m_joints && same.m_weights == subMesh.m_weights && 0 == reduction.GetReducedVertices() && 0.0 == reduction.GetMeanLostWeight() );

        CAssetSubMesh four( subMesh );
        CMeshPreparation::ReduceInfluences( four, 4, reduction );
        ASSERT_TRUE( 4 == four.m_influencesPerVertex && 16 == four.m_joints.size() && 16 == four.m_weights.size() );
        ASSERT_TRUE( 4 == four.m_joints[ 12 ] && 2 == four.m_joints[ 13 ] && 5 == four.m_joints[ 14 ] && 7 == four.m_joints[ 15 ] );
        ASSERT_TRUE( Near( 0.4f / 0.9f, four.m_weights[ 12 ] ) && Near( 1.0f, four.m_weights[ 0 ] + four.m_weights[ 1 ] + four.m_weights[ 2 ] + four.m_weights[ 3 ] ) );
        ASSERT_TRUE( 4 == reduction.GetReducedVertices() && 5 == reduction.GetMostInfluences() );
        ASSERT_TRUE( Near( 0.1f, (Float32) reduction.GetMeanLostWeight() ) && Near( 0.1f, reduction.GetMaxLostWeight() ) );

        CAssetSubMesh two( subMesh );
        CMeshPreparation::ReduceInfluences( two, 2, reduction );
        ASSERT_TRUE( 2 == two.m_influencesPerVertex && 8 == two.m_joints.size() && 8 == reduction.GetReducedVertices() && Near( 0.3f, reduction.GetMaxLostWeight() ) );
        reduction.Clear();
        ASSERT_TRUE( 0 == reduction.GetReducedVertices() && 0 == reduction.GetMostInfluences() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh preparation: tangents follow the UV direction with the handedness of upright and mirrored textures, and need normals and UVs" )
    try
    {
        CAssetScene scene;
        scene.m_materials.resize( 1 );
        CAssetSubMesh quad = MakeQuad( 0.0f, 0 );
        UInt32 uvSet = 7;
        ASSERT_FALSE( CMeshPreparation::NeedsTangents( scene, quad, uvSet ) );
        scene.m_materials[ 0 ].m_normalTexture.textureIndex = 0;
        ASSERT_TRUE( CMeshPreparation::NeedsTangents( scene, quad, uvSet ) && 0 == uvSet );
        scene.m_materials[ 0 ].m_unlit = true;
        ASSERT_FALSE( CMeshPreparation::NeedsTangents( scene, quad, uvSet ) );

        ASSERT_TRUE( CMeshPreparation::GenerateTangents( quad, 0 ) && 16 == quad.m_tangents.size() );
        for ( UInt32 v=0; v<4; ++v )
            ASSERT_TRUE( Near( 1.0f, quad.m_tangents[ v*4 ] ) && Near( 0.0f, quad.m_tangents[ v*4+1 ] ) && Near( 0.0f, quad.m_tangents[ v*4+2 ] ) && 1.0f == quad.m_tangents[ v*4+3 ] );

        CAssetSubMesh mirrored = MakeQuad( 0.0f, 0 );
        for ( UInt32 v=0; v<4; ++v )
            mirrored.m_uvSets[ 0 ][ v*2 ] = 1.0f - mirrored.m_uvSets[ 0 ][ v*2 ];
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( mirrored, 0 ) && Near( -1.0f, mirrored.m_tangents[ 0 ] ) && -1.0f == mirrored.m_tangents[ 3 ] );

        // without a UV direction: a unit vector perpendicular to the normal
        CAssetSubMesh flat = MakeQuad( 0.0f, 0 );
        flat.m_uvSets[ 0 ].assign( 8, 0.5f );
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( flat, 0 ) );
        ASSERT_TRUE( Near( 0.0f, flat.m_tangents[ 2 ] ) && Near( 1.0f, flat.m_tangents[ 0 ] * flat.m_tangents[ 0 ] + flat.m_tangents[ 1 ] * flat.m_tangents[ 1 ] ) );

        ASSERT_FALSE( CMeshPreparation::GenerateTangents( quad, 1 ) );
        ASSERT_FALSE( CMeshPreparation::GenerateTangents( quad, CAssetSubMesh::MaxUvSets ) );
        quad.m_normals.clear();
        ASSERT_FALSE( CMeshPreparation::GenerateTangents( quad, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh preparation: tangents follow the rules of MikkTSpace: weighted by angle, one per run of triangles, split where the texture is mirrored" )
    try
    {
        // a strip of two quads whose texture is mirrored at the edge x = 1, with a stream of every kind
        CAssetSubMesh mirrored;
        for ( UInt32 v=0; v<6; ++v )
        {
            const Float32 x = (Float32) ( v % 3 ), y = (Float32) ( v / 3 );
            const Float32 position[ 3 ] = { x, y, 0.0f }, normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
            mirrored.m_positions.insert( mirrored.m_positions.end(), position, position + 3 );
            mirrored.m_normals.insert( mirrored.m_normals.end(), normal, normal + 3 );
            mirrored.m_uvSets[ 0 ].push_back( 1.0f - fabsf( x - 1.0f ) );
            mirrored.m_uvSets[ 0 ].push_back( 1.0f - y );
            mirrored.m_colours.insert( mirrored.m_colours.end(), 4, 0.1f * v );
            mirrored.m_joints.push_back( v );
            mirrored.m_weights.push_back( 1.0f );
        }
        mirrored.m_influencesPerVertex = 1;
        mirrored.m_morphTargets.resize( 1 );
        mirrored.m_morphTargets[ 0 ].positionDeltas = mirrored.m_positions;
        const UInt32 strip[ 12 ] = { 0, 1, 4, 0, 4, 3, 1, 2, 5, 1, 5, 4 };
        mirrored.m_indices.assign( strip, strip + 12 );
        CAssetSubMesh together( mirrored );
        UInt32 added = 0;
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( mirrored, 0, true, &added ) );
        ASSERT_TRUE( 2 == added && 8 == mirrored.GetVertexCount() && 32 == mirrored.m_tangents.size() && 32 == mirrored.m_colours.size() &&
                     8 == mirrored.m_joints.size() && 8 == mirrored.m_weights.size() && 16 == mirrored.m_uvSets[ 0 ].size() && 24 == mirrored.m_morphTargets[ 0 ].positionDeltas.size() );
        for ( size_t i=0; i<12; ++i )
        {
            // where the corner is stays, u rises to the right on the left quad and to the left on the right one
            const UInt32 v = mirrored.m_indices[ i ];
            ASSERT_TRUE( v < 8 && mirrored.m_positions[ v*3 ] == (Float32) ( strip[ i ] % 3 ) && mirrored.m_positions[ v*3+1 ] == (Float32) ( strip[ i ] / 3 ) );
            ASSERT_TRUE( mirrored.m_joints[ v ] == strip[ i ] && mirrored.m_morphTargets[ 0 ].positionDeltas[ v*3 ] == mirrored.m_positions[ v*3 ] );
            const Float32 side = i < 6 ? 1.0f : -1.0f;
            ASSERT_TRUE( Near( side, mirrored.m_tangents[ v*4 ] ) && Near( 0.0f, mirrored.m_tangents[ v*4+1 ] ) && side == mirrored.m_tangents[ v*4+3 ] );
        }
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( together, 0, false, &added ) );
        ASSERT_TRUE( 0 == added && 6 == together.GetVertexCount() && 24 == together.m_tangents.size() );

        // the middle of a fan: a large triangle does not count for more than a small one, its angle does
        CAssetSubMesh fan;
        const Float32 points[ 5 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -100.0f, 100.0f }, { -1.0f, 0.0f } };
        const Float32 uvs[ 5 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, -1.0f }, { -100.0f, -200.0f }, { -1.0f, -1.0f } };
        for ( UInt32 v=0; v<5; ++v )
        {
            const Float32 position[ 3 ] = { points[ v ][ 0 ], points[ v ][ 1 ], 0.0f }, normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
            fan.m_positions.insert( fan.m_positions.end(), position, position + 3 );
            fan.m_normals.insert( fan.m_normals.end(), normal, normal + 3 );
            fan.m_uvSets[ 0 ].insert( fan.m_uvSets[ 0 ].end(), uvs[ v ], uvs[ v ] + 2 );
        }
        const UInt32 corners[ 9 ] = { 0, 1, 2, 0, 2, 3, 0, 3, 4 };
        fan.m_indices.assign( corners, corners + 9 );
        CAssetSubMesh alone( fan );
        alone.m_indices.resize( 6 );
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( alone, 0, true, &added ) && 0 == added );
        // u runs along +X in the first triangle; in the second, with u = x and v = -y + x, along ( 1, 1 )
        const Float32 first = 90.0f, second = 45.0f, slant = sqrtf( 0.5f );
        const Float32 x = first + second * slant, y = second * slant, length = sqrtf( x * x + y * y );
        ASSERT_TRUE( Near( x / length, alone.m_tangents[ 0 ] ) && Near( y / length, alone.m_tangents[ 1 ] ) );

        // triangles that touch in a point only do not share its tangent
        CAssetSubMesh apart( fan );
        apart.m_uvSets[ 0 ][ 8 ] = 1.0f;
        apart.m_uvSets[ 0 ][ 9 ] = 1.0f;
        apart.m_indices.erase( apart.m_indices.begin() + 3, apart.m_indices.begin() + 6 );
        apart.m_positions[ 9 ] = -1.0f; apart.m_positions[ 10 ] = 1.0f;
        apart.m_uvSets[ 0 ][ 6 ] = 0.0f; apart.m_uvSets[ 0 ][ 7 ] = 1.0f;
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( apart, 0, true, &added ) && 1 == added && 6 == apart.GetVertexCount() );

        // vertices that are apart in the source and equal have the tangent of all their triangles
        CAssetSubMesh loose;
        for ( size_t i=0; i<6; ++i )
        {
            const UInt32 v = alone.m_indices[ i ];
            loose.m_positions.insert( loose.m_positions.end(), alone.m_positions.begin() + v*3, alone.m_positions.begin() + v*3 + 3 );
            loose.m_normals.insert( loose.m_normals.end(), alone.m_normals.begin() + v*3, alone.m_normals.begin() + v*3 + 3 );
            loose.m_uvSets[ 0 ].insert( loose.m_uvSets[ 0 ].end(), alone.m_uvSets[ 0 ].begin() + v*2, alone.m_uvSets[ 0 ].begin() + v*2 + 2 );
            loose.m_indices.push_back( (UInt32) i );
        }
        ASSERT_TRUE( CMeshPreparation::GenerateTangents( loose, 0, true, &added ) && 0 == added );
        for ( size_t i=0; i<6; ++i )
            for ( UInt32 c=0; c<4; ++c )
                ASSERT_TRUE( loose.m_tangents[ i*4+c ] == alone.m_tangents[ alone.m_indices[ i ]*4+c ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level textures: a corner outside of the island of its triangle gets a vertex with the streams of its place and the coordinates and tangent of the island" )
    try
    {
        // two quads side by side, the second mirrored in another part of the texture: vertex 0 to 3 at x 0 and 1, 4 to 7 at x 1 and 4
        static const Float32 x[ 8 ] = { 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 4.0f, 1.0f, 4.0f };
        static const Float32 u[ 8 ] = { 0.0f, 0.1f, 0.0f, 0.1f, 0.9f, 0.6f, 0.9f, 0.6f };
        CAssetSubMesh quads;
        quads.m_influencesPerVertex = 1;
        for ( UInt32 v=0; v<8; ++v )
        {
            const Float32 y = 0 == ( v & 2 ) ? 0.0f : 1.0f;
            const Float32 side = v < 4 ? 1.0f : -1.0f;
            const Float32 position[ 3 ] = { x[ v ], y, 0.0f }, normal[ 3 ] = { 0.0f, 0.0f, 1.0f }, tangent[ 4 ] = { side, 0.0f, 0.0f, side };
            quads.m_positions.insert( quads.m_positions.end(), position, position + 3 );
            quads.m_normals.insert( quads.m_normals.end(), normal, normal + 3 );
            quads.m_tangents.insert( quads.m_tangents.end(), tangent, tangent + 4 );
            quads.m_uvSets[ 0 ].push_back( u[ v ] );
            quads.m_uvSets[ 0 ].push_back( y * 0.1f );
            quads.m_uvSets[ 1 ].push_back( 10.0f + (Float32) ( v / 4 ) );
            quads.m_uvSets[ 1 ].push_back( y );
            for ( UInt32 c=0; c<4; ++c )
                quads.m_colours.push_back( 0.1f * (Float32) v );
            quads.m_joints.push_back( v );
            quads.m_weights.push_back( 1.0f );
        }
        static const UInt32 corners[ 12 ] = { 0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7 };
        quads.m_indices.assign( corners, corners + 12 );
        const CAssetSubMesh whole( quads );

        CLevelTextureFitter fitter( quads );
        // one with its corners in one island; the two over the seam share the vertex at their common corner
        static const UInt32 connected[ 3 ] = { 4, 5, 7 };
        static const UInt32 across[ 6 ] = { 0, 5, 7, 0, 7, 2 };
        CLevelTextureFitter::TUInt32Vector same( connected, connected + 3 ), level( across, across + 6 );
        ASSERT_TRUE( 0 == fitter.FitLevel( same ) && 4 == same[ 0 ] && 5 == same[ 1 ] && 7 == same[ 2 ] );
        ASSERT_TRUE( 2 == fitter.FitLevel( level ) );
        ASSERT_TRUE( 8 == level[ 0 ] && 5 == level[ 1 ] && 7 == level[ 2 ] && 8 == level[ 3 ] && 7 == level[ 4 ] && 9 == level[ 5 ] );
        ASSERT_TRUE( 2 == fitter.Apply() && 10 == quads.GetVertexCount() );
        ASSERT_TRUE( whole.m_indices == quads.m_indices && std::equal( whole.m_uvSets[ 0 ].begin(), whole.m_uvSets[ 0 ].end(), quads.m_uvSets[ 0 ].begin() ) );
        if ( 10 == quads.GetVertexCount() )
        {
            ASSERT_TRUE( 0.0f == quads.m_positions[ 24 ] && 0.0f == quads.m_positions[ 25 ] && 0.0f == quads.m_positions[ 27 ] && 1.0f == quads.m_positions[ 28 ] );
            ASSERT_TRUE( 1.0f == quads.m_normals[ 26 ] && 0.0f == quads.m_colours[ 32 ] && Near( quads.m_colours[ 36 ], 0.2f ) );
            ASSERT_TRUE( 0 == quads.m_joints[ 8 ] && 2 == quads.m_joints[ 9 ] && 1.0f == quads.m_weights[ 9 ] );
            ASSERT_TRUE( Near( quads.m_uvSets[ 0 ][ 16 ], 0.9f ) && Near( quads.m_uvSets[ 0 ][ 17 ], 0.0f ) && Near( quads.m_uvSets[ 0 ][ 18 ], 0.9f ) && Near( quads.m_uvSets[ 0 ][ 19 ], 0.1f ) );
            ASSERT_TRUE( Near( quads.m_uvSets[ 1 ][ 16 ], 11.0f ) && Near( quads.m_uvSets[ 1 ][ 19 ], 1.0f ) );
            ASSERT_TRUE( Near( quads.m_tangents[ 32 ], -1.0f ) && -1.0f == quads.m_tangents[ 35 ] );
        }

        // without texture coordinates there is nothing to fit
        CAssetSubMesh plain( whole );
        plain.m_uvSets[ 0 ].clear();
        plain.m_uvSets[ 1 ].clear();
        CLevelTextureFitter none( plain );
        CLevelTextureFitter::TUInt32Vector unchanged( across, across + 6 );
        ASSERT_TRUE( 0 == none.FitLevel( unchanged ) && 0 == none.Apply() && 0 == unchanged[ 0 ] && 8 == plain.GetVertexCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh preparation: rest weights of morph targets are baked unless a clip animates them or the nodes of the mesh differ" )
    try
    {
        CAssetScene scene;
        scene.m_nodes.resize( 3 );
        CAssetMesh mesh;
        mesh.subMeshes.push_back( MakeQuad( 0.0f, 0 ) );
        CAssetMorphTarget target;
        target.name = "wide";
        target.positionDeltas.assign( 12, 0.0f );
        for ( UInt32 v=0; v<4; ++v )
            target.positionDeltas[ v*3+2 ] = 2.0f;
        mesh.subMeshes[ 0 ].m_morphTargets.push_back( target );
        CMeshPreparation::TUInt32Vector nodes;
        nodes.push_back( 0 );
        nodes.push_back( 1 );

        CAssetMesh baked( mesh );
        ASSERT_TRUE( CMeshPreparation::RESTWEIGHTS_NONE == CMeshPreparation::BakeRestWeights( scene, nodes, baked ) && 0.0f == baked.subMeshes[ 0 ].m_positions[ 2 ] );

        scene.m_nodes[ 0 ].morphWeights.push_back( 0.5f );
        ASSERT_TRUE( CMeshPreparation::RESTWEIGHTS_NOT_BAKED == CMeshPreparation::BakeRestWeights( scene, nodes, baked ) && 0.0f == baked.subMeshes[ 0 ].m_positions[ 2 ] );

        scene.m_nodes[ 1 ].morphWeights.push_back( 0.5f );
        ASSERT_TRUE( CMeshPreparation::RESTWEIGHTS_BAKED == CMeshPreparation::BakeRestWeights( scene, nodes, baked ) && Near( 1.0f, baked.subMeshes[ 0 ].m_positions[ 2 ] ) );

        CAssetAnimation clip;
        clip.channels.push_back( MakeWeightsChannel( 2, 1.0f ) );
        scene.m_animations.push_back( clip );
        baked = mesh;
        ASSERT_TRUE( CMeshPreparation::RESTWEIGHTS_BAKED == CMeshPreparation::BakeRestWeights( scene, nodes, baked ) );
        ASSERT_TRUE( GUCEF_NULL == CMeshPreparation::FindWeightsChannel( scene.m_animations[ 0 ], nodes ) );
        scene.m_animations[ 0 ].channels.push_back( MakeWeightsChannel( 1, 1.0f ) );
        baked = mesh;
        ASSERT_TRUE( CMeshPreparation::RESTWEIGHTS_NOT_BAKED == CMeshPreparation::BakeRestWeights( scene, nodes, baked ) && 0.0f == baked.subMeshes[ 0 ].m_positions[ 2 ] );

        const CAssetAnimationChannel* channel = CMeshPreparation::FindWeightsChannel( scene.m_animations[ 0 ], nodes );
        ASSERT_TRUE( &scene.m_animations[ 0 ].channels[ 1 ] == channel );
        ASSERT_FALSE( CMeshPreparation::HasDifferentWeightsChannel( scene.m_animations[ 0 ], nodes, *channel ) );
        scene.m_animations[ 0 ].channels.push_back( MakeWeightsChannel( 0, 1.0f ) );
        channel = CMeshPreparation::FindWeightsChannel( scene.m_animations[ 0 ], nodes );
        ASSERT_FALSE( CMeshPreparation::HasDifferentWeightsChannel( scene.m_animations[ 0 ], nodes, *channel ) );
        scene.m_animations[ 0 ].channels[ 2 ].values[ 0 ] = 0.25f;
        ASSERT_TRUE( CMeshPreparation::HasDifferentWeightsChannel( scene.m_animations[ 0 ], nodes, *channel ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bone subsets: a submesh with more bones than the limit is split at that limit, every triangle keeps its positions and joints" )
    try
    {
        CAssetMesh mesh;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh& subMesh = mesh.subMeshes[ 0 ];
        subMesh.m_influencesPerVertex = 1;
        const UInt32 bones = 300;
        for ( UInt32 t=0; t<bones; ++t )
            for ( UInt32 c=0; c<3; ++c )
            {
                subMesh.m_positions.push_back( (Float32) t );
                subMesh.m_positions.push_back( (Float32) c );
                subMesh.m_positions.push_back( 0.0f );
                subMesh.m_joints.push_back( bones - 1 - t );
                subMesh.m_weights.push_back( 1.0f );
                subMesh.m_indices.push_back( t * 3 + c );
            }
        static const UInt32 limits[ 2 ] = { 255, 256 };
        for ( UInt32 l=0; l<2; ++l )
        {
            CAssetMesh split;
            UInt32 extra = 0;
            ASSERT_TRUE( 1 == CBoneSubsetSplitter::Split( mesh, limits[ l ], split, extra ) && 1 == extra && 2 == split.subMeshes.size() );
            ASSERT_TRUE( limits[ l ] == split.subMeshes[ 0 ].GetUsedJointCount() && bones - limits[ l ] == split.subMeshes[ 1 ].GetUsedJointCount() );
            UInt32 triangles = 0;
            for ( size_t s=0; s<split.subMeshes.size(); ++s )
            {
                const CAssetSubMesh& part = split.subMeshes[ s ];
                triangles += part.GetTriangleCount();
                for ( size_t i=0; i<part.m_indices.size(); ++i )
                    ASSERT_TRUE( (Float32) ( bones - 1 - part.m_joints[ part.m_indices[ i ] ] ) == part.m_positions[ part.m_indices[ i ] * 3 ] );
            }
            ASSERT_TRUE( bones == triangles );
        }
        CAssetMesh whole;
        UInt32 extra = 5;
        ASSERT_TRUE( 0 == CBoneSubsetSplitter::Split( mesh, bones, whole, extra ) && 0 == extra && 1 == whole.subMeshes.size() && whole.subMeshes[ 0 ].m_indices == subMesh.m_indices );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision file: a mesh collider welds equal positions, -0 and +0 among them, and a box needs no mesh file" )
    try
    {
        CAssetScene scene;
        scene.m_nodes.resize( 1 );
        scene.m_nodes[ 0 ].name = "body";
        CORE::CDataNode document( "collision", GUCEF_DATATYPE_OBJECT );
        CORE::CDynamicBuffer data;
        CCollisionWriter::TNameMap names;
        ASSERT_TRUE( 0 == CCollisionWriter::CountColliders( scene ) );
        ASSERT_FALSE( CCollisionWriter::Build( scene, "a/body.glb", "a/body.scene", "a/body.collision.bin", names, document, data ) );

        CAssetCollider box;
        box.shape = COLLIDERSHAPE_BOX;
        scene.m_nodes[ 0 ].colliders.push_back( box );
        ASSERT_TRUE( 1 == CCollisionWriter::CountColliders( scene ) );
        ASSERT_TRUE( CCollisionWriter::Build( scene, "a/body.glb", "a/body.scene", "a/body.collision.bin", names, document, data ) && 0 == data.GetDataSize() );

        // two quads that share an edge, the shared positions of the second with negative zeros
        scene.m_meshes.resize( 1 );
        scene.m_meshes[ 0 ].subMeshes.push_back( MakeQuad( 0.0f, 0 ) );
        scene.m_meshes[ 0 ].subMeshes.push_back( MakeQuad( 1.0f, 1 ) );
        for ( UInt32 v=0; v<4; ++v )
            scene.m_meshes[ 0 ].subMeshes[ 1 ].m_positions[ v*3+2 ] = -0.0f;
        CAssetCollider mesh;
        mesh.shape = COLLIDERSHAPE_TRIMESH;
        mesh.meshIndex = 0;
        scene.m_nodes[ 0 ].colliders.push_back( mesh );
        CORE::CDataNode both( "collision", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CCollisionWriter::Build( scene, "a/body.glb", "a/body.scene", "a/body.collision.bin", names, both, data ) );
        ASSERT_TRUE( data.GetDataSize() >= 6 * 12 + 12 * 4 + 8 && data.GetDataSize() < 8 * 12 + 12 * 4 + 8 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked file names: unsafe characters go, and a file is found by its resource name below the output folder" )
    try
    {
        ASSERT_TRUE( CCookedFileNames::Sanitize( "a:b*c", "x" ) == "a_b_c" && CCookedFileNames::Sanitize( " .. ", "x" ) == "x" && CCookedFileNames::Sanitize( "name.", "x" ) == "name" );
        ASSERT_TRUE( CCookedFileNames::SanitizePath( "a?b/c d//e|f" ) == "a_b/c d/e_f" );
        ASSERT_TRUE( CCookedFileNames::ToOutputPath( "site/Pack/a/b.mesh", "site/Pack" ) == "a/b.mesh" );
        ASSERT_TRUE( CCookedFileNames::ToOutputPath( "other/b.mesh", "site/Pack" ) == "other/b.mesh" );
        ASSERT_TRUE( CCookedFileNames::ToResourceName( "a/b.mesh", "/site/Pack/" ) == "site/Pack/a/b.mesh" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a texture is written once under its resource name, and reports carry the name of the cooker" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "texturecooker" );
        ASSERT_TRUE( WriteTestPng( "work/texturecooker/src/skin/a.png", 8, 4, 10, 20, 30, 255 ) );
        CTextureCooker cooker( "work/texturecooker/out", "site/pack", "work/texturecooker/inter", "work/texturecooker/src", CCookProfile(), "somecooker" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CAssetTexture texture;
        texture.m_name = "a";
        texture.m_sources.push_back( "work/texturecooker/src/skin/a.png" );
        CORE::CString name;
        ASSERT_TRUE( cooker.Cook( texture, name, report ) && name == "site/pack/skin/a.png" );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/texturecooker/out/skin/a.png" ) && cooker.ToVfsPath( name ) == "work/texturecooker/out/skin/a.png" );
        ASSERT_TRUE( cooker.Cook( texture, name, report ) && 1 == cooker.GetWrittenCount() && cooker.HasOpaqueAlpha( texture ) );

        CAssetTexture missing;
        missing.m_name = "missing";
        missing.m_sources.push_back( "work/texturecooker/src/none.png" );
        ASSERT_FALSE( cooker.Cook( missing, name, report ) );
        bool found = false;
        for ( size_t e=0; e<report.GetEntries().size(); ++e )
            for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
                found = found || ( report.GetEntries()[ e ].items[ i ].source == "somecooker" && report.GetEntries()[ e ].items[ i ].subject == "missing" );
        ASSERT_TRUE( found );

        CORE::CString::StringVector faces;
        CTextureCooker::GetCubeFaceNames( "sky/day.png", faces );
        ASSERT_TRUE( 6 == faces.size() && faces[ 0 ] == "sky/day_rt.png" && faces[ 5 ] == "sky/day_bk.png" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
