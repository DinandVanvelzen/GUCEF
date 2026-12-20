/*
 *  pluginglueOGRENEXT_TestApp: tests of the runtime virtual textures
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
#include <stdlib.h>
#include <algorithm>
#include <OgreCamera.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#include "gucefIMAGE_CBcBlockDecoder.h"
#define GUCEF_IMAGE_CBCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#include "pluginglueOGRENEXT_COgreNextVirtualTextureVolume.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H ? */

#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextVirtualTextures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GRAPHTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Virtual texture tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextVirtualTextureVolume     TVolume;
typedef PLUGINGLUE::OGRENEXT::COgreNextRuntimeVirtualTexture    TVirtualTexture;
typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension        TExtension;
typedef Ogre::Vector3                                           TVector;

const UInt32 DefaultMips = TVirtualTexture::DefaultMipCount;
const char* const SamplerDatablock = "VirtualTextureSampler";
const UInt32 GroundCount = 4;
const char* const GroundDatablocks[ GroundCount - 1 ] = { "VirtualTextureGround0", "VirtualTextureGround1", "VirtualTextureGround2" };

/** The middles of the four parts of the ground */
const Ogre::Real GroundPlaces[ GroundCount ][ 2 ] = { { -1.25f, 1.25f }, { 1.25f, 1.25f }, { -1.25f, -1.25f }, { 1.25f, -1.25f } };

/*-------------------------------------------------------------------------*/

/** The texture of the levels as the regions of a volume fill it: the texel of the grid that each place has */
class CGridTexture
{
    public:

    CGridTexture( const TVolume& volume )
        : m_resolution( volume.GetResolution() )
        , m_places( (size_t) volume.GetLevelCount() * m_resolution * m_resolution * 2, (Int32) NoTexel )
    {
    }

    /** Returns the number of texels */
    UInt32 Draw( const TVolume::TRegionVector& regions )
    {
        UInt32 count = 0;
        for ( size_t r=0; r<regions.size(); ++r )
            for ( UInt32 k=0; k<regions[ r ].depth; ++k )
                for ( UInt32 i=0; i<regions[ r ].width; ++i, ++count )
                {
                    const Int32 x = regions[ r ].x + (Int32) i, z = regions[ r ].z + (Int32) k;
                    Int32* place = At( regions[ r ].level, x, z );
                    place[ 0 ] = x;
                    place[ 1 ] = z;
                }
        return count;
    }

    /** Whether the levels have the texels that belong to them */
    bool IsRight( const TVolume& volume )
    {
        for ( UInt32 l=0; l<volume.GetLevelCount(); ++l )
        {
            Int32 origin[ 2 ];
            volume.GetLevelOrigin( l, origin );
            for ( UInt32 k=0; k<m_resolution; ++k )
                for ( UInt32 i=0; i<m_resolution; ++i )
                {
                    const Int32 x = origin[ 0 ] + (Int32) i, z = origin[ 1 ] + (Int32) k;
                    const Int32* place = At( l, x, z );
                    if ( place[ 0 ] != x || place[ 1 ] != z )
                        return false;
                }
        }
        return true;
    }

    private:

    enum { NoTexel = -1000000 };

    Int32* At( UInt32 level, Int32 x, Int32 z )
    {
        const Int32 size = (Int32) m_resolution;
        return &m_places[ ( ( (size_t) level * m_resolution + (size_t) ( ( z % size + size ) % size ) ) * m_resolution + (size_t) ( ( x % size + size ) % size ) ) * 2 ];
    }

    UInt32 m_resolution;
    GUCEF::vector< Int32 > m_places;
};

/*-------------------------------------------------------------------------*/

void
TestVirtualTextureLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Virtual texture volume: the levels follow the camera inside the box, and only the texels that come in or that changed are drawn" )
        try
        {
            TVolume volume;
            volume.SetBox( TVector( -100.0f, -5.0f, 50.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Y ), TVector( 200.0f, 20.0f, 160.0f ) );
            volume.SetLevels( 3, 50, 0.0f );
            ASSERT_TRUE( 64 == volume.GetResolution() && 3 == volume.GetLevelCount() && 50.0f == volume.GetLevelSide( 0 ) && 200.0f == volume.GetLevelSide( 2 ) );
            const TVector inside = volume.ToWorld( TVector( 90.0f, 3.0f, 70.0f ) );
            ASSERT_TRUE( volume.ToLocal( inside ).positionEquals( TVector( 90.0f, 3.0f, 70.0f ), 0.001f ) );
            ASSERT_FALSE( volume.IsLevelDrawn( 0 ) );

            CGridTexture grid( volume );
            TVolume::TRegionVector regions;
            const UInt32 all = 3 * 64 * 64;
            ASSERT_TRUE( 3 == volume.Move( inside, 8, regions ) && all == grid.Draw( regions ) && grid.IsRight( volume ) );
            ASSERT_TRUE( 0 == volume.Move( inside, 8, regions ) && regions.empty() );
            Int32 origin[ 2 ];
            volume.GetLevelOrigin( 0, origin );
            // the camera is in the middle, to a step of the levels
            ASSERT_TRUE( abs( origin[ 0 ] + 32 - (Int32) ( 90.0f / volume.GetTexelSize( 0 ) ) ) <= TVolume::OriginStep && abs( origin[ 1 ] + 32 - (Int32) ( 70.0f / volume.GetTexelSize( 0 ) ) ) <= TVolume::OriginStep );

            // a step along x: eight columns of the first level
            ASSERT_TRUE( 1 == volume.Move( volume.ToWorld( TVector( 90.0f + 8.0f * volume.GetTexelSize( 0 ), 3.0f, 70.0f ) ), 1, regions ) && 8 * 64 == grid.Draw( regions ) );

            UInt32 random = 12345;
            UInt32 drawn = 0;
            TVector place( 90.0f, 0.0f, 70.0f );
            bool isRight = true;
            for ( UInt32 i=0; i<300; ++i )
            {
                Float32 step[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    random = random * 1664525u + 1013904223u;
                    step[ c ] = (Float32) ( random >> 16 ) / 65535.0f - 0.5f;
                }
                const Float32 reach = 0 == i % 50 ? 400.0f : 12.0f;
                place += TVector( step[ 0 ] * reach, 0.0f, step[ 1 ] * reach );
                if ( 0 == i % 7 )
                    volume.Invalidate( volume.ToWorld( place ) - TVector( 6.0f, 6.0f, 3.0f ), volume.ToWorld( place ) + TVector( 6.0f, 6.0f, 3.0f ) );
                volume.Move( volume.ToWorld( place ), 8, regions );
                drawn += grid.Draw( regions );
                isRight = isRight && grid.IsRight( volume );
                for ( UInt32 l=0; l<3; ++l )
                {
                    // a level that is smaller than the box does not leave it by more than a step
                    volume.GetLevelOrigin( l, origin );
                    const Float32 texel = volume.GetTexelSize( l );
                    isRight = isRight && origin[ 0 ] >= 0 && origin[ 1 ] >= 0 && ( (Float32) origin[ 0 ] + 64.0f ) * texel < std::max( 200.0f, volume.GetLevelSide( l ) ) + 8.5f * texel &&
                              ( (Float32) origin[ 1 ] + 64.0f ) * texel < std::max( 160.0f, volume.GetLevelSide( l ) ) + 8.5f * texel;
                }
            }
            ASSERT_TRUE( isRight );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests: " << drawn << " texels were drawn in 300 moves, " << 300 * all << " without the reuse" );
            ASSERT_TRUE( drawn < 300 * all / 4 );

            // a box that changed, and one beside the volume
            volume.Move( volume.ToWorld( TVector( 90.0f, 0.0f, 70.0f ) ), 8, regions );
            volume.Invalidate( volume.ToWorld( TVector( 90.0f, 1.0f, 70.0f ) ) - TVector( 0.5f, 0.5f, 0.5f ), volume.ToWorld( TVector( 90.0f, 1.0f, 70.0f ) ) + TVector( 0.5f, 0.5f, 0.5f ) );
            ASSERT_TRUE( 3 == volume.Move( volume.ToWorld( TVector( 90.0f, 0.0f, 70.0f ) ), 8, regions ) && 3 == regions.size() && regions[ 0 ].width <= 4 && regions[ 0 ].depth <= 4 );
            volume.Invalidate( volume.ToWorld( TVector( 90.0f, 60.0f, 70.0f ) ), volume.ToWorld( TVector( 91.0f, 60.0f, 70.0f ) ) );
            ASSERT_TRUE( 0 == volume.Move( volume.ToWorld( TVector( 90.0f, 0.0f, 70.0f ) ), 8, regions ) );
            volume.Invalidate();
            ASSERT_TRUE( 2 == volume.Move( volume.ToWorld( TVector( 90.0f, 0.0f, 70.0f ) ), 2, regions ) && volume.IsLevelDrawn( 1 ) && !volume.IsLevelDrawn( 2 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A datablock whose light a reference can have in another place: no highlight and no Fresnel term */
Ogre::HlmsPbsDatablock*
MakeMatt( const char* name, const TVector& colour )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( name, colour );
    datablock->setSpecular( TVector::ZERO );
    datablock->setBrdf( Ogre::PbsBrdf::BlinnPhongLegacyMath );
    return datablock;
}

/*-------------------------------------------------------------------------*/

/** Lets a datablock read a volume; with 'text' it shows that instead of its light */
void
SetSampling( CMaterialTestPbs& hlms, const Ogre::HlmsDatablock& datablock, Int32 volume, UInt32 parts, const char* text )
{GUCEF_TRACE;

    TExtension extension;
    TVirtualTexture::SetSampling( extension, volume, parts );
    if ( GUCEF_NULL != text )
        extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_posExecution", text, TExtension::PASS_COLOUR );
    hlms.SetMaterialExtension( datablock, extension );
}

/*-------------------------------------------------------------------------*/

/** The colour at a place of the plane with the distance 'depth' from the camera, against 'expected' */
bool
Shows( const CMaterialTestScene& scene, const char* what, Ogre::Real x, Ogre::Real y, Ogre::Real depth, const Int32 expected[ 3 ], Int32 tolerance )
{GUCEF_TRACE;

    const Ogre::Real scale = 6.0f / depth;
    Int32 seen[ 3 ];
    bool isSame = true;
    for ( UInt32 c=0; c<3; ++c )
    {
        seen[ c ] = scene.Byte( x * scale, y * scale, c );
        isSame = isSame && abs( seen[ c ] - expected[ c ] ) <= tolerance;
    }
    if ( !isSame )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests: " << what << ": the place " << x << "," << y << " shows " << seen[ 0 ] << "," << seen[ 1 ] << "," << seen[ 2 ]
                                                 << " and not " << expected[ 0 ] << "," << expected[ 1 ] << "," << expected[ 2 ] );
    return isSame;
}

/*-------------------------------------------------------------------------*/

void
TestVirtualTexturePictures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Virtual textures: a surface that reads them looks like the ground below it, in all levels and after the camera moved, and only what comes in is drawn" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            {
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                Ogre::SceneManager* sceneManager = scene.GetSceneManager();
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.4f, -0.2f, -1.0f ), Ogre::Math::PI );
                const Ogre::Real facing = TVector( 0.4f, -0.2f, -1.0f ).normalisedCopy().dotProduct( TVector::NEGATIVE_UNIT_Z );
                const Float32 graphColour[ 3 ] = { 0.1f, 0.3f, 0.9f };

                // the ground: a red part, a metal, a green one that is tilted, and a material graph. The camera sees them from above
                MakeMatt( GroundDatablocks[ 0 ], TVector( 0.8f, 0.2f, 0.1f ) )->setRoughness( 0.8f );
                Ogre::HlmsPbsDatablock* metal = MakeMatt( GroundDatablocks[ 1 ], TVector( 0.9f, 0.6f, 0.2f ) );
                metal->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
                metal->setMetalness( 0.4f );
                metal->setRoughness( 0.3f );
                MakeMatt( GroundDatablocks[ 2 ], TVector( 0.2f, 0.7f, 0.3f ) );
                TGraph graph;
                graph.outputs[ "baseColor" ] = Constant( graph, graphColour[ 0 ], graphColour[ 1 ], graphColour[ 2 ] );
                graph.outputs[ "roughness" ] = Constant( graph, 0.6f );
                graph.outputs[ "metallic" ] = Constant( graph, 0.25f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, GUCEF_NULL, group.GetName() ) );
                for ( UInt32 g=0; g<GroundCount; ++g )
                {
                    Ogre::Item* item = scene.AddItem( g + 1 < GroundCount ? GroundDatablocks[ g ] : materials.GetName(), TVector( GroundPlaces[ g ][ 0 ], GroundPlaces[ g ][ 1 ], -1.0f ), 2.5f );
                    if ( 2 == g )
                        item->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 20.0f ), TVector( 1.0f, 1.0f, 0.0f ).normalisedCopy() ) );
                }

                // the places in all parts, near the camera and far from it
                Ogre::Real places[ 8 ][ 2 ];
                Int32 lit[ 8 ][ 3 ];
                scene.Draw();
                for ( UInt32 p=0; p<8; ++p )
                {
                    const Ogre::Real reach = p < 4 ? 0.72f : 1.4f;
                    places[ p ][ 0 ] = GroundPlaces[ p % 4 ][ 0 ] > 0.0f ? reach : -reach;
                    places[ p ][ 1 ] = GroundPlaces[ p % 4 ][ 1 ] > 0.0f ? reach : -reach;
                    // the graph has a highlight, which the surface that reads the texture has not
                    for ( UInt32 c=0; c<3; ++c )
                        lit[ p ][ c ] = 3 == p % 4 ? (Int32) ( 255.0f * facing * 0.75f * graphColour[ c ] + 0.5f ) : scene.Byte( places[ p ][ 0 ] * 6.0f / 7.0f, places[ p ][ 1 ] * 6.0f / 7.0f, c );
                }
                const Int32 black[ 3 ] = { 0, 0, 0 };
                ASSERT_FALSE( Shows( scene, "the red part has light, so this is an error that is to be there", places[ 0 ][ 0 ], places[ 0 ][ 1 ], 7.0f, black, 20 ) );

                // up in the box is +Z of the world, its z is -Y
                TVolume box;
                box.SetBox( TVector( -4.0f, 4.0f, -2.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ), TVector( 8.0f, 4.0f, 8.0f ) );
                box.SetLevels( 3, 128, 0.0f );
                TVirtualTexture textures;
                CORE::CString problem;
                ASSERT_FALSE( textures.AddVolume( "ground", box, true, true, problem ) );
                ASSERT_TRUE( textures.Create( *hlms, sceneManager, problem ) && textures.IsCreated() && !textures.IsActive() );
                ASSERT_TRUE( textures.AddVolume( "other", box, false, true, problem ) && textures.AddVolume( "ground", box, true, true, problem ) );
                ASSERT_FALSE( textures.AddVolume( "third", box, true, false, problem ) );
                ASSERT_TRUE( 1 == textures.FindVolume( "ground" ) && -1 == textures.FindVolume( "third" ) && GUCEF_NULL == textures.GetColourTexture( 0 ) && GUCEF_NULL != textures.GetHeightTexture( 0 ) &&
                             GUCEF_NULL != textures.GetNormalTexture( 1 ) );

                Ogre::HlmsPbsDatablock* sampler = MakeMatt( SamplerDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                sampler->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
                sampler->setMetalness( 0.0f );
                ASSERT_FALSE( TVirtualTexture::HasSamplers( *hlms ) );
                const UInt32 everything = TVirtualTexture::SAMPLE_BASE_COLOUR | TVirtualTexture::SAMPLE_NORMAL | TVirtualTexture::SAMPLE_ROUGHNESS_METALLIC;
                SetSampling( *hlms, *sampler, 1, everything, GUCEF_NULL );
                ASSERT_TRUE( TVirtualTexture::HasSamplers( *hlms ) );
                Ogre::Item* cover = scene.AddItem( SamplerDatablock, TVector( 0.0f, 0.0f, 0.5f ), 4.2f );

                // before the first update nothing covers the place: the material is as it is without the texture
                scene.Draw();
                const Int32 white[ 3 ] = { (Int32) ( 255.0f * facing + 0.5f ), (Int32) ( 255.0f * facing + 0.5f ), (Int32) ( 255.0f * facing + 0.5f ) };
                ASSERT_TRUE( Shows( scene, "nothing drawn", 0.72f, 0.72f, 5.5f, white, 3 ) );

                const TVector cameras[ 5 ] = { TVector( 0.0f, 0.0f, 6.0f ), TVector( 0.35f, 0.0f, 6.0f ), TVector( 0.9f, -0.8f, 6.0f ), TVector( -9.0f, 9.0f, 6.0f ), TVector( -0.2f, 0.1f, 6.0f ) };
                UInt64 drawn = 0;
                const UInt64 all = 2 * 3 * 128 * 128;
                for ( UInt32 c=0; c<5; ++c )
                {
                    textures.Update( cameras[ c ] );
                    scene.Draw();
                    const UInt64 count = textures.GetDrawnTexelCount() - drawn;
                    drawn += count;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests on " << renderer << ": camera " << c << ": " << count << " of " << all << " texels drawn" );
                    ASSERT_TRUE( textures.GetProblem().IsNULLOrEmpty() && ( 0 == c ? all == count : count > 0 && count < all ) );
                    if ( 1 == c )
                        ASSERT_TRUE( count < all / 4 );
                    for ( UInt32 p=0; p<8; ++p )
                        ASSERT_TRUE( Shows( scene, "as the ground", places[ p ][ 0 ], places[ p ][ 1 ], 5.5f, lit[ p ], 3 ) );
                }
                textures.Update( cameras[ 4 ] );
                scene.Draw();
                ASSERT_TRUE( drawn == textures.GetDrawnTexelCount() );

                // a material graph whose own normal is tilted in the space of the tangents
                TGraph covering;
                covering.tangentSpaceNormal = true;
                covering.outputs[ "baseColor" ] = Constant( covering, 1.0f, 1.0f, 1.0f );
                covering.outputs[ "specular" ] = Constant( covering, 0.0f );
                covering.outputs[ "normal" ] = Constant( covering, 0.48f, 0.36f, 0.8f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( covering, GUCEF_NULL, group.GetName() ) );
                Ogre::HlmsPbsDatablock* graphSampler = static_cast< Ogre::HlmsPbsDatablock* >( hlms->getDatablock( materials.GetName() ) );
                graphSampler->setSpecular( TVector::ZERO );
                graphSampler->setBrdf( Ogre::PbsBrdf::BlinnPhongLegacyMath );
                TExtension extended( *hlms->GetMaterialExtension( *graphSampler ) );
                TVirtualTexture::SetSampling( extended, 1, everything );
                hlms->SetMaterialExtension( *graphSampler, extended );
                cover->getSubItem( 0 )->setDatablock( graphSampler );
                scene.Draw();
                for ( UInt32 p=0; p<8; ++p )
                    ASSERT_TRUE( Shows( scene, "a graph as the ground", places[ p ][ 0 ], places[ p ][ 1 ], 5.5f, lit[ p ], 3 ) );
                cover->getSubItem( 0 )->setDatablock( SamplerDatablock );

                // the variables of the shader
                const Int32 surfaces[ 4 ][ 2 ] = { { 204, 0 }, { 77, 102 }, { 255, 0 }, { 153, 64 } };
                SetSampling( *hlms, *sampler, 1, 0, "outPs_colour0 = float4( gucefRvtRoughnessMetallic, gucefRvtHeight.x * 0.25 + 0.5, 1.0 );" );
                scene.Draw();
                for ( UInt32 p=0; p<8; ++p )
                {
                    const Int32 expected[ 3 ] = { surfaces[ p % 4 ][ 0 ], surfaces[ p % 4 ][ 1 ], (Int32) ( ( places[ p ][ 1 ] * 0.25f + 0.5f ) * 255.0f + 0.5f ) };
                    ASSERT_TRUE( Shows( scene, "roughness, metalness and the height in the world", places[ p ][ 0 ], places[ p ][ 1 ], 5.5f, expected, 3 ) );
                }
                // a volume without a surface
                SetSampling( *hlms, *sampler, 0, everything, "outPs_colour0 = float4( gucefRvtBaseColour.w, gucefRvtHeight.y, gucefRvtHeight.x * 0.25 + 0.5, 1.0 );" );
                scene.Draw();
                const Int32 expected[ 3 ] = { 0, 255, (Int32) ( ( 0.72f * 0.25f + 0.5f ) * 255.0f + 0.5f ) };
                ASSERT_TRUE( Shows( scene, "a volume with a height only", 0.72f, 0.72f, 5.5f, expected, 3 ) );
                ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefRvtHeights1" ) );

                textures.Destroy();
                ASSERT_TRUE( !textures.IsCreated() && 0 == textures.GetVolumeCount() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The channels of the four parts of a surface at a texel of a mipmap of a level, compressed or not */
class CSurfaceTexels
{
    public:

    CSurfaceTexels( TVirtualTexture& textures, UInt32 volume )
        : m_isCompressed( Ogre::PFG_BC7_UNORM_SRGB == textures.GetColourTexture( volume )->getPixelFormat() )
        , m_levels( textures.GetVolume( volume ).GetLevelCount() )
    {
        const Ogre::uint8 last = (Ogre::uint8) ( textures.GetColourTexture( volume )->getNumMipmaps() - 1 );
        m_colour.convertFromTexture( textures.GetColourTexture( volume ), 0, last );
        m_normal.convertFromTexture( textures.GetNormalTexture( volume ), 0, last );
        m_height.convertFromTexture( textures.GetHeightTexture( volume ), 0, last );
    }

    bool IsCompressed( void ) const { return m_isCompressed; }

    /** The colour is as it is stored, so in sRGB */
    void Get( UInt32 x, UInt32 y, UInt32 level, UInt32 mip, Ogre::ColourValue& colour, Ogre::ColourValue& normal, Ogre::ColourValue& height ) const
    {
        height = m_height.getColourAt( x, y, level, (Ogre::uint8) mip );
        if ( !m_isCompressed )
        {
            const UInt8* bytes = static_cast< const UInt8* >( m_colour.getData( (Ogre::uint8) mip ).at( x, y, level ) );
            colour = Ogre::ColourValue( bytes[ 0 ] / 255.0f, bytes[ 1 ] / 255.0f, bytes[ 2 ] / 255.0f, bytes[ 3 ] / 255.0f );
            normal = m_normal.getColourAt( x, y, level, (Ogre::uint8) mip );
            return;
        }
        UInt8 texels[ 3 ][ 64 ];
        IMAGE::CBcBlockDecoder::DecodeBc7( GetBlock( m_colour, x, y, level, mip ), texels[ 0 ] );
        IMAGE::CBcBlockDecoder::DecodeBc5( GetBlock( m_normal, x, y, level, mip ), false, texels[ 1 ] );
        IMAGE::CBcBlockDecoder::DecodeBc5( GetBlock( m_normal, x, y, level + m_levels, mip ), false, texels[ 2 ] );
        const UInt32 at = ( ( y & 3 ) * 4 + ( x & 3 ) ) * 4;
        colour = Ogre::ColourValue( texels[ 0 ][ at ] / 255.0f, texels[ 0 ][ at + 1 ] / 255.0f, texels[ 0 ][ at + 2 ] / 255.0f, texels[ 0 ][ at + 3 ] / 255.0f );
        normal = Ogre::ColourValue( texels[ 1 ][ at ] / 255.0f, texels[ 1 ][ at + 1 ] / 255.0f, texels[ 2 ][ at ] / 255.0f, texels[ 2 ][ at + 1 ] / 255.0f );
    }

    private:

    static const UInt8* GetBlock( const Ogre::Image2& image, UInt32 x, UInt32 y, UInt32 slice, UInt32 mip )
    {
        const Ogre::TextureBox box = image.getData( (Ogre::uint8) mip );
        return static_cast< const UInt8* >( box.data ) + slice * box.bytesPerImage + ( y / 4 ) * box.bytesPerRow + ( x / 4 ) * 16;
    }

    bool m_isCompressed;
    UInt32 m_levels;
    Ogre::Image2 m_colour;
    Ogre::Image2 m_normal;
    Ogre::Image2 m_height;
};

/*-------------------------------------------------------------------------*/

void
TestVirtualTextureContent( const char* renderer, UInt32 mipCount, bool isCompressed )
{GUCEF_TRACE;

    const CORE::CString title = CORE::CString( "Virtual textures: the texels of an upright box have what is below them, changes come with their box, and objects without the visibility flags are left out, with " ) +
                                CORE::ToString( mipCount ) + ( isCompressed ? " mipmaps in blocks" : " mipmaps" );
    GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                MakeMatt( GroundDatablocks[ 0 ], TVector( 1.0f, 0.5f, 0.0f ) );
                Ogre::HlmsPbsDatablock* clear = MakeMatt( GroundDatablocks[ 1 ], TVector( 0.0f, 0.0f, 1.0f ) );
                clear->setTransparency( 0.5f );
                const Ogre::Quaternion up( Ogre::Degree( -90.0f ), TVector::UNIT_X );
                Ogre::Item* item = scene.AddItem( GroundDatablocks[ 0 ], TVector( 1.0f, 0.6f, -2.0f ), 1.5f );
                item->getParentSceneNode()->setOrientation( up );
                item->setVisibilityFlags( 1 );
                Ogre::Item* hidden = scene.AddItem( GroundDatablocks[ 0 ], TVector( -2.0f, 0.6f, 2.0f ), 1.5f );
                hidden->getParentSceneNode()->setOrientation( up );
                hidden->setVisibilityFlags( 2 );
                Ogre::Item* pane = scene.AddItem( GroundDatablocks[ 1 ], TVector( 1.0f, 1.5f, -2.0f ), 1.5f );
                pane->getParentSceneNode()->setOrientation( up );
                pane->setVisibilityFlags( 1 );

                TVolume box;
                box.SetBox( TVector( -4.0f, -1.0f, -4.0f ), Ogre::Quaternion::IDENTITY, TVector( 8.0f, 4.0f, 8.0f ) );
                box.SetLevels( 1, 64, 0.0f );
                TVirtualTexture textures;
                CORE::CString problem;
                ASSERT_TRUE( DefaultMips == textures.GetMipCount() && textures.IsCompressed() );
                textures.SetMipCount( mipCount );
                textures.SetCompressed( isCompressed );
                ASSERT_TRUE( textures.Create( *hlms, scene.GetSceneManager(), problem ) && textures.AddVolume( "floor", box, true, true, problem ) );
                // in blocks a level of 64 texels has regions of 8 texels, so two mipmaps
                const UInt32 mips = isCompressed && TVirtualTexture::IsCompressionSupported() ? std::min( mipCount, 2u ) : mipCount;
                ASSERT_TRUE( mips == textures.GetColourTexture( 0 )->getNumMipmaps() && mips == textures.GetHeightTexture( 0 )->getNumMipmaps() );
                textures.SetVisibilityMask( 1 );
                for ( UInt32 round=0; round<3; ++round )
                {
                    // the second time the object was moved but nobody said so
                    if ( 1 == round )
                        item->getParentSceneNode()->setPosition( 1.0f, 1.6f, 2.0f );
                    if ( 2 == round )
                    {
                        textures.GetVolume( 0 ).Invalidate( TVector( 0.0f, 0.5f, -3.0f ), TVector( 2.0f, 0.7f, -1.0f ) );
                        textures.GetVolume( 0 ).Invalidate( TVector( 0.0f, 1.5f, 1.0f ), TVector( 2.0f, 1.7f, 3.0f ) );
                    }
                    textures.Update( TVector::ZERO );
                    scene.Draw();
                    const CSurfaceTexels surface( textures, 0 );
                    ASSERT_TRUE( ( isCompressed && TVirtualTexture::IsCompressionSupported() ) == surface.IsCompressed() );
                    // the texels of the first place, of the second, and of the object that is left out
                    const UInt32 texels[ 3 ][ 2 ] = { { 40, 16 }, { 40, 48 }, { 16, 48 } };
                    for ( UInt32 t=0; t<3*mips; ++t )
                    {
                        const UInt32 mip = t / 3, place = t % 3;
                        const bool isThere = place == ( 2 == round ? 1u : 0u );
                        Ogre::ColourValue c, n, h;
                        surface.Get( texels[ place ][ 0 ] >> mip, texels[ place ][ 1 ] >> mip, 0, mip, c, n, h );
                        const Float32 level = 2 == round ? 0.65f : 0.4f;
                        // the object is 12 texels wide, so the fourth mipmap has a texel of which 9 of 16 parts are covered; all channels have that share
                        const Float32 share = 3 == mip ? 0.5625f : 1.0f;
                        const Float32 red = 3 == mip ? 0.776f : 1.0f, green = 3 == mip ? 0.569f : 0.735f;
                        const bool isRight = isThere ? fabsf( c.a - share ) < 0.01f && fabsf( c.r - red ) < 0.01f && fabsf( c.g - green ) < 0.01f && c.b < 0.01f && fabsf( n.r - 0.5f * share ) < 0.01f && fabsf( n.g - 0.5f * share ) < 0.01f &&
                                                       fabsf( n.b - share ) < 0.01f && fabsf( h.r - level * share ) < 0.0003f && fabsf( h.g - share ) < 0.01f
                                                     : 0.0f == c.a && 0.0f == h.g && 0.0f == n.b;
                        if ( !isRight )
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests on " << renderer << ": round " << round << ", texel " << t << ": colour " << c.r << " " << c.g << " " << c.b << " " << c.a << ", normal " << n.r << " " << n.g
                                                                     << " " << n.b << ", height " << h.r << " " << h.g );
                        ASSERT_TRUE( isRight );
                    }
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Stripes of black and white with two texels each, from so far away that a pixel is wider than a stripe */
void
TestVirtualTextureDistance( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Virtual textures: from far away a surface that is finer than the pixels has its mean with mipmaps, compressed or not, and flickers without them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                MakeMatt( GroundDatablocks[ 0 ], TVector( 0.0f, 0.0f, 0.0f ) );
                MakeMatt( GroundDatablocks[ 1 ], TVector( 1.0f, 1.0f, 1.0f ) );
                scene.AddItem( GroundDatablocks[ 0 ], TVector( 0.0f, 0.0f, -1.0f ), 8.0f );
                const Ogre::Real stripe = 2.0f * 8.0f / 256.0f;
                for ( UInt32 i=0; i<64; ++i )
                    scene.AddItem( GroundDatablocks[ 1 ], TVector( -4.0f + ( 2.0f * i + 0.5f ) * stripe, 0.0f, -0.5f ), 1.0f )->getParentSceneNode()->setScale( stripe, 8.0f, 1.0f );
                Ogre::HlmsDatablock* sampler = MakeMatt( SamplerDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                scene.AddItem( SamplerDatablock, TVector( 0.0f, 0.0f, 0.6f ), 6.0f );
                SetSampling( *hlms, *sampler, 0, 0, "outPs_colour0 = float4( gucefRvtBaseColour.xyz, 1.0 );" );
                scene.GetCamera()->setPosition( 0.0f, 0.0f, 30.6f );

                TVolume box;
                box.SetBox( TVector( -4.0f, 4.0f, -2.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ), TVector( 8.0f, 4.0f, 8.0f ) );
                box.SetLevels( 1, 256, 0.0f );
                for ( UInt32 way=0; way<3; ++way )
                {
                    TVirtualTexture textures;
                    CORE::CString problem;
                    textures.SetMipCount( 0 == way ? 1 : 4 );
                    textures.SetCompressed( 2 == way );
                    ASSERT_TRUE( textures.Create( *hlms, scene.GetSceneManager(), problem ) && textures.AddVolume( "stripes", box, true, false, problem ) );
                    ASSERT_TRUE( ( 0 == way ? 1 : 4 ) == textures.GetColourTexture( 0 )->getNumMipmaps() );
                    textures.Update( TVector::ZERO );
                    scene.Draw();
                    Int32 lowest = 255, highest = 0;
                    // a pixel is 0.0388 wide at the depth of the pictures that Byte() reads
                    for ( Int32 y=-6; y<=6; ++y )
                        for ( Int32 x=-6; x<=6; ++x )
                        {
                            const Int32 seen = scene.Byte( 0.039f * x, 0.039f * y, 1 );
                            lowest = std::min( lowest, seen );
                            highest = std::max( highest, seen );
                        }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests on " << renderer << ": far away, way " << way << ": from " << lowest << " to " << highest );
                    ASSERT_TRUE( textures.GetProblem().IsNULLOrEmpty() && ( 0 == way ? highest - lowest > 60 : lowest >= 122 && highest <= 133 ) );
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The time and the memory of the textures without mipmaps, with them and with compression */
void
TestVirtualTextureCost( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Virtual textures: the memory of the levels falls with compression; the times of the updates are in the log" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Z, Ogre::Math::PI );
                MakeMatt( GroundDatablocks[ 0 ], TVector( 0.25f, 1.0f, 0.0f ) );
                for ( UInt32 i=0; i<64; ++i )
                    scene.AddItem( GroundDatablocks[ 0 ], TVector( -28.0f + 8.0f * ( i % 8 ), -28.0f + 8.0f * ( i / 8 ), -1.0f ), 8.0f );
                TVolume box;
                box.SetBox( TVector( -32.0f, 32.0f, -2.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ), TVector( 64.0f, 4.0f, 64.0f ) );
                box.SetLevels( 4, 1024, 0.0f );
                const UInt32 rounds = GUCEF_TESTFW_IS_SELECTED( GUCEF_TESTFW_PERFORMANCE ) ? 100 : 4;
                const Float64 toMs = 1000.0 / (Float64) MT::PrecisionTimerResolution();
                UInt64 sizes[ 3 ];
                for ( UInt32 way=0; way<3; ++way )
                {
                    TVirtualTexture textures;
                    CORE::CString problem;
                    textures.SetMipCount( 0 == way ? 1 : DefaultMips );
                    textures.SetCompressed( 2 == way );
                    ASSERT_TRUE( textures.Create( *hlms, scene.GetSceneManager(), problem ) && textures.AddVolume( "wide", box, true, true, problem ) );
                    UInt64 working = 0;
                    sizes[ way ] = textures.GetTextureSize( 0, working );
                    textures.Update( TVector::ZERO );
                    scene.Draw();
                    // nothing, all levels, and a move by 32 texels of the first level, each with the picture and its copy to the memory
                    Float64 times[ 3 ];
                    for ( UInt32 kind=0; kind<3; ++kind )
                    {
                        const UInt64 start = MT::PrecisionTickCount();
                        for ( UInt32 i=0; i<rounds; ++i )
                        {
                            if ( 1 == kind )
                                textures.GetVolume( 0 ).Invalidate();
                            textures.Update( 2 == kind ? TVector( 32.0f * box.GetTexelSize( 0 ) * ( i + 1 ), 0.0f, 0.0f ) : TVector::ZERO );
                            scene.Draw();
                        }
                        times[ kind ] = (Float64) ( MT::PrecisionTickCount() - start ) * toMs / rounds;
                    }
                    ASSERT_TRUE( textures.GetProblem().IsNULLOrEmpty() );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Virtual texture tests on " << renderer << ": 4 levels of 1024, " << textures.GetColourTexture( 0 )->getNumMipmaps() << " mipmaps" << ( 2 == way ? ", compressed" : "" ) << ": " << sizes[ way ] / 1048576.0
                                                               << " MB and " << working / 1048576.0 << " MB to draw into, " << times[ 0 ] << " ms for a picture, with all levels " << times[ 1 ] - times[ 0 ] << " ms and with a move " << times[ 2 ] - times[ 0 ] << " ms more" );
                }
                ASSERT_TRUE( sizes[ 0 ] < sizes[ 1 ] && ( !TVirtualTexture::IsCompressionSupported() || sizes[ 2 ] * 3 < sizes[ 1 ] * 2 ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestVirtualTexturesOfScene( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Virtual textures: the scene binder makes the volumes of a scene when a material reads one, and tells what it leaves out" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddText( "field.scene.gucef.json", "{ \"version\" : 1, \"runtimeVirtualTextureVolumes\" : [ "
                                                     "{ \"name\" : \"ground\", \"node\" : \"Box\", \"kind\" : \"worldHeight+surface\", \"levels\" : 2, \"resolution\" : 64, \"size\" : [ 1, 1, 1 ], \"worldSize\" : [ 8, 4, 8 ] }, "
                                                     "{ \"name\" : \"lost\", \"node\" : \"Gone\", \"kind\" : \"surface\", \"worldSize\" : [ 8, 4, 8 ] }, "
                                                     "{ \"name\" : \"flat\", \"node\" : \"Box\", \"kind\" : \"surface\", \"worldSize\" : [ 8, 0, 8 ] } ] }" );
            {
                CMaterialTestScene scene( false );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Z, Ogre::Math::PI );
                MakeMatt( GroundDatablocks[ 0 ], TVector( 0.25f, 1.0f, 0.0f ) );
                Ogre::HlmsPbsDatablock* sampler = MakeMatt( SamplerDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                scene.AddItem( GroundDatablocks[ 0 ], TVector( 0.0f, 0.0f, -1.0f ), 5.0f );
                scene.AddItem( SamplerDatablock, TVector( 0.0f, 0.0f, 0.5f ), 1.0f );
                Ogre::SceneNode& root = *scene.GetSceneManager()->getRootSceneNode();
                root.createChildSceneNode( Ogre::SCENE_DYNAMIC, TVector::ZERO, Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ) )->setName( "Box" );

                PLUGINGLUE::OGRENEXT::COgreNextSceneBinder binder;
                ASSERT_TRUE( LoadJsonCodec() && binder.Load( "field.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                binder.Apply( *scene.GetSceneManager(), root, GUCEF_NULL, GUCEF_NULL );
                ASSERT_TRUE( 2 == binder.GetProblems().size() && 0 == binder.FindVirtualTexture( "ground" ) && -1 == binder.FindVirtualTexture( "lost" ) );
                binder.Update( scene.GetCamera(), 0.1f );
                ASSERT_FALSE( binder.GetVirtualTextures().IsCreated() );
                SetSampling( *hlms, *sampler, binder.FindVirtualTexture( "ground" ), TVirtualTexture::SAMPLE_BASE_COLOUR, GUCEF_NULL );
                binder.Update( scene.GetCamera(), 0.1f );
                ASSERT_TRUE( binder.GetVirtualTextures().IsCreated() && 1 == binder.GetVirtualTextures().GetVolumeCount() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 64, 255, 0 ) );
                binder.Clear();
                scene.Draw();
                ASSERT_TRUE( !binder.GetVirtualTextures().IsCreated() && scene.Is( 0.0f, 0.0f, 255, 255, 255 ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestVirtualTexturesOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestVirtualTexturePictures( renderer );
    TestVirtualTextureContent( renderer, 1, false );
    TestVirtualTextureContent( renderer, 4, false );
    TestVirtualTextureContent( renderer, 4, true );
    TestVirtualTextureDistance( renderer );
    TestVirtualTextureCost( renderer );
    TestVirtualTexturesOfScene( renderer );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextVirtualTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.VirtualTextures" );
    TestVirtualTextureLevels();
    RunOnMaterialTestRenderers( "Virtual texture tests", TestVirtualTexturesOnRenderer );
}

/*-------------------------------------------------------------------------*/
