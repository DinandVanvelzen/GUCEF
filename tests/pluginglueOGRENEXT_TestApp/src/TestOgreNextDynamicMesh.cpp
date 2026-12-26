/*
 *  pluginglueOGRENEXT_TestApp: tests of the meshes that change while they are drawn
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
#include <OgreCamera.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreQuaternion.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpu.h>
#include <Vao/OgreVaoManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#include "pluginglueOGRENEXT_COgreNextDynamicMesh.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#include "pluginglueOGRENEXT_COgreNextDynamicMeshData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRegionTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H
#include "pluginglueOGRENEXT_COgreNextUploadQueue.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextDynamicMesh.h"
#include "TestOgreNextMaterialScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

#define END_OF_RENDERER_TESTCASE \
        catch ( const Ogre::Exception& e ) \
        { \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Dynamic mesh tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE; \
        } \
        catch ( ... ) \
        { \
            ERRORHERE; \
        } \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextDynamicMesh          TMesh;
typedef PLUGINGLUE::OGRENEXT::COgreNextDynamicMeshData      TData;
typedef PLUGINGLUE::OGRENEXT::COgreNextRegionTexture        TRegion;
typedef PLUGINGLUE::OGRENEXT::COgreNextUploadQueue          TQueue;
typedef Ogre::Vector3                                       TVector;

const char* const RedDatablock = "DynamicMeshRed";
const char* const GreenDatablock = "DynamicMeshGreen";

/*-------------------------------------------------------------------------*/

/** Adds a grid of cells x cells squares in the plane z = 'depth' that faces +Z to a level of a part */
void
AddGrid( TData& data, UInt32 part, UInt32 level, UInt32 cells, Float32 size, Float32 depth, Float32 centreX = 0.0f )
{GUCEF_TRACE;

    const Float32 normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
    const UInt8 values[ 4 ] = { 255, 255, 255, 128 };
    const UInt32 base = (UInt32) data.GetVertices( part ).size();
    const UInt32 side = cells + 1;
    for ( UInt32 y=0; y<side; ++y )
        for ( UInt32 x=0; x<side; ++x )
        {
            const Float32 position[ 3 ] = { centreX + ( (Float32) x / cells - 0.5f ) * size, ( (Float32) y / cells - 0.5f ) * size, depth };
            data.AddVertex( part, position, normal, values );
        }
    for ( UInt32 y=0; y<cells; ++y )
        for ( UInt32 x=0; x<cells; ++x )
        {
            const UInt32 corner = base + y * side + x;
            data.AddTriangle( part, level, corner, corner + 1, corner + side + 1 );
            data.AddTriangle( part, level, corner, corner + side + 1, corner + side );
        }
}

/*-------------------------------------------------------------------------*/

/** A material that shows its light as it is */
Ogre::HlmsPbsDatablock*
MakeShining( const char* name, const TVector& colour )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( name, TVector::ZERO );
    datablock->setSpecular( TVector::ZERO );
    datablock->setEmissive( colour );
    return datablock;
}

/*-------------------------------------------------------------------------*/

Float64
GetMilliseconds( UInt64 start )
{GUCEF_TRACE;

    return (Float64) ( MT::PrecisionTickCount() - start ) * 1000.0 / (Float64) MT::PrecisionTimerResolution();
}

/*-------------------------------------------------------------------------*/

void
TestMeshData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Dynamic mesh: the arrays keep the normals, the offsets, the levels and the bounds, tell a wrong index, and are filled again without an allocation" )
        try
        {
            // the x axis of the quaternion is the normal, for all directions
            Float32 worst = 1.0f;
            for ( Int32 z=-4; z<=4; ++z )
                for ( Int32 y=-4; y<=4; ++y )
                    for ( Int32 x=-4; x<=4; ++x )
                    {
                        if ( 0 == x && 0 == y && 0 == z )
                            continue;
                        const Float32 normal[ 3 ] = { (Float32) x, (Float32) y, (Float32) z };
                        Int16 frame[ 4 ];
                        TData::PackNormal( normal, frame );
                        // x, y, z, w; the sign of w is that of the mirrored tangents
                        const Ogre::Quaternion turn( frame[ 3 ] / 32767.0f, frame[ 0 ] / 32767.0f, frame[ 1 ] / 32767.0f, frame[ 2 ] / 32767.0f );
                        ASSERT_TRUE( frame[ 3 ] > 0 && fabsf( turn.Norm() - 1.0f ) < 1.0e-3f );
                        worst = std::min( worst, turn.xAxis().normalisedCopy().dotProduct( TVector( (Ogre::Real) x, (Ogre::Real) y, (Ogre::Real) z ).normalisedCopy() ) );
                    }
            ASSERT_TRUE( worst > 0.99999f );

            TData data;
            data.Clear( 2, 2 );
            AddGrid( data, 0, 0, 2, 2.0f, 1.0f );
            AddGrid( data, 1, 1, 1, 4.0f, -3.0f );
            ASSERT_TRUE( data.IsValid() && 2 == data.GetPartCount() && 2 == data.GetLevelCount() );
            ASSERT_TRUE( 9 == data.GetVertices( 0 ).size() && 24 == data.GetIndices( 0, 0 ).size() && data.GetIndices( 0, 1 ).empty() && 6 == data.GetIndices( 1, 1 ).size() );
            Float32 lowest[ 3 ], highest[ 3 ];
            ASSERT_TRUE( data.GetBounds( lowest, highest ) && -2.0f == lowest[ 0 ] && 2.0f == highest[ 1 ] && -3.0f == lowest[ 2 ] && 1.0f == highest[ 2 ] );
            const Float32 offset[ 3 ] = { 0.0f, 0.0f, 5.0f };
            data.SetOffsets( 0, 3, offset, 1 );
            ASSERT_TRUE( 27 == data.GetOffsets( 0 ).size() && 0.0f == data.GetOffsets( 0 )[ 0 ] && 5.0f == data.GetOffsets( 0 )[ 11 ] && data.GetOffsets( 1 ).empty() );
            ASSERT_TRUE( data.GetBounds( lowest, highest ) && 6.0f == highest[ 2 ] );
            data.AddTriangle( 0, 0, 0, 1, 9 );
            ASSERT_FALSE( data.IsValid() );
            data.SetTag( 77 );

            TData other;
            other.Swap( data );
            ASSERT_TRUE( 77 == other.GetTag() && 9 == other.GetVertices( 0 ).size() && 0 == data.GetTag() );

            data.Clear( 1, 1 );
            AddGrid( data, 0, 0, 32, 2.0f, 0.0f );
            data.Clear( 1, 1 );
            StartCountingAllocations();
            AddGrid( data, 0, 0, 32, 2.0f, 0.0f );
            const UInt32 allocations = (UInt32) StopCountingAllocations();
            ASSERT_TRUE( 0 == allocations && data.IsValid() && !data.GetBounds( lowest, highest ) == false );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Region texture: the half precision numbers" )
        try
        {
            ASSERT_TRUE( 0x3C00 == TRegion::ToHalf( 1.0f ) && 0xC000 == TRegion::ToHalf( -2.0f ) && 0 == TRegion::ToHalf( 0.0f ) && 0x3555 == TRegion::ToHalf( 0.333251953125f ) && 0x7BFF == TRegion::ToHalf( 65504.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestMeshSwap( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Dynamic mesh: a new mesh is sent in pieces beside the one that is drawn and replaces it at once, with a material for each part" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* red = MakeShining( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) );
                Ogre::HlmsPbsDatablock* green = MakeShining( GreenDatablock, TVector( 0.0f, 1.0f, 0.0f ) );
                TMesh mesh;
                ASSERT_FALSE( mesh.IsCreated() );
                mesh.Create( *scene.GetSceneManager(), "patch", TVector::ZERO, true );
                mesh.SetDatablock( 0, red );
                mesh.SetDatablock( 1, green );
                mesh.SetRenderQueueGroup( 12 );
                scene.Draw();
                ASSERT_TRUE( mesh.IsCreated() && GUCEF_NULL == mesh.GetItem() && scene.Is( 0.0f, 0.0f, 0, 0, 0 ) );

                TData data;
                data.Clear( 1, 1 );
                AddGrid( data, 0, 0, 8, 2.0f, 0.0f );
                data.SetTag( 1 );
                ASSERT_TRUE( mesh.Build( data ) && !mesh.IsReady() && !mesh.Swap() );
                const UInt64 size = 81 * sizeof( TData::SVertex ) + 8 * 8 * 6 * 2;
                ASSERT_TRUE( size == mesh.GetPendingSize() && 1 == mesh.GetPendingTag() && 0 == mesh.GetTag() );
                UInt64 sent = 0;
                UInt32 pieces = 0;
                for ( ; !mesh.IsReady() && pieces<100; ++pieces )
                {
                    const UInt64 piece = mesh.Upload( 500 );
                    ASSERT_TRUE( piece > 0 && piece <= 500 );
                    sent += piece;
                    scene.Draw();
                    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 0, 0, 0 ) );
                }
                ASSERT_TRUE( sent == size && pieces >= 5 && 0 == mesh.GetPendingSize() && 0 == mesh.Upload( 500 ) );
                ASSERT_TRUE( mesh.Swap() && !mesh.IsReady() && 1 == mesh.GetTag() && size == mesh.GetSize() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 255, 0, 0 ) && scene.Is( 0.9f, -0.9f, 255, 0, 0 ) && scene.Is( 1.2f, 0.0f, 0, 0, 0 ) );
                ASSERT_TRUE( 12 == mesh.GetItem()->getRenderQueueGroup() );

                // two parts; the old mesh stays until the exchange. The second has no triangles for the first part
                data.Clear( 2, 1 );
                AddGrid( data, 0, 0, 1, 1.0f, 0.0f, -1.0f );
                AddGrid( data, 1, 0, 1, 1.0f, 0.0f, 1.0f );
                ASSERT_TRUE( mesh.Build( data ) );
                mesh.Upload( 1u << 30 );
                scene.Draw();
                ASSERT_TRUE( mesh.IsReady() && scene.Is( 0.0f, 0.0f, 255, 0, 0 ) );
                ASSERT_TRUE( mesh.Swap() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 0.0f, 255, 0, 0 ) && scene.Is( 1.0f, 0.0f, 0, 255, 0 ) && scene.Is( 0.0f, 0.0f, 0, 0, 0 ) );
                data.Clear( 2, 1 );
                AddGrid( data, 1, 0, 1, 1.0f, 0.0f, 0.0f );
                ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 1u << 30 ) > 0 && mesh.Swap() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 0, 255, 0 ) && scene.Is( -1.0f, 0.0f, 0, 0, 0 ) );
                mesh.SetPosition( TVector( 1.0f, 0.0f, 0.0f ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 1.0f, 0.0f, 0, 255, 0 ) && scene.Is( 0.0f, 0.0f, 0, 0, 0 ) );
                mesh.SetVisible( false );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 1.0f, 0.0f, 0, 0, 0 ) );
                mesh.SetVisible( true );

                // a mesh that waits can be dropped, a wrong one changes nothing, an empty one shows nothing
                AddGrid( data, 0, 0, 1, 1.0f, 0.0f );
                data.Clear( 1, 1 );
                AddGrid( data, 0, 0, 4, 1.0f, 0.0f );
                ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 100 ) > 0 );
                mesh.Discard();
                ASSERT_TRUE( 0 == mesh.GetPendingSize() && !mesh.Swap() );
                data.Clear( 1, 1 );
                data.AddTriangle( 0, 0, 0, 1, 2 );
                ASSERT_FALSE( mesh.Build( data ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 1.0f, 0.0f, 0, 255, 0 ) );
                data.Clear( 1, 1 );
                ASSERT_TRUE( mesh.Build( data ) && mesh.IsReady() && mesh.Swap() && GUCEF_NULL == mesh.GetItem() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 1.0f, 0.0f, 0, 0, 0 ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestMeshLevels( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Dynamic mesh: the distance selects the level, shadow maps take a coarser one, and more than 65535 vertices work" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                // the level 1 is smaller than the level 0, so that the picture tells which one is drawn
                CMaterialTestScene scene( false );
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "levels", TVector::ZERO, false );
                mesh.SetDatablock( 0, MakeShining( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) ) );
                const Float32 share = TMesh::GetScreenShare( *scene.GetCamera(), 1.41421f, 10.0f );
                mesh.SetLevelScreenShares( &share, 1 );
                TData data;
                data.Clear( 1, 2 );
                AddGrid( data, 0, 0, 4, 2.0f, 0.0f );
                AddGrid( data, 0, 1, 1, 1.0f, 0.0f );
                ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 1u << 30 ) > 0 && mesh.Swap() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.8f, 0.0f, 255, 0, 0 ) );
                // from twice the distance the picture is half as large
                scene.GetCamera()->setPosition( 0.0f, 0.0f, 12.0f );
                scene.Draw();
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.15f, 0.0f, 255, 0, 0 ) && scene.Is( 0.4f, 0.0f, 0, 0, 0 ) );

                data.Clear( 1, 1 );
                AddGrid( data, 0, 0, 300, 2.0f, 0.0f );
                ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 1u << 30 ) > 0 && mesh.Swap() );
                ASSERT_TRUE( mesh.GetSize() == 301u * 301u * sizeof( TData::SVertex ) + 300u * 300u * 6u * 4u );
                scene.GetCamera()->setPosition( 0.0f, 0.0f, 6.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.9f, 0.9f, 255, 0, 0 ) && scene.Is( -0.9f, -0.9f, 255, 0, 0 ) );
            }
            {
                // a wall behind: the shadow of the level 1 is that of a smaller square
                CMaterialTestScene scene( true );
                Ogre::HlmsPbsDatablock* matt = MakeMaterialTestDatablock( GreenDatablock, TVector( 0.0f, 1.0f, 0.0f ) );
                matt->setEmissive( TVector::ZERO );
                matt->setSpecular( TVector::ZERO );
                matt->setBrdf( Ogre::PbsBrdf::BlinnPhongLegacyMath );
                scene.AddItem( GreenDatablock, TVector( 0.0f, 0.0f, -1.0f ), 8.0f );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 1.0f, 0.0f, -1.0f ), Ogre::Math::PI * 1.4142f );
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "caster", TVector::ZERO, false );
                mesh.SetDatablock( 0, MakeShining( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) ) );
                TData data;
                for ( UInt32 pass=0; pass<2; ++pass )
                {
                    const Float32 share = 0.0001f;
                    mesh.SetLevelScreenShares( &share, 1 );
                    mesh.SetShadowLevelOffset( pass );
                    data.Clear( 1, 2 );
                    AddGrid( data, 0, 0, 1, 1.6f, 0.4f );
                    AddGrid( data, 0, 1, 1, 0.6f, 0.4f );
                    ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 1u << 30 ) > 0 && mesh.Swap() );
                    scene.Draw();
                    // the shadow is 1.4 to the right; the picture of the wall is 6/7 as large
                    SaveMaterialTestPicture( CORE::CString( "caster" ) + CORE::ToString( pass ) + "_" + renderer, scene.GetPicture() );
                    ASSERT_TRUE( scene.Byte( 0.7f, 0.0f, 0 ) > 250 && scene.Byte( 1.2f, 0.0f, 1 ) < 20 );
                    ASSERT_TRUE( 0 == pass ? scene.Byte( 1.7f, 0.0f, 1 ) < 20 : scene.Byte( 1.7f, 0.0f, 1 ) > 200 );
                }
                mesh.SetCastShadows( false );
                scene.Draw();
                ASSERT_TRUE( scene.Byte( 1.2f, 0.0f, 1 ) > 200 );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestMeshCost( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Dynamic mesh: many exchanges take no more memory than a few; the times of the pieces and of the exchange are in the log" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* red = MakeShining( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) );
                TMesh meshes[ 4 ];
                TQueue queue;
                for ( UInt32 m=0; m<4; ++m )
                {
                    meshes[ m ].Create( *scene.GetSceneManager(), CORE::CString( "cost" ) + CORE::ToString( m ), TVector( ( m % 2 ) * 2.0f - 1.0f, ( m / 2 ) * 2.0f - 1.0f, 0.0f ), true );
                    meshes[ m ].SetDatablock( 0, red );
                    queue.Add( meshes[ m ] );
                }
                TData data;
                const bool isMeasured = GUCEF_TESTFW_IS_SELECTED( GUCEF_TESTFW_PERFORMANCE );
                static const UInt32 sides[ 4 ] = { 48, 84, 171, 242 };      // about 0.09, 0.25, 1 and 2 MB
                for ( UInt32 size=0; size<4; ++size )
                {
                    const UInt32 rounds = isMeasured ? 64 : 12;
                    Float64 worstUpload = 0.0, worstSwap = 0.0, sumUpload = 0.0, sumFrame = 0.0, worstFrame = 0.0, sumEmpty = 0.0;
                    GUCEF::vector< Float64 > uploads;
                    UInt64 bytes = 0;
                    size_t early = 0, late = 0;
                    for ( UInt32 round=0; round<rounds; ++round )
                    {
                        TMesh& mesh = meshes[ round % 4 ];
                        data.Clear( 1, 1 );
                        AddGrid( data, 0, 0, sides[ size ], 1.8f, 0.0f );
                        ASSERT_TRUE( mesh.Build( data ) );
                        bytes = mesh.GetPendingSize();
                        const UInt64 start = MT::PrecisionTickCount();
                        ASSERT_TRUE( bytes == queue.Finish() );
                        const Float64 upload = GetMilliseconds( start );
                        const UInt64 swapStart = MT::PrecisionTickCount();
                        ASSERT_TRUE( mesh.Swap() );
                        const Float64 swap = GetMilliseconds( swapStart );
                        const UInt64 frameStart = MT::PrecisionTickCount();
                        scene.Draw();
                        const Float64 frame = GetMilliseconds( frameStart );
                        const UInt64 emptyStart = MT::PrecisionTickCount();
                        scene.Draw();
                        const Float64 empty = GetMilliseconds( emptyStart );
                        // the first exchange of each mesh makes the pools of the buffers and is not counted
                        if ( round >= 4 )
                        {
                            uploads.push_back( upload );
                            sumUpload += upload;
                            sumFrame += frame;
                            sumEmpty += empty;
                            worstUpload = std::max( worstUpload, upload );
                            worstSwap = std::max( worstSwap, swap );
                            worstFrame = std::max( worstFrame, frame );
                        }
                        size_t capacity = 0, freeBytes = 0;
                        Ogre::VaoManager::MemoryStatsEntryVec entries;
                        bool hasTextures = false;
                        Ogre::Root::getSingleton().getRenderSystem()->getVaoManager()->getMemoryStats( entries, capacity, freeBytes, GUCEF_NULL, hasTextures );
                        if ( rounds / 2 == round )
                            early = capacity;
                        late = capacity;
                    }
                    std::sort( uploads.begin(), uploads.end() );
                    const Float64 counted = (Float64) uploads.size();
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Dynamic mesh tests on " << renderer << ": " << bytes / 1048576.0 << " MB: sent in " << uploads[ uploads.size() / 2 ] << " ms (median), " << sumUpload / counted << " ms (mean), at most " << worstUpload << " ms, exchanged in at most " << worstSwap
                                                               << " ms, the picture after it " << sumFrame / counted << " ms, at most " << worstFrame << " ms, the next one " << sumEmpty / counted << " ms; " << late / 1048576.0 << " MB of buffers" );
                    ASSERT_TRUE( late <= early );
                }
                // in pieces of a frame
                static const UInt32 budgets[ 3 ] = { 262144, 524288, 1048576 };
                for ( UInt32 b=0; b<3; ++b )
                {
                    queue.SetBudget( budgets[ b ] );
                    for ( UInt32 m=0; m<4; ++m )
                    {
                        data.Clear( 1, 1 );
                        AddGrid( data, 0, 0, 171, 1.8f, 0.0f );
                        ASSERT_TRUE( meshes[ m ].Build( data ) );
                    }
                    Float64 worst = 0.0;
                    UInt32 frames = 0;
                    const UInt64 all = queue.GetPendingSize();
                    UInt64 sum = 0;
                    while ( queue.GetPendingSize() > 0 && frames < 1000 )
                    {
                        const UInt64 start = MT::PrecisionTickCount();
                        const UInt64 sent = queue.Update();
                        worst = std::max( worst, GetMilliseconds( start ) );
                        ASSERT_TRUE( sent > 0 && sent <= budgets[ b ] );
                        sum += sent;
                        scene.Draw();
                        ++frames;
                    }
                    const UInt64 start = MT::PrecisionTickCount();
                    for ( UInt32 m=0; m<4; ++m )
                        ASSERT_TRUE( meshes[ m ].Swap() );
                    const Float64 swap = GetMilliseconds( start );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Dynamic mesh tests on " << renderer << ": 4 meshes with " << all / 1048576.0 << " MB in pieces of " << budgets[ b ] / 1024 << " KB: " << frames << " frames, at most " << worst << " ms, all exchanged in " << swap << " ms" );
                    ASSERT_TRUE( sum == all && frames >= all / budgets[ b ] );
                    scene.Draw();
                    ASSERT_TRUE( scene.Is( -1.0f, -1.0f, 255, 0, 0 ) && scene.Is( 1.0f, 1.0f, 255, 0, 0 ) );
                }
                queue.Remove( meshes[ 0 ] );
                data.Clear( 1, 1 );
                AddGrid( data, 0, 0, 2, 1.8f, 0.0f );
                ASSERT_TRUE( meshes[ 0 ].Build( data ) && 0 == queue.Finish() && !meshes[ 0 ].IsReady() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Whether the texture has what the picture in memory has */
bool
IsSent( TRegion& map )
{GUCEF_TRACE;

    Ogre::Root::getSingleton().renderOneFrame();
    Ogre::Image2 image;
    image.convertFromTexture( map.GetTexture(), 0, 0 );
    for ( UInt32 s=0; s<map.GetSliceCount(); ++s )
        for ( UInt32 y=0; y<map.GetHeight(); ++y )
            if ( 0 != memcmp( image.getData( 0 ).at( 0, y, s ), map.GetPixels( s ) + y * map.GetBytesPerRow(), map.GetBytesPerRow() ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Region texture tests: the row " << y << " of the slice " << s << " differs" );
                return false;
            }
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestRegions( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Region texture: the texture has the picture after rectangles in all formats, sends only what changed, and allocates nothing for it" )
        try
        {
            CMaterialTestScene scene( false );
            CORE::CString problem;
            for ( UInt32 f=0; f<TRegion::FORMAT_COUNT; ++f )
            {
                TRegion map;
                const TRegion::EFormat format = (TRegion::EFormat) f;
                // no multiple of the squares
                ASSERT_TRUE( map.Create( CORE::CString( "RegionMap" ) + CORE::ToString( f ), 100, 70, 2, format, problem ) );
                const UInt32 texel = TRegion::GetBytesPerPixel( format );
                ASSERT_TRUE( map.IsCreated() && 100 * texel == map.GetBytesPerRow() && Ogre::TextureTypes::Type2DArray == map.GetTexture()->getTextureType() );
                ASSERT_TRUE( 2u * 100u * 70u * texel == map.GetPendingSize() );
                ASSERT_TRUE( map.GetPendingSize() == map.Upload( 1u << 30 ) + map.GetPendingSize() && 0 == map.GetPendingSize() && IsSent( map ) );
                UInt8 pixels[ 40 * 40 * 8 ];
                for ( UInt32 i=0; i<sizeof( pixels ); ++i )
                    pixels[ i ] = (UInt8) ( i * 7 + f );
                if ( f >= TRegion::FORMAT_RG16_FLOAT )
                    for ( UInt32 i=0; i<sizeof( pixels ) / 2; ++i )
                        reinterpret_cast< UInt16* >( pixels )[ i ] = TRegion::ToHalf( (Float32) i * 0.01f - 5.0f );
                // over the borders of the picture too
                map.Write( 1, 90, 60, 40, 40, pixels );
                map.Write( 0, -10, -5, 40, 40, pixels );
                map.Write( 0, 50, 33, 3, 2, pixels, 20 * texel );
                ASSERT_TRUE( 0 == memcmp( map.GetPixels( 0 ) + 34 * map.GetBytesPerRow() + 50 * texel, pixels + 20 * texel, 3 * texel ) );
                ASSERT_TRUE( 0 == memcmp( map.GetPixels( 0 ), pixels + ( 5 * 40 + 10 ) * texel, 30 * texel ) );
                const UInt64 changed = map.GetPendingSize();
                ASSERT_TRUE( changed > 0 && changed < 100u * 70u * texel );
                UInt32 pieces = 0;
                UInt64 sent = 0;
                for ( ; map.GetPendingSize() > 0 && pieces < 100; ++pieces )
                    sent += map.Upload( 2048 );
                ASSERT_TRUE( sent == changed && pieces >= changed / 2048 && IsSent( map ) );
                map.Write( 1, 200, 0, 4, 4, pixels );
                ASSERT_TRUE( 0 == map.GetPendingSize() && 0 == map.Upload( 100 ) );
                map.Fill( pixels );
                map.Upload( 1u << 30 );
                ASSERT_TRUE( IsSent( map ) );
            }

            TRegion map;
            ASSERT_TRUE( map.Create( "RegionCost", 512, 512, 1, TRegion::FORMAT_RGBA8, problem ) );
            ASSERT_FALSE( TRegion().Create( "RegionNothing", 0, 512, 1, TRegion::FORMAT_RGBA8, problem ) );
            map.Upload( 1u << 30 );
            scene.Draw();
            Float64 worst = 0.0, sum = 0.0;
            UInt64 bytes = 0;
            for ( UInt32 round=0; round<40; ++round )
            {
                map.MarkChanged( 0, 30 + round, 200, 64, 64 );
                const UInt64 start = MT::PrecisionTickCount();
                bytes = map.Upload( 1u << 30 );
                const Float64 time = GetMilliseconds( start );
                sum += time;
                if ( round > 4 )
                    worst = std::max( worst, time );
                scene.Draw();
            }
            StartCountingAllocations();
            map.MarkChanged( 0, 30, 200, 64, 64 );
            const UInt32 allocations = (UInt32) StopCountingAllocations();
            const UInt64 start = MT::PrecisionTickCount();
            map.MarkChanged( 0, 0, 0, 512, 512 );
            map.Upload( 1u << 30 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Region texture tests on " << renderer << ": " << bytes / 1024 << " KB of a map of 512 x 512 take " << sum / 40 << " ms, at most " << worst << " ms, all of it " << GetMilliseconds( start ) << " ms" );
            ASSERT_TRUE( 0 == allocations );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestDynamicMeshesOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestMeshSwap( renderer );
    TestMeshLevels( renderer );
    TestRegions( renderer );
    TestMeshCost( renderer );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextDynamicMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.DynamicMesh" );
    TestMeshData();
    RunOnMaterialTestRenderers( "Dynamic mesh tests", TestDynamicMeshesOnRenderer );
}

/*-------------------------------------------------------------------------*/
