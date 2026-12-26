/*
 *  AssetConverterLib tests: a reduction that goes by the view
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#include "AssetConverterLib_CHiddenTriangleFinder.h"
#define ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#endif /* ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#include "AssetConverterLib_CMeshSimplifyGuide.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H ? */

#ifndef ASSETCONVERTERLIB_CSILHOUETTEFINDER_H
#include "AssetConverterLib_CSilhouetteFinder.h"
#define ASSETCONVERTERLIB_CSILHOUETTEFINDER_H
#endif /* ASSETCONVERTERLIB_CSILHOUETTEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "TestAssetConverterSupport.h"
#include "TestViewAwareReduction.h"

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

typedef MATH::TFloat32Vector3D TVector3;

/** A closed box from -1 to 1 and from 0 to 2 in height, with cells * cells squares a side and hard edges. The bottom is the last side, and rises by 'slope' to the right */
CAssetSubMesh
MakeBox( UInt32 cells, Float32 slope )
{GUCEF_TRACE;

    static const Float32 sides[ 6 ][ 9 ] = {    // a corner, and two edges whose cross product looks outwards
        { -1, 0, 1, 2, 0, 0, 0, 2, 0 }, { 1, 0, -1, -2, 0, 0, 0, 2, 0 }, { 1, 0, 1, 0, 0, -2, 0, 2, 0 }, { -1, 0, -1, 0, 0, 2, 0, 2, 0 }, { -1, 2, 1, 2, 0, 0, 0, 0, -2 }, { -1, 0, -1, 2, 0, 0, 0, 0, 2 } };
    CAssetSubMesh subMesh;
    for ( UInt32 side=0; side<6; ++side )
    {
        const TVector3 corner( sides[ side ][ 0 ], sides[ side ][ 1 ], sides[ side ][ 2 ] ), along( sides[ side ][ 3 ], sides[ side ][ 4 ], sides[ side ][ 5 ] ), up( sides[ side ][ 6 ], sides[ side ][ 7 ], sides[ side ][ 8 ] );
        TVector3 normal = 5 == side ? TVector3( slope, -1.0f, 0.0f ) : along.Cross( up );
        normal.TryNormalize( normal, 1.0e-6f );
        const UInt32 first = subMesh.GetVertexCount();
        for ( UInt32 v=0; v<=cells; ++v )
            for ( UInt32 u=0; u<=cells; ++u )
            {
                TVector3 p = corner + along * ( (Float32) u / (Float32) cells ) + up * ( (Float32) v / (Float32) cells );
                p.y += ( 1.0f - 0.5f * p.y ) * slope * ( p.x + 1.0f );
                const Float32 values[ 6 ] = { p.x, p.y, p.z, normal.x, normal.y, normal.z };
                subMesh.m_positions.insert( subMesh.m_positions.end(), values, values + 3 );
                subMesh.m_normals.insert( subMesh.m_normals.end(), values + 3, values + 6 );
                subMesh.m_uvSets[ 0 ].push_back( ( (Float32) ( side % 3 ) + 0.1f + 0.8f * (Float32) u / (Float32) cells ) / 3.0f );
                subMesh.m_uvSets[ 0 ].push_back( ( (Float32) ( side / 3 ) + 0.1f + 0.8f * (Float32) v / (Float32) cells ) / 2.0f );
            }
        for ( UInt32 v=0; v<cells; ++v )
            for ( UInt32 u=0; u<cells; ++u )
            {
                const UInt32 a = first + v * ( cells + 1 ) + u;
                const UInt32 corners[ 6 ] = { a, a + 1, a + cells + 2, a, a + cells + 2, a + cells + 1 };
                subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
            }
    }
    return subMesh;
}

/** A ball with smooth normals, colours that follow the height, and two joints that share every vertex by the height */
CAssetSubMesh
MakeSkinnedBall( UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    subMesh.m_influencesPerVertex = 2;
    for ( UInt32 r=0; r<=rows; ++r )
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 down = 3.14159265f * (Float32) r / (Float32) rows, turn = 6.28318531f * (Float32) c / (Float32) columns;
            const Float32 n[ 3 ] = { sinf( down ) * sinf( turn ), cosf( down ), sinf( down ) * cosf( turn ) };
            const Float32 height = 0.5f + 0.5f * n[ 1 ];
            subMesh.m_positions.insert( subMesh.m_positions.end(), n, n + 3 );
            subMesh.m_normals.insert( subMesh.m_normals.end(), n, n + 3 );
            subMesh.m_uvSets[ 0 ].push_back( (Float32) c / (Float32) columns );
            subMesh.m_uvSets[ 0 ].push_back( (Float32) r / (Float32) rows );
            const Float32 colour[ 4 ] = { height, height, height, 1.0f };
            subMesh.m_colours.insert( subMesh.m_colours.end(), colour, colour + 4 );
            subMesh.m_joints.push_back( 0 );
            subMesh.m_joints.push_back( 1 );
            subMesh.m_weights.push_back( 1.0f - height );
            subMesh.m_weights.push_back( height );
        }
    for ( UInt32 r=0; r<rows; ++r )
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 a = r * ( columns + 1 ) + c;
            const UInt32 corners[ 6 ] = { a, a + columns + 1, a + columns + 2, a, a + columns + 2, a + 1 };
            for ( UInt32 t=0; t<2; ++t )
                if ( !( 0 == r && 1 == t ) && !( rows - 1 == r && 0 == t ) )
                    subMesh.m_indices.insert( subMesh.m_indices.end(), corners + t*3, corners + t*3 + 3 );
        }
    return subMesh;
}

/** A scene with one node that shows a mesh of one submesh */
void
MakeScene( CAssetScene& scene, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = "Article";
    mesh.subMeshes.push_back( subMesh );
    CAssetMaterial material;
    material.m_name = "own";
    mesh.subMeshes[ 0 ].m_materialIndex = 0;
    scene.m_materials.push_back( material );
    scene.m_meshes.push_back( mesh );
    scene.m_nodes[ scene.AddNode( "Article" ) ].mesh = 0;
}

/** The number of triangles whose plane looks down */
UInt32
CountDown( const CAssetMesh& mesh )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        for ( size_t i=0; i+2<mesh.subMeshes[ s ].m_indices.size(); i+=3 )
        {
            TVector3 corners[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32* const p = &mesh.subMeshes[ s ].m_positions[ (size_t) mesh.subMeshes[ s ].m_indices[ i+c ] * 3 ];
                corners[ c ] = TVector3( p[ 0 ], p[ 1 ], p[ 2 ] );
            }
            TVector3 normal = ( corners[ 1 ] - corners[ 0 ] ).Cross( corners[ 2 ] - corners[ 0 ] );
            if ( normal.TryNormalize( normal, 1.0e-12f ) && normal.y < -0.5f )
                ++count;
        }
    return count;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformViewAwareReductionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.ViewAwareReduction" );

    GUCEF_TESTFW_TESTCASE( "HiddenTriangleFinder: a box on the ground loses its bottom and nothing else, and a side that is seen from the lowest view stays" )
    try
    {
        CHiddenTriangleFinder::TTrianglesVector hidden;
        CAssetScene box;
        MakeScene( box, MakeBox( 4, 0.0f ) );
        ASSERT_TRUE( 32 == CHiddenTriangleFinder::Find( box, 0, 15.0f, hidden ) );
        ASSERT_TRUE( 1 == hidden.size() && 192 == hidden[ 0 ].size() );
        for ( size_t t=0; t<192; ++t )
            ASSERT_TRUE( hidden[ 0 ][ t ] == ( t >= 160 ) );
        ASSERT_TRUE( CHiddenTriangleFinder::CanRemove( box, 0 ) );
        CAssetMesh rest( box.m_meshes[ 0 ] );
        CHiddenTriangleFinder::Remove( rest, hidden );
        ASSERT_TRUE( 160 == rest.GetTriangleCount() && 0 == CountDown( rest ) && 125 == rest.subMeshes[ 0 ].GetVertexCount() );
        // from below it shows
        ASSERT_TRUE( 0 == CHiddenTriangleFinder::Find( box, 0, -30.0f, hidden ) );

        // a bottom that rises by 18 degrees shows at 15, one of 12 degrees does not
        CAssetScene steep, gentle;
        MakeScene( steep, MakeBox( 4, tanf( 18.0f * 3.14159265f / 180.0f ) ) );
        MakeScene( gentle, MakeBox( 4, tanf( 12.0f * 3.14159265f / 180.0f ) ) );
        ASSERT_TRUE( 0 == CHiddenTriangleFinder::Find( steep, 0, 15.0f, hidden ) );
        ASSERT_TRUE( 32 == CHiddenTriangleFinder::Find( gentle, 0, 15.0f, hidden ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HiddenTriangleFinder: what is inside a shell is hidden, unless the shell is cut out, and a submesh that is hidden as a whole keeps a triangle" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, MakeBox( 2, 0.0f ) );
        CAssetSubMesh inside = MakeBox( 1, 0.0f );
        for ( size_t p=0; p<inside.m_positions.size(); ++p )
            inside.m_positions[ p ] = 0.5f * inside.m_positions[ p ] + ( 1 == p % 3 ? 0.5f : 0.0f );
        inside.m_materialIndex = 1;
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_meshes[ 0 ].subMeshes.push_back( inside );
        CHiddenTriangleFinder::TTrianglesVector hidden;
        ASSERT_TRUE( 8 + 11 == CHiddenTriangleFinder::Find( scene, 0, 15.0f, hidden ) );
        scene.m_materials[ 0 ].m_alphaMode = ALPHAMODE_MASK;
        CHiddenTriangleFinder::Find( scene, 0, 15.0f, hidden );
        ASSERT_TRUE( 2 == hidden.size() && 0 == std::count( hidden[ 1 ].begin(), hidden[ 1 ].begin() + 10, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SilhouetteFinder: the edges of a box are kept, the inside of its sides is not" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, MakeBox( 8, 0.0f ) );
        CMeshSimplifyGuide::TVertexFlagsVector flags;
        const CHiddenTriangleFinder::TTrianglesVector none;
        ASSERT_TRUE( CSilhouetteFinder::Find( scene, 0, scene.m_meshes[ 0 ], none, 15.0f, 0, flags ) > 8 );
        const CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 1 == flags.size() && flags[ 0 ].size() == subMesh.GetVertexCount() );
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            UInt32 limits = 0;
            for ( UInt32 c=0; c<3; ++c )
                if ( Near( 1.0f, fabsf( subMesh.m_positions[ (size_t) v*3+c ] - ( 1 == c ? 1.0f : 0.0f ) ) ) )
                    ++limits;
            ASSERT_TRUE( 0 == flags[ 0 ][ v ] || limits >= 2 );
        }
        CMeshSimplifyGuide::TVertexFlagsVector few;
        ASSERT_TRUE( 5 == CSilhouetteFinder::Find( scene, 0, scene.m_meshes[ 0 ], none, 15.0f, 5, few ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: important vertices stay longer, and a guide without a wish changes nothing" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, MakeSkinnedBall( 48, 24 ) );
        const CAssetSubMesh& full = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        CMeshSimplifySettings settings;
        CMeshSimplifyGuide nothing, right;
        right.m_isImportant.resize( 1 );
        for ( UInt32 v=0; v<full.GetVertexCount(); ++v )
            right.m_isImportant[ 0 ].push_back( full.m_positions[ (size_t) v*3 ] > 0.2f ? 1 : 0 );
        CAssetMesh plain, same, favoured;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 400, plain, level ) && 0 == level.m_movedVertices );
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 400, same, level, &nothing ) );
        ASSERT_TRUE( plain.subMeshes[ 0 ].m_indices == same.subMeshes[ 0 ].m_indices && plain.subMeshes[ 0 ].m_positions == same.subMeshes[ 0 ].m_positions && plain.subMeshes[ 0 ].m_uvSets[ 0 ] == same.subMeshes[ 0 ].m_uvSets[ 0 ] );
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 400, favoured, level, &right ) );
        UInt32 counts[ 2 ] = { 0, 0 };
        for ( UInt32 m=0; m<2; ++m )
        {
            const CAssetSubMesh& subMesh = ( 0 == m ? plain : favoured ).subMeshes[ 0 ];
            for ( size_t p=0; p<subMesh.m_positions.size(); p+=3 )
                if ( subMesh.m_positions[ p ] > 0.2f )
                    ++counts[ m ];
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ViewAwareReductionTests: " << counts[ 0 ] << " vertices on the right without a guide, " << counts[ 1 ] << " with one" );
        ASSERT_TRUE( 2 * counts[ 1 ] > 3 * counts[ 0 ] );
        ASSERT_TRUE( favoured.GetTriangleCount() <= 440 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: for a new layout the vertices move to a closer fit, and carry the values of the place that they move to" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, MakeSkinnedBall( 64, 32 ) );
        CMeshSimplifySettings settings;
        CMeshSimplifyGuide guide;
        guide.m_isLaidOutAgain = true;
        CAssetMesh plain, moved;
        CMeshSimplifyLevel plainLevel, movedLevel;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 200, plain, plainLevel ) );
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 200, moved, movedLevel, &guide ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ViewAwareReductionTests: " << plainLevel.ToString() << "; moved: " << movedLevel.ToString() );
        const CAssetSubMesh& subMesh = moved.subMeshes[ 0 ];
        ASSERT_TRUE( movedLevel.m_movedVertices > subMesh.GetVertexCount() / 4 && moved.GetTriangleCount() <= 220 );
        ASSERT_TRUE( movedLevel.m_deviation < 0.8f * plainLevel.m_deviation && movedLevel.m_deviation < 0.08f );
        ASSERT_TRUE( 0 == subMesh.GetUvSetCount() && subMesh.HasNormals() && subMesh.m_weights.size() == (size_t) subMesh.GetVertexCount() * subMesh.m_influencesPerVertex );
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            const Float32* const p = &subMesh.m_positions[ (size_t) v*3 ];
            const Float32* const n = &subMesh.m_normals[ (size_t) v*3 ];
            TVector3 out( p[ 0 ], p[ 1 ], p[ 2 ] );
            const TVector3 normal( n[ 0 ], n[ 1 ], n[ 2 ] );
            ASSERT_TRUE( Near( 1.0f, normal.GetLength(), 1.0e-3f ) && out.TryNormalize( out, 1.0e-6f ) && normal.Dot( out ) > 0.9f );
            Float32 sum = 0.0f, high = 0.0f;
            for ( UInt32 i=0; i<subMesh.m_influencesPerVertex; ++i )
            {
                const Float32 weight = subMesh.m_weights[ (size_t) v * subMesh.m_influencesPerVertex + i ];
                ASSERT_TRUE( weight >= 0.0f );
                sum += weight;
                if ( 1 == subMesh.m_joints[ (size_t) v * subMesh.m_influencesPerVertex + i ] )
                    high += weight;
            }
            ASSERT_TRUE( Near( 1.0f, sum, 1.0e-4f ) && Near( 0.5f + 0.5f * out.y, high, 0.05f ) );
            ASSERT_TRUE( Near( high, subMesh.m_colours[ (size_t) v*4 ], 0.02f ) );
        }

        // a largest deviation is measured at vertices of the source: none moves
        settings.m_maxDeviation = 0.05f;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, scene.m_meshes[ 0 ], settings, 0, moved, movedLevel, &guide ) );
        ASSERT_TRUE( 0 == movedLevel.m_movedVertices && 1 == moved.subMeshes[ 0 ].GetUvSetCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: a reduction for a new layout leaves out what no view shows, and one that gets no layout is made again with its own" )
    try
    {
        CORE::CString problem;
        CORE::CDataNode wrong;
        CSurfaceTransferSettings settings;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"seenFrom\":{\"lowestElevation\":30,\"lowestLight\":20,\"removeHidden\":false,\"keepOutlines\":false}}", wrong ) && settings.Deserialize( wrong, problem ) );
        ASSERT_TRUE( Near( 20.0f, settings.GetLowestView() ) && !settings.m_removesHidden && !settings.m_keepsOutlines );
        CORE::CDataNode written( "settings", GUCEF_DATATYPE_OBJECT );
        settings.Serialize( written );
        CSurfaceTransferSettings read;
        ASSERT_TRUE( read.m_removesHidden && read.m_keepsOutlines && read.Deserialize( written, problem ) && !read.m_removesHidden && !read.m_keepsOutlines && Near( 20.0f, read.m_lowestLight ) );
        CORE::CDataNode refused;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"seenFrom\":{\"lowestLight\":100}}", refused ) && !read.Deserialize( refused, problem ) );

        CAssetScene full;
        MakeScene( full, MakeBox( 12, 0.0f ) );
        const UInt32 all = full.m_meshes[ 0 ].GetTriangleCount();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"SimplifyMeshes\":{\"ratio\":0.1},\"TransferSurface\":{}}", full.m_settings ) );
        CMeshSimplifySettings simplify;
        simplify.m_ratio = 0.1f;

        CAssetScene scene( full );
        CConversionReport report;
        UInt32 target = 0;
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( scene, simplify, report ) );
        ASSERT_TRUE( scene.m_surfaceTransferSource.NeedsLayout( 0, target ) && target == simplify.GetTargetTriangles( all, all ) );
        ASSERT_TRUE( 0 == CountDown( scene.m_meshes[ 0 ] ) && scene.m_meshes[ 0 ].GetTriangleCount() <= all / 10 + 2 && 0 == scene.m_meshes[ 0 ].subMeshes[ 0 ].GetUvSetCount() );
        ASSERT_TRUE( scene.m_surfaceTransferSource.FindMesh( 0 )->GetTriangleCount() == all );
        ASSERT_TRUE( 288 == std::count( ( *scene.m_surfaceTransferSource.FindHiddenTriangles( 0 ) )[ 0 ].begin(), ( *scene.m_surfaceTransferSource.FindHiddenTriangles( 0 ) )[ 0 ].end(), true ) );

        // without a new layout the texture coordinates come back
        CSurfaceTransferSettings leave;
        leave.m_method = CSurfaceTransferSettings::METHOD_LEAVE;
        ASSERT_TRUE( 0 == CTransferSurfacePostProcessor::TransferScene( scene, leave, "work/viewaware/none", "box", report ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_WARNING ) == 1 && scene.m_surfaceTransferSource.IsEmpty() );
        ASSERT_TRUE( 1 == scene.m_meshes[ 0 ].subMeshes[ 0 ].GetUvSetCount() && 0 == CountDown( scene.m_meshes[ 0 ] ) && scene.m_meshes[ 0 ].GetTriangleCount() < all / 4 );
        ASSERT_TRUE( 1 == scene.m_materials.size() && scene.m_materials[ 0 ].m_name == "own" );

        // with the bottom kept, and where something moves the mesh
        CAssetScene kept( full );
        kept.m_settings.FindChild( "TransferSurface" )->AddChild( "seenFrom", GUCEF_DATATYPE_OBJECT )->SetAttribute( "removeHidden", false );
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( kept, simplify, report ) && CountDown( kept.m_meshes[ 0 ] ) > 0 );
        CAssetScene animated( full );
        CAssetAnimation clip;
        clip.channels.resize( 1 );
        clip.channels[ 0 ].targetNode = 0;
        animated.m_animations.push_back( clip );
        ASSERT_FALSE( CHiddenTriangleFinder::CanRemove( animated, 0 ) );
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( animated, simplify, report ) && CountDown( animated.m_meshes[ 0 ] ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: a mesh whose vertices moved gets its layout, and one that was not reduced loses its bottom with a new layout" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "viewaware" );
        CAssetScene full;
        MakeScene( full, MakeBox( 12, 0.0f ) );
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"SimplifyMeshes\":{\"ratio\":0.1},\"TransferSurface\":{}}", full.m_settings ) );
        CMeshSimplifySettings simplify;
        simplify.m_ratio = 0.1f;
        CSurfaceTransferSettings settings;
        settings.m_textureSize = 64;
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene( full );
            CConversionReport report;
            if ( 0 == r )
                ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( scene, simplify, report ) );
            else
                settings.m_method = CSurfaceTransferSettings::METHOD_NEWLAYOUT;
            ASSERT_TRUE( 1 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/viewaware/out", "box", report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == CountDown( scene.m_meshes[ 0 ] ) );
            const CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 1 == subMesh.GetUvSetCount() && subMesh.HasTangents() && scene.m_materials[ 0 ].m_name == "box_surface0" );
            ASSERT_TRUE( 0 == r ? subMesh.GetTriangleCount() < 200 : 1440 == subMesh.GetTriangleCount() );
            CORE::CDataNode values;
            ASSERT_TRUE( CCanonicalJson::Load( "work/viewaware/out/surface0_comparison.json", values ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ViewAwareReductionTests: difference " << values.GetAttributeValue( "difference" ).AsString() << ", " << CCanonicalJson::ToJson( scene.m_extras ) );
            ASSERT_FALSE( values.GetAttributeValue( "isAboveLimit" ).AsBool( true ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
