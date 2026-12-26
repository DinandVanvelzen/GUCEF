/*
 *  AssetConverterLib_TestApp: tests of the order of the triangles and vertices of meshes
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
#include <algorithm>

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#include "TestAssetIndexOrder.h"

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

typedef CIndexOrderOptimiser::TUInt32Vector TUInt32Vector;

/*-------------------------------------------------------------------------*/

/** A pseudo random number below 'limit' that is the same in every run */
UInt32
NextRandom( UInt32& seed, UInt32 limit )
{GUCEF_TRACE;

    seed = seed * 1664525u + 1013904223u;
    return ( seed >> 8 ) % limit;
}

/*-------------------------------------------------------------------------*/

/** A grid of n x n quads with four vertices per quad, as an exporter without shared vertices writes it, and its triangles in a random order */
void
MakeLooseGrid( CAssetSubMesh& subMesh, UInt32 n )
{GUCEF_TRACE;

    subMesh.m_materialIndex = -1;
    for ( UInt32 y=0; y<n; ++y )
        for ( UInt32 x=0; x<n; ++x )
        {
            const UInt32 first = subMesh.GetVertexCount();
            for ( UInt32 c=0; c<4; ++c )
            {
                const Float32 u = (Float32) ( x + ( c & 1 ) ) / (Float32) n;
                const Float32 v = (Float32) ( y + ( c >> 1 ) ) / (Float32) n;
                subMesh.m_positions.push_back( u );
                subMesh.m_positions.push_back( v );
                subMesh.m_positions.push_back( 0.0f );
                subMesh.m_normals.push_back( 0.0f );
                subMesh.m_normals.push_back( 0.0f );
                subMesh.m_normals.push_back( 1.0f );
                subMesh.m_uvSets[ 0 ].push_back( u );
                subMesh.m_uvSets[ 0 ].push_back( v );
            }
            const UInt32 corners[ 6 ] = { 0, 1, 2, 2, 1, 3 };
            for ( UInt32 i=0; i<6; ++i )
                subMesh.m_indices.push_back( first + corners[ i ] );
        }
    UInt32 seed = 7;
    for ( UInt32 t=subMesh.GetTriangleCount()-1; t>0; --t )
    {
        const UInt32 other = NextRandom( seed, t + 1 );
        for ( UInt32 c=0; c<3; ++c )
            std::swap( subMesh.m_indices[ (size_t) t * 3 + c ], subMesh.m_indices[ (size_t) other * 3 + c ] );
    }
}

/*-------------------------------------------------------------------------*/

/** The positions of the corners of every triangle, in an order that does not depend on that of the triangles; each triangle keeps the order of its corners */
void
GetTriangleKeys( const CAssetSubMesh& subMesh, GUCEF::vector< GUCEF::vector< Float32 > >& keys )
{GUCEF_TRACE;

    keys.clear();
    for ( size_t t=0; t<subMesh.m_indices.size(); t+=3 )
    {
        GUCEF::vector< Float32 > key;
        for ( size_t c=0; c<3; ++c )
            for ( size_t i=0; i<3; ++i )
                key.push_back( subMesh.m_positions[ (size_t) subMesh.m_indices[ t + c ] * 3 + i ] );
        keys.push_back( key );
    }
    std::sort( keys.begin(), keys.end() );
}

/*-------------------------------------------------------------------------*/

bool
IsSameSurface( const CAssetSubMesh& a, const CAssetSubMesh& b )
{GUCEF_TRACE;

    GUCEF::vector< GUCEF::vector< Float32 > > first, second;
    GetTriangleKeys( a, first );
    GetTriangleKeys( b, second );
    return !first.empty() && first == second;
}

/*-------------------------------------------------------------------------*/

/** A scene with the submesh as its only mesh */
void
MakeScene( CAssetScene& scene, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = "Grid";
    mesh.subMeshes.push_back( subMesh );
    scene.m_meshes.push_back( mesh );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetIndexOrderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.IndexOrder" );

    GUCEF_TESTFW_TESTCASE( "Index order: the misses of a vertex cache are counted" )
    try
    {
        const UInt32 strip[ 9 ] = { 0, 1, 2, 2, 1, 3, 4, 5, 0 };
        const TUInt32Vector indices( strip, strip + 9 );
        ASSERT_TRUE( 6 == CIndexOrderOptimiser::GetCacheMisses( indices, 6, 16 ) );
        // with room for 3 vertices the first one is gone when it is needed again
        ASSERT_TRUE( 7 == CIndexOrderOptimiser::GetCacheMisses( indices, 6, 3 ) );
        ASSERT_TRUE( 0 == CIndexOrderOptimiser::GetCacheMisses( TUInt32Vector(), 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Index order: a mesh is welded, its triangles and vertices are ordered and its surface stays the same" )
    try
    {
        CAssetSubMesh grid;
        MakeLooseGrid( grid, 40 );
        CAssetScene scene;
        MakeScene( scene, grid );
        CAssetMesh mesh = scene.m_meshes[ 0 ];
        CConversionReport report;
        report.SelectAsset( "asset" );
        CIndexOrderOptimiser::OptimiseMesh( scene, 0, mesh, "somecooker", report );
        const CAssetSubMesh& ordered = mesh.subMeshes[ 0 ];
        ASSERT_TRUE( 41 * 41 == ordered.GetVertexCount() && grid.m_indices.size() == ordered.m_indices.size() );
        ASSERT_TRUE( IsSameSurface( grid, ordered ) );
        const Float32 ratio = (Float32) CIndexOrderOptimiser::GetCacheMisses( ordered.m_indices, ordered.GetVertexCount() ) / (Float32) ordered.GetTriangleCount();
        ASSERT_TRUE( ratio < 0.8f );
        // vertices are numbered by their first use
        UInt32 next = 0;
        bool inOrder = true;
        for ( size_t i=0; i<ordered.m_indices.size(); ++i )
        {
            inOrder = inOrder && ordered.m_indices[ i ] <= next;
            if ( ordered.m_indices[ i ] == next )
                ++next;
        }
        ASSERT_TRUE( inOrder && next == ordered.GetVertexCount() );
        CORE::CDataNode document;
        report.Serialize( document );
        ASSERT_TRUE( 0 <= CCanonicalJson::ToJson( document ).HasSubstr( "ordered for the vertex cache" ) );

        // the same input gives the same output, and an ordered mesh has nothing left to gain
        CAssetMesh again = scene.m_meshes[ 0 ];
        CIndexOrderOptimiser::OptimiseMesh( scene, 0, again, "somecooker", report );
        ASSERT_TRUE( again.subMeshes[ 0 ].m_indices == ordered.m_indices && again.subMeshes[ 0 ].m_positions == ordered.m_positions );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Index order: indices that are not complete triangles or that are beyond the vertices change nothing" )
    try
    {
        const UInt32 values[ 7 ] = { 0, 1, 2, 2, 1, 9, 0 };
        TUInt32Vector indices( values, values + 6 );
        const TUInt32Vector before = indices;
        ASSERT_FALSE( CIndexOrderOptimiser::OrderTriangles( indices, 4 ) );
        ASSERT_TRUE( before == indices );
        TUInt32Vector incomplete( values, values + 7 );
        ASSERT_FALSE( CIndexOrderOptimiser::OrderTriangles( incomplete, 10 ) );
        CAssetSubMesh subMesh;
        MakeLooseGrid( subMesh, 2 );
        subMesh.m_normals.pop_back();
        const TUInt32Vector kept = subMesh.m_indices;
        ASSERT_TRUE( 0 == CIndexOrderOptimiser::WeldVertices( subMesh ) && !CIndexOrderOptimiser::OrderVertices( subMesh ) && kept == subMesh.m_indices );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Index order: vertices that differ in an influence, a morph target or the way around of their texture stay apart" )
    try
    {
        // 2 x 2 quads of 4 vertices: 16 vertices at 9 places
        CAssetSubMesh subMesh;
        MakeLooseGrid( subMesh, 2 );
        CAssetSubMesh plain = subMesh;
        ASSERT_TRUE( 7 == CIndexOrderOptimiser::WeldVertices( plain ) );

        CAssetSubMesh skinned = subMesh;
        skinned.m_influencesPerVertex = 1;
        skinned.m_weights.assign( 16, 1.0f );
        for ( UInt32 v=0; v<16; ++v )
            skinned.m_joints.push_back( v / 4 );
        ASSERT_TRUE( 0 == CIndexOrderOptimiser::WeldVertices( skinned ) );

        CAssetSubMesh morphed = subMesh;
        CAssetMorphTarget target;
        target.name = "Open";
        target.positionDeltas.assign( 48, 0.0f );
        for ( UInt32 v=0; v<16; ++v )
            target.positionDeltas[ v * 3 ] = (Float32) ( v / 4 );
        morphed.m_morphTargets.push_back( target );
        ASSERT_TRUE( 0 == CIndexOrderOptimiser::WeldVertices( morphed ) );

        // a texture mirrored at the line between two triangles: the vertices of the line are equal
        CAssetSubMesh mirrored;
        const Float32 x[ 6 ] = { 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f };
        const Float32 y[ 6 ] = { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f };
        for ( UInt32 v=0; v<6; ++v )
        {
            mirrored.m_positions.push_back( x[ v ] );
            mirrored.m_positions.push_back( y[ v ] );
            mirrored.m_positions.push_back( 0.0f );
            mirrored.m_uvSets[ 0 ].push_back( 1.0f - (Float32) fabs( x[ v ] ) );
            mirrored.m_uvSets[ 0 ].push_back( y[ v ] );
        }
        const UInt32 corners[ 6 ] = { 0, 1, 2, 4, 3, 5 };
        mirrored.m_indices.assign( corners, corners + 6 );
        CAssetSubMesh copy = mirrored;
        ASSERT_TRUE( 0 == CIndexOrderOptimiser::WeldVertices( mirrored, 0 ) );
        ASSERT_TRUE( 2 == CIndexOrderOptimiser::WeldVertices( copy ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Index order: blended triangles keep their order and the mesh of a cloth its vertices" )
    try
    {
        CAssetSubMesh grid;
        MakeLooseGrid( grid, 12 );
        grid.m_materialIndex = 0;
        CAssetScene scene;
        MakeScene( scene, grid );
        CAssetMaterial material;
        material.m_name = "Glass";
        material.m_alphaMode = ALPHAMODE_BLEND;
        scene.m_materials.push_back( material );
        CAssetMesh mesh = scene.m_meshes[ 0 ];
        CConversionReport report;
        report.SelectAsset( "asset" );
        CIndexOrderOptimiser::OptimiseMesh( scene, 0, mesh, "somecooker", report );
        const CAssetSubMesh& blended = mesh.subMeshes[ 0 ];
        ASSERT_TRUE( 13 * 13 == blended.GetVertexCount() );
        bool sameOrder = true;
        for ( size_t i=0; i<grid.m_indices.size(); ++i )
            for ( size_t c=0; c<3; ++c )
                sameOrder = sameOrder && grid.m_positions[ (size_t) grid.m_indices[ i ] * 3 + c ] == blended.m_positions[ (size_t) blended.m_indices[ i ] * 3 + c ];
        ASSERT_TRUE( sameOrder );

        CAssetCloth cloth;
        cloth.mesh = 0;
        scene.m_cloths.push_back( cloth );
        ASSERT_TRUE( !CIndexOrderOptimiser::CanRenumber( scene, 0 ) && CIndexOrderOptimiser::CanRenumber( scene, 1 ) );
        CAssetMesh deformed = scene.m_meshes[ 0 ];
        CIndexOrderOptimiser::OptimiseMesh( scene, 0, deformed, "somecooker", report );
        ASSERT_TRUE( grid.m_indices == deformed.subMeshes[ 0 ].m_indices && grid.m_positions == deformed.subMeshes[ 0 ].m_positions );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
