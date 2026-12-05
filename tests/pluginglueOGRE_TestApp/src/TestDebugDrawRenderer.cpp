/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#include <stdlib.h>
#include <math.h>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgreException.h"
#include "OgreDataStream.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#include "gucefGEOMETRY_CTTransformGizmo.h"
#define GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#endif /* GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#include "TestSupport.h"
#include "TestDebugDrawRenderer.h"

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

typedef GEOMETRY::CDebugDrawList                    TList;
typedef PLUGINGLUE::OGRE::COgreDebugDrawRenderer    TRenderer;

const char* const OgrePluginGroup = "ogredebugdrawtests";
const char* const OccluderMaterial = "pluginglueOGRE_TestApp/Occluder";
const Float32 CameraDistance = 10.0f;
const Float32 FieldOfView = 0.78539816339f;     /* 45 degrees, vertical */
const UInt8 Gray = 100;                         /* the occluder */

/*-------------------------------------------------------------------------*/

/** Why nothing is rendered here, empty when it is */
CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems of the support library with the OpenGL 3+ render system, a headless window and the shader generator */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_DebugDraw", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::MaterialPtr occluder = Ogre::MaterialManager::getSingleton().create( OccluderMaterial, Ogre::RGN_INTERNAL );
    Ogre::Pass* pass = occluder->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    // the setup is made by a test case, so there is nothing to remove when no case that needs it ran
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( OccluderMaterial, Ogre::RGN_INTERNAL ) )
        Ogre::MaterialManager::getSingleton().remove( OccluderMaterial, Ogre::RGN_INTERNAL );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/**
 *  A scene seen from (0, 0, 10) down the negative z axis into a texture: the left half of the view is covered by a gray
 *  wall at z = 0, so what is behind it on the left is hidden and what is on the right is in view
 */
class CTestScene
{
    public:

    Ogre::SceneManager* sceneManager;
    UInt32 width;
    UInt32 height;
    GUCEF::vector< UInt8 > pixels;

    CTestScene( const char* textureName, UInt32 w, UInt32 h )
        : sceneManager( GUCEF_NULL ), width( w ), height( h ), pixels( (size_t) w * h * 4 ), m_texture(), m_target( GUCEF_NULL )
    {
        Ogre::Root& root = Ogre::Root::getSingleton();
        sceneManager = root.createSceneManager();
        Ogre::Camera* camera = sceneManager->createCamera( "camera" );
        camera->setNearClipDistance( 0.5f );
        camera->setFarClipDistance( 100.0f );
        camera->setFOVy( Ogre::Radian( FieldOfView ) );
        camera->setAspectRatio( (Ogre::Real) w / (Ogre::Real) h );
        Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 0, 0, CameraDistance );
        cameraNode->attachObject( camera );

        Ogre::ManualObject* wall = sceneManager->createManualObject( "wall" );
        wall->begin( OccluderMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::RGN_INTERNAL );
        const float corners[ 6 ][ 2 ] = { { -20, -20 }, { 0, -20 }, { 0, 20 }, { -20, -20 }, { 0, 20 }, { -20, 20 } };
        for ( UInt32 i=0; i<6; ++i )
        {
            wall->position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
            wall->colour( Gray / 255.0f, Gray / 255.0f, Gray / 255.0f, 1.0f );
        }
        wall->end();
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( wall );

        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, w, h, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CTestScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    /** Renders a frame and takes its pixels */
    void Draw( void )
    {
        // as Root::renderOneFrame() does: the tracker of the shader generator learns of new scene managers then
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    }

    bool Save( const CORE::CString& filename )
    {
        CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( path, filename );
        // the picture is opaque, whatever alpha the blending left in the target
        GUCEF::vector< UInt8 > rgb( (size_t) width * height * 3 );
        for ( size_t i=0; i<(size_t) width * height; ++i )
            for ( UInt32 k=0; k<3; ++k )
                rgb[ i * 3 + k ] = pixels[ i * 4 + k ];
        Ogre::Image image;
        image.loadDynamicImage( &rgb[ 0 ], width, height, 1, Ogre::PF_BYTE_RGB );
        Ogre::DataStreamPtr encoded = image.encode( "png" );
        if ( !encoded )
            return false;
        GUCEF::vector< UInt8 > bytes( encoded->size() );
        if ( bytes.empty() || bytes.size() != encoded->read( &bytes[ 0 ], bytes.size() ) )
            return false;
        CORE::CFileAccess file( path, "wb" );
        if ( !file.IsValid() || 1 != file.Write( &bytes[ 0 ], (UInt32) bytes.size(), 1 ) )
            return false;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DebugDrawRenderer tests: wrote the picture " << path );
        return true;
    }

    /** The pixel at which the point is seen */
    void Project( Float32 x, Float32 y, Float32 z, Int32& px, Int32& py ) const
    {
        const Float32 tanHalf = tanf( 0.5f * FieldOfView );
        const Float32 depth = CameraDistance - z;
        px = (Int32) ( ( x / ( depth * tanHalf * (Float32) width / (Float32) height ) + 1.0f ) * 0.5f * (Float32) width );
        py = (Int32) ( ( 1.0f - y / ( depth * tanHalf ) ) * 0.5f * (Float32) height );
    }

    bool PixelAt( Int32 px, Int32 py, UInt32 r, UInt32 g, UInt32 b, Int32 tolerance ) const
    {
        const UInt8* p = &pixels[ ( (size_t) py * width + px ) * 4 ];
        return abs( (Int32) p[ 0 ] - (Int32) r ) <= tolerance && abs( (Int32) p[ 1 ] - (Int32) g ) <= tolerance && abs( (Int32) p[ 2 ] - (Int32) b ) <= tolerance;
    }

    /** Whether what is seen at the point has the colour */
    bool Sees( Float32 x, Float32 y, Float32 z, UInt32 r, UInt32 g, UInt32 b, Int32 tolerance = 3 ) const
    {
        Int32 px = 0, py = 0;
        Project( x, y, z, px, py );
        if ( PixelAt( px, py, r, g, b, tolerance ) )
            return true;
        const UInt8* p = &pixels[ ( (size_t) py * width + px ) * 4 ];
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DebugDrawRenderer tests: pixel " << px << "," << py << " is " << (UInt32) p[ 0 ] << "," << (UInt32) p[ 1 ] << "," << (UInt32) p[ 2 ]
            << ", expected " << r << "," << g << "," << b );
        return false;
    }

    /** Whether a pixel within two pixels of the point has the colour: for lines, which are one pixel wide */
    bool SeesNear( Float32 x, Float32 y, Float32 z, UInt32 r, UInt32 g, UInt32 b, Int32 tolerance = 3 ) const
    {
        Int32 px = 0, py = 0;
        Project( x, y, z, px, py );
        for ( Int32 dy=-2; dy<=2; ++dy )
            for ( Int32 dx=-2; dx<=2; ++dx )
                if ( PixelAt( px + dx, py + dy, r, g, b, tolerance ) )
                    return true;
        return false;
    }

    private:

    CTestScene( const CTestScene& src );
    CTestScene& operator=( const CTestScene& src );

    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

/*-------------------------------------------------------------------------*/

void
AddQuad( TList& list, Float32 x0, Float32 x1, Float32 y0, Float32 y1, Float32 z, UInt32 colour, UInt8 layer, UInt8 flags )
{GUCEF_TRACE;

    const TList::TPoint a( x0, y0, z ), b( x1, y0, z ), c( x1, y1, z ), d( x0, y1, z );
    list.AddTriangle( a, b, c, colour, layer, flags );
    list.AddTriangle( a, c, d, colour, layer, flags );
}

/*-------------------------------------------------------------------------*/

const UInt8 XRay = TList::DRAWFLAG_XRAY;
const UInt8 XRaySolid = TList::DRAWFLAG_XRAY | TList::DRAWFLAG_SOLID;
const Float32 Behind = -2.0f;

/** Everything a list holds, behind the wall on the left and in view on the right; 'shift' moves it all a little */
void
FillList( TList& list, Float32 shift = 0.0f )
{GUCEF_TRACE;

    list.Clear();
    AddQuad( list, -4.0f + shift, 4.0f + shift, 2.5f, 3.4f, Behind, TList::MakeColour( 255, 0, 0, 255 ), 0, 0 );
    AddQuad( list, -4.0f + shift, 4.0f + shift, 1.0f, 2.0f, Behind, TList::MakeColour( 0, 0, 255, 255 ), 0, XRay );
    AddQuad( list, -4.0f + shift, 4.0f + shift, -0.5f, 0.5f, Behind, TList::MakeColour( 255, 0, 255, 255 ), 1, XRay );
    list.AddSphere( TList::TPoint( -2.0f + shift, -1.6f, Behind ), 0.6f, TList::MakeColour( 0, 255, 255, 255 ), 0, XRaySolid );
    list.AddSphere( TList::TPoint( 2.0f + shift, -1.6f, Behind ), 0.6f, TList::MakeColour( 0, 255, 255, 255 ), 0, XRaySolid );
    list.AddSegment( TList::TPoint( -4.0f + shift, -2.8f, Behind ), TList::TPoint( 4.0f + shift, -2.8f, Behind ), TList::MakeColour( 255, 255, 0, 255 ), 0, XRay );
    list.AddSegment( TList::TPoint( -4.0f + shift, -3.6f, Behind ), TList::TPoint( 4.0f + shift, -3.6f, Behind ), TList::MakeColour( 255, 255, 255, 255 ), 0, 0 );
    list.AddSphere( TList::TPoint( 5.2f + shift, 0.0f, Behind ), 0.8f, TList::MakeColour( 255, 128, 0, 255 ), 0, 0 );
    AddQuad( list, -3.6f + shift, -2.8f + shift, 1.0f, 2.0f, Behind, TList::MakeColour( 0, 255, 0, 255 ), 2, XRay );
    AddQuad( list, 2.8f + shift, 3.6f + shift, 1.0f, 2.0f, Behind, TList::MakeColour( 0, 255, 0, 255 ), 2, XRay );
    AddQuad( list, -3.0f + shift, -2.0f + shift, 3.0f, 3.4f, 1.0f, TList::MakeColour( 255, 128, 255, 255 ), 0, XRay );
    list.AddLabel( TList::TPoint( 0.0f, 0.0f, 0.0f ), "a label", 0xFFFFFFFF, 0xFFFFFFFF, 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
TestPixels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: segments, triangles and spheres are seen with their colours, depth tested without x-ray, and translucent behind something with it" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/DebugDraw", 320, 240 );
            TRenderer renderer;
            TList list;
            ASSERT_FALSE( renderer.IsInitialized() );
            ASSERT_FALSE( renderer.Render( list ) );
            ASSERT_FALSE( renderer.Initialize( GUCEF_NULL ) );
            ASSERT_TRUE( renderer.Initialize( scene.sceneManager ) );
            ASSERT_FALSE( renderer.Initialize( scene.sceneManager ) );
            renderer.SetLayerXRayAlpha( 1, 1.0f );
            ASSERT_TRUE( 1.0f == renderer.GetLayerXRayAlpha( 1 ) && renderer.GetXRayAlpha() == renderer.GetLayerXRayAlpha( 0 ) );
            ASSERT_TRUE( fabsf( renderer.GetXRayAlpha() - 0.45f ) < 1e-6f );

            // what is drawn first is empty, and an empty list makes nothing
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( GUCEF_NULL == renderer.GetLayerObject( 0 ) && 0 == renderer.GetBufferCreationCount() );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( -2.0f, 1.5f, Behind, Gray, Gray, Gray ) );
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 0 ) );

            FillList( list );
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( 1 == renderer.GetLabelCount() );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetLayerObject( 0 ) && GUCEF_NULL != renderer.GetLayerObject( 1 ) &&
                         GUCEF_NULL != renderer.GetLayerObject( 2 ) && GUCEF_NULL == renderer.GetLayerObject( 3 ) );
            ASSERT_TRUE( 6 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_TRIANGLES ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_SPHERES ) );
            ASSERT_TRUE( 2 + 3 * 2 * TRenderer::WireSphereSegments == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 12 == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_TRIANGLES ) && 12 == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_TRIANGLES ) );
            ASSERT_TRUE( 2 * TRenderer::SolidSphereVertices == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_SPHERES ) );
            ASSERT_TRUE( 2 * TRenderer::SolidSphereVertices == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_SPHERES ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_LINES ) );
            const Ogre::AxisAlignedBox& box = renderer.GetLayerObject( 0 )->getBoundingBox();
            ASSERT_TRUE( box.isFinite() && fabsf( box.getMinimum().x + 4.0f ) < 1e-4f && fabsf( box.getMaximum().x - 6.0f ) < 1e-4f && fabsf( box.getMaximum().z - 1.0f ) < 1e-4f );

            scene.Draw();
            ASSERT_TRUE( scene.Save( "pluginglueOGRE_TestApp_DebugDraw.png" ) );
            // without x-ray: hidden by the wall, seen beside it
            ASSERT_TRUE( scene.Sees( -1.5f, 2.9f, Behind, Gray, Gray, Gray ) );
            ASSERT_TRUE( scene.Sees( 1.5f, 2.9f, Behind, 255, 0, 0 ) );
            ASSERT_TRUE( scene.SeesNear( 1.5f, -3.6f, Behind, 255, 255, 255 ) );
            ASSERT_FALSE( scene.SeesNear( -1.5f, -3.6f, Behind, 255, 255, 255 ) );
            ASSERT_TRUE( scene.SeesNear( 4.4f, 0.0f, Behind, 255, 128, 0 ) );
            // with x-ray: 45 percent of the colour over the wall
            ASSERT_TRUE( scene.Sees( -1.5f, 1.5f, Behind, 55, 55, 170 ) );
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 255 ) );
            ASSERT_TRUE( scene.Sees( -2.0f, -1.6f, Behind, 55, 170, 170 ) );      // once: the back of the sphere is not drawn
            ASSERT_TRUE( scene.Sees( 2.0f, -1.6f, Behind, 0, 255, 255 ) );
            ASSERT_TRUE( scene.SeesNear( -1.0f, -2.8f, Behind, 170, 170, 55 ) );
            ASSERT_TRUE( scene.SeesNear( 1.0f, -2.8f, Behind, 255, 255, 0 ) );
            // in front of the wall nothing is faded
            ASSERT_TRUE( scene.Sees( -2.5f, 3.2f, 1.0f, 255, 128, 255 ) );
            // layer 1 has its own x-ray alpha of 1: on top of everything
            ASSERT_TRUE( scene.Sees( -1.5f, 0.0f, Behind, 255, 0, 255 ) );
            ASSERT_TRUE( scene.Sees( 1.5f, 0.0f, Behind, 255, 0, 255 ) );
            // a layer is drawn over the ones below it
            ASSERT_TRUE( scene.Sees( 3.2f, 1.5f, Behind, 0, 255, 0 ) );
            ASSERT_TRUE( scene.Sees( -3.2f, 1.5f, Behind, 30, 145, 93 ) );

            // without the x-ray pass the hidden parts are gone, for every layer
            renderer.SetXRayEnabled( false );
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_TRIANGLES ) && 12 == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_TRIANGLES ) );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( -1.5f, 1.5f, Behind, Gray, Gray, Gray ) );
            ASSERT_TRUE( scene.Sees( -1.5f, 0.0f, Behind, Gray, Gray, Gray ) );
            ASSERT_TRUE( scene.Sees( -2.0f, -1.6f, Behind, Gray, Gray, Gray ) );
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 255 ) );
            ASSERT_TRUE( scene.Sees( -2.5f, 3.2f, 1.0f, 255, 128, 255 ) );

            // an x-ray alpha of 1 draws on top
            renderer.SetXRayEnabled( true );
            renderer.SetXRayAlpha( 2.0f );
            ASSERT_TRUE( 1.0f == renderer.GetXRayAlpha() );
            ASSERT_TRUE( renderer.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( -1.5f, 1.5f, Behind, 0, 0, 255 ) );
            ASSERT_TRUE( scene.Sees( -1.5f, 2.9f, Behind, Gray, Gray, Gray ) );
            renderer.SetXRayAlpha( 0.45f );
            ASSERT_TRUE( renderer.Render( list ) );

            // the node places the list in the scene
            renderer.GetSceneNode()->setPosition( 0.0f, -1.0f, 0.0f );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 1.9f, Behind, 255, 0, 0 ) );
            renderer.GetSceneNode()->setPosition( 0.0f, 0.0f, 0.0f );

            renderer.SetVisible( false );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 0 ) );
            renderer.SetVisible( true );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 255 ) );

            // a layer that the next list does not use is empty
            list.ClearLayer( 1 );
            ASSERT_TRUE( renderer.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 0.0f, Behind, 0, 0, 0 ) && scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 255 ) );
            renderer.Clear();
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 0 ) && scene.Sees( -1.5f, 1.5f, Behind, Gray, Gray, Gray ) );

            // taken out of the scene, and put back
            renderer.Shutdown();
            ASSERT_TRUE( !renderer.IsInitialized() && GUCEF_NULL == renderer.GetSceneNode() && GUCEF_NULL == renderer.GetLayerObject( 0 ) );
            scene.Draw();
            ASSERT_TRUE( renderer.Initialize( scene.sceneManager ) );
            FillList( list );
            ASSERT_TRUE( renderer.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Sees( 1.5f, 1.5f, Behind, 0, 0, 255 ) && scene.Sees( -1.5f, 1.5f, Behind, 55, 55, 170 ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDrawRenderer tests: " << e.getFullDescription() );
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
TestNoAllocationsOnceWarm( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: once warm, rendering a list that fits makes no buffers and allocates nothing" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/DebugDrawAllocations", 320, 240 );
            TRenderer renderer;
            ASSERT_TRUE( renderer.Initialize( scene.sceneManager ) );
            TList list;
            list.Reserve( 64, 64, 8, 4, 64 );
            for ( UInt32 i=0; i<3; ++i )
            {
                FillList( list, 0.01f * (Float32) i );
                ASSERT_TRUE( renderer.Render( list ) );
                scene.Draw();
            }
            const UInt32 buffers = renderer.GetBufferCreationCount();
            ASSERT_TRUE( buffers > 0 );

            UInt64 total = 0;
            bool counted = false;
            for ( UInt32 i=0; i<50; ++i )
            {
                // what changes from frame to frame: the places, and so the bounds
                FillList( list, 0.01f * (Float32) ( i % 7 ) );
                if ( 0 != ( i & 1 ) )
                    list.ClearLayer( 2 );
                UInt64 before = 0, after = 0;
                counted = GetProcessAllocationCount( before );
                const bool rendered = renderer.Render( list );
                GetProcessAllocationCount( after );
                total += after - before;
                ASSERT_TRUE( rendered );
                scene.Draw();
            }
            ASSERT_TRUE( buffers == renderer.GetBufferCreationCount() );
            if ( counted )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DebugDrawRenderer tests: allocations of 50 warm calls of Render(): " << total );
                ASSERT_TRUE( 0 == total );
            }

            // a list that does not fit makes larger buffers, once
            FillList( list );
            for ( UInt32 i=0; i<600; ++i )
                list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 1.0f, 1.0f, 0.0f ), 0xFFFFFFFF, 0, 0 );
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( buffers + 1 == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( buffers + 1 == renderer.GetBufferCreationCount() );
            scene.Draw();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDrawRenderer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A bone as a skeleton overlay draws it: eight triangles from the joint over a square at a fifth of its length to the child, two shades */
void
AddBone( TList& list, const TList::TPoint& joint, const TList::TPoint& child, UInt32 colour, UInt8 layer )
{GUCEF_TRACE;

    const TList::TVector along = child - joint;
    const Float32 length = along.GetLength();
    const TList::TVector u = along.Cross( TList::TVector( 0.0f, 0.0f, 1.0f ) ).Normalized() * ( 0.1f * length );
    const TList::TVector v = along.Cross( u ).Normalized() * ( 0.1f * length );
    const TList::TPoint middle = joint + along * 0.2f;
    const TList::TPoint square[ 4 ] = { middle + u, middle + v, middle - u, middle - v };
    const UInt32 shade = ( ( colour >> 1 ) & 0x7F7F7F00 ) | ( colour & 0xFF );
    for ( UInt32 i=0; i<4; ++i )
    {
        list.AddTriangle( joint, square[ ( i + 1 ) % 4 ], square[ i ], 0 == ( i & 1 ) ? colour : shade, layer, XRay );
        list.AddTriangle( child, square[ i ], square[ ( i + 1 ) % 4 ], 0 == ( i & 1 ) ? shade : colour, layer, XRay );
        list.AddSegment( joint, square[ i ], 0xE0E0F0FF, layer, XRay );
        list.AddSegment( square[ i ], child, 0xE0E0F0FF, layer, XRay );
    }
}

/*-------------------------------------------------------------------------*/

void
TestGizmoPicture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: the draw lists of the transform gizmo over a bone chain, drawn on top of what hides the chain" )
        try
        {
            CTestScene scene( "pluginglueOGRE_TestApp/DebugDrawGizmo", 640, 480 );
            TRenderer renderer;
            ASSERT_TRUE( renderer.Initialize( scene.sceneManager ) );
            renderer.SetLayerXRayAlpha( 1, 1.0f );

            typedef GEOMETRY::CTTransformGizmo< Float32 > TGizmo;
            TGizmo move, turn;
            move.SetTransform( MATH::CTPoint3D< Float32 >( -1.8f, -1.0f, -2.0f ), MATH::CTQuaternion< Float32 >() );
            turn.SetMode( TGizmo::GIZMOMODE_ROTATE );
            MATH::CTDirectionVector3D< Float32 > tilted;
            ASSERT_TRUE( MATH::CTDirectionVector3D< Float32 >::TryCreate( MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 0.3f ), tilted ) );
            turn.SetTransform( MATH::CTPoint3D< Float32 >( 2.2f, -1.0f, -2.0f ), MATH::CTQuaternion< Float32 >::FromAxisAngle( tilted, MATH::CTRadian< Float32 >( 0.7f ) ) );
            turn.SetSpace( TGizmo::GIZMOSPACE_LOCAL );
            move.SetCamera( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, CameraDistance ), MATH::CTVector3D< Float32 >( 0.0f, 0.0f, -1.0f ), FieldOfView );
            turn.SetCamera( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, CameraDistance ), MATH::CTVector3D< Float32 >( 0.0f, 0.0f, -1.0f ), FieldOfView );
            move.SetHovered( TGizmo::GIZMOHANDLE_TRANSLATE_Y );

            TList list;
            const TList::TPoint joints[ 5 ] = { TList::TPoint( -4.5f, 1.2f, -2.0f ), TList::TPoint( -2.2f, 2.4f, -2.0f ), TList::TPoint( 0.2f, 1.6f, -2.0f ),
                                                TList::TPoint( 2.4f, 2.6f, -2.0f ), TList::TPoint( 4.6f, 1.4f, -2.0f ) };
            for ( UInt32 i=0; i<5; ++i )
            {
                if ( i + 1 < 5 )
                    AddBone( list, joints[ i ], joints[ i + 1 ], TList::MakeColour( 112, 144, 192, 255 ), 0 );
                list.AddSphere( joints[ i ], 0.22f, 2 == i ? TList::MakeColour( 255, 140, 0, 255 ) : TList::MakeColour( 150, 176, 216, 255 ), 0, XRaySolid );
            }
            move.BuildDrawList( list, 1, XRay );
            turn.BuildDrawList( list, 1, XRay );
            ASSERT_TRUE( renderer.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Save( "pluginglueOGRE_TestApp_DebugDrawGizmo.png" ) );

            // the arrow of the X axis over the wall, in its full colour: red, and lit yellow for the Y axis
            const Float32 s = move.GetScale();
            ASSERT_TRUE( scene.SeesNear( -1.8f + 0.7f * s, -1.0f, -2.0f, 224, 64, 64 ) );
            ASSERT_TRUE( scene.SeesNear( -1.8f, -1.0f + 0.7f * s, -2.0f, 255, 224, 0 ) );
            // the joint behind the wall is faded, the one beside it is not
            ASSERT_TRUE( scene.Sees( -2.2f, 2.55f, -1.8f, 123, 134, 152, 4 ) );
            ASSERT_TRUE( scene.Sees( 2.4f, 2.75f, -1.8f, 150, 176, 216 ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDrawRenderer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

} // anonymous namespace

/*-------------------------------------------------------------------------*/

void
PerformDebugDrawRendererTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.DebugDrawRenderer" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDrawRenderer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestPixels();
        TestNoAllocationsOnceWarm();
        TestGizmoPicture();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
