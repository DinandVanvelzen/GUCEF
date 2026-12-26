/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlit.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreParticle.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemRenderer.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#include "pluginglueOGRE_CGasGrid.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRID_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H
#include "pluginglueOGRENEXT_COgreNextGasVolume.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextEffectPictures.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CEffectDefinition                    TDefinition;
typedef SFX::SEffectLayer                         TLayer;
typedef PLUGINGLUE::OGRENEXT::CEffectPlayer       TPlayer;
typedef PLUGINGLUE::OGRENEXT::CEffectTarget       TTarget;
typedef PLUGINGLUE::OGRENEXT::TEffectHandle       THandle;
typedef PLUGINGLUE::OGRENEXT::COgreNextGasVolume  TGasVolume;
typedef PLUGINGLUE::OGRENEXT::CGasGrid            TGasGrid;

const UInt32 PictureSize = 128;
const Float32 Step = 1.0f / 60.0f;
const Float32 CameraDistance = 6.0f;
const Int32 ByteTolerance = 3;
const char* const FlatDatablock = "pluginglueOGRENEXT_TestApp/PictureFlat";
const char* const LitDatablock = "pluginglueOGRENEXT_TestApp/PictureLit";
const char* const PlaneMesh = "pluginglueOGRENEXT_TestApp/PicturePlane";
const char* const PictureWorkspace = "pluginglueOGRENEXT_TestApp/PictureWorkspace";

/*-------------------------------------------------------------------------*/

/** The scene of a test rig with a camera at ( 0, 0, 6 ) that looks at the origin, drawn to a texture over a black background */
class CPictureScene
{
    public:

    CPictureScene( void )
        : rig()
        , m_camera( GUCEF_NULL )
        , m_texture( GUCEF_NULL )
        , m_workspace( GUCEF_NULL )
        , m_image()
    {GUCEF_TRACE;

        static UInt32 counter = 0;
        Ogre::Root& root = Ogre::Root::getSingleton();
        m_camera = rig.sm->createCamera( "picturecamera" );
        m_camera->setPosition( 0.0f, 0.0f, CameraDistance );
        m_camera->lookAt( 0.0f, 0.0f, 0.0f );
        m_camera->setFOVy( Ogre::Degree( 45.0f ) );
        m_camera->setAspectRatio( 1.0f );
        m_camera->setNearClipDistance( 0.1f );
        m_camera->setFarClipDistance( 100.0f );

        Ogre::TextureGpuManager* textures = root.getRenderSystem()->getTextureGpuManager();
        m_texture = textures->createTexture( ( "EffectPicture" + CORE::UInt32ToString( ++counter ) ).STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                             Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
        m_texture->setResolution( PictureSize, PictureSize );
        m_texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
        m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );

        Ogre::CompositorManager2* compositor = root.getCompositorManager2();
        if ( !compositor->hasWorkspaceDefinition( PictureWorkspace ) )
            compositor->createBasicWorkspaceDef( PictureWorkspace, Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1.0f ) );
        m_workspace = compositor->addWorkspace( rig.sm, m_texture, m_camera, PictureWorkspace, true );
    }

    ~CPictureScene()
    {GUCEF_TRACE;

        Ogre::Root& root = Ogre::Root::getSingleton();
        rig.player.Shutdown();
        root.getCompositorManager2()->removeWorkspace( m_workspace );
        root.getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
    }

    Ogre::Camera* GetCamera( void ) const {GUCEF_TRACE; return m_camera;}

    void Draw( void )
    {GUCEF_TRACE;

        Ogre::Root::getSingleton().renderOneFrame();
        m_image.convertFromTexture( m_texture, 0, 0 );
    }

    Int32 Byte( UInt32 x, UInt32 y, UInt32 channel ) const
    {GUCEF_TRACE;

        return (Int32) static_cast< const UInt8* >( m_image.getData( 0 ).at( x, y, 0 ) )[ channel ];
    }

    bool IsBlack( UInt32 x, UInt32 y ) const
    {GUCEF_TRACE;

        return 0 == Byte( x, y, 0 ) && 0 == Byte( x, y, 1 ) && 0 == Byte( x, y, 2 );
    }

    /** Whether a pixel has a colour within the tolerance of a byte; the log says what it has when not */
    bool Is( UInt32 x, UInt32 y, Float64 r, Float64 g, Float64 b, Int32 tolerance = ByteTolerance ) const
    {GUCEF_TRACE;

        const bool same = fabs( Byte( x, y, 0 ) - r ) <= tolerance && fabs( Byte( x, y, 1 ) - g ) <= tolerance && fabs( Byte( x, y, 2 ) - b ) <= tolerance;
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: pixel " << x << "," << y << " is " << Byte( x, y, 0 ) << "," << Byte( x, y, 1 ) << "," << Byte( x, y, 2 )
                << ", expected " << r << "," << g << "," << b );
        return same;
    }

    /** The pixels of the rectangle [ x0, x1 ) x [ y0, y1 ) that are not black */
    UInt32 CountDrawn( UInt32 x0, UInt32 y0, UInt32 x1, UInt32 y1 ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( UInt32 y=y0; y<y1; ++y )
            for ( UInt32 x=x0; x<x1; ++x )
                count += IsBlack( x, y ) ? 0 : 1;
        return count;
    }

    UInt32 CountDrawn( void ) const {GUCEF_TRACE; return CountDrawn( 0, 0, PictureSize, PictureSize );}

    /** The ray of a pixel centre; row 0 is the top */
    Ogre::Ray PixelRay( UInt32 x, UInt32 y ) const
    {GUCEF_TRACE;

        return m_camera->getCameraToViewportRay( ( (Float32) x + 0.5f ) / (Float32) PictureSize, ( (Float32) y + 0.5f ) / (Float32) PictureSize );
    }

    CEffectTestRig rig;

    private:

    CPictureScene( const CPictureScene& src );              /**< not implemented */
    CPictureScene& operator=( const CPictureScene& src );   /**< not implemented */

    Ogre::Camera* m_camera;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    Ogre::Image2 m_image;
};

/*-------------------------------------------------------------------------*/

bool
MakePictureDatablocks( void )
{GUCEF_TRACE;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsMacroblock macroblock;
    macroblock.mCullMode = Ogre::CULL_NONE;
    macroblock.mDepthWrite = false;
    Ogre::HlmsBlendblock blendblock;
    blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
    hlmsManager->getHlms( Ogre::HLMS_UNLIT )->createDatablock( FlatDatablock, FlatDatablock, macroblock, blendblock, Ogre::HlmsParamVec() );
    Ogre::HlmsPbsDatablock* lit = static_cast< Ogre::HlmsPbsDatablock* >( hlmsManager->getHlms( Ogre::HLMS_PBS )->createDatablock( LitDatablock, LitDatablock,
                Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    lit->setDiffuse( Ogre::Vector3( 0.8f, 0.8f, 0.8f ) );
    lit->setRoughness( 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeEffect( const char* id, TLayer layer )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = 0.0f;
    def.m_fadeOutTime = 0.0f;
    def.m_category = "area";
    layer.name = "layer";
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** A box of 2 m with a flat ramp of the colour 0.5 */
SFX::CGasDefinition
MakeBoxGas( void )
{GUCEF_TRACE;

    SFX::CGasDefinition gas;
    for ( UInt32 i=0; i<3; ++i )
    {
        gas.m_extents[ i ] = 2.0f;
        gas.m_pivot[ i ] = 0.0f;
    }
    gas.m_resolutionMaxAxis = 8;
    gas.m_densityRange[ 0 ] = 0.0f;
    gas.m_densityRange[ 1 ] = 1.0f;
    gas.m_temperatureRange[ 0 ] = 0.0f;
    gas.m_temperatureRange[ 1 ] = 1.0f;
    gas.m_densityGain = 1.0f;
    gas.m_temperatureOpacityGain = 0.0f;
    gas.m_densityAlbedo = 0.0f;
    gas.m_temperatureColourGain = 1.0f;
    gas.m_stepSizeMult = 1.0f;
    gas.m_temperatureRamp.clear();
    gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.5f, 0.5f, 0.5f ) );
    gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 0.5f, 0.5f, 0.5f ) );
    for ( UInt32 i=0; i<4; ++i )
        gas.m_colourTint[ i ] = 1.0f;
    for ( UInt32 i=0; i<SFX::CGasDefinition::LightCount; ++i )
        gas.m_lights[ i ].enabled = false;
    return gas;
}

/*-------------------------------------------------------------------------*/

/** The length of a ray in the box [ -1, 1 ]^3 */
Float64
GetLengthInBox( const Ogre::Ray& ray )
{GUCEF_TRACE;

    const std::pair< bool, Ogre::Real > front = ray.intersects( Ogre::AxisAlignedBox( -1, -1, -1, 1, 1, 1 ) );
    if ( !front.first )
        return 0.0;
    const Ogre::Vector3 origin = ray.getOrigin() + ray.getDirection() * 100.0f;
    const std::pair< bool, Ogre::Real > back = Ogre::Ray( origin, -ray.getDirection() ).intersects( Ogre::AxisAlignedBox( -1, -1, -1, 1, 1, 1 ) );
    return 100.0 - (Float64) back.second - (Float64) front.second;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestGasModel( const char* renderer )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": a gas volume has the colour of its model: tint x ramp x ( 1 - exp( -sigma x length ) ), lit smoke, the axes of the grid and the box on a turned node";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        try
        {
            CPictureScene scene;
            SFX::CGasDefinition gas = MakeBoxGas();
            gas.m_colourTint[ 1 ] = 0.5f;
            gas.m_colourTint[ 2 ] = 0.25f;
            TGasGrid grid;
            grid.Reset( 8, 8, 8, 0.25f );
            for ( size_t i=0; i<grid.density.size(); ++i )
                grid.density[ i ] = 0.75f;

            TGasVolume volume( *scene.rig.sm, "gasmodel" );
            CORE::CString problem;
            const bool created = volume.Create( Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, gas, grid.nx, grid.ny, grid.nz, problem );
            if ( !created )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << problem );
            ASSERT_TRUE( created && volume.UploadGrid( grid, problem ) );
            Ogre::SceneNode* node = scene.rig.sm->getRootSceneNode()->createChildSceneNode();
            node->attachObject( &volume );

            // uniform gas: the length of the ray in the box gives the opacity
            static const UInt32 pixels[ 5 ][ 2 ] = { { 64, 64 }, { 50, 72 }, { 80, 45 }, { 56, 56 }, { 72, 80 } };
            scene.Draw();
            for ( UInt32 p=0; p<5; ++p )
            {
                const Float64 value = 127.5 * ( 1.0 - exp( -0.75 * GetLengthInBox( scene.PixelRay( pixels[ p ][ 0 ], pixels[ p ][ 1 ] ) ) ) );
                ASSERT_TRUE( value > 50.0 && scene.Is( pixels[ p ][ 0 ], pixels[ p ][ 1 ], value, value * 0.5, value * 0.25 ) );
            }
            ASSERT_TRUE( scene.IsBlack( 4, 4 ) && scene.IsBlack( 123, 64 ) );

            // half of the opacity is half of the colour
            volume.SetOpacity( 0.5f );
            scene.Draw();
            const Float64 half = 0.5 * 127.5 * ( 1.0 - exp( -1.5 ) );
            ASSERT_TRUE( scene.Is( 64, 64, half, half * 0.5, half * 0.25 ) );
            volume.SetOpacity( 1.0f );

            // gas in the corner of +x and +y only: right and up in the picture, and after half a turn about Y left and up
            for ( UInt32 k=0; k<grid.nz; ++k )
                for ( UInt32 j=0; j<grid.ny; ++j )
                    for ( UInt32 i=0; i<grid.nx; ++i )
                        grid.density[ grid.CellIndex( i, j, k ) ] = i >= 5 && j >= 5 ? 1.0f : 0.0f;
            ASSERT_TRUE( volume.UploadGrid( grid, problem ) );
            scene.Draw();
            ASSERT_TRUE( scene.CountDrawn( 80, 0, 128, 48 ) > 100 );
            ASSERT_TRUE( scene.IsBlack( 48, 48 ) && scene.IsBlack( 48, 80 ) && scene.IsBlack( 80, 80 ) );
            node->setOrientation( Ogre::Quaternion( Ogre::Degree( 180.0f ), Ogre::Vector3::UNIT_Y ) );
            scene.Draw();
            ASSERT_TRUE( scene.CountDrawn( 0, 0, 48, 48 ) > 100 );
            ASSERT_TRUE( scene.IsBlack( 80, 48 ) && scene.IsBlack( 48, 80 ) && scene.IsBlack( 80, 80 ) );
            node->setOrientation( Ogre::Quaternion::IDENTITY );

            // smoke that scatters a red light with half of it through: no colour of its own
            for ( size_t i=0; i<grid.density.size(); ++i )
                grid.density[ i ] = 0.75f;
            gas = MakeBoxGas();
            gas.m_temperatureColourGain = 0.0f;
            gas.m_densityAlbedo = 1.0f;
            ASSERT_TRUE( volume.UploadGrid( grid, problem ) && volume.ApplyDefinition( gas, problem ) );
            volume.SetLightColour( 0, 1.0f, 0.0f, 0.0f );
            const GUCEF::vector< UInt8 > transmittance( 64, 128 );
            ASSERT_TRUE( volume.UploadLighting( 0, transmittance, 4, 4, 4, problem ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( 64, 64, 128.0 * ( 1.0 - exp( -1.5 ) ), 0.0, 0.0 ) );
            ASSERT_TRUE( volume.UploadLighting( 0, transmittance, 0, 0, 0, problem ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( 64, 64, 255.0 * ( 1.0 - exp( -1.5 ) ), 0.0, 0.0 ) );

            // gone
            node->detachObject( &volume );
            volume.Destroy();
            ASSERT_FALSE( volume.IsCreated() );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLayerPictures( const char* renderer )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": a beam, a trail, a decal and an icon are drawn in their colour and a shell in that of its material, at their place, over the opaque scene";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        try
        {
            CPictureScene scene;
            TLayer beam;
            beam.kind = SFX::EFFECTLAYERKIND_BEAM;
            beam.material = FlatDatablock;
            beam.colour = MATH::TFloat32LinearColour( 1.0f, 0.0f, 0.0f, 1.0f );
            beam.size = 0.4f;
            beam.beamJitter = 0.0f;
            beam.beamSegments = 4;
            TLayer trail;
            trail.kind = SFX::EFFECTLAYERKIND_TRAIL;
            trail.material = FlatDatablock;
            trail.colour = MATH::TFloat32LinearColour( 0.0f, 0.0f, 1.0f, 1.0f );
            trail.size = 0.4f;
            trail.trailLength = 4.0f;
            trail.trailElements = 32;
            TLayer decal;
            decal.kind = SFX::EFFECTLAYERKIND_GROUNDDECAL;
            decal.material = FlatDatablock;
            decal.colour = MATH::TFloat32LinearColour( 0.0f, 1.0f, 0.0f, 1.0f );
            decal.size = 1.0f;
            TLayer icon;
            icon.kind = SFX::EFFECTLAYERKIND_ICON;
            icon.material = FlatDatablock;
            icon.colour = MATH::TFloat32LinearColour( 1.0f, 1.0f, 0.0f, 1.0f );
            icon.iconColumns = 1;
            icon.iconRows = 1;
            icon.size = 0.5f;
            TLayer shell;
            shell.kind = SFX::EFFECTLAYERKIND_MESHSHELL;
            shell.mesh = PlaneMesh;
            shell.material = FlatDatablock;
            Ogre::SceneNode* planeNode = GUCEF_NULL;
            Ogre::Item* plane = MakeEffectTestItem( scene.rig.sm, PlaneMesh, planeNode );
            plane->setVisible( false );
            ASSERT_TRUE( scene.rig.library.Add( MakeEffect( "fx/beam", beam ) ) && scene.rig.library.Add( MakeEffect( "fx/trail", trail ) ) &&
                         scene.rig.library.Add( MakeEffect( "fx/decal", decal ) ) && scene.rig.library.Add( MakeEffect( "fx/icon", icon ) ) &&
                         scene.rig.library.Add( MakeEffect( "fx/shell", shell ) ) );
            TPlayer& player = scene.rig.player;
            ASSERT_TRUE( player.Initialize( scene.rig.sm, &scene.rig.library ) );
            player.SetCamera( scene.GetCamera() );

            // a beam along the middle row
            THandle h = player.PlayAt( "fx/beam", Ogre::Vector3( -1.5f, 0.0f, 0.0f ) );
            ASSERT_TRUE( 0 != h && player.SetBeamEnd( h, Ogre::Vector3( 1.5f, 0.0f, 0.0f ) ) );
            player.Update( Step );
            scene.Draw();
            ASSERT_TRUE( scene.Is( 64, 64, 255, 0, 0 ) && scene.Is( 48, 64, 255, 0, 0 ) && scene.Is( 80, 64, 255, 0, 0 ) );
            ASSERT_TRUE( scene.IsBlack( 64, 40 ) && scene.IsBlack( 64, 90 ) && scene.IsBlack( 4, 64 ) );
            player.StopAll( true );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn() );

            // a trail behind a node that rises
            Ogre::SceneNode* mover = scene.rig.sm->getRootSceneNode()->createChildSceneNode();
            mover->setPosition( 0.0f, -1.5f, 0.0f );
            ASSERT_TRUE( 0 != player.Play( "fx/trail", player.RegisterTarget( TTarget( mover, 1.0f ) ) ) );
            for ( UInt32 i=0; i<60; ++i )
            {
                mover->setPosition( 0.0f, -1.5f + 0.05f * (Float32) i, 0.0f );
                player.Update( Step );
                scene.Draw();
            }
            ASSERT_TRUE( scene.CountDrawn( 56, 30, 72, 98 ) > 200 && scene.Byte( 64, 50, 2 ) > 100 && 0 == scene.Byte( 64, 50, 0 ) );
            ASSERT_TRUE( scene.IsBlack( 40, 64 ) && scene.IsBlack( 90, 64 ) );
            player.StopAll( true );

            // an icon faces the camera
            ASSERT_TRUE( 0 != player.PlayAt( "fx/icon", Ogre::Vector3( 1.0f, 1.0f, 0.0f ) ) );
            player.Update( Step );
            scene.Draw();
            const UInt32 drawnIcon = scene.CountDrawn( 64, 0, 128, 64 );
            ASSERT_TRUE( drawnIcon > 80 && drawnIcon == scene.CountDrawn() );
            player.StopAll( true );

            // a shell has the shape of its mesh: the plane of one unit
            ASSERT_TRUE( 0 != player.PlayAt( "fx/shell", Ogre::Vector3::ZERO ) );
            player.Update( Step );
            scene.Draw();
            ASSERT_TRUE( scene.Is( 64, 64, 255, 255, 255 ) && scene.CountDrawn() > 400 && scene.IsBlack( 64, 30 ) );
            player.StopAll( true );

            // a decal lies on the ground: seen from above it is a square of twice its radius, over the plane below it
            planeNode->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
            planeNode->setScale( 4.0f, 4.0f, 1.0f );
            plane->getSubItem( 0 )->setDatablock( LitDatablock );
            plane->setVisible( true );
            scene.GetCamera()->setPosition( 0.0f, CameraDistance, 0.001f );
            scene.GetCamera()->lookAt( 0.0f, 0.0f, 0.0f );
            ASSERT_TRUE( 0 != player.PlayAt( "fx/decal", Ogre::Vector3( 0.0f, 0.5f, 0.0f ) ) );
            player.Update( Step );
            scene.Draw();
            ASSERT_TRUE( scene.Is( 64, 64, 0, 255, 0 ) && scene.Is( 48, 80, 0, 255, 0 ) && 0 == scene.Byte( 30, 64, 1 ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLightAndTintPictures( const char* renderer )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": a light layer lights a surface in its colour with a falloff, a tint colours an item and a dissolve lets the scene behind it through";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        try
        {
            CPictureScene scene;
            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::Item* item = MakeEffectTestItem( scene.rig.sm, PlaneMesh, node );
            item->getSubItem( 0 )->setDatablock( LitDatablock );
            node->setScale( 3.0f, 3.0f, 1.0f );

            TLayer light;
            light.kind = SFX::EFFECTLAYERKIND_LIGHT;
            light.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.0f, 1.0f );
            light.lightRange = 4.0f;
            light.lightFlicker = 0.0f;
            TLayer tint;
            tint.kind = SFX::EFFECTLAYERKIND_TINT;
            tint.colour = MATH::TFloat32LinearColour( 0.0f, 1.0f, 0.0f, 1.0f );
            tint.tintStrength = 1.0f;
            TLayer dissolve = tint;
            dissolve.duration = 2.0f;
            dissolve.tintDissolveCurve.AddPoint( 0.0f, 0.0f );
            dissolve.tintDissolveCurve.AddPoint( 1.0f, 1.0f );
            TDefinition dissolveEffect = MakeEffect( "fx/dissolve", dissolve );
            dissolveEffect.m_duration = 2.0f;
            ASSERT_TRUE( scene.rig.library.Add( MakeEffect( "fx/light", light ) ) && scene.rig.library.Add( MakeEffect( "fx/tint", tint ) ) && scene.rig.library.Add( dissolveEffect ) );
            TPlayer& player = scene.rig.player;
            ASSERT_TRUE( player.Initialize( scene.rig.sm, &scene.rig.library ) );

            // without a light the surface is black, with it it has the colour of the light, most where the light is near
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn() );
            ASSERT_TRUE( 0 != player.PlayAt( "fx/light", Ogre::Vector3( 0.0f, 0.0f, 1.0f ) ) );
            player.Update( Step );
            scene.Draw();
            scene.Draw();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << renderer << ": lit " << scene.Byte( 64, 64, 0 ) << "," << scene.Byte( 64, 64, 1 ) << "," << scene.Byte( 64, 64, 2 )
                << " in the middle and " << scene.Byte( 34, 64, 0 ) << "," << scene.Byte( 34, 64, 1 ) << " at the side" );
            ASSERT_TRUE( scene.Byte( 64, 64, 0 ) > 15 && scene.Byte( 64, 64, 1 ) > 7 && scene.Byte( 64, 64, 0 ) > scene.Byte( 64, 64, 1 ) && 0 == scene.Byte( 64, 64, 2 ) );
            ASSERT_TRUE( scene.Byte( 34, 64, 0 ) < scene.Byte( 64, 64, 0 ) );
            player.StopAll( true );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn() );

            // a tint shows without a light
            TTarget description( node, 1.0f );
            description.entities.push_back( item );
            const PLUGINGLUE::OGRENEXT::TEffectTargetId target = player.RegisterTarget( description );
            ASSERT_TRUE( 0 != player.Play( "fx/tint", target ) );
            player.Update( Step );
            scene.Draw();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << renderer << ": tinted " << scene.Byte( 64, 64, 0 ) << "," << scene.Byte( 64, 64, 1 ) << "," << scene.Byte( 64, 64, 2 ) );
            const Int32 tinted = scene.Byte( 64, 64, 1 );
            ASSERT_TRUE( tinted > 40 && 0 == scene.Byte( 64, 64, 0 ) );
            player.StopAll( true );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn() );

            // three quarters dissolved: a quarter of the colour is left over the black background
            ASSERT_TRUE( 0 != player.Play( "fx/dissolve", target ) );
            player.Update( 1.5f );
            scene.Draw();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << renderer << ": three quarters dissolved " << scene.Byte( 64, 64, 1 ) << " of " << tinted );
            ASSERT_TRUE( scene.Byte( 64, 64, 1 ) > 0 && scene.Byte( 64, 64, 1 ) < tinted / 2 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestGasEffect( const char* renderer )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": a gas layer of an effect simulates and draws its gas, over the scene behind it and behind the scene in front of it";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        try
        {
            CPictureScene scene;
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_GAS;
            layer.attach = SFX::EFFECTATTACH_WORLD;
            layer.gas = MakeBoxGas();
            layer.gas.m_resolutionMaxAxis = 16;
            layer.gas.m_temperatureBuoyancy = 2.0f;
            SFX::CGasDefinition::SSource sphere;
            sphere.position[ 0 ] = sphere.position[ 1 ] = sphere.position[ 2 ] = 0.0f;
            sphere.radius = 0.4f;
            sphere.density = 8.0f;
            sphere.temperature = 1.0f;
            layer.gas.m_sources.push_back( sphere );
            ASSERT_TRUE( scene.rig.library.Add( MakeEffect( "fx/gas", layer ) ) );
            TPlayer& player = scene.rig.player;
            ASSERT_TRUE( player.Initialize( scene.rig.sm, &scene.rig.library ) );
            ASSERT_TRUE( 0 != player.PlayAt( "fx/gas", Ogre::Vector3::ZERO ) );
            for ( UInt32 i=0; i<30; ++i )
                player.Update( Step );
            scene.Draw();
            const UInt32 drawn = scene.CountDrawn();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << renderer << ": the gas covers " << drawn << " pixels, " << scene.Byte( 64, 64, 0 ) << " in the middle" );
            ASSERT_TRUE( drawn > 200 && scene.Byte( 64, 64, 0 ) > 30 && scene.IsBlack( 4, 4 ) );

            // an opaque plane in front of the gas hides it: the plane is black without a light
            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::Item* item = MakeEffectTestItem( scene.rig.sm, PlaneMesh, node );
            item->getSubItem( 0 )->setDatablock( LitDatablock );
            node->setScale( 4.0f, 4.0f, 1.0f );
            node->setPosition( 0.0f, 0.0f, 1.5f );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountDrawn( 32, 32, 96, 96 ) );
            node->setPosition( 0.0f, 0.0f, -1.5f );
            scene.Draw();
            ASSERT_TRUE( scene.CountDrawn() == drawn );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMeshParticlePictures( const char* renderer )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": mesh particles are drawn at their place with the material of the entry times the colour and opacity of the particle, unlit and lit, and mirrored ones show their front";
    const CORE::CString pluginGroup( "ogrenextmeshparticles" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        try
        {
            CORE::CDataNode config;
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", pluginGroup );
            group->SetAttribute( "LoadImmediately", true );
            AddBootstrapEntry( *group, "OgreNextPlugin_GucefParticleFX", "OgreNextPlugin", false );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) );
            {
                CPictureScene scene;
                Ogre::SceneNode* planeNode = GUCEF_NULL;
                Ogre::Item* plane = MakeEffectTestItem( scene.rig.sm, PlaneMesh, planeNode );
                scene.rig.sm->setAmbientLight( Ogre::ColourValue( 2.0f, 2.0f, 2.0f ), Ogre::ColourValue( 2.0f, 2.0f, 2.0f ), Ogre::Vector3::UNIT_Y );
                // the lit plane as an item says what the light gives
                plane->getSubItem( 0 )->setDatablock( LitDatablock );
                scene.Draw();
                const Int32 lit = scene.Byte( 64, 64, 0 );
                ASSERT_TRUE( lit > 40 && lit < 250 );
                planeNode->setVisible( false );

                static const char* const entries[ 3 ] = { " 1 materials ", " 1 scale -1 1 1 materials ", " 1 materials " };
                for ( UInt32 pass=0; pass<3; ++pass )
                {
                    Ogre::ParticleSystem* system = scene.rig.sm->createParticleSystem( 10 );
                    system->setRenderer( "gucef_mesh" );
                    system->setNonVisibleUpdateTimeout( 0 );
                    system->setDefaultDimensions( 1.0f, 1.0f );
                    system->getRenderer()->setParameter( "reference_size", "1" );
                    // an entry whose name has no spaces; the last pass is unlit and blends
                    ASSERT_TRUE( system->getRenderer()->setParameter( "mesh", Ogre::String( PlaneMesh ) + entries[ pass ] + ( pass < 2 ? LitDatablock : FlatDatablock ) ) );
                    Ogre::SceneNode* node = scene.rig.sm->getRootSceneNode()->createChildSceneNode();
                    node->setPosition( -1.0f, 0.0f, 0.0f );
                    node->attachObject( system );
                    system->_update( 0.001f );      // makes the pool of the particles
                    static const Float32 places[ 2 ] = { -1.0f, 1.0f };
                    for ( UInt32 p=0; p<2; ++p )
                    {
                        Ogre::Particle* particle = system->createParticle();
                        particle->mPosition = Ogre::Vector3( places[ p ], 0.0f, 0.0f );
                        particle->mDirection = Ogre::Vector3::ZERO;
                        particle->mTimeToLive = particle->mTotalTimeToLive = 100.0f;
                        particle->mColour = 0 == p ? Ogre::ColourValue( 1.0f, 0.5f, 0.0f, 1.0f ) : Ogre::ColourValue( 0.0f, 0.5f, 1.0f, 0.5f );
                    }
                    scene.Draw();
                    // one unit is 25.75 pixels at the distance of six
                    if ( pass < 2 )
                    {
                        ASSERT_TRUE( scene.Is( 38, 64, lit, 0.5 * lit, 0.0, 4 ) && scene.Is( 90, 64, 0.0, 0.5 * lit, lit, 4 ) );
                    }
                    else
                        ASSERT_TRUE( scene.Is( 38, 64, 255.0, 127.5, 0.0 ) && scene.Is( 90, 64, 0.0, 63.75, 127.5 ) );
                    ASSERT_TRUE( scene.IsBlack( 64, 64 ) && scene.IsBlack( 38, 32 ) );
                    const UInt32 drawn = scene.CountDrawn();
                    ASSERT_TRUE( drawn > 1100 && drawn < 1500 );

                    // the buffers grow with the particles
                    for ( UInt32 p=0; p<40 && pass == 0; ++p )
                    {
                        if ( 0 == p )
                        {
                            system->setParticleQuota( 100 );
                            system->_update( 0.001f );
                        }
                        Ogre::Particle* particle = system->createParticle();
                        particle->mPosition = Ogre::Vector3( 0.0f, 1.5f, 0.0f );
                        particle->mDirection = Ogre::Vector3::ZERO;
                        particle->mTimeToLive = particle->mTotalTimeToLive = 100.0f;
                        particle->mColour = Ogre::ColourValue::White;
                    }
                    if ( 0 == pass )
                    {
                        scene.Draw();
                        ASSERT_TRUE( scene.Is( 64, 25, lit, lit, lit, 4 ) && scene.Is( 38, 64, lit, 0.5 * lit, 0.0, 4 ) );
                    }
                    node->detachObject( system );
                    scene.rig.sm->destroyParticleSystem( system );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( pluginGroup );
        CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( pluginGroup );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderer( const char* renderer, const char* renderSystemPlugin )
{GUCEF_TRACE;

    bool ready = false;
    const CORE::CString name = CORE::CString( "Effect pictures on " ) + renderer + ": the OgreNext systems with a window without a display";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
        if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
        try
        {
            ready = SetUpEffectSystems( renderSystemPlugin, renderer ) && MakePictureDatablocks();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect picture tests: " << e.getFullDescription() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( !ready )
        {
            TearDownEffectSystems();
            GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !ready )
        return;
    TestGasModel( renderer );
    TestGasEffect( renderer );
    TestLayerPictures( renderer );
    TestLightAndTintPictures( renderer );
    TestMeshParticlePictures( renderer );
    TearDownEffectSystems();
}

/*-------------------------------------------------------------------------*/

void
PerformEffectPictureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.EffectPictures" );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    TestRenderer( "Metal", "OgreNextRenderSystem_Metal" );
    #else
    TestRenderer( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestRenderer( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    #endif
}

/*-------------------------------------------------------------------------*/
