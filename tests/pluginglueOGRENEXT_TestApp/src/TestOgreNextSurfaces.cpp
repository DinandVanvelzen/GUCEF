/*
 *  pluginglueOGRENEXT_TestApp: tests of the surfaces with layers and those that flow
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

#include <OgreCamera.h>
#include <OgreDecal.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreLight.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#include "pluginglueOGRENEXT_COgreNextDynamicMesh.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#include "pluginglueOGRENEXT_COgreNextDynamicMeshData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H
#include "pluginglueOGRENEXT_COgreNextFlowSurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H
#include "pluginglueOGRENEXT_COgreNextLayeredSurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRegionTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSurfaces.h"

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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Surface tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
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
typedef PLUGINGLUE::OGRENEXT::COgreNextFlowSurface          TFlow;
typedef PLUGINGLUE::OGRENEXT::COgreNextLayeredSurface       TLayered;
typedef PLUGINGLUE::OGRENEXT::COgreNextRegionTexture        TRegion;
typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook            TLook;
typedef PLUGINGLUE::OGRENEXT::COgreNextSurfaceMaterial      TSurface;
typedef MATERIAL::CSceneLookDefinition                      TDefinition;
typedef Ogre::Vector3                                       TVector;

const char* const GroundDatablock = "SurfaceGround";
const char* const WallDatablock = "SurfaceWall";
const char* const FlowDatablock = "SurfaceFlow";
const char* const CrustDatablock = "SurfaceCrust";
const char* const CasterDatablock = "SurfaceCaster";

/** The power of a light that shows the colour of a surface with the roughness 1 as it is when it shines from the camera: the diffuse term has the factor 1 / 1.51 */
const Float32 PlainPower = 3.14159265f * 1.51f;

const Float32 LayerTints[ 4 ][ 3 ] = { { 0.8f, 0.0f, 0.0f }, { 0.0f, 0.8f, 0.0f }, { 0.0f, 0.0f, 0.8f }, { 0.8f, 0.8f, 0.0f } };

/*-------------------------------------------------------------------------*/

/** A corner of a square: its place, normal and values */
class CCorner
{
    public:

    CCorner( const TVector& cornerPosition, const TVector& cornerNormal, Float32 x = 1.0f, Float32 y = 1.0f, Float32 z = 1.0f, Float32 w = 0.5f )
        : position( cornerPosition )
        , normal( cornerNormal )
    {
        const Float32 given[ 4 ] = { x, y, z, w };
        for ( UInt32 v=0; v<4; ++v )
            values[ v ] = (UInt8) ( given[ v ] * 255.0f + 0.5f );
    }

    TVector position;
    TVector normal;
    UInt8 values[ 4 ];
};

/*-------------------------------------------------------------------------*/

/** Adds a square whose corners go around against the clock */
void
AddSquare( TData& data, const CCorner& a, const CCorner& b, const CCorner& c, const CCorner& d )
{GUCEF_TRACE;

    const CCorner* const corners[ 4 ] = { &a, &b, &c, &d };
    UInt32 first = 0;
    for ( UInt32 i=0; i<4; ++i )
    {
        const UInt32 index = data.AddVertex( 0, corners[ i ]->position.ptr(), corners[ i ]->normal.ptr(), corners[ i ]->values );
        first = 0 == i ? index : first;
    }
    data.AddTriangle( 0, 0, first, first + 1, first + 2 );
    data.AddTriangle( 0, 0, first, first + 2, first + 3 );
}

/*-------------------------------------------------------------------------*/

/** Adds a flat square around the origin that looks up */
void
AddFloor( TData& data, Float32 size, Float32 height )
{GUCEF_TRACE;

    const Float32 h = size * 0.5f;
    AddSquare( data, CCorner( TVector( -h, height, h ), TVector::UNIT_Y ), CCorner( TVector( h, height, h ), TVector::UNIT_Y ),
                     CCorner( TVector( h, height, -h ), TVector::UNIT_Y ), CCorner( TVector( -h, height, -h ), TVector::UNIT_Y ) );
}

/*-------------------------------------------------------------------------*/

void
Show( TMesh& mesh, TData& data )
{GUCEF_TRACE;

    ASSERT_TRUE( mesh.Build( data ) && mesh.Upload( 1u << 30 ) > 0 && mesh.Swap() );
}

/*-------------------------------------------------------------------------*/

/** The camera looks down from the height 6: the right of the picture is +x and its lower side +z */
void
LookDown( const CMaterialTestScene& scene )
{GUCEF_TRACE;

    scene.GetCamera()->setPosition( 0.0f, 6.0f, 0.0f );
    scene.GetCamera()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
}

/*-------------------------------------------------------------------------*/

/** The PBS datablock of a surface. */
Ogre::HlmsPbsDatablock&
MakeSurfaceDatablock( const char* name )
{GUCEF_TRACE;

    return *MakeMaterialTestDatablock( name, TVector::UNIT_SCALE );
}

/*-------------------------------------------------------------------------*/

/** Ground without a reflection whose layers have plain colours, in the short form */
bool
MakePlainGround( CMaterialTestPbs& hlms, TLayered& surface, TLayered::EKind kind = TLayered::KIND_GROUND )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !surface.Create( hlms, MakeSurfaceDatablock( GroundDatablock ), kind, problem ) )
        return false;
    surface.SetShortForm();
    surface.SetReflection( 0.0f, 1.0f );
    surface.SetMapArea( -4.0f, -4.0f, 8.0f, 8.0f );
    for ( UInt32 l=0; l<4; ++l )
        surface.SetLayer( l, 1.0f, LayerTints[ l ] );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A map whose four quarters have one texel each: x to the right, y down */
void
FillQuarters( TRegion& map, UInt32 slice, const UInt8 texels[ 4 ][ 4 ] )
{GUCEF_TRACE;

    for ( UInt32 y=0; y<map.GetHeight(); ++y )
        for ( UInt32 x=0; x<map.GetWidth(); ++x )
            memcpy( map.GetPixels( slice ) + y * map.GetBytesPerRow() + x * 4, texels[ ( y * 2 / map.GetHeight() ) * 2 + x * 2 / map.GetWidth() ], 4 );
    map.MarkChanged( slice, 0, 0, map.GetWidth(), map.GetHeight() );
}

/*-------------------------------------------------------------------------*/

/** An array of pictures that repeat without a seam, with their mipmaps: 'kind' 0 colour with height, 1 normal, 2 roughness, occlusion, porosity and emission.
 *  Each slice has waves of another number and direction */
Ogre::TextureGpu*
MakePatternArray( const char* name, UInt32 kind, UInt32 slices )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textures->findTextureNoThrow( name );
    if ( GUCEF_NULL != texture )
        return texture;
    const UInt32 size = 64;
    const Float32 turn = 6.2831853f / size;
    Ogre::Image2 image;
    image.createEmptyImage( size, size, slices, Ogre::TextureTypes::Type2DArray, 0 == kind ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RGBA8_UNORM, 7 );
    for ( UInt32 s=0; s<slices; ++s )
        for ( UInt32 y=0; y<size; ++y )
            for ( UInt32 x=0; x<size; ++x )
            {
                const Float32 fx = (Float32) ( 1 + s % 4 ), fy = (Float32) ( 1 + ( s * 2 + 1 ) % 3 );
                const Float32 wave = sinf( x * turn * fx ) * sinf( y * turn * fy ) * 0.5f + 0.5f;
                const Float32 slopeX = cosf( x * turn * fx ) * sinf( y * turn * fy ) * 0.35f, slopeY = sinf( x * turn * fx ) * cosf( y * turn * fy ) * 0.35f;
                Ogre::ColourValue texel( 0.6f + 0.4f * wave, 0.6f + 0.4f * wave, 0.6f + 0.4f * wave, wave );
                if ( 1 == kind )
                    texel = Ogre::ColourValue( 0.5f - slopeX * 0.5f, 0.5f - slopeY * 0.5f, 1.0f, 1.0f );
                if ( 2 == kind )
                    texel = Ogre::ColourValue( 0.9f - 0.2f * wave, 0.7f + 0.3f * wave, 0.8f, 0.0f );
                image.setColourAt( texel, x, y, s );
            }
    for ( UInt32 m=1; m<image.getNumMipmaps(); ++m )
        for ( UInt32 s=0; s<slices; ++s )
            for ( UInt32 y=0; y<( size >> m ); ++y )
                for ( UInt32 x=0; x<( size >> m ); ++x )
                {
                    const UInt8 finer = (UInt8) ( m - 1 );
                    const Ogre::ColourValue sum = image.getColourAt( x * 2, y * 2, s, finer ) + image.getColourAt( x * 2 + 1, y * 2, s, finer ) + image.getColourAt( x * 2, y * 2 + 1, s, finer ) + image.getColourAt( x * 2 + 1, y * 2 + 1, s, finer );
                    image.setColourAt( sum * 0.25f, x, y, s, (UInt8) m );
                }
    texture = textures->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
    texture->setResolution( size, size, slices );
    texture->setNumMipmaps( image.getNumMipmaps() );
    texture->setPixelFormat( image.getPixelFormat() );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    for ( UInt8 m=0; m<image.getNumMipmaps(); ++m )
        image.uploadTo( texture, m, m );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
TestLayers( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layered surface: the weights select the kinds of ground and their layers, also of the second slice, and a change of the map is in the picture" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                LookDown( scene );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Y, PlainPower );
                CORE::CString problem;
                TRegion weights;
                ASSERT_TRUE( weights.Create( "SurfaceWeights", 64, 64, 2, TRegion::FORMAT_RGBA8, problem ) );
                static const UInt8 first[ 4 ][ 4 ] = { { 255, 0, 0, 0 }, { 0, 255, 0, 0 }, { 0, 0, 255, 0 }, { 0, 0, 0, 0 } };
                static const UInt8 second[ 4 ][ 4 ] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 255, 0, 0 } };
                FillQuarters( weights, 0, first );
                FillQuarters( weights, 1, second );
                weights.Upload( 1u << 30 );
                TLayered surface;
                ASSERT_TRUE( MakePlainGround( *hlms, surface ) );
                surface.SetGroundKindCount( 6 );
                surface.SetGroundKind( 5, 3, 3 );
                ASSERT_TRUE( surface.SetTexture( TLayered::TEXTURE_WEIGHTS, weights.GetTexture() ) );
                surface.Apply();
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "ground", TVector::ZERO, true );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                TData data;
                AddFloor( data, 4.6f, 0.0f );
                Show( mesh, data );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 204, 0, 0 ) && scene.Is( 1.0f, 1.0f, 0, 204, 0 ) && scene.Is( -1.0f, -1.0f, 0, 0, 204 ) && scene.Is( 1.0f, -1.0f, 204, 204, 0 ) );
                ASSERT_TRUE( scene.Is( 2.45f, 0.0f, 0, 0, 0 ) );

                // values without Apply(), the map without anything
                const Float32 grey[ 3 ] = { 0.4f, 0.4f, 0.4f };
                surface.SetLayer( 0, 1.0f, grey );
                const UInt8 texel[ 4 ] = { 0, 0, 255, 0 };
                UInt8 pixels[ 16 * 16 * 4 ];
                for ( UInt32 i=0; i<256; ++i )
                    memcpy( pixels + i * 4, texel, 4 );
                weights.Write( 0, 36, 20, 8, 8, pixels, 64 );
                weights.Upload( 1u << 30 );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 102, 102, 102 ) && scene.Is( 1.0f, 1.0f, 0, 0, 204 ) && scene.Is( 2.0f, 2.0f, 0, 204, 0 ) );

                // the text of the application and its values
                const Float32 half[ 4 ] = { 0.5f, 1.0f, 1.0f, 0.0f };
                surface.SetUserValue( 1, half );
                surface.SetCode( CORE::CString( "gucefSurfaceBaseColor *= GUCEF_SURFACE_VALUE( " ) + CORE::ToString( surface.GetUserValueIndex() + 1 ) + " ).xyz;" );
                surface.Apply();
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 51, 102, 102 ) );

                // the borders blend by the heights: without heights and with a wide band both halves are mixed at the border
                surface.SetCode( CORE::CString() );
                surface.SetDetail( 2, false );
                surface.SetBlending( 1.0f, 0.0f, 0.0f );
                surface.SetLayer( 0, 1.0f, LayerTints[ 0 ] );
                surface.Apply();
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 204, 0, 0 ) && scene.Byte( 0.0f, 2.0f, 0 ) > 50 && scene.Byte( 0.0f, 2.0f, 1 ) > 50 );

                mesh.Destroy();
                surface.Release();
                ASSERT_TRUE( !surface.IsCreated() && GUCEF_NULL == surface.GetDatablock() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestState( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layered surface: burnt, wet, hot and dusty places, the stages of the cracks, steep places, the values of the vertices" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                LookDown( scene );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Y, PlainPower );
                CORE::CString problem;
                TRegion state, stress;
                ASSERT_TRUE( state.Create( "SurfaceState", 64, 64, 1, TRegion::FORMAT_RGBA8, problem ) && stress.Create( "SurfaceStress", 64, 64, 1, TRegion::FORMAT_R8, problem ) );
                static const UInt8 states[ 4 ][ 4 ] = { { 255, 0, 0, 0 }, { 0, 255, 0, 0 }, { 0, 0, 255, 0 }, { 0, 0, 0, 255 } };
                FillQuarters( state, 0, states );
                state.Upload( 1u << 30 );
                stress.Upload( 1u << 30 );
                TLayered surface;
                ASSERT_TRUE( MakePlainGround( *hlms, surface ) );
                const Float32 burnt[ 3 ] = { 0.5f, 0.5f, 0.5f }, dust[ 3 ] = { 0.2f, 0.3f, 0.4f }, heat[ 3 ] = { 0.5f, 0.25f, 0.0f };
                surface.SetBurnt( burnt, 1.0f );
                surface.SetDust( dust, 1.0f );
                surface.SetHeat( heat, 0.0f );
                surface.SetWet( 0.5f, 1.0f );
                surface.SetLayerSurface( 0, 1.0f, 0.0f, 1.0f, 1.0f );
                surface.SetTexture( TLayered::TEXTURE_STATE, state.GetTexture() );
                surface.Apply();
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "ground", TVector::ZERO, true );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                TData data;
                AddFloor( data, 4.6f, 0.0f );
                Show( mesh, data );
                scene.Draw();
                // the porosity without a texture is 0.5 * 1 * 2; the heat is 1.3 - 0.3 * 0.5 at the height 0.5, at most 1
                ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 102, 0, 0 ) && scene.Is( 1.0f, 1.0f, 102, 0, 0 ) && scene.Is( -1.0f, -1.0f, 255, 64, 0 ) && scene.Is( 1.0f, -1.0f, 51, 77, 102 ) );

                // the stress: nothing, then lines, then cracks, then light in wide ones. Each stage has more of it than the one before
                surface.SetTexture( TLayered::TEXTURE_STATE, GUCEF_NULL );
                surface.EnableFeature( TLayered::FEATURE_STRESS, true );
                surface.SetTexture( TLayered::TEXTURE_STRESS, stress.GetTexture() );
                surface.Apply();
                UInt32 dark[ 5 ], light[ 5 ];
                for ( UInt32 stage=0; stage<5; ++stage )
                {
                    const UInt8 value = (UInt8) ( stage * 255 / 4 );
                    stress.Fill( &value );
                    stress.Upload( 1u << 30 );
                    scene.Draw();
                    dark[ stage ] = light[ stage ] = 0;
                    for ( Int32 y=-50; y<50; ++y )
                        for ( Int32 x=-50; x<50; ++x )
                        {
                            const Int32 red = scene.Byte( x * 0.04f, y * 0.04f, 0 ), blue = scene.Byte( x * 0.04f, y * 0.04f, 2 );
                            dark[ stage ] += red < 120 ? 1 : 0;
                            light[ stage ] += blue > 60 ? 1 : 0;
                        }
                    SaveMaterialTestPicture( CORE::CString( "stress" ) + CORE::ToString( stage ) + "_" + renderer, scene.GetPicture() );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Surface tests on " << renderer << ": the stages of the stress have dark pixels " << dark[ 0 ] << "," << dark[ 1 ] << "," << dark[ 2 ] << "," << dark[ 3 ] << "," << dark[ 4 ]
                                                           << " and light ones " << light[ 0 ] << "," << light[ 1 ] << "," << light[ 2 ] << "," << light[ 3 ] << "," << light[ 4 ] );
                ASSERT_TRUE( 0 == dark[ 0 ] && 0 == light[ 0 ] && 0 == dark[ 1 ] && light[ 1 ] == 0 && dark[ 2 ] > 100 && light[ 2 ] < light[ 3 ] && light[ 3 ] > 300 && light[ 4 ] >= light[ 3 ] );

                // a steep place has the second layer; the first value of the vertices is the occlusion of the light from around
                surface.SetTexture( TLayered::TEXTURE_STRESS, GUCEF_NULL );
                surface.EnableFeature( TLayered::FEATURE_SLOPE, true );
                surface.SetGroundKind( 0, 1, 2 );
                surface.Apply();
                scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue::White * Ogre::Math::PI, Ogre::ColourValue::White * Ogre::Math::PI, TVector::UNIT_Y );
                scene.GetSceneManager()->destroyAllLights();
                data.Clear( 1, 1 );
                AddSquare( data, CCorner( TVector( -2.0f, 0.0f, 2.0f ), TVector::UNIT_Y ), CCorner( TVector( 0.0f, 0.0f, 2.0f ), TVector::UNIT_Y ), CCorner( TVector( 0.0f, 0.0f, -2.0f ), TVector::UNIT_Y ), CCorner( TVector( -2.0f, 0.0f, -2.0f ), TVector::UNIT_Y ) );
                const TVector steep = TVector( 1.0f, 1.0f, 0.0f ).normalisedCopy();
                AddSquare( data, CCorner( TVector( 0.0f, 0.0f, 2.0f ), steep, 0.5f ), CCorner( TVector( 2.0f, -2.0f, 2.0f ), steep, 0.5f ), CCorner( TVector( 2.0f, -2.0f, -2.0f ), steep, 0.5f ), CCorner( TVector( 0.0f, 0.0f, -2.0f ), steep, 0.5f ) );
                Show( mesh, data );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.0f, 0.0f, 0, 204, 0, 4 ) && scene.Is( 0.8f, 0.0f, 0, 0, 102, 6 ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestWall( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layered surface: a wall has its strata at the heights of the world and its cover where it is flat" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Z, PlainPower );
                TLayered surface;
                ASSERT_TRUE( MakePlainGround( *hlms, surface, TLayered::KIND_WALL ) );
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f }, half[ 3 ] = { 0.5f, 0.5f, 0.5f };
                surface.SetLayer( 0, 1.0f, white );
                surface.SetWallLayers( 0, 1, 2, 0.45f, 0.7f );
                surface.SetStrata( 3, 0.5f, 0.0f, 0.0f, 0.0f );
                // 512 / 0.5 = 1024 strata are below the height 0, which is the second of three
                surface.SetStratum( 0, half, false );
                surface.SetStratum( 1, white, false );
                surface.SetStratum( 2, white, true );
                surface.Apply();
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "wall", TVector::ZERO, true );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                TData data;
                AddSquare( data, CCorner( TVector( -2.0f, -2.0f, 0.0f ), TVector::UNIT_Z ), CCorner( TVector( 2.0f, -2.0f, 0.0f ), TVector::UNIT_Z ), CCorner( TVector( 2.0f, 2.0f, 0.0f ), TVector::UNIT_Z ), CCorner( TVector( -2.0f, 2.0f, 0.0f ), TVector::UNIT_Z ) );
                Show( mesh, data );
                scene.Draw();
                for ( Int32 band=-3; band<3; ++band )
                {
                    const UInt32 stratum = (UInt32) ( band + 1024 ) % 3;
                    const Float32 height = band * 0.5f + 0.3f;
                    ASSERT_TRUE( 0 == stratum ? scene.Is( 0.5f, height, 128, 128, 128 ) : ( 1 == stratum ? scene.Is( 0.5f, height, 255, 255, 255 ) : scene.Is( 0.5f, height, 0, 204, 0 ) ) );
                }
                // the same wall as a floor has the cover
                scene.GetSceneManager()->destroyAllLights();
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Y, PlainPower );
                LookDown( scene );
                data.Clear( 1, 1 );
                AddFloor( data, 4.0f, 0.0f );
                Show( mesh, data );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.5f, 0.5f, 0, 0, 204 ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTransition( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Surfaces: the first user value of the object moves the vertices from the place of their offset to their own, in the shadow too" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( true );
                LookDown( scene );
                Ogre::HlmsPbsDatablock* matt = MakeMaterialTestDatablock( CasterDatablock, TVector( 0.0f, 1.0f, 0.0f ) );
                matt->setSpecular( TVector::ZERO );
                scene.AddItem( CasterDatablock, TVector( 0.0f, -1.0f, 0.0f ), 9.0f )->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 1.0f, -1.0f, 0.0f ), PlainPower * 1.4142f );
                TLayered surface;
                ASSERT_TRUE( MakePlainGround( *hlms, surface ) );
                surface.SetTransition( true );
                surface.Apply();
                PLUGINGLUE::OGRENEXT::COgreNextObjectData record;
                record.SetUserValue( 0, 0.0f );
                const UInt32 index = hlms->GetObjectData().Create( record );
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "moving", TVector::ZERO, false );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                mesh.SetObjectData( index );
                TData data;
                data.Clear( 1, 1 );
                AddFloor( data, 1.0f, 0.0f );
                // from the left
                Float32 offsets[ 12 ];
                for ( UInt32 v=0; v<4; ++v )
                {
                    offsets[ v * 3 ] = -1.5f;
                    offsets[ v * 3 + 1 ] = offsets[ v * 3 + 2 ] = 0.0f;
                }
                data.SetOffsets( 0, 0, offsets, 4 );
                Show( mesh, data );
                for ( UInt32 step=0; step<3; ++step )
                {
                    const Float32 way = step * 0.5f, place = -1.5f * ( 1.0f - way );
                    record.SetUserValue( 0, way );
                    ASSERT_TRUE( hlms->GetObjectData().Update( index, record ) );
                    scene.Draw();
                    ASSERT_TRUE( scene.Is( place - 0.4f, 0.0f, 204, 0, 0, 4 ) && scene.Is( place + 0.4f, 0.0f, 204, 0, 0, 4 ) );
                    SaveMaterialTestPicture( CORE::CString( "transition" ) + CORE::ToString( step ) + "_" + renderer, scene.GetPicture() );
                    // the shadow is 1 to the right on the floor below, which is 6/7 as large in the picture
                    ASSERT_TRUE( scene.Is( ( place + 1.2f ) * 6.0f / 7.0f, 0.0f, 0, 0, 0, 12 ) && scene.Byte( ( place + 1.8f ) * 6.0f / 7.0f, 0.0f, 1 ) > 200 && scene.Byte( ( place - 1.0f ) * 6.0f / 7.0f, 0.0f, 1 ) > 200 );
                }
                hlms->GetObjectData().Release( index );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Fills a map of the speed with one value */
void
FillFlow( TRegion& map, Float32 x, Float32 z, Float32 temperature )
{GUCEF_TRACE;

    const UInt16 texel[ 4 ] = { TRegion::ToHalf( x ), TRegion::ToHalf( z ), TRegion::ToHalf( temperature ), 0 };
    map.Fill( texel );
    map.Upload( 1u << 30 );
}

/*-------------------------------------------------------------------------*/

/** The way along x in pixels by which the second picture has to go back to be the first one, from the least sum of squares */
Int32
FindShift( const Ogre::Image2& first, const Ogre::Image2& second, Int32 most, UInt32 channel )
{GUCEF_TRACE;

    const Int32 size = (Int32) first.getWidth();
    Float64 best = 1.0e30;
    Int32 found = 0;
    for ( Int32 step=0; step<=most*2; ++step )
    {
        // from 0 to both sides, so that a picture without a pattern has not moved
        const Int32 shift = 0 == step % 2 ? -step / 2 : ( step + 1 ) / 2;
        Float64 sum = 0.0;
        for ( Int32 y=size/4; y<size*3/4; ++y )
            for ( Int32 x=size/4; x<size*3/4; ++x )
            {
                const Float64 a = static_cast< const UInt8* >( first.getData( 0 ).at( (size_t) x, (size_t) y, 0 ) )[ channel ];
                const Float64 b = static_cast< const UInt8* >( second.getData( 0 ).at( (size_t) ( x + shift ), (size_t) y, 0 ) )[ channel ];
                sum += ( a - b ) * ( a - b );
            }
        if ( sum < best )
        {
            best = sum;
            found = shift;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
TestFlow( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Flow surface: the pattern moves by the speed of the map, stands when the time does, and tells the speed by its lines" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                CMaterialTestScene scene( false, GUCEF_NULL, 256 );
                LookDown( scene );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Y, PlainPower );
                CORE::CString problem;
                TRegion speeds;
                ASSERT_TRUE( speeds.Create( CORE::CString( "SurfaceFlowMap" ) + CORE::ToString( kind ), 32, 32, 1, TRegion::FORMAT_RGBA16_FLOAT, problem ) );
                TFlow surface;
                ASSERT_TRUE( surface.Create( *hlms, MakeSurfaceDatablock( FlowDatablock ), 0 == kind ? TFlow::KIND_LIQUID : TFlow::KIND_CRUST, problem ) );
                surface.SetMapArea( -4.0f, -4.0f, 8.0f, 8.0f );
                surface.SetTexture( TFlow::TEXTURE_FLOW, speeds.GetTexture() );
                surface.SetReflection( 1.0f, 0.0f, 1.33f );
                surface.EnableFeature( TFlow::FEATURE_FOAM, false );
                surface.EnableFeature( TFlow::FEATURE_TEMPERATURE, true );
                surface.SetPattern( 4.0f, 0.3f, 1.0f, 2.2f );
                surface.SetCrust( LayerTints[ 1 ], 1.0f, 1.0f );
                surface.Apply();
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "flow", TVector::ZERO, true );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                TData data;
                AddFloor( data, 5.2f, 0.0f );
                Show( mesh, data );

                const Float32 metresPerPixel = 12.0f * 0.414213562f / 256.0f;
                Float32 white[ 3 ];
                for ( UInt32 s=0; s<3; ++s )
                {
                    static const Float32 fast[ 3 ] = { 0.0f, 0.4f, 1.2f };
                    FillFlow( speeds, fast[ s ], 0.0f, 0.5f );
                    hlms->GetGraphPassData().SetTime( 20.0f, 20.0f, 0.0f );
                    scene.Draw();
                    const Ogre::Image2 before( scene.GetPicture() );
                    SaveMaterialTestPicture( CORE::CString( 0 == kind ? "liquid" : "crust" ) + CORE::ToString( s ) + "_" + renderer, before );
                    Float32 mean = 0.0f;
                    hlms->GetGraphPassData().SetTime( 25.0f, 20.0f, 0.0f );
                    scene.Draw();
                    ASSERT_TRUE( 0.0f == CompareMaterialTestPictures( before, scene.GetPicture(), 0, mean ) && 0.0f == mean );
                    const Float32 step = 0.25f;
                    hlms->GetGraphPassData().SetTime( 20.0f + step, 20.0f + step, step );
                    scene.Draw();
                    const Int32 shift = FindShift( before, scene.GetPicture(), 40, 1 );
                    const Int32 expected = (Int32) ( fast[ s ] * step / metresPerPixel + 0.5f );
                    UInt64 sum = 0;
                    for ( UInt32 y=64; y<192; ++y )
                        for ( UInt32 x=64; x<192; ++x )
                            sum += static_cast< const UInt8* >( before.getData( 0 ).at( x, y, 0 ) )[ 0 ];
                    white[ s ] = (Float32) sum / ( 128.0f * 128.0f );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Surface tests on " << renderer << ": kind " << kind << " with " << fast[ s ] << " metres per second goes " << shift << " pixels, expected " << expected << "; mean red " << white[ s ] );
                    ASSERT_TRUE( abs( shift - expected ) <= 1 + expected / 10 );
                }
                if ( 0 == kind )
                    ASSERT_TRUE( white[ 0 ] < white[ 1 ] && white[ 1 ] < white[ 2 ] );
                hlms->GetGraphPassData().SetTime( 0.0f, 0.0f, 0.0f );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Flow surface: deep places are darker and less transparent, the bank has no opacity, foam lies where the vertices tell it" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                LookDown( scene );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector::NEGATIVE_UNIT_Y, PlainPower );
                Ogre::HlmsPbsDatablock* bed = MakeMaterialTestDatablock( CasterDatablock, TVector::ZERO );
                bed->setSpecular( TVector::ZERO );
                bed->setEmissive( TVector( 1.0f, 0.0f, 0.0f ) );
                scene.AddItem( CasterDatablock, TVector( 0.0f, -1.0f, 0.0f ), 9.0f )->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
                CORE::CString problem;
                TFlow surface;
                ASSERT_TRUE( surface.Create( *hlms, MakeSurfaceDatablock( FlowDatablock ), TFlow::KIND_LIQUID, problem ) );
                const Float32 shallow[ 3 ] = { 0.0f, 0.4f, 0.0f }, deep[ 3 ] = { 0.0f, 0.0f, 0.4f }, white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                surface.SetLiquidColours( shallow, 0.5f, deep, 1.0f );
                surface.SetDepth( 4.0f, 0.8f );
                surface.SetFoam( white, 1.0f, 0.2f );
                surface.SetReflection( 1.0f, 0.0f, 1.33f );
                surface.Apply();
                TMesh mesh;
                mesh.Create( *scene.GetSceneManager(), "pool", TVector::ZERO, true );
                mesh.SetDatablock( 0, surface.GetDatablock() );
                TData data;
                data.Clear( 1, 1 );
                // stripes along z: no depth, shallow, deep, and foam at an obstacle
                static const Float32 values[ 4 ][ 4 ] = { { 0.0f, 1.0f, 1.0f, 1.0f }, { 0.1f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f } };
                for ( UInt32 s=0; s<4; ++s )
                {
                    const Float32 left = -2.0f + s, *v = values[ s ];
                    AddSquare( data, CCorner( TVector( left, 0.0f, 2.0f ), TVector::UNIT_Y, v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] ), CCorner( TVector( left + 1.0f, 0.0f, 2.0f ), TVector::UNIT_Y, v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] ),
                                     CCorner( TVector( left + 1.0f, 0.0f, -2.0f ), TVector::UNIT_Y, v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] ), CCorner( TVector( left, 0.0f, -2.0f ), TVector::UNIT_Y, v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] ) );
                }
                Show( mesh, data );
                scene.Draw();
                SaveMaterialTestPicture( CORE::CString( "pool_" ) + renderer, scene.GetPicture() );
                ASSERT_TRUE( scene.Is( -1.5f, 0.0f, 255, 0, 0 ) );
                ASSERT_TRUE( scene.Byte( -0.5f, 0.0f, 0 ) > 90 && scene.Byte( -0.5f, 0.0f, 0 ) < 200 && scene.Byte( -0.5f, 0.0f, 1 ) > 30 );
                ASSERT_TRUE( scene.Byte( 0.5f, 0.0f, 0 ) < 20 && scene.Byte( 0.5f, 0.0f, 2 ) > 70 && scene.Byte( 0.5f, 0.0f, 1 ) < 20 );
                ASSERT_TRUE( scene.Byte( 1.5f, 0.0f, 0 ) > 200 && scene.Byte( 1.5f, 0.0f, 1 ) > 180 && scene.Byte( 1.5f, 0.0f, 2 ) > 180 );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A valley: ground on two heights, a wall between them, a channel with something that flows, and a pillar. With all textures and all parts of the surfaces */
class CValley
{
    public:

    CValley( void )
        : weights()
        , state()
        , stress()
        , speeds()
        , ground()
        , wall()
        , flow()
        , groundMesh()
        , wallMesh()
        , flowMesh()
    {
    }

    ~CValley()
    {
        groundMesh.Destroy();
        wallMesh.Destroy();
        flowMesh.Destroy();
        ground.Release();
        wall.Release();
        flow.Release();
    }

    bool Create( CMaterialTestPbs& hlms, Ogre::SceneManager& sceneManager, bool isFull, TFlow::EKind flowKind, CORE::CString& problem );

    TRegion weights;
    TRegion state;
    TRegion stress;
    TRegion speeds;
    TLayered ground;
    TLayered wall;
    TFlow flow;
    TMesh groundMesh;
    TMesh wallMesh;
    TMesh flowMesh;

    private:

    CValley( const CValley& src );              /**< not implemented */
    CValley& operator=( const CValley& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

bool
CValley::Create( CMaterialTestPbs& hlms, Ogre::SceneManager& sceneManager, bool isFull, TFlow::EKind flowKind, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !weights.Create( "ValleyWeights", 64, 64, 2, TRegion::FORMAT_RGBA8, problem ) || !state.Create( "ValleyState", 64, 64, 1, TRegion::FORMAT_RGBA8, problem ) ||
         !stress.Create( "ValleyStress", 64, 64, 1, TRegion::FORMAT_R8, problem ) || !speeds.Create( "ValleySpeeds", 64, 64, 1, TRegion::FORMAT_RGBA16_FLOAT, problem ) )
        return false;
    // the maps lie on 16 x 16 metres around the origin
    for ( UInt32 y=0; y<64; ++y )
        for ( UInt32 x=0; x<64; ++x )
        {
            const Float32 wx = ( x + 0.5f ) / 4.0f - 8.0f, wz = ( y + 0.5f ) / 4.0f - 8.0f;
            UInt8* weight = weights.GetPixels( 0 ) + y * weights.GetBytesPerRow() + x * 4;
            const Float32 patch = sinf( wx * 0.9f ) * cosf( wz * 0.7f );
            weight[ 0 ] = patch < 0.0f ? 255 : 0;
            weight[ 1 ] = patch < 0.0f || patch > 0.5f ? 0 : 255;
            weight[ 2 ] = patch > 0.5f ? 255 : 0;
            UInt8* what = state.GetPixels( 0 ) + y * state.GetBytesPerRow() + x * 4;
            const Float32 burnt = 1.0f - sqrtf( ( wx - 3.0f ) * ( wx - 3.0f ) + ( wz - 3.0f ) * ( wz - 3.0f ) ) / 2.0f;
            const Float32 hot = 1.0f - sqrtf( ( wx + 4.5f ) * ( wx + 4.5f ) + ( wz - 4.0f ) * ( wz - 4.0f ) ) / 1.5f;
            what[ 0 ] = (UInt8) ( burnt > 0.0f ? std::min( 255.0f, burnt * 400.0f ) : 0.0f );
            what[ 1 ] = wz > -1.6f && wz < 1.6f ? 200 : 0;
            what[ 2 ] = (UInt8) ( hot > 0.0f ? std::min( 255.0f, hot * 400.0f ) : 0.0f );
            what[ 3 ] = wx > 5.5f ? 220 : 0;
            stress.GetPixels( 0 )[ y * stress.GetBytesPerRow() + x ] = (UInt8) ( wx < -2.0f && wz > 5.0f ? 191 : 0 );
            UInt16* speed = reinterpret_cast< UInt16* >( speeds.GetPixels( 0 ) + y * speeds.GetBytesPerRow() + x * 8 );
            speed[ 0 ] = TRegion::ToHalf( 0.9f );
            speed[ 1 ] = 0;
            speed[ 2 ] = TRegion::ToHalf( 0.7f );
            speed[ 3 ] = 0;
        }
    for ( UInt32 m=0; m<4; ++m )
    {
        TRegion& map = 0 == m ? weights : ( 1 == m ? state : ( 2 == m ? stress : speeds ) );
        map.Upload( 1u << 30 );
    }

    static const Float32 tints[ 4 ][ 3 ] = { { 0.30f, 0.34f, 0.18f }, { 0.42f, 0.36f, 0.26f }, { 0.36f, 0.36f, 0.38f }, { 0.46f, 0.38f, 0.30f } };
    Ogre::TextureGpu* const colours = MakePatternArray( "ValleyColours", 0, 4 );
    Ogre::TextureGpu* const normals = MakePatternArray( "ValleyNormals", 1, 4 );
    Ogre::TextureGpu* const surfaces = MakePatternArray( "ValleySurfaces", 2, 4 );
    for ( UInt32 s=0; s<2; ++s )
    {
        TLayered& surface = 0 == s ? ground : wall;
        if ( !surface.Create( hlms, MakeSurfaceDatablock( 0 == s ? GroundDatablock : WallDatablock ), 0 == s ? TLayered::KIND_GROUND : TLayered::KIND_WALL, problem ) )
            return false;
        surface.SetMapArea( -8.0f, -8.0f, 16.0f, 16.0f );
        for ( UInt32 l=0; l<4; ++l )
            surface.SetLayer( l, 2.0f, tints[ l ] );
        surface.SetTexture( TLayered::TEXTURE_COLOUR, colours );
        surface.SetTexture( TLayered::TEXTURE_NORMAL, normals );
        surface.SetTexture( TLayered::TEXTURE_SURFACE, surfaces );
        surface.SetTexture( TLayered::TEXTURE_STATE, state.GetTexture() );
        if ( 0 == s )
        {
            surface.SetTexture( TLayered::TEXTURE_WEIGHTS, weights.GetTexture() );
            surface.SetTexture( TLayered::TEXTURE_STRESS, stress.GetTexture() );
            surface.SetTexture( TLayered::TEXTURE_VARIATION, MakePatternArray( "ValleyVariation", 0, 1 ) );
            surface.SetGroundKindCount( 5 );
            for ( UInt32 k=0; k<4; ++k )
                surface.SetGroundKind( k, k, 2 );
        }
        else
        {
            surface.SetWallLayers( 2, 3, 0, 0.45f, 0.7f );
            surface.SetStrata( 5, 0.45f, 0.1f, 0.35f, 0.6f );
            for ( UInt32 b=0; b<5; ++b )
            {
                const Float32 bright = 0.7f + 0.15f * ( b * 3 % 5 );
                const Float32 band[ 3 ] = { bright, bright * 0.93f, bright * 0.85f };
                surface.SetStratum( b, band, 1 == b % 2 );
            }
        }
        surface.EnableFeature( TLayered::FEATURE_HEX_TILING, isFull );
        if ( !isFull )
            surface.SetShortForm();
        surface.Apply();
    }
    if ( !flow.Create( hlms, MakeSurfaceDatablock( FlowDatablock ), flowKind, problem ) )
        return false;
    flow.SetMapArea( -8.0f, -8.0f, 16.0f, 16.0f );
    flow.SetTexture( TFlow::TEXTURE_FLOW, speeds.GetTexture() );
    flow.SetTexture( TFlow::TEXTURE_NORMAL, normals );
    flow.SetTexture( TFlow::TEXTURE_COLOUR, colours );
    flow.EnableFeature( TFlow::FEATURE_TEMPERATURE, true );
    flow.SetDepth( 1.0f, 0.3f );
    flow.Apply();

    // the lower ground around the channel, the higher one behind it
    TData data;
    data.Clear( 1, 1 );
    const TVector up = TVector::UNIT_Y, front = TVector::UNIT_Z, back = TVector::NEGATIVE_UNIT_Z;
    const Float32 left = -8.0f, right = 8.0f;
    AddSquare( data, CCorner( TVector( left, 0.0f, 8.0f ), up ), CCorner( TVector( right, 0.0f, 8.0f ), up ), CCorner( TVector( right, 0.0f, 1.2f ), up ), CCorner( TVector( left, 0.0f, 1.2f ), up ) );
    AddSquare( data, CCorner( TVector( left, 0.0f, -1.2f ), up ), CCorner( TVector( right, 0.0f, -1.2f ), up ), CCorner( TVector( right, 0.0f, -3.0f ), up, 0.3f ), CCorner( TVector( left, 0.0f, -3.0f ), up, 0.3f ) );
    AddSquare( data, CCorner( TVector( left, -1.0f, 1.2f ), up ), CCorner( TVector( right, -1.0f, 1.2f ), up ), CCorner( TVector( right, -1.0f, -1.2f ), up ), CCorner( TVector( left, -1.0f, -1.2f ), up ) );
    AddSquare( data, CCorner( TVector( left, 2.5f, -3.0f ), up ), CCorner( TVector( right, 2.5f, -3.0f ), up ), CCorner( TVector( right, 2.5f, -8.0f ), up ), CCorner( TVector( left, 2.5f, -8.0f ), up ) );
    groundMesh.Create( sceneManager, "valley ground", TVector::ZERO, true );
    groundMesh.SetDatablock( 0, ground.GetDatablock() );
    Show( groundMesh, data );
    data.Clear( 1, 1 );
    AddSquare( data, CCorner( TVector( left, 0.0f, -3.0f ), front, 0.4f, 1.0f, 0.0f ), CCorner( TVector( right, 0.0f, -3.0f ), front, 0.4f, 1.0f, 0.0f ), CCorner( TVector( right, 2.5f, -3.0f ), front ), CCorner( TVector( left, 2.5f, -3.0f ), front ) );
    AddSquare( data, CCorner( TVector( left, -1.0f, -1.2f ), front, 0.4f, 1.0f, 0.0f ), CCorner( TVector( right, -1.0f, -1.2f ), front, 0.4f, 1.0f, 0.0f ), CCorner( TVector( right, 0.0f, -1.2f ), front ), CCorner( TVector( left, 0.0f, -1.2f ), front ) );
    AddSquare( data, CCorner( TVector( right, -1.0f, 1.2f ), back, 0.4f, 1.0f, 0.0f ), CCorner( TVector( left, -1.0f, 1.2f ), back, 0.4f, 1.0f, 0.0f ), CCorner( TVector( left, 0.0f, 1.2f ), back ), CCorner( TVector( right, 0.0f, 1.2f ), back ) );
    // a pillar
    const TVector sides[ 4 ] = { TVector::UNIT_Z, TVector::UNIT_X, TVector::NEGATIVE_UNIT_Z, TVector::NEGATIVE_UNIT_X };
    for ( UInt32 s=0; s<4; ++s )
    {
        const TVector middle = TVector( 1.0f, 0.0f, 4.0f ) + sides[ s ] * 0.5f, across = sides[ ( s + 1 ) % 4 ] * 0.5f, high( 0.0f, 1.8f, 0.0f );
        AddSquare( data, CCorner( middle - across, sides[ s ], 0.5f, 1.0f, 0.0f ), CCorner( middle + across, sides[ s ], 0.5f, 1.0f, 0.0f ), CCorner( middle + across + high, sides[ s ] ), CCorner( middle - across + high, sides[ s ] ) );
    }
    AddSquare( data, CCorner( TVector( 0.5f, 1.8f, 4.5f ), up ), CCorner( TVector( 1.5f, 1.8f, 4.5f ), up ), CCorner( TVector( 1.5f, 1.8f, 3.5f ), up ), CCorner( TVector( 0.5f, 1.8f, 3.5f ), up ) );
    wallMesh.Create( sceneManager, "valley wall", TVector::ZERO, true );
    wallMesh.SetDatablock( 0, wall.GetDatablock() );
    Show( wallMesh, data );
    data.Clear( 1, 1 );
    AddSquare( data, CCorner( TVector( left, -0.3f, 1.2f ), up, 0.7f, 0.0f, 1.0f, 1.0f ), CCorner( TVector( right, -0.3f, 1.2f ), up, 0.7f, 0.0f, 1.0f, 1.0f ), CCorner( TVector( right, -0.3f, 0.0f ), up, 0.7f, 1.0f, 1.0f, 1.0f ), CCorner( TVector( left, -0.3f, 0.0f ), up, 0.7f, 1.0f, 1.0f, 1.0f ) );
    AddSquare( data, CCorner( TVector( left, -0.3f, 0.0f ), up, 0.7f, 1.0f, 1.0f, 1.0f ), CCorner( TVector( right, -0.3f, 0.0f ), up, 0.7f, 1.0f, 1.0f, 1.0f ), CCorner( TVector( right, -0.3f, -1.2f ), up, 0.7f, 0.0f, 1.0f, 1.0f ), CCorner( TVector( left, -0.3f, -1.2f ), up, 0.7f, 0.0f, 1.0f, 1.0f ) );
    flowMesh.Create( sceneManager, "valley flow", TVector::ZERO, true );
    flowMesh.SetDatablock( 0, flow.GetDatablock() );
    if ( TFlow::KIND_LIQUID == flowKind )
        flowMesh.SetRenderQueueGroup( TLook::AfterOpaqueQueue );
    Show( flowMesh, data );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The pictures of the first renderer, for the comparison with those of the second one */
GUCEF::vector< Ogre::Image2* > ReferencePictures;

/** A valley with a look: fog, occlusion and what reads the scene */
void
SetUpValleyLook( CLookTestScene& test, TDefinition& definition )
{GUCEF_TRACE;

    Ogre::Camera* camera = test.scene.GetCamera();
    camera->setPosition( -2.0f, 7.0f, 11.0f );
    camera->lookAt( 0.0f, 0.0f, 0.0f );
    test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.6f, -1.0f, -0.35f ), Ogre::Math::PI * 1.2f );
    definition.ambient.hasAmbient = true;
    for ( UInt32 c=0; c<3; ++c )
        definition.ambient.colour[ c ] = 0.35f;
    definition.screenSpace.m_aoIntensity = 1.0f;
    definition.screenSpace.m_aoRadius = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
TestValley( const char* renderer )
{GUCEF_TRACE;

    static const char* const names[ 4 ] = { "valley_short", "valley_full", "valley_crust", "valley_fog" };
    GUCEF_TESTFW_TESTCASE( "Surfaces: ground, wall and flow with all textures and parts in the look, the same on all renderers, and in the other shader languages" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            const bool isFirst = ReferencePictures.empty();
            for ( UInt32 p=0; p<4; ++p )
            {
                CLookTestScene test( true, 512 );
                CORE::CString problem;
                CValley valley;
                ASSERT_TRUE( valley.Create( *hlms, *test.scene.GetSceneManager(), p > 0, 2 == p ? TFlow::KIND_CRUST : TFlow::KIND_LIQUID, problem ) );
                TDefinition definition;
                SetUpValleyLook( test, definition );
                if ( 3 == p )
                {
                    definition.fog.mode = TDefinition::FOGMODE_EXP;
                    definition.fog.density = 0.08f;
                    definition.fog.colour[ 0 ] = 0.5f; definition.fog.colour[ 1 ] = 0.55f; definition.fog.colour[ 2 ] = 0.6f;
                    valley.flow.EnableFeature( TFlow::FEATURE_REFRACTION, true );
                    valley.flow.EnableFeature( TFlow::FEATURE_SCENE_DEPTH, true );
                    valley.flow.Apply();
                }
                ASSERT_TRUE( test.Create( definition ) );
                hlms->GetGraphPassData().SetTime( 10.0f, 10.0f, 0.0f );
                for ( UInt32 i=0; i<3; ++i )
                    test.Draw();
                SaveMaterialTestPicture( CORE::CString( names[ p ] ) + "_" + renderer, test.GetPicture() );
                if ( isFirst )
                    ReferencePictures.push_back( new Ogre::Image2( test.GetPicture() ) );
                else
                {
                    Float32 mean = 0.0f;
                    const Float32 share = CompareMaterialTestPictures( *ReferencePictures[ p ], test.GetPicture(), 8, mean );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Surface tests on " << renderer << ": " << names[ p ] << " differs from the other renderer by more than 8 of 255 in " << share * 100.0f << " percent of the pixels, by " << mean << " in the mean" );
                    ASSERT_TRUE( share < 0.02f && mean < 1.0f );
                }
                hlms->GetGraphPassData().SetTime( 0.0f, 0.0f, 0.0f );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefFlowStreak" ) && hlms->IsInOtherLanguages( "gucefLayeredArea" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSceneOnSurfaces( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Surfaces: shadows, decals, fog and occlusion are on them as on a material without a surface" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::TextureGpu* mark = MakeMaterialTestTexture( "SurfaceDecal", 0, 0, 160, 255 );
            // with a plain material, the ground, the crust and the liquid
            Int32 shadows[ 4 ], decals[ 4 ], open[ 4 ];
            for ( UInt32 way=0; way<4; ++way )
            {
                CORE::CString problem;
                CMaterialTestScene scene( true );
                LookDown( scene );
                Ogre::SceneManager& manager = *scene.GetSceneManager();
                manager.setForwardClustered( true, 4, 4, 4, 8, 8, 0, 0.5f, 50.0f );
                manager.setDecalsDiffuse( mark );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 1.0f, -1.0f, 0.0f ), PlainPower * 1.4142f );
                TLayered ground;
                TFlow flow;
                Ogre::HlmsPbsDatablock* datablock = GUCEF_NULL;
                if ( 0 == way )
                {
                    datablock = MakeMaterialTestDatablock( WallDatablock, TVector( LayerTints[ 0 ][ 0 ], LayerTints[ 0 ][ 1 ], LayerTints[ 0 ][ 2 ] ) );
                    datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
                    datablock->setMetalness( 0.0f );
                }
                else
                if ( 1 == way )
                {
                    ASSERT_TRUE( MakePlainGround( *hlms, ground ) );
                    ground.Apply();
                    datablock = ground.GetDatablock();
                }
                else
                {
                    ASSERT_TRUE( flow.Create( *hlms, MakeSurfaceDatablock( FlowDatablock ), 2 == way ? TFlow::KIND_CRUST : TFlow::KIND_LIQUID, problem ) );
                    const Float32 none[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    flow.SetCrust( LayerTints[ 0 ], 1.0f, 2.5f );
                    flow.SetGlow( none, 0.0f );
                    flow.SetLiquidColours( LayerTints[ 0 ], 1.0f, LayerTints[ 0 ], 1.0f );
                    flow.SetReflection( 1.0f, 0.0f, 1.33f );
                    flow.Apply();
                    datablock = flow.GetDatablock();
                }
                TMesh mesh;
                mesh.Create( manager, "receiver", TVector::ZERO, true );
                mesh.SetDatablock( 0, datablock );
                TData data;
                data.Clear( 1, 1 );
                AddFloor( data, 4.6f, 0.0f );
                Show( mesh, data );
                MakeMaterialTestDatablock( CasterDatablock, TVector::ZERO );
                scene.AddItem( CasterDatablock, TVector( -1.0f, 1.0f, 1.0f ), 1.0f )->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
                Ogre::SceneNode* node = manager.getRootSceneNode()->createChildSceneNode();
                node->setPosition( 1.0f, 0.0f, 1.0f );
                Ogre::Decal* decal = manager.createDecal();
                decal->setDiffuseTextureRaw( mark, 0 );
                decal->setRoughness( 1.0f );
                decal->setMetalness( 0.0f );
                node->attachObject( decal );
                scene.Draw();
                SaveMaterialTestPicture( CORE::CString( "receiver" ) + CORE::ToString( way ) + "_" + renderer, scene.GetPicture() );
                // the shadow of the caster at the height 1 is 1 to its right
                shadows[ way ] = scene.Byte( 0.0f, -1.0f, 0 );
                decals[ way ] = scene.Byte( 1.0f, -1.0f, 2 );
                open[ way ] = scene.Byte( 0.0f, 1.0f, 0 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Surface tests on " << renderer << ": way " << way << " has " << open[ way ] << " in the light, " << shadows[ way ] << " in the shadow and " << decals[ way ] << " under the decal" );
                ASSERT_TRUE( open[ way ] > 80 && shadows[ way ] < 3 && decals[ way ] > 100 && abs( decals[ way ] - decals[ 0 ] ) < ( way < 2 ? 20 : 60 ) );
                manager.setDecalsDiffuse( GUCEF_NULL );
            }

            // the fog and the occlusion of a corner, against the plain material of the wall
            for ( UInt32 way=0; way<2; ++way )
            {
                CLookTestScene test;
                TLayered ground;
                ASSERT_TRUE( MakePlainGround( *hlms, ground ) );
                const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
                ground.SetLayer( 0, 1.0f, grey );
                ground.Apply();
                Ogre::HlmsPbsDatablock* plain = MakeMaterialTestDatablock( WallDatablock, TVector( 0.5f, 0.5f, 0.5f ) );
                plain->setSpecular( TVector::ZERO );
                Ogre::HlmsDatablock* datablock = 0 == way ? static_cast< Ogre::HlmsDatablock* >( plain ) : ground.GetDatablock();
                // a floor and a wall behind it
                TMesh mesh;
                mesh.Create( *test.scene.GetSceneManager(), "corner", TVector::ZERO, true );
                mesh.SetDatablock( 0, datablock );
                TData data;
                data.Clear( 1, 1 );
                AddFloor( data, 6.0f, -1.0f );
                AddSquare( data, CCorner( TVector( -3.0f, -1.0f, -1.0f ), TVector::UNIT_Z ), CCorner( TVector( 3.0f, -1.0f, -1.0f ), TVector::UNIT_Z ), CCorner( TVector( 3.0f, 3.0f, -1.0f ), TVector::UNIT_Z ), CCorner( TVector( -3.0f, 3.0f, -1.0f ), TVector::UNIT_Z ) );
                Show( mesh, data );
                TDefinition definition;
                definition.ambient.hasAmbient = true;
                for ( UInt32 c=0; c<3; ++c )
                    definition.ambient.colour[ c ] = 0.8f;
                definition.screenSpace.m_aoIntensity = 1.0f;
                definition.screenSpace.m_aoRadius = 1.5f;
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                test.Draw();
                // y = -0.857 of the picture is the corner
                const Int32 corner = test.Byte( 0.0f, -0.8f, 0 ), away = test.Byte( 0.0f, 1.2f, 0 );
                test.look.Destroy();
                definition.fog.mode = TDefinition::FOGMODE_EXP;
                definition.fog.density = 0.3f;
                definition.fog.colour[ 0 ] = 0.0f; definition.fog.colour[ 1 ] = 0.0f; definition.fog.colour[ 2 ] = 1.0f;
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                test.Draw();
                const Int32 fog = test.Byte( 0.0f, 1.2f, 0 ), fogBlue = test.Byte( 0.0f, 1.2f, 2 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Surface tests on " << renderer << ": way " << way << ": the corner has " << corner << ", the open wall " << away << ", in the fog " << fog << " with blue " << fogBlue );
                static Int32 expected[ 4 ];
                if ( 0 == way )
                {
                    expected[ 0 ] = corner; expected[ 1 ] = away; expected[ 2 ] = fog; expected[ 3 ] = fogBlue;
                    ASSERT_TRUE( corner < away - 10 && fog < away - 20 && fogBlue > away );
                }
                else
                    ASSERT_TRUE( abs( corner - expected[ 0 ] ) <= 4 && abs( away - expected[ 1 ] ) <= 4 && abs( fog - expected[ 2 ] ) <= 4 && abs( fogBlue - expected[ 3 ] ) <= 4 );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSurfacesOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestLayers( renderer );
    TestState( renderer );
    TestWall( renderer );
    TestTransition( renderer );
    TestFlow( renderer );
    TestSceneOnSurfaces( renderer );
    TestValley( renderer );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextSurfaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Surfaces" );
    RunOnMaterialTestRenderers( "Surface tests", TestSurfacesOnRenderer );
    for ( size_t p=0; p<ReferencePictures.size(); ++p )
        delete ReferencePictures[ p ];
    ReferencePictures.clear();
}

/*-------------------------------------------------------------------------*/
