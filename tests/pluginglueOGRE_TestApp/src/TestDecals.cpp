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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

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
#include <stdexcept>

#include "OgreArchiveManager.h"
#include "OgreDataStream.h"
#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"
#include "OgreMeshSerializer.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreScriptCompiler.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#include "TestSupport.h"
#include "TestDecals.h"
#include "TestRenderScene.h"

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

    GUCEF_TESTFW_TESTCASE( "Decal objects: the classes before use, geometry from the clipper, the fade multiplier and a material that does not exist" )
        try
        {
            PLUGINGLUE::OGRE::CMeshTriangleCache cache;
            ASSERT_TRUE( 0 == cache.GetCachedMeshCount() );
            const PLUGINGLUE::OGRE::CMeshTriangleCache::TSubMeshVector* submeshes = GUCEF_NULL;
            CORE::CString problem;
            ASSERT_FALSE( cache.GetTriangles( "", "", submeshes, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );

            PLUGINGLUE::OGRE::CDecalObject decal( "decalWithoutGeometry" );
            ASSERT_TRUE( 0 == decal.GetTriangleCount() );
            ASSERT_TRUE( decal.getMovableType() == "GucefDecal" );
            decal.SetFade( 2.0f );
            ASSERT_TRUE( 1.0f == decal.GetFade() );
            decal.SetFade( -1.0f );
            ASSERT_TRUE( 0.0f == decal.GetFade() );

            PLUGINGLUE::OGRE::CDecalBuilder builder;
            ASSERT_TRUE( 0 == builder.GetDecalObjectCount() );
            ASSERT_TRUE( GUCEF_NULL == builder.GetDecalObject( 0 ) );
            ASSERT_FALSE( builder.BuildFromSceneNodes( GUCEF_NULL, GUCEF_NULL, "", GUCEF_NULL, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const DecalGroup = "pluginglueOGRE_TestApp/Decals";
const char* const DecalLocation = "pluginglueOGRE_TestApp_DecalMemory";
const char* const ReceiverMesh = "pluginglueOGRE_TestApp_DecalReceiver.mesh";
const char* const ReceiverMaterial = "pluginglueOGRE_TestApp/Decals/Receiver";
const Float32 ReceiverSize = 4.0f;
const Float32 ReceiverGrey = 0.3f;
const Float64 DecalPixelTolerance = 4.0e-3;

/*-------------------------------------------------------------------------*/

/**
 *  Serialises a mesh of a square of ReceiverSize metres in the plane z = 0 facing +z with the vertex colour ReceiverGrey
 *  and ReceiverMaterial into 'meshFile'; the decals take their receivers from mesh files
 */
bool
WriteReceiverMesh( Ogre::SceneManager* sceneManager, CORE::CDynamicBuffer& meshFile )
{GUCEF_TRACE;

    Ogre::ManualObject* square = sceneManager->createManualObject();
    square->begin( ReceiverMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, DecalGroup );
    const Float32 h = 0.5f * ReceiverSize;
    const Float32 corners[ 4 ][ 2 ] = { { -h, -h }, { h, -h }, { h, h }, { -h, h } };
    for ( UInt32 c=0; c<4; ++c )
    {
        square->position( corners[ c ][ 0 ], corners[ c ][ 1 ], 0.0f );
        square->normal( 0.0f, 0.0f, 1.0f );
        square->colour( ReceiverGrey, ReceiverGrey, ReceiverGrey, 1.0f );
        square->textureCoord( corners[ c ][ 0 ] / ReceiverSize + 0.5f, 0.5f - corners[ c ][ 1 ] / ReceiverSize );
    }
    square->quad( 0, 1, 2, 3 );
    square->end();
    Ogre::MeshPtr mesh = square->convertToMesh( "pluginglueOGRE_TestApp/Decals/ReceiverSource", RenderTestGroup );
    Ogre::MemoryDataStream* memory = OGRE_NEW Ogre::MemoryDataStream( 64 * 1024, true, false );
    Ogre::DataStreamPtr stream( memory );
    Ogre::MeshSerializer serializer;
    serializer.exportMesh( mesh.get(), stream );
    const size_t size = stream->tell();
    meshFile.CopyFrom( (UInt32) size, memory->getPtr() );
    Ogre::MeshManager::getSingleton().remove( mesh->getName(), mesh->getGroup() );
    sceneManager->destroyManualObject( square );
    return size > 0;
}

/*-------------------------------------------------------------------------*/

/** A scene definition with relative units and no tonemapping: the scene texture holds the colours as drawn */
MATERIAL::CSceneLookDefinition
PlainLook( void )
{GUCEF_TRACE;

    MATERIAL::CSceneLookDefinition definition;
    definition.lightingUnits = "relative";
    definition.look.overrides = MATERIAL::CLookSettings::OVERRIDE_TONEMAP;
    definition.look.tonemapper = MATERIAL::CLookSettings::TONEMAPPER_NONE;
    return definition;
}

/*-------------------------------------------------------------------------*/

/** An unlit decal material: a texture or, with an empty texture name, the colour 'colour' */
void
MakeDecalMaterial( const char* name, const char* texture, const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, DecalGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setDiffuse( colour[ 0 ], colour[ 1 ], colour[ 2 ], 1.0f );
    if ( GUCEF_NULL != texture && '\0' != *texture )
    {
        Ogre::TextureUnitState* unit = pass->createTextureUnitState( texture );
        unit->setTextureFiltering( Ogre::TFO_BILINEAR );
        unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    }
}

/*-------------------------------------------------------------------------*/

/** A decal node with the user data of a cooked scene */
Ogre::SceneNode*
AddDecalNode( Ogre::SceneManager* sceneManager, const Ogre::Vector3& position, Float32 degreesAboutZ, const char* material,
              const char* size, Float32 sortOrder, Float32 opacity, const char* fade )
{GUCEF_TRACE;

    Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode( position, Ogre::Quaternion( Ogre::Degree( degreesAboutZ ), Ogre::Vector3::UNIT_Z ) );
    Ogre::UserObjectBindings& bindings = node->getUserObjectBindings();
    bindings.setUserAny( "decalMaterial", Ogre::Any( Ogre::String( material ) ) );
    bindings.setUserAny( "decalSize", Ogre::Any( Ogre::String( size ) ) );
    bindings.setUserAny( "decalSortOrder", Ogre::Any( (Ogre::Real) sortOrder ) );
    bindings.setUserAny( "decalOpacity", Ogre::Any( (Ogre::Real) opacity ) );
    if ( GUCEF_NULL != fade )
        bindings.setUserAny( "decalFade", Ogre::Any( Ogre::String( fade ) ) );
    return node;
}

/*-------------------------------------------------------------------------*/

/** A receiver entity of the receiver mesh centred at ( x, y, 0 ) */
Ogre::SceneNode*
AddReceiver( Ogre::SceneManager* sceneManager, Float32 x, Float32 y, bool receivesDecals )
{GUCEF_TRACE;

    static UInt32 counter = 0;
    Ogre::Entity* entity = sceneManager->createEntity( "pluginglueOGRE_TestApp/Decals/Receiver" + CORE::ToString( ++counter ), ReceiverMesh, DecalGroup );
    Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( x, y, 0.0f ) );
    node->attachObject( entity );
    if ( !receivesDecals )
        node->getUserObjectBindings().setUserAny( "receivesDecals", Ogre::Any( false ) );
    return node;
}

/*-------------------------------------------------------------------------*/

/**
 *  The decal texture coordinate of the points of the plane z = 0 by CDecalClipper: the box of a decal node at 'position'
 *  turned by 'degreesAboutZ' of 'sizeX' x 'sizeY' x 1 clips a large square; the coordinate is affine over the plane, so
 *  u = coefficients[ 0 ] x + [ 1 ] y + [ 2 ], v = [ 3 ] x + [ 4 ] y + [ 5 ] from three corners of the output
 */
bool
ClipperUvPlane( const Ogre::Vector3& position, Float32 degreesAboutZ, Float32 sizeX, Float32 sizeY, Float64 coefficients[ 6 ] )
{GUCEF_TRACE;

    const Ogre::Quaternion orientation( Ogre::Degree( degreesAboutZ ), Ogre::Vector3::UNIT_Z );
    const Ogre::Vector3 right = orientation * Ogre::Vector3::UNIT_X;
    const Ogre::Vector3 up = orientation * Ogre::Vector3::UNIT_Y;
    const Ogre::Vector3 forward = orientation * Ogre::Vector3::NEGATIVE_UNIT_Z;
    TClipper::SDecalBox box;
    for ( UInt32 i=0; i<3; ++i )
    {
        box.centre[ i ] = position[ i ];
        box.right[ i ] = right[ i ];
        box.up[ i ] = up[ i ];
        box.forward[ i ] = forward[ i ];
    }
    box.size[ 0 ] = sizeX;
    box.size[ 1 ] = sizeY;
    box.size[ 2 ] = 1.0f;

    TClipper::TVertexVector vertices, outVertices;
    TClipper::TIndexVector indices, outIndices;
    MakeQuad( -20.0f, -20.0f, 20.0f, 20.0f, 0.0f, vertices, indices );
    for ( size_t v=0; v<vertices.size(); ++v )
        vertices[ v ].normal[ 2 ] = 1.0f;
    CORE::CString problem;
    if ( !TClipper::Clip( box, vertices, indices, outVertices, outIndices, problem ) || outIndices.size() < 3 )
        return false;

    const Float32* a = outVertices[ outIndices[ 0 ] ].position;
    const Float32* b = outVertices[ outIndices[ 1 ] ].position;
    const Float32* c = outVertices[ outIndices[ 2 ] ].position;
    const Float64 determinant = ( (Float64) b[ 0 ] - a[ 0 ] ) * ( (Float64) c[ 1 ] - a[ 1 ] ) - ( (Float64) c[ 0 ] - a[ 0 ] ) * ( (Float64) b[ 1 ] - a[ 1 ] );
    if ( ::fabs( determinant ) < 1.0e-9 )
        return false;
    for ( UInt32 k=0; k<2; ++k )
    {
        const Float64 fa = outVertices[ outIndices[ 0 ] ].decalUv[ k ];
        const Float64 fb = outVertices[ outIndices[ 1 ] ].decalUv[ k ];
        const Float64 fc = outVertices[ outIndices[ 2 ] ].decalUv[ k ];
        const Float64 gx = ( ( fb - fa ) * ( c[ 1 ] - a[ 1 ] ) - ( fc - fa ) * ( b[ 1 ] - a[ 1 ] ) ) / determinant;
        const Float64 gy = ( ( fc - fa ) * ( b[ 0 ] - a[ 0 ] ) - ( fb - fa ) * ( c[ 0 ] - a[ 0 ] ) ) / determinant;
        coefficients[ k * 3 + 0 ] = gx;
        coefficients[ k * 3 + 1 ] = gy;
        coefficients[ k * 3 + 2 ] = fa - gx * a[ 0 ] - gy * a[ 1 ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Where the ray of a pixel meets the plane z = 0, the camera at ( 0, 0, 5 ) looking along -z */
Ogre::Vector3
PlanePoint( const CLookTestScene& scene, UInt32 x, UInt32 y )
{GUCEF_TRACE;

    const Ogre::Vector3 ray = scene.PixelRay( x, y );
    return Ogre::Vector3( 0.0f, 0.0f, 5.0f ) + ray * ( 5.0f / -ray.z );
}

/*-------------------------------------------------------------------------*/

/** The decal texture: red is u and green v at the texel centres, blue 0.25 */
Ogre::TexturePtr
MakeUvTexture( const char* name )
{GUCEF_TRACE;

    const UInt32 size = 64;
    GUCEF::vector< Float32 > texels( size * size * 4 );
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            Float32* t = &texels[ ( y * size + x ) * 4 ];
            t[ 0 ] = ( x + 0.5f ) / size;
            t[ 1 ] = ( y + 0.5f ) / size;
            t[ 2 ] = 0.25f;
            t[ 3 ] = 1.0f;
        }
    }
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, DecalGroup, Ogre::TEX_TYPE_2D, size, size, 0, Ogre::PF_FLOAT32_RGBA );
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( size, size, 1, Ogre::PF_FLOAT32_RGBA, &texels[ 0 ] ) );
    return texture;
}

/*-------------------------------------------------------------------------*/

/** The scene colour of a plane point, found through the pixel whose ray meets the plane nearest to it in either row order */
void
PixelAt( const CLookTestScene& scene, UInt32 flip, Float32 px, Float32 py, Float64 rgb[ 3 ] )
{GUCEF_TRACE;

    UInt32 bestX = 0, bestY = 0;
    Float32 bestDistance = 1.0e9f;
    for ( UInt32 y=0; y<RenderTargetSize; ++y )
    {
        for ( UInt32 x=0; x<RenderTargetSize; ++x )
        {
            const Ogre::Vector3 p = PlanePoint( scene, x, 0 == flip ? y : RenderTargetSize - 1 - y );
            const Float32 distance = ( p.x - px ) * ( p.x - px ) + ( p.y - py ) * ( p.y - py );
            if ( distance < bestDistance )
            {
                bestDistance = distance;
                bestX = x;
                bestY = y;
            }
        }
    }
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = scene.Hdr( bestX, bestY, c );
}

/*-------------------------------------------------------------------------*/

/**
 *  The receiver colour as the scene holds it, at a plane point without a decal: the look converts the vertex colour
 *  ReceiverGrey to its linear value; grey and darker than ReceiverGrey
 */
bool
ReceiverBase( const CLookTestScene& scene, Float32 px, Float32 py, Float64& base )
{GUCEF_TRACE;

    Float64 rgb[ 3 ];
    PixelAt( scene, 0, px, py, rgb );
    base = rgb[ 1 ];
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: the receiver in the scene: " << rgb[ 0 ] << " " << rgb[ 1 ] << " " << rgb[ 2 ] );
    return rgb[ 1 ] > 0.02 && rgb[ 1 ] <= ReceiverGrey + 0.002 && ::fabs( rgb[ 0 ] - rgb[ 1 ] ) < 0.002 && ::fabs( rgb[ 2 ] - rgb[ 1 ] ) < 0.002;
}

/*-------------------------------------------------------------------------*/

void
TestDecalProjection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Decal render: the pixels of a turned decal on a mesh receiver hold the decal texture at the texture coordinates of CDecalClipper, the receiver outside of it" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Decals/Projection" );
            const char* textureName = "pluginglueOGRE_TestApp/Decals/UvTexture";
            const char* material = "pluginglueOGRE_TestApp/Decals/Pattern";
            Ogre::TexturePtr texture = MakeUvTexture( textureName );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            MakeDecalMaterial( material, textureName, white );
            AddReceiver( scene.sceneManager, 0.0f, 0.0f, true );
            AddReceiver( scene.sceneManager, 0.0f, ReceiverSize, true );
            const Ogre::Vector3 position( 0.4f, 0.6f, 0.0f );
            Ogre::SceneNode* decalNode = AddDecalNode( scene.sceneManager, position, 20.0f, material, "3 2.5 1", 0.0f, 1.0f, GUCEF_NULL );

            PLUGINGLUE::OGRE::CDecalBuilder builder;
            CORE::CString problem;
            ASSERT_TRUE( builder.BuildFromSceneNodes( scene.sceneManager, scene.sceneManager->getRootSceneNode(), DecalGroup, GUCEF_NULL, problem ) );
            ASSERT_TRUE( 1 == builder.GetDecalObjectCount() );
            PLUGINGLUE::OGRE::CDecalObject* decal = builder.GetDecalObject( 0 );
            ASSERT_TRUE( GUCEF_NULL != decal && decal->getParentSceneNode() == decalNode );
            if ( GUCEF_NULL == decal )
                throw std::runtime_error( "no decal object" );
            ASSERT_TRUE( decal->GetTriangleCount() > 0 );
            ASSERT_TRUE( Ogre::RENDER_QUEUE_MAIN + 1 == decal->getRenderQueueGroup() );

            PLUGINGLUE::OGRE::CSceneLook look;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, PlainLook(), RenderTestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );

            // the receivers cover x -2..2 and y -2..6 of the plane, the background (black) is around them
            Float64 receiver = 0.0;
            ASSERT_TRUE( ReceiverBase( scene, -1.7f, -1.7f, receiver ) );
            Float64 uvPlane[ 6 ];
            ASSERT_TRUE( ClipperUvPlane( position, 20.0f, 3.0f, 2.5f, uvPlane ) );
            const Float64 margin = 0.03;
            Float64 largest[ 2 ] = { 0.0, 0.0 };
            UInt32 decalPixels[ 2 ] = { 0, 0 };
            UInt32 receiverPixels[ 2 ] = { 0, 0 };
            for ( UInt32 flip=0; flip<2; ++flip )
            {
                for ( UInt32 y=0; y<RenderTargetSize; ++y )
                {
                    for ( UInt32 x=0; x<RenderTargetSize; ++x )
                    {
                        const Ogre::Vector3 p = PlanePoint( scene, x, 0 == flip ? y : RenderTargetSize - 1 - y );
                        const Float64 u = uvPlane[ 0 ] * p.x + uvPlane[ 1 ] * p.y + uvPlane[ 2 ];
                        const Float64 v = uvPlane[ 3 ] * p.x + uvPlane[ 4 ] * p.y + uvPlane[ 5 ];
                        Float64 expected[ 3 ];
                        const Float32 receiverEdge = std::min( 2.0f - ::fabs( p.x ), p.y + 2.0f );
                        if ( ::fabs( receiverEdge ) < 0.06f )
                            continue;
                        if ( receiverEdge < 0.0f )
                        {
                            expected[ 0 ] = expected[ 1 ] = expected[ 2 ] = 0.0;
                        }
                        else
                        if ( u > margin && u < 1.0 - margin && v > margin && v < 1.0 - margin )
                        {
                            expected[ 0 ] = u; expected[ 1 ] = v; expected[ 2 ] = 0.25;
                            ++decalPixels[ flip ];
                        }
                        else
                        if ( u < -margin || u > 1.0 + margin || v < -margin || v > 1.0 + margin )
                        {
                            expected[ 0 ] = expected[ 1 ] = expected[ 2 ] = receiver;
                            ++receiverPixels[ flip ];
                        }
                        else
                            continue;
                        for ( UInt32 c=0; c<3; ++c )
                            largest[ flip ] = std::max( largest[ flip ], ::fabs( scene.Hdr( x, y, c ) - expected[ c ] ) );
                    }
                }
            }
            const UInt32 best = largest[ 0 ] <= largest[ 1 ] ? 0 : 1;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: projection: " << decalPixels[ best ] << " decal pixels, " << receiverPixels[ best ]
                << " receiver pixels, largest difference to the CDecalClipper coordinates " << largest[ best ] << " (rows " << ( 0 == best ? "as read" : "mirrored" )
                << ", the other order " << largest[ 1 - best ] << ")" );
            ASSERT_TRUE( decalPixels[ best ] > 200 && receiverPixels[ best ] > 800 );
            ASSERT_TRUE( 0 == best );
            ASSERT_TRUE( largest[ best ] < DecalPixelTolerance );

            look.Destroy();
            builder.Clear();
            ASSERT_FALSE( decal == GUCEF_NULL );
            ASSERT_TRUE( 0 == decalNode->numAttachedObjects() );
            Ogre::MaterialManager::getSingleton().remove( material, DecalGroup );
            Ogre::TextureManager::getSingleton().remove( texture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Decal tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The unlit material of a decal that draws the emissive colour 'colour' and the opacity 'opacity' of a graph of the domain decal */
bool
MakeDecalGraphMaterial( const char* name, const char* blend, const char* passLines, const Float32 colour[ 3 ], Float32 opacity )
{GUCEF_TRACE;

    MATERIAL::CMaterialGraph graph;
    graph.domain = "decal";
    graph.shadingModel = "unlit";
    graph.blend = blend;
    graph.outputs[ "emissive" ] = graph.AddConstant( colour, 3 );
    graph.outputs[ "opacity" ] = graph.AddConstant( &opacity, 1 );
    CORE::CString problem;
    PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name );
    if ( !library.Add( name, graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: the graph " << name << " is refused: " << problem );
        return false;
    }
    const Ogre::String script = Ogre::String( "material " ) + name + "\n{\n technique\n {\n  pass\n  {\n   " + passLines + "\n   depth_write off\n   depth_func less_equal\n   depth_bias 1 1\n"
                                "   rtshader_system\n   {\n    gucef_transform graph \"" + name + "\"\n    gucef_material_graph \"" + name + "\"\n    gucef_lighting unlit\n   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, DecalGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestDecalGraphs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Decal render: material graphs of the domain decal in the blends translucent, additive, modulate and alphaComposite give the colour of the blend with the opacity of the decal, and a factor on the receiver has no exposure and fades to 1 in fog" )
        try
        {
            enum { BLEND_COUNT = 4 };
            const char* const blends[ BLEND_COUNT ] = { "translucent", "additive", "modulate", "alphaComposite" };
            const char* const passes[ BLEND_COUNT ] = { "scene_blend alpha_blend", "scene_blend src_alpha one", "scene_blend modulate", "scene_blend one one_minus_src_alpha" };
            const char* const names[ BLEND_COUNT ] = { "pluginglueOGRE_TestApp/Decals/GraphTranslucent", "pluginglueOGRE_TestApp/Decals/GraphAdditive",
                                                       "pluginglueOGRE_TestApp/Decals/GraphModulate", "pluginglueOGRE_TestApp/Decals/GraphComposite" };
            const Float32 colour[ 3 ] = { 0.8f, 0.4f, 0.1f };
            const Float32 graphOpacity = 0.75f, decalOpacity = 0.6f;
            CLookTestScene scene( "pluginglueOGRE_TestApp/Decals/Graphs" );
            AddReceiver( scene.sceneManager, 0.0f, 0.0f, true );
            for ( UInt32 b=0; b<BLEND_COUNT; ++b )
            {
                ASSERT_TRUE( MakeDecalGraphMaterial( names[ b ], blends[ b ], passes[ b ], colour, graphOpacity ) );
                AddDecalNode( scene.sceneManager, Ogre::Vector3( 0 == b % 2 ? -0.9f : 0.9f, b < 2 ? -0.9f : 0.9f, 0.0f ), 0.0f, names[ b ], "1.2 1.2 1", 0.0f, decalOpacity, GUCEF_NULL );
            }
            PLUGINGLUE::OGRE::CDecalBuilder builder;
            CORE::CString problem;
            ASSERT_TRUE( builder.BuildFromSceneNodes( scene.sceneManager, scene.sceneManager->getRootSceneNode(), DecalGroup, GUCEF_NULL, problem ) );
            ASSERT_TRUE( BLEND_COUNT == builder.GetDecalObjectCount() );

            // the exposure of the look is not 1, so that a factor that is exposed shows
            MATERIAL::CSceneLookDefinition definition = PlainLook();
            definition.lightingUnits = "physical";
            definition.look.overrides |= MATERIAL::CLookSettings::OVERRIDE_EXPOSURE;
            definition.look.exposureMode = MATERIAL::CLookSettings::EXPOSUREMODE_FIXED;
            definition.look.exposureEv100 = 1.0f;
            PLUGINGLUE::OGRE::CSceneLook look;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, definition, RenderTestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );

            const Float64 exposure = PLUGINGLUE::OGRE::CExposureSubRenderState::GetSharedExposure();
            Float64 receiver[ 3 ];
            PixelAt( scene, 0, 0.0f, 0.0f, receiver );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: graphs: the exposure " << exposure << ", the receiver " << receiver[ 0 ] );
            ASSERT_TRUE( ::fabs( exposure - 1.0 ) > 0.2 && receiver[ 0 ] > 0.005 );
            const Float64 fade = CORE::UInt32( decalOpacity * 255.0f + 0.5f ) / 255.0;
            for ( UInt32 b=0; b<BLEND_COUNT; ++b )
            {
                Float64 rgb[ 3 ];
                PixelAt( scene, 0, 0 == b % 2 ? -0.9f : 0.9f, b < 2 ? -0.9f : 0.9f, rgb );
                Float64 largest = 0.0;
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 light = colour[ c ] * exposure, opacity = graphOpacity * fade;
                    const Float64 expected = 0 == b ? light * opacity + receiver[ c ] * ( 1.0 - opacity ) :
                                             ( 1 == b ? light * opacity + receiver[ c ] :
                                             ( 2 == b ? receiver[ c ] * ( 1.0 + ( colour[ c ] - 1.0 ) * fade ) : light * fade + receiver[ c ] * ( 1.0 - opacity ) ) );
                    largest = std::max( largest, ::fabs( rgb[ c ] - expected ) );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: graphs: " << blends[ b ] << ": " << rgb[ 0 ] << " " << rgb[ 1 ] << " " << rgb[ 2 ] << ", the largest difference " << largest );
                ASSERT_TRUE( largest < DecalPixelTolerance );
            }
            look.Destroy();

            // fog of a constant density: the receiver has its fog, the factor goes towards 1 with the transmittance
            definition.fog.mode = MATERIAL::CSceneLookDefinition::FOGMODE_EXP;
            definition.fog.density = 0.14f;
            definition.fog.heightFalloff = 0.0f;
            definition.fog.start = 0.0f;
            definition.fog.maxOpacity = 1.0f;
            definition.fog.colour[ 0 ] = definition.fog.colour[ 1 ] = definition.fog.colour[ 2 ] = 0.5f;
            PLUGINGLUE::OGRE::CSceneLook fogLook;
            ASSERT_TRUE( fogLook.Create( scene.sceneManager, scene.viewport, definition, RenderTestGroup, problem ) );
            scene.Draw( &fogLook );
            scene.Draw( &fogLook );
            Float64 fogged[ 3 ], rgb[ 3 ];
            // as far from the camera as the decal, between the decals
            PixelAt( scene, 0, 1.2728f, 0.0f, fogged );
            PixelAt( scene, 0, -0.9f, 0.9f, rgb );
            const Float64 transmittance = ::exp( -0.14 * ::sqrt( 25.0 + 1.62 ) );
            ASSERT_TRUE( fogged[ 0 ] > receiver[ 0 ] * 1.2 );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 expected = fogged[ c ] * ( 1.0 + ( colour[ c ] - 1.0 ) * fade * transmittance );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: graphs: modulate in fog: " << rgb[ c ] << ", expected " << expected << " on the receiver " << fogged[ c ] );
                ASSERT_TRUE( ::fabs( rgb[ c ] - expected ) < DecalPixelTolerance );
            }
            fogLook.Destroy();
            builder.Clear();
            for ( UInt32 b=0; b<BLEND_COUNT; ++b )
            {
                Ogre::MaterialManager::getSingleton().remove( names[ b ], DecalGroup );
                PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Remove( names[ b ] );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Decal tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDecalOrderFadeAndReceivers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Decal render: the higher sort order on top, the opacity and the draw distance fade blend over the receiver, SetFade(), no decal on a receiver with receivesDecals false" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Decals/Order" );
            const char* redName = "pluginglueOGRE_TestApp/Decals/Red";
            const char* greenName = "pluginglueOGRE_TestApp/Decals/Green";
            const char* blueName = "pluginglueOGRE_TestApp/Decals/Blue";
            const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f };
            const Float32 green[ 3 ] = { 0.0f, 1.0f, 0.0f };
            const Float32 blue[ 3 ] = { 0.0f, 0.0f, 1.0f };
            MakeDecalMaterial( redName, "", red );
            MakeDecalMaterial( greenName, "", green );
            MakeDecalMaterial( blueName, "", blue );
            AddReceiver( scene.sceneManager, -2.0f, 0.0f, true );
            AddReceiver( scene.sceneManager, 2.0f, 0.0f, false );

            // red over [-2,0] x [-0.5,1.5], sort order 5; green under it over [-2,0] x [-1.5,0.5], sort order 1, half opaque and faded by distance
            AddDecalNode( scene.sceneManager, Ogre::Vector3( -1.0f, 0.5f, 0.0f ), 0.0f, redName, "2 2 1", 5.0f, 1.0f, GUCEF_NULL );
            AddDecalNode( scene.sceneManager, Ogre::Vector3( -1.0f, -0.5f, 0.0f ), 0.0f, greenName, "2 2 1", 1.0f, 0.5f, "0 0 0 10 0.2" );
            // blue on the receiver that takes no decals
            AddDecalNode( scene.sceneManager, Ogre::Vector3( 2.0f, 0.0f, 0.0f ), 0.0f, blueName, "2 2 1", 9.0f, 1.0f, GUCEF_NULL );

            PLUGINGLUE::OGRE::CDecalBuilder builder;
            CORE::CString problem;
            ASSERT_TRUE( builder.BuildFromSceneNodes( scene.sceneManager, scene.sceneManager->getRootSceneNode(), DecalGroup, GUCEF_NULL, problem ) );
            ASSERT_TRUE( 2 == builder.GetDecalObjectCount() );
            PLUGINGLUE::OGRE::CDecalObject* redDecal = GUCEF_NULL;
            PLUGINGLUE::OGRE::CDecalObject* greenDecal = GUCEF_NULL;
            for ( UInt32 d=0; d<builder.GetDecalObjectCount(); ++d )
            {
                PLUGINGLUE::OGRE::CDecalObject* decal = builder.GetDecalObject( d );
                if ( GUCEF_NULL == decal || GUCEF_NULL == decal->getParentSceneNode() )
                    continue;
                if ( decal->getParentSceneNode()->getPosition().y > 0.0f )
                    redDecal = decal;
                else
                    greenDecal = decal;
            }
            ASSERT_TRUE( GUCEF_NULL != redDecal && GUCEF_NULL != greenDecal );
            if ( GUCEF_NULL == redDecal || GUCEF_NULL == greenDecal )
                throw std::runtime_error( "no decal objects" );

            PLUGINGLUE::OGRE::CSceneLook look;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, PlainLook(), RenderTestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );

            // the draw distance fade: from 10 x 0.2 metres to 0 at 10 metres, by the distance of the camera to the centre of the bounds
            const Float32 distance = (Float32) Ogre::Vector3( 0.0f, 0.0f, 5.0f ).distance( greenDecal->getWorldBoundingBox( true ).getCenter() );
            const Float64 distanceFade = ( 10.0 - distance ) / ( 10.0 - 2.0 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: the draw distance fade at " << distance << " m: " << greenDecal->GetAppliedFade() << ", expected " << distanceFade );
            ASSERT_TRUE( ::fabs( greenDecal->GetAppliedFade() - distanceFade ) < 0.02 );
            ASSERT_TRUE( 1.0f == redDecal->GetAppliedFade() );

            Float64 receiver = 0.0;
            ASSERT_TRUE( ReceiverBase( scene, -1.0f, -1.9f, receiver ) );

            // the green alpha as stored in 8 bits
            const Float64 greenAlpha = ::floor( 0.5 * greenDecal->GetAppliedFade() * 255.0 + 0.5 ) / 255.0;
            Float64 largest[ 2 ] = { 0.0, 0.0 };
            for ( UInt32 flip=0; flip<2; ++flip )
            {
                Float64 rgb[ 3 ];
                const Float32 points[ 5 ][ 2 ] = { { -1.0f, 1.0f }, { -1.0f, 0.0f }, { -1.0f, -1.0f }, { -1.0f, -1.9f }, { 2.0f, 0.0f } };
                const Float64 g = receiver;
                const Float64 expected[ 5 ][ 3 ] = { { 1.0, 0.0, 0.0 },                                                                     // red only
                                                     { 1.0, 0.0, 0.0 },                                                                     // red over green
                                                     { g * ( 1.0 - greenAlpha ), greenAlpha + g * ( 1.0 - greenAlpha ), g * ( 1.0 - greenAlpha ) },  // green over the receiver
                                                     { g, g, g },                                                                           // no decal
                                                     { g, g, g } };                                                                         // receivesDecals false
                for ( UInt32 p=0; p<5; ++p )
                {
                    PixelAt( scene, flip, points[ p ][ 0 ], points[ p ][ 1 ], rgb );
                    for ( UInt32 c=0; c<3; ++c )
                        largest[ flip ] = std::max( largest[ flip ], ::fabs( rgb[ c ] - expected[ p ][ c ] ) );
                }
            }
            const UInt32 best = largest[ 0 ] <= largest[ 1 ] ? 0 : 1;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Decal tests: order, opacity and fade: largest difference " << largest[ best ] << " (the other row order " << largest[ 1 - best ] << ")" );
            ASSERT_TRUE( largest[ best ] < DecalPixelTolerance );
            ASSERT_TRUE( 0 == best );

            // SetFade( 0 ) takes the red decal away: green over the receiver where they overlap
            redDecal->SetFade( 0.0f );
            scene.Draw( &look );
            Float64 rgb[ 3 ];
            PixelAt( scene, best, -1.0f, 0.0f, rgb );
            const Float64 g = receiver;
            ASSERT_TRUE( ::fabs( rgb[ 0 ] - g * ( 1.0 - greenAlpha ) ) < DecalPixelTolerance );
            ASSERT_TRUE( ::fabs( rgb[ 1 ] - ( greenAlpha + g * ( 1.0 - greenAlpha ) ) ) < DecalPixelTolerance );
            PixelAt( scene, best, -1.0f, 1.0f, rgb );
            ASSERT_TRUE( ::fabs( rgb[ 0 ] - g ) < DecalPixelTolerance && ::fabs( rgb[ 1 ] - g ) < DecalPixelTolerance );

            look.Destroy();
            builder.Clear();
            Ogre::MaterialManager::getSingleton().remove( redName, DecalGroup );
            Ogre::MaterialManager::getSingleton().remove( greenName, DecalGroup );
            Ogre::MaterialManager::getSingleton().remove( blueName, DecalGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Decal tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformDecalRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.DecalRender" );

    bool isSetUp = false;
    GUCEF_TESTFW_TESTCASE( "Decal render: the receiver mesh file in a memory archive of its resource group" )
        try
        {
            // the mesh file is served from memory (COgreIOAccessArchive of OgrePlugin_GucefVFS)
            Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
            ASSERT_TRUE( archives.hasArchiveFactory( "GucefIOAccess" ) );
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            groups.createResourceGroup( DecalGroup );
            MakeVertexColourMaterial( ReceiverMaterial, DecalGroup );
            Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
            CORE::CDynamicBuffer meshFile;
            const bool written = WriteReceiverMesh( sceneManager, meshFile );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
            ASSERT_TRUE( written );
            Ogre::Archive* archive = archives.load( DecalLocation, "GucefIOAccess", true );
            PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* memory = PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
            ASSERT_TRUE( GUCEF_NULL != memory );
            CORE::CDynamicBuffer* buffer = GUCEF_NEW CORE::CDynamicBuffer( meshFile );
            ASSERT_TRUE( memory->AddResource( ReceiverMesh, CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( buffer, true ) ) ) );
            groups.addResourceLocation( DecalLocation, "GucefIOAccess", DecalGroup, true );
            groups.initialiseResourceGroup( DecalGroup );
            ASSERT_TRUE( groups.resourceExists( DecalGroup, ReceiverMesh ) );
            isSetUp = true;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Decal tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( isSetUp )
    {
        TestDecalProjection();
        TestDecalGraphs();
        TestDecalOrderFadeAndReceivers();
    }

    try
    {
        if ( Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( DecalGroup ) )
            Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( DecalGroup );
        Ogre::ArchiveManager::getSingleton().unload( DecalLocation );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Decal tests: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/
