/*
 *  pluginglueOGRE_TestApp: Tests of the decals: clipping, the decal object and the decal builder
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#include "pluginglueOGRE_CDecalClipper.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#include "pluginglueOGRE_CMeshTriangleCache.h"
#define GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#include "pluginglueOGRE_CDecalObject.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#include "pluginglueOGRE_CDecalBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H ? */

#include <math.h>

#include "TestSupport.h"
#include "TestDecals.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CDecalClipper TClipper;

bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return ::fabs( a - b ) <= tolerance;
}

TClipper::SVertex
MakeVertex( Float32 x, Float32 y, Float32 z, Float32 u = 0.0f, Float32 v = 0.0f )
{
    TClipper::SVertex vertex;
    vertex.position[ 0 ] = x; vertex.position[ 1 ] = y; vertex.position[ 2 ] = z;
    vertex.uv0[ 0 ] = u; vertex.uv0[ 1 ] = v;
    return vertex;
}

/** A square receiver of two triangles in the plane z = 'z' spanning [x0,x1] x [y0,y1], facing +z; the receiver uv runs from 0 to 1 over it */
void
MakeQuad( Float32 x0, Float32 y0, Float32 x1, Float32 y1, Float32 z, TClipper::TVertexVector& vertices, TClipper::TIndexVector& indices )
{
    vertices.clear();
    indices.clear();
    vertices.push_back( MakeVertex( x0, y0, z, 0.0f, 0.0f ) );
    vertices.push_back( MakeVertex( x1, y0, z, 1.0f, 0.0f ) );
    vertices.push_back( MakeVertex( x1, y1, z, 1.0f, 1.0f ) );
    vertices.push_back( MakeVertex( x0, y1, z, 0.0f, 1.0f ) );
    const UInt32 order[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    for ( UInt32 i=0; i<6; ++i )
        indices.push_back( order[ i ] );
}

/** A unit box at the origin that projects along -z with u along +x and v along -y: the setup of the brief */
TClipper::SDecalBox
MakeBox( Float32 size )
{
    TClipper::SDecalBox box;
    box.forward[ 2 ] = -1.0f;
    box.size[ 0 ] = box.size[ 1 ] = box.size[ 2 ] = size;
    return box;
}

Float64
TriangleArea( const TClipper::TVertexVector& vertices, const TClipper::TIndexVector& indices )
{
    Float64 area = 0.0;
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        const Float32* a = vertices[ indices[ t ] ].position;
        const Float32* b = vertices[ indices[ t + 1 ] ].position;
        const Float32* c = vertices[ indices[ t + 2 ] ].position;
        const Float64 e1[ 3 ] = { (Float64) b[ 0 ] - a[ 0 ], (Float64) b[ 1 ] - a[ 1 ], (Float64) b[ 2 ] - a[ 2 ] };
        const Float64 e2[ 3 ] = { (Float64) c[ 0 ] - a[ 0 ], (Float64) c[ 1 ] - a[ 1 ], (Float64) c[ 2 ] - a[ 2 ] };
        const Float64 x = e1[ 1 ] * e2[ 2 ] - e1[ 2 ] * e2[ 1 ];
        const Float64 y = e1[ 2 ] * e2[ 0 ] - e1[ 0 ] * e2[ 2 ];
        const Float64 z = e1[ 0 ] * e2[ 1 ] - e1[ 1 ] * e2[ 0 ];
        area += 0.5 * ::sqrt( x * x + y * y + z * z );
    }
    return area;
}

}

void
PerformDecalTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.Decals" );

    GUCEF_TESTFW_TESTCASE( "Decal clipper: a receiver quad across a unit box gives two triangles of 6 vertices with the corner texture coordinates" )
        try
        {
            TClipper::TVertexVector vertices, outVertices;
            TClipper::TIndexVector indices, outIndices;
            CORE::CString problem;
            MakeQuad( -2.0f, -2.0f, 2.0f, 2.0f, 0.0f, vertices, indices );

            const TClipper::SDecalBox box = MakeBox( 1.0f );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( 6 == outVertices.size() );
            ASSERT_TRUE( 6 == outIndices.size() );
            ASSERT_TRUE( Near( TriangleArea( outVertices, outIndices ), 1.0, 1.0e-5 ) );

            // the corners of the box carry the corner texture coordinates: +y is v 0, +x is u 1
            bool corners[ 4 ] = { false, false, false, false };
            for ( size_t i=0; i<outVertices.size(); ++i )
            {
                const TClipper::SVertex& vertex = outVertices[ i ];
                const bool right = vertex.position[ 0 ] > 0.0f;
                const bool top = vertex.position[ 1 ] > 0.0f;
                ASSERT_TRUE( Near( ::fabs( vertex.position[ 0 ] ), 0.5, 1.0e-5 ) && Near( ::fabs( vertex.position[ 1 ] ), 0.5, 1.0e-5 ) );
                ASSERT_TRUE( Near( vertex.decalUv[ 0 ], right ? 1.0 : 0.0, 1.0e-5 ) );
                ASSERT_TRUE( Near( vertex.decalUv[ 1 ], top ? 0.0 : 1.0, 1.0e-5 ) );
                ASSERT_TRUE( Near( vertex.position[ 2 ], 0.0, 1.0e-6 ) );
                ASSERT_TRUE( 1.0f == vertex.alpha );
                // the receiver texture coordinates are interpolated: the quad spans 4 m
                ASSERT_TRUE( Near( vertex.uv0[ 0 ], ( vertex.position[ 0 ] + 2.0 ) / 4.0, 1.0e-5 ) );
                ASSERT_TRUE( Near( vertex.uv0[ 1 ], ( vertex.position[ 1 ] + 2.0 ) / 4.0, 1.0e-5 ) );
                ASSERT_TRUE( Near( vertex.normal[ 2 ], 1.0, 1.0e-6 ) );
                corners[ ( right ? 1 : 0 ) + ( top ? 2 : 0 ) ] = true;
            }
            ASSERT_TRUE( corners[ 0 ] && corners[ 1 ] && corners[ 2 ] && corners[ 3 ] );

            // the same through uv scale and offset, and the opacity in the alpha
            TClipper::SDecalBox scaled = box;
            scaled.uvScale[ 0 ] = 2.0f; scaled.uvScale[ 1 ] = 3.0f; scaled.uvOffset[ 0 ] = 0.25f; scaled.uvOffset[ 1 ] = -0.5f;
            scaled.opacity = 0.4f;
            outVertices.clear(); outIndices.clear();
            ASSERT_TRUE( TClipper::Clip( scaled, vertices, indices, outVertices, outIndices, problem ) );
            for ( size_t i=0; i<outVertices.size(); ++i )
            {
                const Float64 u = outVertices[ i ].position[ 0 ] > 0.0f ? 1.0 : 0.0;
                const Float64 v = outVertices[ i ].position[ 1 ] > 0.0f ? 0.0 : 1.0;
                ASSERT_TRUE( Near( outVertices[ i ].decalUv[ 0 ], u * 2.0 + 0.25, 1.0e-5 ) && Near( outVertices[ i ].decalUv[ 1 ], v * 3.0 - 0.5, 1.0e-5 ) );
                ASSERT_TRUE( Near( outVertices[ i ].alpha, 0.4, 1.0e-6 ) );
            }

            // the output is appended to what is there
            const size_t before = outVertices.size();
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( before + 6 == outVertices.size() && 12 == outIndices.size() && outIndices[ 6 ] >= before );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal clipper: triangles outside the box give nothing, a receiver across one face is clipped to an exact area" )
        try
        {
            TClipper::TVertexVector vertices, outVertices;
            TClipper::TIndexVector indices, outIndices;
            CORE::CString problem;
            const TClipper::SDecalBox box = MakeBox( 1.0f );

            // outside in the plane, above and below
            MakeQuad( 3.0f, 3.0f, 5.0f, 5.0f, 0.0f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( outVertices.empty() && outIndices.empty() );
            MakeQuad( -2.0f, -2.0f, 2.0f, 2.0f, 0.75f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( outVertices.empty() );
            MakeQuad( -2.0f, -2.0f, 2.0f, 2.0f, -0.75f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( outVertices.empty() );

            // a receiver that covers the right half of the box: 0.5 square metres
            MakeQuad( 0.0f, -3.0f, 3.0f, 3.0f, 0.0f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( Near( TriangleArea( outVertices, outIndices ), 0.5, 1.0e-5 ) );
            for ( size_t i=0; i<outVertices.size(); ++i )
            {
                ASSERT_TRUE( outVertices[ i ].position[ 0 ] >= -1.0e-6f && outVertices[ i ].position[ 0 ] <= 0.5f + 1.0e-6f );
                ASSERT_TRUE( outVertices[ i ].decalUv[ 0 ] >= 0.5f - 1.0e-5f && outVertices[ i ].decalUv[ 0 ] <= 1.0f + 1.0e-5f );
            }

            // a quad that sticks out of the corner: a quarter of the box, 0.25
            outVertices.clear(); outIndices.clear();
            MakeQuad( 0.0f, 0.0f, 3.0f, 3.0f, 0.0f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( Near( TriangleArea( outVertices, outIndices ), 0.25, 1.0e-5 ) );

            // a vertical wall through the box: a quad in the plane x = 0.25, 1 x 1 inside of the box
            outVertices.clear(); outIndices.clear();
            TClipper::TVertexVector wall;
            TClipper::TIndexVector wallIndices;
            wall.push_back( MakeVertex( 0.25f, -3.0f, -3.0f ) ); wall.push_back( MakeVertex( 0.25f, 3.0f, -3.0f ) );
            wall.push_back( MakeVertex( 0.25f, 3.0f, 3.0f ) ); wall.push_back( MakeVertex( 0.25f, -3.0f, 3.0f ) );
            for ( UInt32 i=0; i<4; ++i )
            {
                wall[ i ].normal[ 0 ] = 1.0f; wall[ i ].normal[ 1 ] = 0.0f; wall[ i ].normal[ 2 ] = 0.0f;
            }
            const UInt32 wallOrder[ 6 ] = { 0, 1, 2, 0, 2, 3 };
            for ( UInt32 i=0; i<6; ++i )
                wallIndices.push_back( wallOrder[ i ] );
            ASSERT_TRUE( TClipper::Clip( box, wall, wallIndices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( Near( TriangleArea( outVertices, outIndices ), 1.0, 1.0e-5 ) );

            // a triangle without area and a list that is no list of triangles
            outVertices.clear(); outIndices.clear();
            TClipper::TVertexVector flat;
            TClipper::TIndexVector flatIndices;
            flat.push_back( MakeVertex( 0.0f, 0.0f, 0.0f ) ); flat.push_back( MakeVertex( 0.1f, 0.0f, 0.0f ) ); flat.push_back( MakeVertex( 0.2f, 0.0f, 0.0f ) );
            flatIndices.push_back( 0 ); flatIndices.push_back( 1 ); flatIndices.push_back( 2 );
            ASSERT_TRUE( TClipper::Clip( box, flat, flatIndices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( outVertices.empty() );
            flatIndices.push_back( 0 );
            ASSERT_FALSE( TClipper::Clip( box, flat, flatIndices, outVertices, outIndices, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            flatIndices.clear();
            flatIndices.push_back( 0 ); flatIndices.push_back( 1 ); flatIndices.push_back( 7 );
            ASSERT_FALSE( TClipper::Clip( box, flat, flatIndices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( TClipper::Clip( box, flat, TClipper::TIndexVector(), outVertices, outIndices, problem ) );    // an empty list is a success

            // a box without size
            TClipper::SDecalBox flatBox = box;
            flatBox.size[ 1 ] = 0.0f;
            ASSERT_FALSE( TClipper::Clip( flatBox, vertices, indices, outVertices, outIndices, problem ) );
            flatBox = box;
            flatBox.forward[ 2 ] = 0.0f;
            ASSERT_FALSE( TClipper::Clip( flatBox, vertices, indices, outVertices, outIndices, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal clipper: the box position and orientation, the angle fade of the triangle" )
        try
        {
            TClipper::TVertexVector vertices, outVertices;
            TClipper::TIndexVector indices, outIndices;
            CORE::CString problem;

            // the same unit box moved to (10, 20, 30): the receiver at that height
            TClipper::SDecalBox moved = MakeBox( 1.0f );
            moved.centre[ 0 ] = 10.0f; moved.centre[ 1 ] = 20.0f; moved.centre[ 2 ] = 30.0f;
            MakeQuad( 8.0f, 18.0f, 12.0f, 22.0f, 30.0f, vertices, indices );
            ASSERT_TRUE( TClipper::Clip( moved, vertices, indices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( 6 == outVertices.size() && Near( TriangleArea( outVertices, outIndices ), 1.0, 1.0e-4 ) );
            ASSERT_TRUE( Near( outVertices[ 0 ].decalUv[ 0 ], 0.0, 1.0e-4 ) || Near( outVertices[ 0 ].decalUv[ 0 ], 1.0, 1.0e-4 ) );

            // a box turned a quarter about the up axis: its right axis is the world -z and its forward axis the world +x; a wall at x = 0 faces it
            TClipper::SDecalBox turned = MakeBox( 2.0f );
            turned.right[ 0 ] = 0.0f; turned.right[ 2 ] = -1.0f;
            turned.forward[ 0 ] = 1.0f; turned.forward[ 2 ] = 0.0f;
            TClipper::TVertexVector wall;
            TClipper::TIndexVector wallIndices;
            wall.push_back( MakeVertex( 0.0f, -3.0f, -3.0f ) ); wall.push_back( MakeVertex( 0.0f, -3.0f, 3.0f ) );
            wall.push_back( MakeVertex( 0.0f, 3.0f, 3.0f ) ); wall.push_back( MakeVertex( 0.0f, 3.0f, -3.0f ) );
            for ( UInt32 i=0; i<4; ++i )
            {
                wall[ i ].normal[ 0 ] = -1.0f; wall[ i ].normal[ 1 ] = 0.0f; wall[ i ].normal[ 2 ] = 0.0f;
            }
            const UInt32 order[ 6 ] = { 0, 1, 2, 0, 2, 3 };
            for ( UInt32 i=0; i<6; ++i )
                wallIndices.push_back( order[ i ] );
            outVertices.clear(); outIndices.clear();
            ASSERT_TRUE( TClipper::Clip( turned, wall, wallIndices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( Near( TriangleArea( outVertices, outIndices ), 4.0, 1.0e-4 ) );
            for ( size_t i=0; i<outVertices.size(); ++i )
            {
                // u along -z, v down along -y
                ASSERT_TRUE( Near( outVertices[ i ].decalUv[ 0 ], 0.5 - outVertices[ i ].position[ 2 ] / 2.0, 1.0e-4 ) );
                ASSERT_TRUE( Near( outVertices[ i ].decalUv[ 1 ], 0.5 - outVertices[ i ].position[ 1 ] / 2.0, 1.0e-4 ) );
            }

            // the angle fade: 1 up to the start, 0 from the end, linear between
            ASSERT_TRUE( Near( TClipper::AngleFade( 1.0f, 30.0f, 60.0f ), 1.0, 1.0e-6 ) );
            ASSERT_TRUE( Near( TClipper::AngleFade( ::cosf( 0.785398163f ), 30.0f, 60.0f ), 0.5, 1.0e-4 ) );    // 45 degrees
            ASSERT_TRUE( Near( TClipper::AngleFade( ::cosf( 0.523598776f ) + 1.0e-6f, 30.0f, 60.0f ), 1.0, 1.0e-4 ) );
            ASSERT_TRUE( 0.0f == TClipper::AngleFade( ::cosf( 1.2f ), 30.0f, 60.0f ) );                          // 68.8 degrees
            ASSERT_TRUE( 1.0f == TClipper::AngleFade( -1.0f, 180.0f, 180.0f ) );                                 // 180: no fade, even for a face turned away
            ASSERT_TRUE( 1.0f == TClipper::AngleFade( 0.0f, 180.0f, 180.0f ) );
            ASSERT_TRUE( 1.0f == TClipper::AngleFade( 0.0f, 90.0f, 90.0f ) && 0.0f == TClipper::AngleFade( -0.1f, 90.0f, 90.0f ) );

            // a face of 45 degrees to the projection: a quad tilted about the x axis; the receiver alpha is the fade times the opacity
            TClipper::TVertexVector tilted;
            TClipper::TIndexVector tiltedIndices;
            const Float32 s = 0.70710678f;
            tilted.push_back( MakeVertex( -2.0f, -2.0f * s, -2.0f * s ) ); tilted.push_back( MakeVertex( 2.0f, -2.0f * s, -2.0f * s ) );
            tilted.push_back( MakeVertex( 2.0f, 2.0f * s, 2.0f * s ) ); tilted.push_back( MakeVertex( -2.0f, 2.0f * s, 2.0f * s ) );
            for ( UInt32 i=0; i<4; ++i )
            {
                tilted[ i ].normal[ 0 ] = 0.0f; tilted[ i ].normal[ 1 ] = -s; tilted[ i ].normal[ 2 ] = s;
            }
            for ( UInt32 i=0; i<6; ++i )
                tiltedIndices.push_back( order[ i ] );
            TClipper::SDecalBox fading = MakeBox( 1.0f );
            fading.startAngleFade = 30.0f; fading.endAngleFade = 60.0f; fading.opacity = 0.8f;
            outVertices.clear(); outIndices.clear();
            ASSERT_TRUE( TClipper::Clip( fading, tilted, tiltedIndices, outVertices, outIndices, problem ) );
            ASSERT_FALSE( outVertices.empty() );
            for ( size_t i=0; i<outVertices.size(); ++i )
                ASSERT_TRUE( Near( outVertices[ i ].alpha, 0.5 * 0.8, 1.0e-3 ) );
            // beyond the end angle the triangle is dropped
            fading.startAngleFade = 10.0f; fading.endAngleFade = 40.0f;
            outVertices.clear(); outIndices.clear();
            ASSERT_TRUE( TClipper::Clip( fading, tilted, tiltedIndices, outVertices, outIndices, problem ) );
            ASSERT_TRUE( outVertices.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WS21f placeholder: the decal classes exist; the tests of the sub work package WS21f replace this case" )
        try
        {
            PLUGINGLUE::OGRE::CDecalClipper::SDecalBox box;
            ASSERT_TRUE( 1.0f == box.opacity );

            PLUGINGLUE::OGRE::CMeshTriangleCache cache;
            ASSERT_TRUE( 0 == cache.GetCachedMeshCount() );

            PLUGINGLUE::OGRE::CDecalObject decal( "placeholderDecal" );
            ASSERT_TRUE( 0 == decal.GetTriangleCount() );
            ASSERT_TRUE( decal.getMovableType() == "GucefDecal" );

            PLUGINGLUE::OGRE::CDecalBuilder builder;
            ASSERT_TRUE( 0 == builder.GetDecalObjectCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
