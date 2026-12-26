/*
 *  AssetConverterLib_TestApp: tests of the reduction of meshes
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

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#include "TestAssetConverterSupport.h"
#include "TestMeshSimplifier.h"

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

typedef CAssetSubMesh::TFloatVector TFloatVector;
typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

void
AddVertex( CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, Float32 nx, Float32 ny, Float32 nz, Float32 u, Float32 v )
{GUCEF_TRACE;

    const Float32 position[ 3 ] = { x, y, z }, normal[ 3 ] = { nx, ny, nz };
    subMesh.positions.insert( subMesh.positions.end(), position, position + 3 );
    subMesh.normals.insert( subMesh.normals.end(), normal, normal + 3 );
    subMesh.uvSets[ 0 ].push_back( u );
    subMesh.uvSets[ 0 ].push_back( v );
}

/*-------------------------------------------------------------------------*/

/** The triangles of a grid of ( columns + 1 ) x ( rows + 1 ) vertices from 'first' */
void
AddGridTriangles( CAssetSubMesh& subMesh, UInt32 first, UInt32 columns, UInt32 /* rows */, UInt32 fromRow, UInt32 toRow )
{GUCEF_TRACE;

    for ( UInt32 r=fromRow; r<toRow; ++r )
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 a = first + r * ( columns + 1 ) + c, b = a + 1, d = a + columns + 1, e = d + 1;
            const UInt32 corners[ 6 ] = { a, b, d, d, b, e };
            subMesh.indices.insert( subMesh.indices.end(), corners, corners + 6 );
        }
}

/*-------------------------------------------------------------------------*/

/** A bumpy ball: the texture goes around it once, with a seam where the ends meet, whose vertices are there twice */
void
MakeBall( CAssetSubMesh& subMesh, UInt32 columns, UInt32 rows, UInt32 fromRow, UInt32 toRow )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<=rows; ++r )
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 u = (Float32) c / (Float32) columns, v = (Float32) r / (Float32) rows;
            // the ends of a row and all vertices of a pole are at one place
            const Float32 around = c == columns ? 0.0f : u * 2.0f * Pi;
            const Float32 ring = 0 == r || rows == r ? 0.0f : sinf( v * Pi );
            const Float32 x = ring * cosf( around ), y = ring * sinf( around ), z = 0 == r ? 1.0f : ( rows == r ? -1.0f : cosf( v * Pi ) );
            const Float32 bump = 1.0f + 0.03f * sinf( 5.0f * around ) * ring;
            AddVertex( subMesh, x * bump, y * bump, z * bump, x, y, z, u, v );
        }
    AddGridTriangles( subMesh, 0, columns, rows, fromRow, toRow );
    // the triangles at the poles that have two corners at one place are none
    TUInt32Vector kept;
    for ( size_t i=0; i<subMesh.indices.size(); i+=3 )
    {
        bool same = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 a = subMesh.indices[ i+c ], b = subMesh.indices[ i+(c+1)%3 ];
            same = same || std::equal( subMesh.positions.begin() + a*3, subMesh.positions.begin() + a*3 + 3, subMesh.positions.begin() + b*3 );
        }
        if ( !same )
            kept.insert( kept.end(), subMesh.indices.begin() + i, subMesh.indices.begin() + i + 3 );
    }
    subMesh.indices.swap( kept );
}

/*-------------------------------------------------------------------------*/

/** The open edges of a surface: those that not exactly two triangles have at their places. The submeshes are taken together */
UInt32
CountOpenEdges( const CAssetMesh& mesh, const GUCEF::vector< TUInt32Vector >& indices )
{GUCEF_TRACE;

    TFloatVector positions;
    TUInt32Vector triangles, places;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const UInt32 first = (UInt32) ( positions.size() / 3 );
        positions.insert( positions.end(), mesh.subMeshes[ s ].positions.begin(), mesh.subMeshes[ s ].positions.end() );
        for ( size_t i=0; i<indices[ s ].size(); ++i )
            triangles.push_back( first + indices[ s ][ i ] );
    }
    CMeshSimplifier::FindPlaces( positions, places );
    GUCEF::map< std::pair< UInt32, UInt32 >, UInt32 > edges;
    for ( size_t i=0; i+2<triangles.size(); i+=3 )
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 a = places[ triangles[ i+c ] ], b = places[ triangles[ i+(c+1)%3 ] ];
            ++edges[ a < b ? std::pair< UInt32, UInt32 >( a, b ) : std::pair< UInt32, UInt32 >( b, a ) ];
        }
    UInt32 open = 0;
    for ( GUCEF::map< std::pair< UInt32, UInt32 >, UInt32 >::const_iterator e = edges.begin(); e != edges.end(); ++e )
        if ( 2 != (*e).second )
            ++open;
    return open;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< TUInt32Vector >
GetIndices( const CAssetMesh& mesh )
{GUCEF_TRACE;

    GUCEF::vector< TUInt32Vector > indices;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        indices.push_back( mesh.subMeshes[ s ].indices );
    return indices;
}

/*-------------------------------------------------------------------------*/

/** The largest distance between two surfaces, from the vertices of both */
Float32
GetDeviation( const TFloatVector& positionsA, const TUInt32Vector& indicesA, const TFloatVector& positionsB, const TUInt32Vector& indicesB )
{GUCEF_TRACE;

    TFloatVector a, b;
    TUInt32Vector ia, ib;
    CSurfaceDeviation::AppendPart( positionsA, indicesA, a, ia );
    CSurfaceDeviation::AppendPart( positionsB, indicesB, b, ib );
    const Float32 there = CSurfaceDeviation::Compute( &a[ 0 ], (UInt32) a.size() / 3, &b[ 0 ], (UInt32) b.size() / 3, &ib[ 0 ], (UInt32) ib.size() );
    const Float32 back = CSurfaceDeviation::Compute( &b[ 0 ], (UInt32) b.size() / 3, &a[ 0 ], (UInt32) a.size() / 3, &ia[ 0 ], (UInt32) ia.size() );
    return there > back ? there : back;
}

/*-------------------------------------------------------------------------*/

/** The largest difference of U between two corners of a triangle */
Float32
GetWidestU( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Float32 widest = 0.0f;
    for ( size_t i=0; i<indices.size(); ++i )
    {
        const size_t next = i % 3 == 2 ? i - 2 : i + 1;
        const Float32 width = fabsf( subMesh.uvSets[ 0 ][ indices[ i ]*2 ] - subMesh.uvSets[ 0 ][ indices[ next ]*2 ] );
        widest = width > widest ? width : widest;
    }
    return widest;
}

/*-------------------------------------------------------------------------*/

/** The positions of a skinned tube with its second joint turned by 90 degrees around the X axis at the middle */
void
Bend( const CAssetSubMesh& subMesh, TFloatVector& positions )
{GUCEF_TRACE;

    positions = subMesh.positions;
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        Float32 turned = 0.0f;
        for ( UInt32 i=0; i<subMesh.influencesPerVertex; ++i )
            if ( 1 == subMesh.joints[ v*subMesh.influencesPerVertex+i ] )
                turned += subMesh.weights[ v*subMesh.influencesPerVertex+i ];
        const Float32 y = subMesh.positions[ v*3+1 ], z = subMesh.positions[ v*3+2 ];
        positions[ v*3+1 ] = ( 1.0f - turned ) * y - turned * z;
        positions[ v*3+2 ] = ( 1.0f - turned ) * z + turned * y;
    }
}

/*-------------------------------------------------------------------------*/

/** A crown of quads that are not connected, on a ball, and the area of the triangles */
void
MakeCrown( CAssetSubMesh& subMesh, UInt32 leaves )
{GUCEF_TRACE;

    for ( UInt32 l=0; l<leaves; ++l )
    {
        const Float32 z = 1.0f - 2.0f * ( (Float32) l + 0.5f ) / (Float32) leaves, around = 2.399963f * (Float32) l, ring = sqrtf( 1.0f - z * z );
        const Float32 n[ 3 ] = { ring * cosf( around ), ring * sinf( around ), z };
        const Float32 a[ 3 ] = { -sinf( around ), cosf( around ), 0.0f };
        const Float32 b[ 3 ] = { n[ 1 ] * a[ 2 ] - n[ 2 ] * a[ 1 ], n[ 2 ] * a[ 0 ] - n[ 0 ] * a[ 2 ], n[ 0 ] * a[ 1 ] - n[ 1 ] * a[ 0 ] };
        const UInt32 first = subMesh.GetVertexCount();
        for ( UInt32 c=0; c<4; ++c )
        {
            const Float32 s = 0.04f * ( 0 == ( c & 1 ) ? -1.0f : 1.0f ), t = 0.04f * ( 0 == ( c & 2 ) ? -1.0f : 1.0f );
            AddVertex( subMesh, n[ 0 ] + a[ 0 ]*s + b[ 0 ]*t, n[ 1 ] + a[ 1 ]*s + b[ 1 ]*t, n[ 2 ] + a[ 2 ]*s + b[ 2 ]*t, n[ 0 ], n[ 1 ], n[ 2 ], (Float32) ( c & 1 ), (Float32) ( c >> 1 ) );
        }
        const UInt32 corners[ 6 ] = { first, first+1, first+2, first+2, first+1, first+3 };
        subMesh.indices.insert( subMesh.indices.end(), corners, corners + 6 );
    }
}

/*-------------------------------------------------------------------------*/

Float64
GetSurfaceArea( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Float64 area = 0.0;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const Float32* p[ 3 ] = { &subMesh.positions[ indices[ i ]*3 ], &subMesh.positions[ indices[ i+1 ]*3 ], &subMesh.positions[ indices[ i+2 ]*3 ] };
        Float64 u[ 3 ], v[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            u[ c ] = p[ 1 ][ c ] - p[ 0 ][ c ];
            v[ c ] = p[ 2 ][ c ] - p[ 0 ][ c ];
        }
        const Float64 x = u[ 1 ]*v[ 2 ] - u[ 2 ]*v[ 1 ], y = u[ 2 ]*v[ 0 ] - u[ 0 ]*v[ 2 ], z = u[ 0 ]*v[ 1 ] - u[ 1 ]*v[ 0 ];
        area += 0.5 * sqrt( x*x + y*y + z*z );
    }
    return area;
}

/*-------------------------------------------------------------------------*/

/** A post-processor that notes the triangles of the source of the large mesh of the test, which one asset has */
class CSourceSpy : public CIAssetPostProcessor
{
    public:

    UInt32 sourceTriangles;

    CSourceSpy( void ) : CIAssetPostProcessor(), sourceTriangles( 0 ) {}

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "SourceSpy"; }

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& /* settings */, CConversionReport& /* report */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CAssetMesh* const source = scene.surfaceTransferSource.FindMesh( 0 );
        if ( GUCEF_NULL != source && source->GetTriangleCount() > 1000 )
            sourceTriangles = source->GetTriangleCount();
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** A flat square of n x n quads from 0 to 1 */
void
MakeSquare( CAssetSubMesh& subMesh, UInt32 n )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<=n; ++r )
        for ( UInt32 c=0; c<=n; ++c )
            AddVertex( subMesh, (Float32) c / (Float32) n, (Float32) r / (Float32) n, 0.0f, 0.0f, 0.0f, 1.0f, (Float32) c / (Float32) n, (Float32) r / (Float32) n );
    AddGridTriangles( subMesh, 0, n, n, 0, n );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMeshSimplifierTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.MeshSimplifier" );

    GUCEF_TESTFW_TESTCASE( "Simplifier: a closed mesh with a seam of the texture stays closed, meets the target and shows no triangle across the seam" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 1 );
        MakeBall( mesh.subMeshes[ 0 ], 64, 32, 0, 32 );
        const CAssetMesh source( mesh );
        ASSERT_TRUE( 0 == CountOpenEdges( source, GetIndices( source ) ) );
        const UInt32 triangles = source.GetTriangleCount();

        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        Float32 before = 0.0f;
        static const UInt32 parts[ 3 ] = { 2, 5, 20 };
        for ( UInt32 p=0; p<3; ++p )
        {
            CMeshSimplifyLevel level;
            const UInt32 target = triangles / parts[ p ];
            ASSERT_TRUE( simplifier.MakeLevel( target, level ) );
            ASSERT_TRUE( level.triangles <= target + target / 20 + 2 && level.triangles > target / 2 );
            ASSERT_TRUE( triangles == level.sourceTriangles && level.triangles * 3 == level.indices[ 0 ].size() );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.indices ) );
            ASSERT_TRUE( GetWidestU( mesh.subMeshes[ 0 ], level.indices[ 0 ] ) < 0.6f );
            const Float32 deviation = GetDeviation( source.subMeshes[ 0 ].positions, source.subMeshes[ 0 ].indices, mesh.subMeshes[ 0 ].positions, level.indices[ 0 ] );
            ASSERT_TRUE( deviation >= before * 0.5f && deviation < 0.005f * (Float32) ( parts[ p ] * parts[ p ] ) );
            before = deviation;
        }
        // the full detail did not change
        ASSERT_TRUE( source.subMeshes[ 0 ].indices == mesh.subMeshes[ 0 ].indices );
        ASSERT_TRUE( std::equal( source.subMeshes[ 0 ].positions.begin(), source.subMeshes[ 0 ].positions.end(), mesh.subMeshes[ 0 ].positions.begin() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a mesh with flat faces that each show a point of a palette meets its target" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh ball;
        MakeBall( ball, 32, 16, 0, 16 );
        CAssetSubMesh& flat = mesh.subMeshes[ 0 ];
        for ( size_t i=0; i+2<ball.indices.size(); i+=3 )
        {
            const Float32* p[ 3 ];
            Float32 normal[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 c=0; c<3; ++c )
            {
                p[ c ] = &ball.positions[ (size_t) ball.indices[ i+c ] * 3 ];
                for ( UInt32 a=0; a<3; ++a )
                    normal[ a ] += p[ c ][ a ];
            }
            const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
            // the faces take turns with four colours, so that no large reduction can keep the colours apart
            const Float32 u = 0.125f + 0.25f * (Float32) ( ( i / 6 ) % 4 );
            for ( UInt32 c=0; c<3; ++c )
            {
                AddVertex( flat, p[ c ][ 0 ], p[ c ][ 1 ], p[ c ][ 2 ], normal[ 0 ] / length, normal[ 1 ] / length, normal[ 2 ] / length, u + 0.00001f * c, 0.5f + ( 1 == c ? 0.00002f : 0.0f ) );
                flat.indices.push_back( (UInt32) flat.indices.size() );
            }
        }
        const UInt32 triangles = mesh.GetTriangleCount();
        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        for ( UInt32 part=2; part<=8; part*=2 )
        {
            CMeshSimplifyLevel level;
            const UInt32 target = triangles / part;
            const bool made = simplifier.MakeLevel( target, level );
            simplifier.MeasureDeviation( level );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simplifier palette: " << level.ToString() << ", open edges " << CountOpenEdges( mesh, level.indices ) );
            ASSERT_TRUE( made && level.triangles <= target + target / 20 + 2 );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.indices ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: two materials keep their border closed, and the deviation alone can end the reduction" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 2 );
        MakeBall( mesh.subMeshes[ 0 ], 64, 32, 0, 13 );
        MakeBall( mesh.subMeshes[ 1 ], 64, 32, 13, 32 );
        ASSERT_TRUE( 0 == CountOpenEdges( mesh, GetIndices( mesh ) ) );
        CMeshSimplifySettings settings;
        {
            CMeshSimplifier simplifier( scene, mesh, settings );
            CMeshSimplifyLevel level;
            ASSERT_TRUE( simplifier.MakeLevel( mesh.GetTriangleCount() / 8, level ) );
            ASSERT_FALSE( level.indices[ 0 ].empty() || level.indices[ 1 ].empty() );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.indices ) );
        }
        settings.maxDeviation = 0.005f;
        CMeshSimplifier limited( scene, mesh, settings );
        CMeshSimplifyLevel level;
        ASSERT_TRUE( limited.MakeLevel( 0, level ) );
        limited.MeasureDeviation( level );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simplifier deviation: " << level.ToString() );
        ASSERT_TRUE( level.triangles < mesh.GetTriangleCount() / 2 && level.triangles > 50 && level.deviation > 0.0f && level.deviation <= 0.005f * 2.1f );
        ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.indices ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a flat square keeps its outline, locked borders keep their vertices, vertices that are apart for no reason are one" )
    try
    {
        CAssetScene scene;
        CMeshSimplifySettings settings;
        CAssetMesh mesh, reduced;
        CMeshSimplifyLevel level;
        mesh.subMeshes.resize( 1 );
        MakeSquare( mesh.subMeshes[ 0 ], 16 );
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 2, reduced, level ) );
        ASSERT_TRUE( 2 == reduced.GetTriangleCount() && 4 == reduced.GetVertexCount() );
        ASSERT_TRUE( fabs( GetSurfaceArea( reduced.subMeshes[ 0 ], reduced.subMeshes[ 0 ].indices ) - 1.0 ) < 0.00001 );

        settings.lockBorders = true;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 2, reduced, level ) );
        GUCEF::set< std::pair< Float32, Float32 > > border;
        for ( UInt32 v=0; v<reduced.GetVertexCount(); ++v )
        {
            const Float32 x = reduced.subMeshes[ 0 ].positions[ v*3 ], y = reduced.subMeshes[ 0 ].positions[ v*3+1 ];
            if ( 0.0f == x || 1.0f == x || 0.0f == y || 1.0f == y )
                border.insert( std::pair< Float32, Float32 >( x, y ) );
        }
        ASSERT_TRUE( 64 == border.size() && fabs( GetSurfaceArea( reduced.subMeshes[ 0 ], reduced.subMeshes[ 0 ].indices ) - 1.0 ) < 0.00001 );

        // three vertices per triangle
        settings.lockBorders = false;
        CAssetMesh loose;
        loose.subMeshes.resize( 1 );
        const CAssetSubMesh& square = mesh.subMeshes[ 0 ];
        for ( size_t i=0; i<square.indices.size(); ++i )
        {
            const UInt32 v = square.indices[ i ];
            AddVertex( loose.subMeshes[ 0 ], square.positions[ v*3 ], square.positions[ v*3+1 ], 0.0f, 0.0f, 0.0f, 1.0f, square.uvSets[ 0 ][ v*2 ], square.uvSets[ 0 ][ v*2+1 ] );
            loose.subMeshes[ 0 ].indices.push_back( (UInt32) i );
        }
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, loose, settings, 2, reduced, level ) && 2 == reduced.GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a box of many triangles becomes one of twelve with its hard edges" )
    try
    {
        CAssetScene scene;
        CAssetMesh box, reduced;
        box.subMeshes.resize( 1 );
        CAssetSubMesh& subMesh = box.subMeshes[ 0 ];
        for ( UInt32 f=0; f<6; ++f )
        {
            CAssetSubMesh face;
            MakeSquare( face, 8 );
            const UInt32 first = subMesh.GetVertexCount(), axis = f / 2;
            const bool isFar = 1 == f % 2;
            for ( UInt32 v=0; v<face.GetVertexCount(); ++v )
            {
                Float32 p[ 3 ], n[ 3 ] = { 0.0f, 0.0f, 0.0f };
                p[ axis ] = isFar ? 1.0f : 0.0f;
                p[ ( axis+1 )%3 ] = face.positions[ v*3 + ( isFar ? 0 : 1 ) ];
                p[ ( axis+2 )%3 ] = face.positions[ v*3 + ( isFar ? 1 : 0 ) ];
                n[ axis ] = isFar ? 1.0f : -1.0f;
                AddVertex( subMesh, p[ 0 ], p[ 1 ], p[ 2 ], n[ 0 ], n[ 1 ], n[ 2 ], face.uvSets[ 0 ][ v*2 ] + (Float32) f, face.uvSets[ 0 ][ v*2+1 ] );
            }
            for ( size_t i=0; i<face.indices.size(); ++i )
                subMesh.indices.push_back( first + face.indices[ i ] );
        }
        ASSERT_TRUE( 0 == CountOpenEdges( box, GetIndices( box ) ) );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, box, settings, 12, reduced, level ) );
        ASSERT_TRUE( 12 == reduced.GetTriangleCount() && 0 == CountOpenEdges( reduced, GetIndices( reduced ) ) && level.deviation >= 0.0f && level.deviation < 0.001f );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        for ( size_t i=0; i<out.indices.size(); i+=3 )
            for ( UInt32 c=1; c<3; ++c )
                for ( UInt32 a=0; a<3; ++a )
                    ASSERT_TRUE( out.normals[ out.indices[ i ]*3+a ] == out.normals[ out.indices[ i+c ]*3+a ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a reduced skinned tube bends like the source, with the influences of its vertices" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh, reduced;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh& tube = mesh.subMeshes[ 0 ];
        tube.influencesPerVertex = 2;
        for ( UInt32 r=0; r<=64; ++r )
            for ( UInt32 c=0; c<=24; ++c )
            {
                const Float32 u = (Float32) c / 24.0f, z = (Float32) r / 16.0f - 2.0f, around = 24 == c ? 0.0f : u * 2.0f * Pi;
                AddVertex( tube, 0.3f * cosf( around ), 0.3f * sinf( around ), z, cosf( around ), sinf( around ), 0.0f, u, (Float32) r / 64.0f );
                const Float32 turned = z < -0.3f ? 0.0f : ( z > 0.3f ? 1.0f : ( z + 0.3f ) / 0.6f );
                tube.joints.push_back( 0 );
                tube.joints.push_back( 1 );
                tube.weights.push_back( 1.0f - turned );
                tube.weights.push_back( turned );
            }
        AddGridTriangles( tube, 0, 24, 64, 0, 64 );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, tube.GetTriangleCount() / 8, reduced, level ) );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        ASSERT_TRUE( 2 == out.influencesPerVertex && out.weights.size() == (size_t) out.GetVertexCount() * 2 && out.joints.size() == out.weights.size() );
        for ( UInt32 v=0; v<out.GetVertexCount(); ++v )
        {
            const Float32 z = out.positions[ v*3+2 ], turned = z < -0.3f ? 0.0f : ( z > 0.3f ? 1.0f : ( z + 0.3f ) / 0.6f );
            ASSERT_TRUE( fabsf( out.weights[ v*2 ] + out.weights[ v*2+1 ] - 1.0f ) < 0.00001f && fabsf( out.weights[ v*2+1 ] - turned ) < 0.00001f );
        }
        TFloatVector bent, reducedBent;
        Bend( tube, bent );
        Bend( out, reducedBent );
        const Float32 withWeights = GetDeviation( bent, tube.indices, reducedBent, out.indices );
        ASSERT_TRUE( withWeights < 0.04f );

        // the straight tube has no need for the rings in the middle: without the weights in the measure the bend loses its shape
        settings.skinWeight = 0.0f;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, tube.GetTriangleCount() / 8, reduced, level ) );
        Bend( reduced.subMeshes[ 0 ], reducedBent );
        ASSERT_TRUE( GetDeviation( bent, tube.indices, reducedBent, reduced.subMeshes[ 0 ].indices ) > 2.0f * withWeights );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: the shape of a morph target stays, on a surface that is flat without it" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh, reduced;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh& square = mesh.subMeshes[ 0 ];
        MakeSquare( square, 32 );
        CAssetMorphTarget target;
        target.name = "hill";
        for ( UInt32 v=0; v<square.GetVertexCount(); ++v )
        {
            const Float32 x = square.positions[ v*3 ] - 0.5f, y = square.positions[ v*3+1 ] - 0.5f, d = sqrtf( x*x + y*y );
            target.positionDeltas.push_back( 0.0f );
            target.positionDeltas.push_back( 0.0f );
            target.positionDeltas.push_back( d < 0.3f ? 0.3f * ( 1.0f + cosf( d / 0.3f * Pi ) ) * 0.5f : 0.0f );
        }
        square.morphTargets.push_back( target );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 200, reduced, level ) && reduced.GetTriangleCount() <= 210 );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        ASSERT_TRUE( 1 == out.morphTargets.size() && out.morphTargets[ 0 ].positionDeltas.size() == out.positions.size() );
        TFloatVector shape( square.positions ), reducedShape( out.positions );
        for ( size_t i=0; i<shape.size(); ++i )
            shape[ i ] += target.positionDeltas[ i ];
        for ( size_t i=0; i<reducedShape.size(); ++i )
            reducedShape[ i ] += out.morphTargets[ 0 ].positionDeltas[ i ];
        ASSERT_TRUE( GetDeviation( shape, square.indices, reducedShape, out.indices ) < 0.03f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: foliage keeps whole leaves and its area; a coarser level goes on from a finer one" )
    try
    {
        CAssetScene scene;
        scene.materials.resize( 2 );
        scene.materials[ 0 ].alphaMode = ALPHAMODE_MASK;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 2 );
        MakeCrown( mesh.subMeshes[ 0 ], 1000 );
        mesh.subMeshes[ 0 ].materialIndex = 0;
        MakeBall( mesh.subMeshes[ 1 ], 32, 16, 0, 16 );
        mesh.subMeshes[ 1 ].materialIndex = 1;
        const CAssetMesh source( mesh );
        const Float64 area = GetSurfaceArea( mesh.subMeshes[ 0 ], mesh.subMeshes[ 0 ].indices );
        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        UInt32 before = 1000;
        for ( UInt32 part=2; part<=8; part*=2 )
        {
            CMeshSimplifyLevel level;
            const UInt32 target = source.GetTriangleCount() / part;
            ASSERT_TRUE( simplifier.MakeLevel( target, level ) && level.triangles <= target + target / 20 + 2 );
            const TUInt32Vector& leaves = level.indices[ 0 ];
            ASSERT_TRUE( 1000 == level.sourceCards && level.cards * 6 == leaves.size() && level.cards < before && level.cards > 700 / part );
            before = level.cards;
            // every leaf is a quad with the four corners of the texture
            for ( size_t i=0; i+5<leaves.size(); i+=6 )
                ASSERT_TRUE( leaves[ i+1 ] == leaves[ i+4 ] && leaves[ i+2 ] == leaves[ i+3 ] && 1.0f == mesh.subMeshes[ 0 ].uvSets[ 0 ][ leaves[ i+5 ]*2 ] && 0.0f == mesh.subMeshes[ 0 ].uvSets[ 0 ][ leaves[ i ]*2 ] );
            const Float64 left = GetSurfaceArea( mesh.subMeshes[ 0 ], leaves );
            ASSERT_TRUE( left > 0.9 * area && left < 1.01 * area );
            // the crown stays where it is
            for ( size_t i=0; i<leaves.size(); ++i )
            {
                const Float32* p = &mesh.subMeshes[ 0 ].positions[ leaves[ i ]*3 ];
                const Float32 distance = sqrtf( p[ 0 ]*p[ 0 ] + p[ 1 ]*p[ 1 ] + p[ 2 ]*p[ 2 ] );
                ASSERT_TRUE( distance > 0.8f && distance < 1.2f );
            }
            ASSERT_TRUE( level.addedVertices > 0 && mesh.subMeshes[ 0 ].normals.size() == mesh.subMeshes[ 0 ].positions.size() );
        }

        // an opaque material is not foliage unless the settings say so
        scene.materials[ 0 ].alphaMode = ALPHAMODE_OPAQUE;
        CAssetMesh opaque( source ), reduced;
        CMeshSimplifyLevel level;
        CMeshSimplifier::Simplify( scene, opaque, settings, source.GetTriangleCount() / 2, reduced, level );
        ASSERT_TRUE( 0 == level.sourceCards );
        settings.foliage = CMeshSimplifySettings::FOLIAGE_ON;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, opaque, settings, source.GetTriangleCount() / 2, reduced, level ) && 1000 == level.sourceCards );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: degenerate, broken and empty meshes are left alone or reduced without harm" )
    try
    {
        CAssetScene scene;
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        CAssetMesh mesh, reduced;
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        mesh.subMeshes.resize( 2 );
        MakeSquare( mesh.subMeshes[ 0 ], 4 );
        mesh.subMeshes[ 0 ].uvSets[ 0 ].pop_back();
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        ASSERT_TRUE( 32 == level.triangles && 32 == reduced.GetTriangleCount() );
        mesh.subMeshes[ 0 ].uvSets[ 0 ].push_back( 1.0f );
        mesh.subMeshes[ 0 ].positions[ 0 ] = (Float32) sqrt( -1.0 );
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        // all vertices at one place
        mesh.subMeshes[ 0 ].positions.assign( mesh.subMeshes[ 0 ].positions.size(), 2.0f );
        CMeshSimplifier::Simplify( scene, mesh, settings, 4, reduced, level );
        ASSERT_TRUE( level.triangles <= 32 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the levels of the settings are stated for the cooker, with or without a reduction; levels of the asset stay" )
    try
    {
        CAssetScene scene;
        scene.name = "ball";
        scene.meshes.resize( 1 );
        scene.meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( scene.meshes[ 0 ].subMeshes[ 0 ], 64, 32, 0, 32 );
        const UInt32 node = scene.AddNode( "ball" );
        scene.nodes[ node ].mesh = 0;
        CAssetScene untouched( scene );

        CORE::CDataNode settings;
        CConversionReport report;
        CSimplifyMeshesPostProcessor postProcessor;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"triangles\":2000,\"levels\":[1000,250]}", settings ) );
        ASSERT_TRUE( postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report ) );
        const Float32 triangles = (Float32) scene.meshes[ 0 ].GetTriangleCount();
        ASSERT_TRUE( triangles <= 2100.0f && 1 == scene.lodGroups.size() && 0 == scene.nodes[ node ].lodGroup );
        ASSERT_TRUE( 1 == scene.lodGroups[ 0 ].levels.size() && 2 == scene.lodGroups[ 0 ].generated.size() && scene.lodGroups[ 0 ].autoScreenSize );
        ASSERT_TRUE( Near( scene.lodGroups[ 0 ].generated[ 0 ].percentTriangles * triangles, 1000.0f, 1.0f ) );
        ASSERT_TRUE( Near( scene.lodGroups[ 0 ].generated[ 1 ].percentTriangles * triangles, 250.0f, 1.0f ) && 2 == scene.lodGroups[ 0 ].generated[ 1 ].lodIndex );

        // levels alone; one that the mesh is under already is not made
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[100000,250]}", settings ) );
        scene = untouched;
        ASSERT_TRUE( postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report ) );
        ASSERT_TRUE( untouched.meshes[ 0 ].GetTriangleCount() == scene.meshes[ 0 ].GetTriangleCount() && 1 == scene.lodGroups[ 0 ].generated.size() );

        // the asset has levels
        scene = untouched;
        scene.lodGroups.resize( 1 );
        scene.lodGroups[ 0 ].AddLevel( node, 0.5f );
        scene.lodGroups[ 0 ].AddLevel( node, 0.1f );
        ASSERT_TRUE( postProcessor.Process( scene, settings, report ) && 2 == scene.lodGroups[ 0 ].levels.size() && scene.lodGroups[ 0 ].generated.empty() );

        // the screen heights of the levels
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[1000,250],\"screenSizes\":[0.2,0.05]}", settings ) );
        scene = untouched;
        ASSERT_TRUE( postProcessor.Process( scene, settings, report ) && 2 == scene.lodGroups[ 0 ].generated.size() );
        ASSERT_TRUE( Near( scene.lodGroups[ 0 ].generated[ 0 ].screenRelativeHeight, 0.2f, 0.0001f ) && Near( scene.lodGroups[ 0 ].generated[ 1 ].screenRelativeHeight, 0.05f, 0.0001f ) );
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[1000,250],\"screenSizes\":[0.05,0.2]}", settings ) );
        scene = untouched;
        ASSERT_FALSE( postProcessor.Process( scene, settings, report ) );

        // levels that do not get smaller are refused
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[250,250]}", settings ) );
        scene = untouched;
        ASSERT_FALSE( postProcessor.Process( scene, settings, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: the post-processor shares the triangles of an asset, leaves cloths alone and refuses wrong settings" )
    try
    {
        CAssetScene scene;
        scene.meshes.resize( 3 );
        for ( UInt32 m=0; m<3; ++m )
        {
            scene.meshes[ m ].name = "mesh" + CORE::UInt32ToString( m );
            scene.meshes[ m ].subMeshes.resize( 1 );
            MakeBall( scene.meshes[ m ].subMeshes[ 0 ], 32, 16, 0, 16 );
        }
        CAssetCloth cloth;
        cloth.mesh = 2;
        scene.cloths.push_back( cloth );
        const UInt32 triangles = scene.meshes[ 0 ].GetTriangleCount();

        CSimplifyMeshesPostProcessor processor;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( processor.IsActiveFor( scene, settings ) );
        CORE::CString problem;
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify", "600", settings, problem ) && processor.IsActiveFor( scene, settings ) );
        CConversionReport report;
        report.SelectAsset( "asset" );
        ASSERT_TRUE( processor.Process( scene, settings, report ) );
        ASSERT_TRUE( triangles == scene.meshes[ 2 ].GetTriangleCount() );
        ASSERT_TRUE( scene.meshes[ 0 ].GetTriangleCount() <= 212 && scene.meshes[ 0 ].GetTriangleCount() > 100 && scene.meshes[ 1 ].GetTriangleCount() <= 212 );

        CORE::CDataNode options( "options", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify", "25%", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-error", "0.01", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "foliage=off", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "lockBorders=true", options, problem ) );
        CMeshSimplifySettings read;
        ASSERT_TRUE( read.Deserialize( options, problem ) && fabsf( read.ratio - 0.25f ) < 0.0001f && fabsf( read.maxDeviation - 0.01f ) < 0.0001f );
        ASSERT_TRUE( read.lockBorders && CMeshSimplifySettings::FOLIAGE_OFF == read.foliage && 250 == read.GetTargetTriangles( 1000, 5000 ) );
        static const char* const bad[ 7 ][ 2 ] = { { "simplify", "0" }, { "simplify", "150%" }, { "simplify", "lots" }, { "simplify-error", "2" }, { "simplify-set", "nothing" }, { "simplify-set", "colour=red" }, { "simplify-set", "foliage=maybe" } };
        for ( UInt32 b=0; b<7; ++b )
        {
            CORE::CDataNode refused( "refused", GUCEF_DATATYPE_OBJECT );
            problem.Clear();
            ASSERT_FALSE( CSimplifyMeshesPostProcessor::ReadOption( bad[ b ][ 0 ], bad[ b ][ 1 ], refused, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        CORE::CDataNode wrong( "wrong", GUCEF_DATATYPE_OBJECT );
        wrong.SetAttribute( "ratio", "7" );
        ASSERT_TRUE( processor.IsActiveFor( scene, wrong ) );
        ASSERT_FALSE( processor.Process( scene, wrong, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the pixel error and the weights of the levels reach the levels only, and are written only when they are given" )
    try
    {
        CAssetScene source;
        source.name = "ball";
        source.meshes.resize( 1 );
        source.meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( source.meshes[ 0 ].subMeshes[ 0 ], 64, 32, 0, 32 );
        source.nodes[ source.AddNode( "ball" ) ].mesh = 0;

        static const char* const texts[ 2 ] = { "{\"triangles\":2000,\"levels\":[1000,250]}",
            "{\"triangles\":2000,\"levels\":[1000,250],\"pixelError\":1.5,\"levelWeights\":{\"normalWeight\":2,\"uvWeight\":0}}" };
        CAssetScene scenes[ 2 ];
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CDataNode settings;
            CConversionReport report;
            CSimplifyMeshesPostProcessor postProcessor;
            scenes[ r ] = source;
            ASSERT_TRUE( CCanonicalJson::Parse( texts[ r ], settings ) && postProcessor.Process( scenes[ r ], settings, report ) );
            ASSERT_TRUE( 1 == scenes[ r ].lodGroups.size() && 2 == scenes[ r ].lodGroups[ 0 ].generated.size() );
        }
        // the mesh itself is the same
        const CAssetSubMesh& plain = scenes[ 0 ].meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh& weighed = scenes[ 1 ].meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( plain.positions == weighed.positions && plain.normals == weighed.normals && plain.uvSets[ 0 ] == weighed.uvSets[ 0 ] && plain.indices == weighed.indices );

        for ( UInt32 l=0; l<2; ++l )
        {
            const CAssetLodGroup::SGeneratedLevel& without = scenes[ 0 ].lodGroups[ 0 ].generated[ l ];
            const CAssetLodGroup::SGeneratedLevel& with = scenes[ 1 ].lodGroups[ 0 ].generated[ l ];
            ASSERT_TRUE( 8.0f == without.pixelError && without.weights.IsEmpty() );
            ASSERT_TRUE( 1.5f == with.pixelError && 2.0f == with.weights.GetWeight( CMeshSimplifyWeights::WEIGHT_NORMAL ) && 0.0f == with.weights.GetWeight( CMeshSimplifyWeights::WEIGHT_UV ) );
            ASSERT_FALSE( with.weights.IsGiven( CMeshSimplifyWeights::WEIGHT_SKIN ) );
        }
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CDataNode written( "group", GUCEF_DATATYPE_OBJECT );
            scenes[ r ].lodGroups[ 0 ].SerializeSettings( written );
            const CORE::CString text = CCanonicalJson::ToJson( written );
            ASSERT_TRUE( ( 1 == r ) == ( text.HasSubstr( "weights" ) >= 0 ) );
            CORE::CDataNode parsed;
            ASSERT_TRUE( CCanonicalJson::Parse( text, parsed ) );
            CAssetLodGroup read;
            read.DeserializeSettings( parsed );
            ASSERT_TRUE( 2 == read.generated.size() );
            if ( 2 == read.generated.size() )
                ASSERT_TRUE( read.generated[ 1 ].weights == scenes[ r ].lodGroups[ 0 ].generated[ 1 ].weights && read.generated[ 1 ].pixelError == scenes[ r ].lodGroups[ 0 ].generated[ 1 ].pixelError );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the pixel error and the weights of the levels are read over what is there, and wrong ones are refused" )
    try
    {
        CORE::CString problem;
        CMeshSimplifySettings settings;
        ASSERT_TRUE( 8.0f == settings.pixelError && settings.levelWeights.IsEmpty() );
        CORE::CDataNode first, second;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"pixelError\":2,\"levelWeights\":{\"normalWeight\":1}}", first ) && settings.Deserialize( first, problem ) );
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levelWeights\":{\"skinWeight\":3}}", second ) && settings.Deserialize( second, problem ) );
        ASSERT_TRUE( 2.0f == settings.pixelError && 1.0f == settings.levelWeights.GetWeight( CMeshSimplifyWeights::WEIGHT_NORMAL ) && 3.0f == settings.levelWeights.GetWeight( CMeshSimplifyWeights::WEIGHT_SKIN ) );
        CORE::CDataNode written( "settings", GUCEF_DATATYPE_OBJECT );
        settings.Serialize( written );
        CMeshSimplifySettings read;
        ASSERT_TRUE( read.Deserialize( written, problem ) && read.pixelError == settings.pixelError && read.levelWeights == settings.levelWeights );

        CMeshSimplifySettings applied;
        settings.levelWeights.ApplyTo( applied );
        ASSERT_TRUE( 1.0f == applied.normalWeight && 3.0f == applied.skinWeight && read.uvWeight == applied.uvWeight && read.colourWeight == applied.colourWeight && read.morphWeight == applied.morphWeight );

        static const char* const wrong[] = { "{\"pixelError\":0}", "{\"pixelError\":101}", "{\"pixelError\":\"small\"}", "{\"levelWeights\":2}",
            "{\"levelWeights\":{\"normalWeight\":-1}}", "{\"levelWeights\":{\"normalWeight\":101}}", "{\"levelWeights\":{\"normal\":1}}" };
        for ( size_t w=0; w<sizeof( wrong ) / sizeof( wrong[ 0 ] ); ++w )
        {
            CORE::CDataNode node;
            CMeshSimplifySettings refused;
            problem.Clear();
            ASSERT_TRUE( CCanonicalJson::Parse( wrong[ w ], node ) );
            ASSERT_FALSE( refused.Deserialize( node, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 8.0f == refused.pixelError && refused.levelWeights.IsEmpty() );
        }
        CORE::CDataNode options( "options", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "pixelError=2", options, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: a mesh that is reduced keeps its source for a transfer of its surface, and only for that" )
    try
    {
        CAssetScene source;
        source.meshes.resize( 2 );
        source.meshes[ 0 ].name = "ball";
        source.meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( source.meshes[ 0 ].subMeshes[ 0 ], 32, 16, 0, 16 );
        source.meshes[ 1 ].name = "square";
        source.meshes[ 1 ].subMeshes.resize( 1 );
        MakeSquare( source.meshes[ 1 ].subMeshes[ 0 ], 2 );
        CORE::CDataNode settings;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"ratio\":0.5,\"minTriangles\":100}", settings ) );

        static const char* const rules[ 4 ] = { "{}", "{\"TransferSurface\":{\"method\":\"leave\"}}", "{\"TransferSurface\":{}}", "{\"TransferSurface\":{\"method\":\"newLayout\"}}" };
        CAssetScene reduced[ 4 ];
        for ( UInt32 r=0; r<4; ++r )
        {
            reduced[ r ] = source;
            CConversionReport report;
            CSimplifyMeshesPostProcessor processor;
            ASSERT_TRUE( CCanonicalJson::Parse( rules[ r ], reduced[ r ].settings ) );
            ASSERT_TRUE( processor.Process( reduced[ r ], settings, report ) );
            ASSERT_TRUE( reduced[ r ].meshes[ 0 ].GetTriangleCount() < source.meshes[ 0 ].GetTriangleCount() );
            // without a transfer the view does not count
            if ( r < 2 )
                ASSERT_TRUE( reduced[ r ].meshes[ 0 ].subMeshes[ 0 ].positions == reduced[ 0 ].meshes[ 0 ].subMeshes[ 0 ].positions && reduced[ r ].meshes[ 0 ].subMeshes[ 0 ].indices == reduced[ 0 ].meshes[ 0 ].subMeshes[ 0 ].indices );
            ASSERT_TRUE( ( r > 1 ? 1u : 0u ) == reduced[ r ].surfaceTransferSource.GetCount() );
        }
        // the ball as it was, also when it is reduced again; the square was not reduced
        CConversionReport report;
        CSimplifyMeshesPostProcessor again;
        const UInt32 once = reduced[ 2 ].meshes[ 0 ].GetTriangleCount();
        ASSERT_TRUE( again.Process( reduced[ 2 ], settings, report ) && reduced[ 2 ].meshes[ 0 ].GetTriangleCount() < once );
        const CAssetMesh* const kept = reduced[ 2 ].surfaceTransferSource.FindMesh( 0 );
        ASSERT_TRUE( GUCEF_NULL != kept && GUCEF_NULL == reduced[ 2 ].surfaceTransferSource.FindMesh( 1 ) );
        if ( GUCEF_NULL != kept )
            ASSERT_TRUE( kept->subMeshes[ 0 ].positions == source.meshes[ 0 ].subMeshes[ 0 ].positions && kept->subMeshes[ 0 ].indices == source.meshes[ 0 ].subMeshes[ 0 ].indices );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: in a conversion the source meshes are gone behind the transfer of the surface, a transfer that keeps the textures changes nothing, and one that bakes writes its pictures and the comparison" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        CSourceSpy* const spy = GUCEF_NEW CSourceSpy();
        const TAssetPostProcessorPtr spyPtr( spy );
        ASSERT_TRUE( plugins.RegisterPostProcessor( spyPtr ) );
        static const char* const names[ 3 ] = { "sourcegone", "sourcekept", "sourcebaked" };
        static const char* const transfers[ 3 ] = { "", ", \"TransferSurface\": { \"method\": \"keep\", \"seenFrom\": { \"removeHidden\": false, \"keepOutlines\": false } }", ", \"TransferSurface\": { \"method\": \"newLayout\", \"textureSize\": 64 }" };
        CORE::CString intermediates[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
        {
            const CORE::CString name = names[ r ];
            const CORE::CString manifest = WriteStandardPack( name, "\"rules\": { \"SimplifyMeshes\": { \"ratio\": 0.25 }" + CORE::CString( transfers[ r ] ) +
                " }, \"postProcessors\": { \"stub\": [ \"SourceSpy\" ] }" );
            WriteWorkFile( name + "/src/props/sheet.stub", "{ \"nodes\": [ { \"name\": \"Sheet\", \"mesh\": true, \"grid\": 40, \"material\": 0 } ], \"materials\": [ { \"name\": \"SheetMaterial\", \"baseColor\": \"rock.png\" } ] }" );
            spy->sourceTriangles = 0;
            CConversionReport report;
            CAssetPipeline pipeline;
            CAssetPackManifest pack;
            ASSERT_TRUE( pack.Load( manifest ) && pipeline.RunPack( pack, CAssetPipelineOptions(), report ) );
            ASSERT_TRUE( 0 == spy->sourceTriangles );
            intermediates[ r ] = ReadVfsText( "work/" + name + "/intermediate/props/sheet.gltf" );
        }
        ASSERT_TRUE( !intermediates[ 0 ].IsNULLOrEmpty() && intermediates[ 0 ] == intermediates[ 1 ] );
        ASSERT_TRUE( !intermediates[ 2 ].IsNULLOrEmpty() && intermediates[ 0 ] != intermediates[ 2 ] );
        ASSERT_FALSE( ReadVfsText( "work/sourcebaked/intermediate/embedded/props/sheet/surface0_comparison.json" ).IsNULLOrEmpty() );
        ASSERT_TRUE( ReadVfsText( "work/sourcekept/intermediate/embedded/props/sheet/surface0_comparison.json" ).IsNULLOrEmpty() );
        plugins.UnregisterPostProcessor( "SourceSpy" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
