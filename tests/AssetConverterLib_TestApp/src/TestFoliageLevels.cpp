/*
 *  AssetConverterLib_TestApp: tests of the levels of detail of trees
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
#include <string.h>

#include "gucef_test_framework.h"

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#include "AssetConverterLib_CFoliageClusterBuilder.h"
#define ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#include "AssetConverterLib_CFoliageLevelsPostProcessor.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#include "TestAssetConverterSupport.h"
#include "TestFoliageLevels.h"
#include "TestFoliageTrees.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVec;
typedef GUCEF::vector< Float32 > TFloatVector;
typedef GUCEF::vector< UInt8 > TByteVector;

static const Float32 Pi = 3.14159265f;
static const UInt32 PictureSide = 192;      /**< the samples along a side of a view */
static const UInt32 CellSide = 12;          /**< the samples along a side of the cells that are compared */

/*-------------------------------------------------------------------------*/

/** What a view of a mesh shows */
class CTreeView
{
    public:

    Float32 cover;                  /**< the covered part of the picture */
    Float32 colour[ 3 ];            /**< the mean of what is covered, linear and lit by one light and the sky */
    TFloatVector cells;             /**< the covered part of each cell */

    CTreeView( void ) : cover( 0.0f ), cells() { colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 0.0f; }
};

/*-------------------------------------------------------------------------*/

/** Shows a mesh from a far place, with rays; its surfaces are those of the materials */
bool
MakeView( const CAssetScene& scene, const CAssetMesh& mesh, const TVec& toEye, CTreeView& view )
{GUCEF_TRACE;

    CMaterialSurfaceSampler sampler;
    CConversionReport report;
    CORE::CString problem;
    if ( !sampler.SetMesh( scene, mesh, report, problem ) )
        return false;
    GEOMETRY::TFloat32TriangleMesh triangles;
    GUCEF::vector< UInt32 > subMeshes, numbers;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        for ( UInt32 t=0; t<mesh.subMeshes[ s ].GetTriangleCount(); ++t )
        {
            const UInt32 first = triangles.GetVertexCount();
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32* const p = &mesh.subMeshes[ s ].m_positions[ (size_t) mesh.subMeshes[ s ].m_indices[ t*3+c ] * 3 ];
                triangles.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( p[ 0 ], p[ 1 ], p[ 2 ] ) );
            }
            triangles.AddTriangle( first, first+1, first+2 );
            subMeshes.push_back( (UInt32) s );
            numbers.push_back( t );
        }
    GEOMETRY::TFloat32MeshBvh tree;
    if ( !tree.Build( triangles ) )
        return false;
    const TVec right = TVec( 0.0f, 1.0f, 0.0f ).Cross( toEye ).Normalized(), up = toEye.Cross( right ), centre( 0.0f, 3.6f, 0.0f ), toLight = TVec( 0.5f, 0.7f, 0.3f ).Normalized();
    const UInt32 cellCount = PictureSide / CellSide;
    view = CTreeView();
    view.cells.assign( cellCount * cellCount, 0.0f );
    UInt32 covered = 0;
    for ( UInt32 y=0; y<PictureSide; ++y )
        for ( UInt32 x=0; x<PictureSide; ++x )
        {
            TVec origin = centre + right * ( 8.4f * ( ( (Float32) x + 0.5f ) / PictureSide - 0.5f ) ) + up * ( 8.4f * ( ( (Float32) y + 0.5f ) / PictureSide - 0.5f ) ) + toEye * 10.0f;
            for ( UInt32 layer=0; layer<64; ++layer )
            {
                GEOMETRY::TFloat32MeshBvh::TRayHit found;
                if ( !tree.RayCast( GEOMETRY::CTRay3D< Float32 >( GEOMETRY::CTRay3D< Float32 >::TPoint( origin.x, origin.y, origin.z ), GEOMETRY::CTRay3D< Float32 >::TDirection::FromNormalized( toEye * -1.0f ) ), 20.0f, found ) || found.featureIndex < 0 )
                    break;
                CMaterialSurfaceSampler::CHit hit;
                hit.subMesh = subMeshes[ (size_t) found.featureIndex ];
                hit.triangle = numbers[ (size_t) found.featureIndex ];
                hit.u = found.u;
                hit.v = found.v;
                hit.footprint = 0.0f;
                origin += toEye * ( -found.distance - 0.0001f );
                TVec face;
                sampler.GetFaceNormal( hit.subMesh, hit.triangle, face );
                const bool isBack = face.Dot( toEye ) < 0.0f;
                CMaterialSurfaceSampler::CSample sample;
                if ( ( isBack && !sampler.GetSurface( hit.subMesh ).doubleSided ) || !sampler.Sample( hit, sample ) ||
                     ( ALPHAMODE_OPAQUE != sampler.GetSurface( hit.subMesh ).alphaMode && sample.colour[ 3 ] < sampler.GetSurface( hit.subMesh ).alphaCutoff ) )
                    continue;
                const TVec normal = isBack ? sample.normal * -1.0f : sample.normal;
                const Float32 light = 0.35f + 0.15f * normal.y + std::max( 0.0f, normal.Dot( toLight ) );
                for ( UInt32 c=0; c<3; ++c )
                    view.colour[ c ] += sample.colour[ c ] * light;
                view.cells[ ( y / CellSide ) * cellCount + x / CellSide ] += 1.0f / (Float32) ( CellSide * CellSide );
                ++covered;
                break;
            }
        }
    view.cover = (Float32) covered / (Float32) ( PictureSide * PictureSide );
    for ( UInt32 c=0; c<3; ++c )
        view.colour[ c ] /= (Float32) std::max( 1u, covered );
    return covered > 0;
}

/*-------------------------------------------------------------------------*/

/** What two views have that is not the same, as parts of the first */
class CViewDifference
{
    public:

    Float32 cover;                  /**< of the covered area, with its sign */
    Float32 shape;                  /**< of the cells, without their sign */
    Float32 brightness;             /**< with its sign */

    CViewDifference( const CTreeView& first, const CTreeView& second )
        : cover( second.cover / first.cover - 1.0f )
        , shape( 0.0f )
        , brightness( ( second.colour[ 0 ] + second.colour[ 1 ] + second.colour[ 2 ] ) / ( first.colour[ 0 ] + first.colour[ 1 ] + first.colour[ 2 ] ) - 1.0f )
    {
        Float32 all = 0.0f;
        for ( size_t c=0; c<first.cells.size(); ++c )
        {
            shape += fabsf( first.cells[ c ] - second.cells[ c ] );
            all += first.cells[ c ];
        }
        shape /= all;
    }
};

/*-------------------------------------------------------------------------*/

bool
HasErrors( const CConversionReport& report )
{GUCEF_TRACE;

    for ( size_t e=0; e<report.GetEntries().size(); ++e )
        if ( report.GetEntries()[ e ].HasErrors() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether a mesh has a triangle that is one of the source, in place and size */
bool
HasSourceTriangle( const CAssetSubMesh& made, const CAssetSubMesh& source )
{GUCEF_TRACE;

    for ( size_t t=0; t+2<made.m_indices.size(); t+=3 )
        for ( size_t s=0; s+2<source.m_indices.size(); s+=3 )
        {
            // all corners of the one near one of the other
            UInt32 nearCount = 0;
            for ( UInt32 a=0; a<3; ++a )
            {
                bool isNear = false;
                for ( UInt32 b=0; b<3 && !isNear; ++b )
                {
                    const Float32* const p = &made.m_positions[ (size_t) made.m_indices[ t+a ] * 3 ];
                    const Float32* const q = &source.m_positions[ (size_t) source.m_indices[ s+b ] * 3 ];
                    isNear = ( TVec( p[ 0 ], p[ 1 ], p[ 2 ] ) - TVec( q[ 0 ], q[ 1 ], q[ 2 ] ) ).GetLength() < 0.02f;
                }
                nearCount += isNear ? 1 : 0;
            }
            if ( 3 == nearCount )
                return true;
        }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFoliageLevelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.FoliageLevels" );

    GUCEF_TESTFW_TESTCASE( "Trees: a mesh with many cut out cards that is large enough is one; a small plant, a mesh without cards and one with a skin are none" )
    try
    {
        CAssetScene scene;
        MakeTestTree( scene, "work/none.png", 300, false );
        CFoliageClusterBuilder::TBoolVector isFoliage;
        ASSERT_TRUE( CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ 0 ], 2.0f, isFoliage ) );
        ASSERT_TRUE( 2 == isFoliage.size() && !isFoliage[ 0 ] && isFoliage[ 1 ] );
        ASSERT_FALSE( CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ 0 ], 10.0f, isFoliage ) );
        CAssetScene opaque( scene );
        opaque.m_materials[ 1 ].m_alphaMode = ALPHAMODE_OPAQUE;
        ASSERT_FALSE( CFoliageClusterBuilder::FindFoliage( opaque, opaque.m_meshes[ 0 ], 2.0f, isFoliage ) );
        CAssetMesh trunk( scene.m_meshes[ 0 ] );
        trunk.subMeshes.pop_back();
        ASSERT_FALSE( CFoliageClusterBuilder::FindFoliage( scene, trunk, 2.0f, isFoliage ) );
        CAssetMesh skinned( scene.m_meshes[ 0 ] );
        skinned.subMeshes[ 1 ].m_influencesPerVertex = 4;
        skinned.subMeshes[ 1 ].m_joints.assign( (size_t) skinned.subMeshes[ 1 ].GetVertexCount() * 4, 0 );
        skinned.subMeshes[ 1 ].m_weights.assign( (size_t) skinned.subMeshes[ 1 ].GetVertexCount() * 4, 0.25f );
        ASSERT_FALSE( CFoliageClusterBuilder::FindFoliage( scene, skinned, 2.0f, isFoliage ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: they are read and written, wrong ones are refused, and the step is on for a tree unless they switch it off" )
    try
    {
        CFoliageLevelSettings settings;
        settings.m_triangles = 260;
        settings.m_lowestElevation = 20.0f;
        CORE::CDataNode node( "FoliageLevels", GUCEF_DATATYPE_OBJECT );
        settings.Serialize( node );
        CFoliageLevelSettings read;
        CORE::CString problem;
        ASSERT_TRUE( read.Deserialize( node, problem ) && read.m_enabled && 260 == read.m_triangles && 20.0f == read.m_lowestElevation && 1024 == read.m_atlasSize );
        static const char* const wrong[ 4 ][ 2 ] = { { "atlasSize", "1000" }, { "maxCorners", "3" }, { "screenRelativeHeight", "-1" }, { "triangles", "0" } };
        for ( UInt32 w=0; w<4; ++w )
        {
            CORE::CDataNode bad( "FoliageLevels", GUCEF_DATATYPE_OBJECT );
            bad.SetAttribute( wrong[ w ][ 0 ], CORE::CString( wrong[ w ][ 1 ] ) );
            CFoliageLevelSettings unread;
            problem.Clear();
            ASSERT_FALSE( unread.Deserialize( bad, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        CAssetScene scene;
        MakeTestTree( scene, "work/none.png", 300, false );
        CFoliageLevelsPostProcessor step;
        CORE::CDataNode none( "FoliageLevels", GUCEF_DATATYPE_OBJECT ), off( "FoliageLevels", GUCEF_DATATYPE_OBJECT );
        off.SetAttribute( "enabled", false );
        ASSERT_TRUE( step.IsActiveFor( scene, none ) );
        ASSERT_FALSE( step.IsActiveFor( scene, off ) );
        ASSERT_FALSE( step.IsActiveFor( CAssetScene(), none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cluster level: from all sides it covers what the tree covers, at the same places and as bright, within its triangles and texture, and has no card of the tree" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( SaveTestLeaves( "work/foliage/leaves.png" ) );
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            CAssetScene scene;
            MakeTestTree( scene, "work/foliage/leaves.png", 2 == kind ? 1800 : 500, 1 == kind );
            const CAssetMesh source( scene.m_meshes[ 0 ] );
            CFoliageLevelSettings settings;
            settings.m_removesUnseen = false;
            CConversionReport report;
            ASSERT_TRUE( 1 == CFoliageLevelsPostProcessor::AddLevels( scene, settings, "work/foliage/made" + CORE::UInt32ToString( kind ), "tree", report ) );
            ASSERT_FALSE( HasErrors( report ) );
            ASSERT_TRUE( 2 == scene.m_meshes.size() && 1 == scene.m_lodGroups.size() && 2 == scene.m_lodGroups[ 0 ].m_levels.size() );
            if ( 2 != scene.m_meshes.size() || 2 != scene.m_lodGroups[ 0 ].m_levels.size() )
                continue;
            ASSERT_TRUE( 0.22f == scene.m_lodGroups[ 0 ].m_levels[ 1 ].screenRelativeHeight && 1 == scene.m_nodes[ scene.m_lodGroups[ 0 ].m_levels[ 1 ].node ].mesh );
            const CAssetMesh& level = scene.m_meshes[ 1 ];
            ASSERT_TRUE( level.GetTriangleCount() <= settings.m_triangles && level.GetTriangleCount() >= settings.m_triangles / 4 );
            ASSERT_FALSE( HasSourceTriangle( level.subMeshes[ 0 ], source.subMeshes[ 1 ] ) );
            const CAssetMaterial& material = scene.m_materials[ (size_t) level.subMeshes[ 0 ].m_materialIndex ];
            ASSERT_TRUE( ALPHAMODE_MASK == material.m_alphaMode && 0.5f == material.m_alphaCutoff && !material.m_doubleSided );
            ASSERT_TRUE( scene.m_textures[ (size_t) material.m_baseColorTexture.textureIndex ].m_maxSize <= settings.m_atlasSize );
            ASSERT_TRUE( scene.m_textures[ (size_t) material.m_baseColorTexture.textureIndex ].m_sources[ 0 ] != "work/foliage/leaves.png" );

            static const Float32 elevations[ 4 ] = { 15.0f, 40.0f, 55.0f, 70.0f };
            Float32 worst[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 e=0; e<4; ++e )
                for ( UInt32 a=0; a<4; ++a )
                {
                    const Float32 up = elevations[ e ] * Pi / 180.0f, turn = ( (Float32) a * 0.25f + 0.1f ) * 2.0f * Pi;
                    const TVec toEye( cosf( up ) * cosf( turn ), sinf( up ), cosf( up ) * sinf( turn ) );
                    CTreeView views[ 2 ];
                    ASSERT_TRUE( MakeView( scene, source, toEye, views[ 0 ] ) && MakeView( scene, level, toEye, views[ 1 ] ) );
                    const CViewDifference difference( views[ 0 ], views[ 1 ] );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "foliage level " << kind << " from " << elevations[ e ] << "/" << a << ": cover " << views[ 0 ].cover << " " << difference.cover << ", shape " << difference.shape << ", brightness " << difference.brightness );
                    if ( e > 0 )
                    {
                        worst[ 0 ] = std::max( worst[ 0 ], fabsf( difference.cover ) );
                        worst[ 1 ] = std::max( worst[ 1 ], difference.shape );
                        worst[ 2 ] = std::max( worst[ 2 ], fabsf( difference.brightness ) );
                    }
                }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "foliage level " << kind << ": triangles " << level.GetTriangleCount() << " texture " << scene.m_textures[ (size_t) material.m_baseColorTexture.textureIndex ].m_maxSize << " worst cover " << worst[ 0 ] << " shape " << worst[ 1 ] << " brightness " << worst[ 2 ] );
            ASSERT_TRUE( worst[ 0 ] < 0.17f );
            ASSERT_TRUE( worst[ 1 ] < 0.20f );
            ASSERT_TRUE( worst[ 2 ] < 0.14f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cluster level: one thread and several make the same bytes" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( SaveTestLeaves( "work/foliage/leaves.png" ) );
        CAssetScene scene;
        MakeTestTree( scene, "work/foliage/leaves.png", 300, false );
        CFoliageClusterBuilder::TBoolVector isFoliage;
        ASSERT_TRUE( CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ 0 ], 2.0f, isFoliage ) );
        CFoliageClusterBuilder::CResult results[ 2 ];
        CConversionReport report;
        CORE::CString problem;
        for ( UInt32 r=0; r<2; ++r )
            ASSERT_TRUE( CFoliageClusterBuilder::Build( scene, scene.m_meshes[ 0 ], isFoliage, CFoliageLevelSettings(), results[ r ], report, problem, 0 == r ? 1 : 4 ) );
        ASSERT_TRUE( results[ 0 ].mesh.subMeshes[ 0 ].m_positions == results[ 1 ].mesh.subMeshes[ 0 ].m_positions && results[ 0 ].mesh.subMeshes[ 0 ].m_normals == results[ 1 ].mesh.subMeshes[ 0 ].m_normals );
        ASSERT_TRUE( results[ 0 ].colour->GetTotalSizeInBytes() == results[ 1 ].colour->GetTotalSizeInBytes() && 0 == memcmp( results[ 0 ].colour->GetDataPtr(), results[ 1 ].colour->GetDataPtr(), results[ 0 ].colour->GetTotalSizeInBytes() ) );
        ASSERT_TRUE( 0 == memcmp( results[ 0 ].normal->GetDataPtr(), results[ 1 ].normal->GetDataPtr(), results[ 0 ].normal->GetTotalSizeInBytes() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "First level: cards inside a closed box are left out, all others stay as they are" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( SaveTestLeaves( "work/foliage/leaves.png" ) );
        CAssetScene scene;
        MakeTestTree( scene, "work/foliage/leaves.png", 200, false );
        // a box with cards in it above the tree
        CAssetSubMesh& trunk = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        const TVec middle( 0.0f, 9.0f, 0.0f );
        for ( UInt32 a=0; a<3; ++a )
            for ( UInt32 side=0; side<2; ++side )
            {
                const TVec axes[ 3 ] = { TVec( 1.0f, 0.0f, 0.0f ), TVec( 0.0f, 1.0f, 0.0f ), TVec( 0.0f, 0.0f, 1.0f ) };
                const TVec normal = axes[ a ] * ( 0 == side ? 1.0f : -1.0f );
                const TVec x = axes[ ( a+1 ) % 3 ] * ( 0 == side ? 1.0f : -1.0f );
                AddTestQuad( trunk, middle + normal, x, axes[ ( a+2 ) % 3 ], normal );
            }
        CAssetSubMesh& crown = scene.m_meshes[ 0 ].subMeshes[ 1 ];
        const UInt32 open = crown.GetTriangleCount();
        const CAssetSubMesh before( crown );
        for ( UInt32 c=0; c<20; ++c )
            AddTestQuad( crown, middle + TVec( 0.0f, 0.03f * (Float32) c - 0.3f, 0.0f ), TVec( 0.45f, 0.0f, 0.0f ), TVec( 0.0f, 0.0f, 0.45f ), TVec( 0.0f, 1.0f, 0.0f ) );
        CFoliageClusterBuilder::TBoolVector isFoliage;
        ASSERT_TRUE( CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ 0 ], 2.0f, isFoliage ) );
        GUCEF::vector< CFoliageClusterBuilder::TBoolVector > unseen;
        CConversionReport report;
        const UInt32 count = CFoliageClusterBuilder::FindUnseen( scene, scene.m_meshes[ 0 ], isFoliage, 15.0f, unseen, report );
        ASSERT_TRUE( count >= 20 && count < 40 );
        ASSERT_TRUE( 2 == unseen.size() && unseen[ 0 ].empty() && unseen[ 1 ].size() == open + 40 );
        for ( UInt32 t=open; t<(UInt32) unseen[ 1 ].size(); ++t )
            ASSERT_TRUE( unseen[ 1 ][ t ] );
        ASSERT_TRUE( 1 == CFoliageLevelsPostProcessor::AddLevels( scene, CFoliageLevelSettings(), "work/foliage/box", "tree", report ) );
        const CAssetSubMesh& kept = scene.m_meshes[ 0 ].subMeshes[ 1 ];
        ASSERT_TRUE( kept.GetTriangleCount() == open + 40 - 2 * count );
        // every corner that is left is one of the source
        UInt32 moved = 0;
        for ( UInt32 v=0; v<kept.GetVertexCount(); ++v )
        {
            bool isFound = false;
            for ( UInt32 w=0; w<before.GetVertexCount() && !isFound; ++w )
                isFound = kept.m_positions[ v*3 ] == before.m_positions[ w*3 ] && kept.m_positions[ v*3+1 ] == before.m_positions[ w*3+1 ] && kept.m_positions[ v*3+2 ] == before.m_positions[ w*3+2 ];
            moved += isFound ? 0 : 1;
        }
        ASSERT_TRUE( 0 == moved );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: levels that the tree had are replaced, nodes with the same mesh share the level, and other meshes keep theirs" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( SaveTestLeaves( "work/foliage/leaves.png" ) );
        CAssetScene scene;
        MakeTestTree( scene, "work/foliage/leaves.png", 200, false );
        CAssetMesh fewer( scene.m_meshes[ 0 ] ), rock( scene.m_meshes[ 0 ] );
        fewer.subMeshes[ 1 ].m_indices.resize( 300 );
        rock.subMeshes.pop_back();
        scene.m_meshes.push_back( fewer );
        scene.m_meshes.push_back( rock );
        for ( Int32 n=0; n<3; ++n )
        {
            CAssetNode node;
            node.name = 0 == n ? "TreeLod" : ( 1 == n ? "Second" : "Rock" );
            node.mesh = 0 == n ? 1 : ( 1 == n ? 0 : 2 );
            node.transform.position.x = 10.0f * (Float32) n;
            scene.m_nodes.push_back( node );
            scene.m_rootNodes.push_back( (UInt32) scene.m_nodes.size() - 1 );
        }
        CAssetLodGroup group;
        group.m_name = "Tree";
        group.AddLevel( 0, -1.0f );
        group.AddLevel( 1, 0.3f );
        scene.m_lodGroups.push_back( group );
        scene.m_nodes[ 0 ].lodGroup = 0;
        CORE::CDataNode settings( "FoliageLevels", GUCEF_DATATYPE_OBJECT );
        settings.SetAttribute( CIAssetPostProcessor::SettingIntermediateDir, CORE::CString( "work/foliage/levels" ) );
        settings.SetAttribute( CIAssetPostProcessor::SettingAssetPath, CORE::CString( "trees/one.fbx" ) );
        CFoliageLevelsPostProcessor step;
        CConversionReport report;
        ASSERT_TRUE( step.Process( scene, settings, report ) && !HasErrors( report ) );
        ASSERT_TRUE( 2 == scene.m_lodGroups.size() );
        if ( 2 == scene.m_lodGroups.size() )
        {
            ASSERT_TRUE( 2 == scene.m_lodGroups[ 0 ].m_levels.size() && 0 == scene.m_lodGroups[ 0 ].m_levels[ 0 ].node && 2 == scene.m_lodGroups[ 1 ].m_levels[ 0 ].node );
            const CAssetNode& first = scene.m_nodes[ scene.m_lodGroups[ 0 ].m_levels[ 1 ].node ];
            const CAssetNode& second = scene.m_nodes[ scene.m_lodGroups[ 1 ].m_levels[ 1 ].node ];
            ASSERT_TRUE( first.mesh == second.mesh && first.mesh >= 3 && 10.0f == second.transform.position.x );
        }
        ASSERT_TRUE( -1 == scene.m_nodes[ 1 ].mesh && -1 == scene.m_nodes[ 3 ].lodGroup );
        ASSERT_TRUE( GUCEF_NULL != scene.m_extras.FindChild( CFoliageLevelsPostProcessor::ExtrasName ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/foliage/levels/embedded/trees/one/foliage0_colour.png" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
