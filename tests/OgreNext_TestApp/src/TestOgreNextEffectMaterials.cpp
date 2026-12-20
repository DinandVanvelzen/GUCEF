/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreRoot.h"
#include "OgreWindow.h"
#include "OgreCamera.h"
#include "OgreTextureBox.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreManualObject2.h"
#include "OgreBillboardSet.h"
#include "OgreBillboard.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsUnlit.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreResourceGroupManager.h"
#include "OgreStringConverter.h"
#include "OgreException.h"
#include "OgreOverlay.h"
#include "OgreOverlayContainer.h"
#include "OgreOverlayManager.h"
#include "OgreOverlaySystem.h"
#include "OgreTextAreaOverlayElement.h"
#include "OgreFont.h"
#include "OgreFontManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <X11/Xlib.h>
#include "OgreNextTest_CX11StandInWindow.h"
#endif

#include "OgreNextTest_ChildProcess.h"
#include "OgreNextTest_DriverProbe.h"
#include "OgreNextTest_CWindowFixture.h"
#include "TestOgreNextHlms.h"
#include "TestOgreNextEffectMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const GlPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_GL3PLUS_PLUGIN";
static const char* const FontEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_FONT";
static const char* const GlRenderSystemName = "OpenGL 3+ Rendering Subsystem";
static const char* const HelperPrefix = "effectmat-";
static const int HelperExitPass = 0;
static const int HelperExitFail = 3;
static const int HelperExitSkip = 6;

/// the window is 256 by 128 pixels and the camera is orthographic over the same size: one world unit is one pixel
static const GUCEF::UInt32 TargetWidth = 256;
static const GUCEF::UInt32 TargetHeight = 128;

/// the render queue of the x-ray lines: a queue of v2 objects after the queue of the planes
static const Ogre::uint8 XrayRenderQueue = 210;

static GUCEF::UInt32 g_failedChecks = 0;

/*-------------------------------------------------------------------------*/

/** Records the result of one check in the log of the helper, which the case reads */
static void
Check( const char* id, bool passed, const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    if ( !passed )
        ++g_failedChecks;
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CHECK " << id << ( passed ? " PASS " : " FAIL " ) << text );
}

/*-------------------------------------------------------------------------*/

/** Records something that was found out and that is not a pass or a fail */
static void
Fact( const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "FACT " << text );
}

/*-------------------------------------------------------------------------*/

static int
Skip( const GUCEF::CORE::CString& reason )
{GUCEF_TRACE;

    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SKIP " << reason );
    return HelperExitSkip;
}

/*-------------------------------------------------------------------------*/

/** The number of pixels of the columns x0 to x1 (all rows) that have the colour, within a tolerance of 0.05 in each channel */
static GUCEF::UInt32
CountColour( const Ogre::Image2& image, GUCEF::UInt32 x0, GUCEF::UInt32 x1, const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const Ogre::TextureBox box = image.getData( 0 );
    GUCEF::UInt32 count = 0;
    for ( GUCEF::UInt32 y=0; y<image.getHeight(); ++y )
    {
        for ( GUCEF::UInt32 x=x0; x<=x1 && x<image.getWidth(); ++x )
        {
            const Ogre::ColourValue pixel = box.getColourAt( x, y, 0, image.getPixelFormat() );
            if ( fabsf( pixel.r - colour.r ) < 0.05f && fabsf( pixel.g - colour.g ) < 0.05f && fabsf( pixel.b - colour.b ) < 0.05f )
                ++count;
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** The colour of the pixel in the middle of the columns x0 to x1 on the middle row, as text */
static GUCEF::CORE::CString
CentreColourText( const Ogre::Image2& image, GUCEF::UInt32 x0, GUCEF::UInt32 x1 )
{GUCEF_TRACE;

    const Ogre::TextureBox box = image.getData( 0 );
    const Ogre::ColourValue pixel = box.getColourAt( ( x0 + x1 ) / 2, image.getHeight() / 2, 0, image.getPixelFormat() );
    return GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( pixel.r * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( pixel.g * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( pixel.b * 255.0f + 0.5f ) );
}

/*-------------------------------------------------------------------------*/

static Ogre::HlmsDatablock*
MakeUnlitDatablock( Ogre::HlmsUnlit* unlit, const char* name, const Ogre::HlmsMacroblock& macroblock, const Ogre::HlmsBlendblock& blendblock )
{GUCEF_TRACE;

    return unlit->createDatablock( name, name, macroblock, blendblock, Ogre::HlmsParamVec(), true, Ogre::BLANKSTRING,
                                   Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
}

/*-------------------------------------------------------------------------*/

static Ogre::HlmsDatablock*
MakePbsDatablock( Ogre::HlmsPbs* pbs, const char* name, const Ogre::HlmsMacroblock& macroblock )
{GUCEF_TRACE;

    return pbs->createDatablock( name, name, macroblock, Ogre::HlmsBlendblock(), Ogre::HlmsParamVec(), true, Ogre::BLANKSTRING,
                                 Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
}

/*-------------------------------------------------------------------------*/

/** A v2 line list of horizontal lines from x0 to x1 at the heights, all of one colour, in the render queue */
static Ogre::ManualObject*
MakeLines( Ogre::SceneManager* sceneManager   ,
           const char* datablockName          ,
           float x0                           ,
           float x1                           ,
           const float* heights               ,
           GUCEF::UInt32 numHeights           ,
           float z                            ,
           const Ogre::ColourValue& colour    ,
           Ogre::uint8 renderQueue            )
{GUCEF_TRACE;

    Ogre::ManualObject* lines = sceneManager->createManualObject( Ogre::SCENE_DYNAMIC );
    lines->begin( datablockName, Ogre::OT_LINE_LIST );
    for ( GUCEF::UInt32 i=0; i<numHeights; ++i )
    {
        lines->position( x0, heights[ i ], z );
        lines->colour( colour );
        lines->position( x1, heights[ i ], z );
        lines->colour( colour );
        lines->line( i * 2, i * 2 + 1 );
    }
    lines->end();
    lines->setRenderQueueGroup( renderQueue );
    return lines;
}

/*-------------------------------------------------------------------------*/

static Ogre::SceneNode*
MakeNode( Ogre::SceneManager* sceneManager, float x, float y, float z )
{GUCEF_TRACE;

    Ogre::SceneNode* node = sceneManager->getRootSceneNode( Ogre::SCENE_DYNAMIC )->createChildSceneNode( Ogre::SCENE_DYNAMIC );
    node->setPosition( x, y, z );
    return node;
}

/*-------------------------------------------------------------------------*/

/** An Item of the plane mesh, in a node of its own at the x of the pixel column, scaled to a square of 'size' pixels, drawn with the datablock */
static Ogre::Item*
MakePlane( Ogre::SceneManager* sceneManager, const char* meshName, float pixelColumn, float size, Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    Ogre::Item* item = sceneManager->createItem( meshName, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::SCENE_DYNAMIC );
    item->getSubItem( 0 )->setDatablock( datablock );
    Ogre::SceneNode* node = MakeNode( sceneManager, pixelColumn - (float) TargetWidth * 0.5f, 0.0f, 0.0f );
    node->setScale( size, size, 1.0f );
    node->attachObject( item );
    return item;
}

/*-------------------------------------------------------------------------*/

/** A v1 billboard set with one billboard of 'size' pixels at the pixel column, with the vertex colour */
static Ogre::v1::BillboardSet*
MakeBillboard( Ogre::SceneManager* sceneManager, float pixelColumn, float size, const Ogre::ColourValue& colour, Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    Ogre::v1::BillboardSet* billboards = sceneManager->createBillboardSet( 1, Ogre::SCENE_DYNAMIC );
    billboards->setDefaultDimensions( size, size );
    billboards->createBillboard( Ogre::Vector3::ZERO, colour );
    billboards->setDatablock( datablock );
    MakeNode( sceneManager, pixelColumn - (float) TargetWidth * 0.5f, 0.0f, 0.0f )->attachObject( billboards );
    return billboards;
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

static int
RunEffectMaterialCase( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", 100, 100, TargetWidth, TargetHeight ) )
        return Skip( "no X server to make a native window on" );

    const GUCEF::CORE::CString pluginPath = GUCEF::CORE::GetEnv( GlPluginEnvironmentVariable );
    if ( pluginPath.IsNULLOrEmpty() )
        return Skip( "the render system library is not built" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !fixture.Setup( pluginPath, GlRenderSystemName, Ogre::NameValuePairList(), failure ) )
        return Skip( "the render system does not start here: " + failure );

    // the window: a GLX child window of the native window
    Ogre::NameValuePairList parameters;
    parameters[ "vsync" ] = "false";
    parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) standIn.GetWindow() );
    const Ogre::ColourValue background( 0.25f, 0.25f, 0.25f, 1.0f );
    Ogre::Window* window = fixture.CreateWindow( "effectmat", TargetWidth, TargetHeight, parameters, background, failure );
    Check( "EM1.1", GUCEF_NULL != window, "a GL3Plus window of " + GUCEF::CORE::UInt32ToString( TargetWidth ) + "x" + GUCEF::CORE::UInt32ToString( TargetHeight ) + " is made: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "window: " + fixture.DescribeWindow( window ) );

    // HlmsUnlit and HlmsPbs of the GLSL data folders
    const bool hlmsMade = RegisterHlmsFromVfs( fixture.GetEnvironment(), failure );
    Check( "EM1.2", hlmsMade, "HlmsUnlit and HlmsPbs are made from the data of their modules on GL3Plus: " + failure );
    if ( !hlmsMade )
        return HelperExitFail;
    Ogre::HlmsUnlit* unlit = fixture.GetEnvironment().GetHlmsUnlit();
    Ogre::HlmsPbs* pbs = fixture.GetEnvironment().GetHlmsPbs();

    Ogre::SceneManager* sceneManager = fixture.GetSceneManager();
    Ogre::Camera* camera = fixture.GetCamera();
    try
    {
        camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        camera->setOrthoWindow( (Ogre::Real) TargetWidth, (Ogre::Real) TargetHeight );
        camera->setNearClipDistance( 1.0f );
        camera->setFarClipDistance( 500.0f );
        camera->setPosition( 0.0f, 0.0f, 50.0f );
        camera->lookAt( 0.0f, 0.0f, 0.0f );

        // a plane of one unit, imported as a v2 mesh from the v1 mesh; the items scale it
        const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
        Ogre::v1::MeshPtr planeV1 = Ogre::v1::MeshManager::getSingleton().createPlane( "OgreNextTestEffectPlaneV1", group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ),
                                                                                         1.0f, 1.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
        Ogre::MeshPtr planeV2 = Ogre::MeshManager::getSingleton().createByImportingV1( "OgreNextTestEffectPlane", group, planeV1.get(), false, false, false );
        if ( !planeV2.isNull() )
            planeV2->load();
        Check( "EM1.3", !planeV2.isNull() && 1 == planeV2->getNumSubMeshes(),
               "a v1 plane mesh is imported as a v2 mesh with one sub mesh (" + GUCEF::CORE::UInt32ToString( planeV2.isNull() ? 0 : (GUCEF::UInt32) planeV2->getNumSubMeshes() ) + " sub meshes)" );

        // the datablocks: no colour of their own, a colour of their own, depth tested lines, x-ray lines
        Ogre::HlmsMacroblock twoSided;
        twoSided.mCullMode = Ogre::CULL_NONE;
        Ogre::HlmsMacroblock xrayMacroblock;
        xrayMacroblock.mDepthCheck = false;
        xrayMacroblock.mDepthWrite = false;
        Ogre::HlmsBlendblock xrayBlendblock;
        xrayBlendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );

        Ogre::HlmsDatablock* plain = MakeUnlitDatablock( unlit, "OgreNextTestEffectPlain", twoSided, Ogre::HlmsBlendblock() );
        Ogre::HlmsDatablock* blue = MakeUnlitDatablock( unlit, "OgreNextTestEffectBlue", twoSided, Ogre::HlmsBlendblock() );
        static_cast< Ogre::HlmsUnlitDatablock* >( blue )->setUseColour( true );
        static_cast< Ogre::HlmsUnlitDatablock* >( blue )->setColour( Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        Ogre::HlmsDatablock* lineTested = MakeUnlitDatablock( unlit, "OgreNextTestEffectLineTested", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock() );
        Ogre::HlmsDatablock* lineXray = MakeUnlitDatablock( unlit, "OgreNextTestEffectLineXray", xrayMacroblock, xrayBlendblock );
        Check( "EM1.4", GUCEF_NULL != plain && GUCEF_NULL != blue && GUCEF_NULL != lineTested && GUCEF_NULL != lineXray, "the HlmsUnlit datablocks are made" );

        // the pixel columns of the scene, left to right
        //   4..20 billboard red, 22..38 billboard green, 40..56 billboard of a datablock with a colour of its own and a red vertex colour
        //   62..86 lines (magenta above the middle, yellow below)
        //   90..114 plane with the plain datablock, 118..142 plane with a tinted clone of it
        //   146..170 plane with a PBS datablock, 174..198 plane with a tinted clone of it
        //   202..246 two lines tested and two x-ray lines behind the blue plane at 208..240
        MakeBillboard( sceneManager, 12.0f, 16.0f, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), plain );
        MakeBillboard( sceneManager, 30.0f, 16.0f, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), plain );
        MakeBillboard( sceneManager, 48.0f, 16.0f, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), blue );

        const float aboveHeights[ 3 ] = { 20.0f, 21.0f, 22.0f };
        const float belowHeights[ 3 ] = { -20.0f, -21.0f, -22.0f };
        MakeNode( sceneManager, 0.0f, 0.0f, 0.0f )->attachObject( MakeLines( sceneManager, "OgreNextTestEffectPlain", -66.0f, -42.0f, aboveHeights, 3, 0.0f, Ogre::ColourValue( 1.0f, 0.0f, 1.0f, 1.0f ), 10 ) );
        MakeNode( sceneManager, 0.0f, 0.0f, 0.0f )->attachObject( MakeLines( sceneManager, "OgreNextTestEffectPlain", -66.0f, -42.0f, belowHeights, 3, 0.0f, Ogre::ColourValue( 1.0f, 1.0f, 0.0f, 1.0f ), 10 ) );

        // the tinted clone is made tinted after the clone exists: the datablock it was cloned from is the one the plane at 90 draws
        MakePlane( sceneManager, "OgreNextTestEffectPlane", 102.0f, 24.0f, plain );
        Ogre::HlmsDatablock* plainClone = plain->clone( "OgreNextTestEffectPlainTinted" );
        Check( "EM3.1", GUCEF_NULL != plainClone && plainClone != plain, "HlmsDatablock::clone makes a second datablock" );
        if ( GUCEF_NULL != plainClone )
        {
            static_cast< Ogre::HlmsUnlitDatablock* >( plainClone )->setUseColour( true );
            static_cast< Ogre::HlmsUnlitDatablock* >( plainClone )->setColour( Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ) );
            MakePlane( sceneManager, "OgreNextTestEffectPlane", 130.0f, 24.0f, plainClone );
        }
        Check( "EM3.2", GUCEF_NULL != plainClone && static_cast< Ogre::HlmsUnlitDatablock* >( plain )->hasColour() == false && static_cast< Ogre::HlmsUnlitDatablock* >( plainClone )->hasColour() == true,
               "the colour of the clone is not the colour of the datablock it was cloned from" );

        Ogre::HlmsDatablock* pbsBase = MakePbsDatablock( pbs, "OgreNextTestEffectPbs", twoSided );
        Ogre::HlmsPbsDatablock* pbsBlock = static_cast< Ogre::HlmsPbsDatablock* >( pbsBase );
        pbsBlock->setDiffuse( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
        pbsBlock->setEmissive( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
        MakePlane( sceneManager, "OgreNextTestEffectPlane", 158.0f, 24.0f, pbsBase );
        Ogre::HlmsDatablock* pbsClone = pbsBase->clone( "OgreNextTestEffectPbsTinted" );
        if ( GUCEF_NULL != pbsClone )
        {
            Ogre::HlmsPbsDatablock* pbsCloneBlock = static_cast< Ogre::HlmsPbsDatablock* >( pbsClone );
            pbsCloneBlock->setDiffuse( Ogre::Vector3( 1.0f, 0.0f, 1.0f ) );
            pbsCloneBlock->setEmissive( Ogre::Vector3( 1.0f, 0.0f, 1.0f ) );
            MakePlane( sceneManager, "OgreNextTestEffectPlane", 186.0f, 24.0f, pbsClone );
        }
        Check( "EM3.3", GUCEF_NULL != pbsClone && pbsClone != pbsBase &&
                        pbsBlock->getEmissive() == Ogre::Vector3( 1.0f, 1.0f, 1.0f ) &&
                        static_cast< Ogre::HlmsPbsDatablock* >( pbsClone )->getEmissive() == Ogre::Vector3( 1.0f, 0.0f, 1.0f ),
               "the clone of a PBS datablock has its own diffuse and emissive colour and the datablock it was cloned from keeps its own" );

        // the x-ray pair: the plane is in front of the lines (z of the lines is behind it)
        MakePlane( sceneManager, "OgreNextTestEffectPlane", 224.0f, 32.0f, blue );
        const float testedHeights[ 2 ] = { 8.0f, 9.0f };
        const float xrayHeights[ 2 ] = { -8.0f, -9.0f };
        MakeNode( sceneManager, 0.0f, 0.0f, 0.0f )->attachObject( MakeLines( sceneManager, "OgreNextTestEffectLineTested", 74.0f, 118.0f, testedHeights, 2, -5.0f, Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ), 10 ) );
        MakeNode( sceneManager, 0.0f, 0.0f, 0.0f )->attachObject( MakeLines( sceneManager, "OgreNextTestEffectLineXray", 74.0f, 118.0f, xrayHeights, 2, -5.0f, Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), XrayRenderQueue ) );

        // two frames: the first one makes the pipeline state objects, the second is read
        Ogre::Image2 image;
        const bool captured = fixture.CaptureImage( window, image ) && fixture.CaptureImage( window, image );
        Check( "EM2.0", captured, "two frames of the scene are rendered and the colour target of the window is read" );
        if ( !captured )
            return HelperExitFail;

        const Ogre::ColourValue red( 1.0f, 0.0f, 0.0f ), green( 0.0f, 1.0f, 0.0f ), blueColour( 0.0f, 0.0f, 1.0f ), white( 1.0f, 1.0f, 1.0f ),
                                magenta( 1.0f, 0.0f, 1.0f ), yellow( 1.0f, 1.0f, 0.0f );

        // vertex colour: billboards
        const GUCEF::UInt32 redInRed = CountColour( image, 4, 20, red );
        const GUCEF::UInt32 greenInGreen = CountColour( image, 22, 38, green );
        const GUCEF::UInt32 whiteInBillboards = CountColour( image, 4, 38, white );
        Check( "EM2.1", redInRed >= 100 && greenInGreen >= 100 && whiteInBillboards < 10 && CountColour( image, 22, 38, red ) < 10 && CountColour( image, 4, 20, green ) < 10,
               "a v1 billboard is drawn in the vertex colour of its billboard through a datablock without colour (red " + GUCEF::CORE::UInt32ToString( redInRed ) +
               " pixels, green " + GUCEF::CORE::UInt32ToString( greenInGreen ) + " pixels, white " + GUCEF::CORE::UInt32ToString( whiteInBillboards ) + ")" );

        // vertex colour: lines
        const GUCEF::UInt32 magentaLines = CountColour( image, 62, 86, magenta );
        const GUCEF::UInt32 yellowLines = CountColour( image, 62, 86, yellow );
        Check( "EM2.2", magentaLines >= 30 && yellowLines >= 30 && CountColour( image, 62, 86, white ) < 10,
               "the lines of a v2 ManualObject are drawn in their vertex colours (magenta " + GUCEF::CORE::UInt32ToString( magentaLines ) +
               " pixels, yellow " + GUCEF::CORE::UInt32ToString( yellowLines ) + " pixels)" );

        // a datablock colour and a vertex colour together
        Fact( "a billboard with a red vertex colour on a datablock with the colour blue draws as " + CentreColourText( image, 40, 56 ) + " (the datablock colour is " +
              GUCEF::CORE::CString( CountColour( image, 40, 56, red ) > 50 ? "replaced by the vertex colour" : ( CountColour( image, 40, 56, blueColour ) > 50 ? "kept and the vertex colour ignored" : "multiplied with it" ) ) + ")" );

        // tint of the clone of an Unlit datablock
        const GUCEF::UInt32 whitePlane = CountColour( image, 90, 114, white );
        const GUCEF::UInt32 greenPlane = CountColour( image, 118, 142, green );
        Check( "EM3.4", whitePlane >= 400 && greenPlane >= 400 && CountColour( image, 90, 114, green ) < 10 && CountColour( image, 118, 142, white ) < 10,
               "a plane with a tinted clone draws green while the plane with the datablock it was cloned from still draws white (white " +
               GUCEF::CORE::UInt32ToString( whitePlane ) + " pixels, green " + GUCEF::CORE::UInt32ToString( greenPlane ) + " pixels)" );

        // tint of the clone of a PBS datablock
        const GUCEF::UInt32 whitePbs = CountColour( image, 146, 170, white );
        const GUCEF::UInt32 magentaPbs = CountColour( image, 174, 198, magenta );
        Fact( "PBS planes without a light: base " + CentreColourText( image, 146, 170 ) + ", tinted clone " + CentreColourText( image, 174, 198 ) );
        Check( "EM3.5", whitePbs >= 400 && magentaPbs >= 400 && CountColour( image, 146, 170, magenta ) < 10 && CountColour( image, 174, 198, white ) < 10,
               "a plane with a tinted clone of a PBS datablock draws magenta while the plane with the datablock it was cloned from still draws white (white " +
               GUCEF::CORE::UInt32ToString( whitePbs ) + " pixels, magenta " + GUCEF::CORE::UInt32ToString( magentaPbs ) + " pixels)" );

        // x-ray: outside the plane both kinds of lines show, behind it only the x-ray lines
        const GUCEF::UInt32 testedOutside = CountColour( image, 202, 207, red ) + CountColour( image, 241, 246, red );
        const GUCEF::UInt32 testedBehind = CountColour( image, 210, 238, red );
        const GUCEF::UInt32 xrayBehind = CountColour( image, 210, 238, green );
        const GUCEF::UInt32 planeBlue = CountColour( image, 210, 238, blueColour );
        Check( "EM4.1", testedOutside >= 8 && testedBehind == 0 && xrayBehind >= 40 && planeBlue >= 400,
               "a line behind the plane is hidden with a depth tested datablock and visible with a datablock that has the depth check off (tested outside the plane " +
               GUCEF::CORE::UInt32ToString( testedOutside ) + " pixels, tested behind it " + GUCEF::CORE::UInt32ToString( testedBehind ) + " pixels, x-ray behind it " +
               GUCEF::CORE::UInt32ToString( xrayBehind ) + " pixels, plane " + GUCEF::CORE::UInt32ToString( planeBlue ) + " pixels)" );

        // the second frame of the same scene is the same: nothing changes the pixels from frame to frame
        Ogre::Image2 again;
        const bool capturedAgain = fixture.CaptureImage( window, again );
        Check( "EM4.2", capturedAgain && CountColour( again, 210, 238, green ) == xrayBehind && CountColour( again, 118, 142, green ) == greenPlane,
               "a further frame draws the same pixels" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "RunEffectMaterialCase: " << e.getFullDescription().c_str() );
        Check( "EM0.1", false, "no exception: " + GUCEF::CORE::CString( e.getFullDescription().c_str() ) );
    }

    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** Gives the font of the test the content of the file, which is in no resource location */
class CFontFileListener : public Ogre::ResourceLoadingListener
{
    public:

    explicit CFontFileListener( const GUCEF::CORE::CString& filePath ) : m_filePath( filePath ) {}

    virtual Ogre::DataStreamPtr resourceLoading( const Ogre::String& name, const Ogre::String&, Ogre::Resource* )
    {
        GUCEF::CORE::CFileAccess file( m_filePath, "rb" );
        if ( "OgreNextTestFont.ttf" != name || !file.IsValid() || 0 == file.GetSize() )
            return Ogre::DataStreamPtr();
        Ogre::MemoryDataStream* content = OGRE_NEW Ogre::MemoryDataStream( name, (size_t) file.GetSize() );
        file.Read( content->getPtr(), 1, (GUCEF::UInt32) file.GetSize() );
        return Ogre::DataStreamPtr( content );
    }
    virtual bool grouplessResourceExists( const Ogre::String& ) { return false; }
    virtual Ogre::DataStreamPtr grouplessResourceLoading( const Ogre::String& ) { return Ogre::DataStreamPtr(); }
    virtual Ogre::DataStreamPtr grouplessResourceOpened( const Ogre::String&, Ogre::Archive*, Ogre::DataStreamPtr& stream ) { return stream; }
    virtual void resourceStreamOpened( const Ogre::String&, const Ogre::String&, Ogre::Resource*, Ogre::DataStreamPtr& ) {}
    virtual bool resourceCollision( Ogre::Resource*, Ogre::ResourceManager* ) { return false; }

    private:

    GUCEF::CORE::CString m_filePath;
};

/*-------------------------------------------------------------------------*/

static Ogre::v1::TextAreaOverlayElement*
MakeText( Ogre::v1::OverlayContainer* panel, const char* name, float left, const char* caption, const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    Ogre::v1::TextAreaOverlayElement* text = static_cast< Ogre::v1::TextAreaOverlayElement* >( Ogre::v1::OverlayManager::getSingleton().createOverlayElement( "TextArea", name ) );
    text->setMetricsMode( Ogre::v1::GMM_PIXELS );
    text->setPosition( left, 32.0f );
    text->setDimensions( 100.0f, 64.0f );
    text->setFontName( "OgreNextTestFont" );
    text->setCharHeight( 64.0f );
    text->setColour( colour );
    text->setCaption( caption );
    panel->addChild( text );
    return text;
}

/*-------------------------------------------------------------------------*/

/** Text of a TrueType font in an overlay: the glyphs are rendered by FreeType into a texture that HlmsUnlit draws */
static int
RunOverlayTextCase( void )
{GUCEF_TRACE;

    CX11StandInWindow standIn;
    if ( !standIn.Create( "OgreNextTestStandIn", 100, 100, TargetWidth, TargetHeight ) )
        return Skip( "no X server to make a native window on" );

    CWindowFixture fixture;
    GUCEF::CORE::CString failure;
    if ( !fixture.Setup( GUCEF::CORE::GetEnv( GlPluginEnvironmentVariable ), GlRenderSystemName, Ogre::NameValuePairList(), failure ) )
        return Skip( "the render system does not start here: " + failure );

    // made before the window, as an application does
    Ogre::v1::OverlaySystem* overlaySystem = OGRE_NEW Ogre::v1::OverlaySystem();
    CFontFileListener fontFile( GUCEF::CORE::GetEnv( FontEnvironmentVariable ) );
    Ogre::ResourceGroupManager::getSingleton().setLoadingListener( &fontFile );
    try
    {
        Ogre::NameValuePairList parameters;
        parameters[ "vsync" ] = "false";
        parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) standIn.GetWindow() );
        Ogre::Window* window = fixture.CreateWindow( "overlaytext", TargetWidth, TargetHeight, parameters, Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), failure );
        const bool ready = GUCEF_NULL != window && RegisterHlmsFromVfs( fixture.GetEnvironment(), failure );
        Check( "OT1.1", ready, "a GL3Plus window and the Hlms are made: " + failure );
        if ( ready )
        {
            fixture.GetSceneManager()->addRenderQueueListener( overlaySystem );
            fixture.GetSceneManager()->getRenderQueue()->setSortRenderQueue( Ogre::v1::OverlayManager::getSingleton().mDefaultRenderQueueId, Ogre::RenderQueue::StableSort );

            Ogre::FontPtr font = Ogre::FontManager::getSingleton().create( "OgreNextTestFont", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
            font->setType( Ogre::FT_TRUETYPE );
            font->setSource( "OgreNextTestFont.ttf" );
            font->setTrueTypeSize( 48.0f );
            font->setTrueTypeResolution( 96 );
            font->load();
            Check( "OT1.2", font->isLoaded() && font->getGlyphInfo( 'H' ).aspectRatio > 0.0f && font->getGlyphInfo( 'W' ).aspectRatio > font->getGlyphInfo( 'l' ).aspectRatio,
                   "the glyphs of the TrueType font are made, a W wider than an l" );

            Ogre::v1::OverlayManager& overlays = Ogre::v1::OverlayManager::getSingleton();
            Ogre::v1::Overlay* overlay = overlays.create( "OgreNextTestText" );
            Ogre::v1::OverlayContainer* panel = static_cast< Ogre::v1::OverlayContainer* >( overlays.createOverlayElement( "Panel", "OgreNextTestTextPanel" ) );
            panel->setMetricsMode( Ogre::v1::GMM_PIXELS );
            panel->setPosition( 0.0f, 0.0f );
            panel->setDimensions( (Ogre::Real) TargetWidth, (Ogre::Real) TargetHeight );
            overlay->add2D( panel );
            MakeText( panel, "OgreNextTestTextLeft", 16.0f, "H", Ogre::ColourValue( 1.0f, 1.0f, 1.0f, 1.0f ) );
            Ogre::v1::TextAreaOverlayElement* right = MakeText( panel, "OgreNextTestTextRight", 144.0f, "l", Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ) );
            overlay->show();

            const Ogre::ColourValue white( 1.0f, 1.0f, 1.0f ), red( 1.0f, 0.0f, 0.0f ), blue( 0.0f, 0.0f, 1.0f );
            Ogre::Image2 image;
            const bool captured = fixture.CaptureImage( window, image ) && fixture.CaptureImage( window, image );
            Check( "OT2.0", captured, "two frames are rendered and the window is read" );
            if ( captured )
            {
                const GUCEF::UInt32 whiteLeft = CountColour( image, 0, 127, white );
                const GUCEF::UInt32 redRight = CountColour( image, 128, 255, red );
                Check( "OT2.1", whiteLeft >= 300 && redRight >= 100 && whiteLeft > redRight && 0 == CountColour( image, 0, 127, red ) && 0 == CountColour( image, 128, 255, white ),
                       "the letters are drawn in their colours (H " + GUCEF::CORE::UInt32ToString( whiteLeft ) + " pixels, l " + GUCEF::CORE::UInt32ToString( redRight ) + " pixels)" );
                Check( "OT2.2", CountColour( image, 0, 127, blue ) >= 5000 && CountColour( image, 128, 255, blue ) >= 5000, "what is around the letters shows the background" );
            }

            // another text and none
            right->setCaption( "H" );
            const GUCEF::UInt32 more = fixture.CaptureImage( window, image ) ? CountColour( image, 128, 255, red ) : 0;
            overlay->hide();
            const GUCEF::UInt32 none = fixture.CaptureImage( window, image ) ? CountColour( image, 0, 127, white ) + CountColour( image, 128, 255, red ) : 1;
            Check( "OT2.3", more >= 300 && 0 == none, "a text that changes is drawn anew, a hidden overlay is not drawn (" + GUCEF::CORE::UInt32ToString( more ) + " and " + GUCEF::CORE::UInt32ToString( none ) + " pixels)" );

            fixture.GetSceneManager()->removeRenderQueueListener( overlaySystem );
            overlays.destroyAll();
            overlays.destroyAllOverlayElements();
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "RunOverlayTextCase: " << e.getFullDescription().c_str() );
        Check( "OT0.1", false, "no exception: " + GUCEF::CORE::CString( e.getFullDescription().c_str() ) );
    }
    Ogre::ResourceGroupManager::getSingleton().setLoadingListener( GUCEF_NULL );
    OGRE_DELETE overlaySystem;

    fixture.Shutdown();
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

int
RunEffectMaterialHelper( const GUCEF::CORE::CString& mode )
{GUCEF_TRACE;

    int result = HelperExitFail;
    try
    {
        // what the helper logs goes to the file the case reads
        const GUCEF::CORE::CString logPath = GUCEF::CORE::GetEnv( HelperLogEnvironmentVariable );
        GUCEF::CORE::CFileAccess logFileAccess( logPath, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        if ( !logPath.IsNULLOrEmpty() )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::VFS::CVfsGlobal::Instance();

        const GUCEF::CORE::CString name = mode.SubstrToIndex( (GUCEF::UInt32) strlen( HelperPrefix ), false );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        if ( "gl-glx" == name )
            result = RunEffectMaterialCase();
        else
        if ( "overlay-glx" == name )
            result = RunOverlayTextCase();
        else
        #endif
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Unknown effect material helper: " << mode );
            result = Skip( "no such effect material helper: " + mode );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": " << e.getFullDescription().c_str() );
        result = HelperExitFail;
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": unknown exception" );
        result = HelperExitFail;
    }
    GUCEF::CORE::CLogStreamScope::FlushLogs();
    GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE CASES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A font file of the source tree this application was built in, empty when it runs somewhere else */
static GUCEF::CORE::CString
FindFontFile( void )
{GUCEF_TRACE;

    GUCEF::CORE::CString dir = GUCEF::CORE::StripFilename( GUCEF::CORE::RelativePath( GetTestAppPath() ) );
    for ( GUCEF::UInt32 level=0; level<8; ++level )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( dir, "platform/gucefGUI/data/fonts/NotoSans-Regular.ttf" );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
        dir = GUCEF::CORE::RelativePath( GUCEF::CORE::CombinePath( dir, ".." ) );
    }
    return GUCEF::CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Runs this application as the helper of a case and asserts that its checks have passed. Gives a reason when the helper skipped */
static void
RunHelperOfCase( const char* mode                       ,
                 const GUCEF::CORE::CString& exePath    ,
                 const GUCEF::CORE::CString& glPlugin   ,
                 const GUCEF::CORE::CString& fontPath   ,
                 const char* const* checks              ,
                 GUCEF::CORE::CString& skipReason       )
{GUCEF_TRACE;

    const GUCEF::CORE::CString workDirName = GUCEF::CORE::CString( "E_" ) + mode;
    GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );

    const GUCEF::CORE::CString workDir = GetTestWorkDir( workDirName );
    const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );
    GUCEF::CORE::CProcess::TStringMap environment;
    // the GL client software renders: the result does not depend on the video card of the machine
    environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
    environment[ HelperEnvironmentVariable ] = HelperPrefix + GUCEF::CORE::CString( mode );
    environment[ HelperLogEnvironmentVariable ] = logPath;
    environment[ GlPluginEnvironmentVariable ] = glPlugin;
    environment[ FontEnvironmentVariable ] = fontPath;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";

    GUCEF::Int32 exitCode = -1;
    GUCEF::CORE::CString output;
    const bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 240000 );
    const GUCEF::CORE::CString log = ReadTextFile( logPath );
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Effect material helper: exit code " << exitCode << ", log:\n" << log << "\noutput: " << output );
    RemoveTestWorkDir( workDirName );

    GUCEF_TESTFW_ASSERT_TRUE( ran );
    if ( ran )
    {
        if ( HelperExitSkip == exitCode )
        {
            skipReason = GetSkipReason( log );
            if ( skipReason.IsNULLOrEmpty() )
                skipReason = "the helper skipped the case";
        }
        else
        {
            GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );
            for ( size_t i=0; GUCEF_NULL != checks[ i ]; ++i )
            {
                const bool passed = HasPassedCheck( log, checks[ i ] );
                if ( !passed )
                {
                    GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, mode << ": check " << checks[ i ] << " did not pass" );
                }
                GUCEF_TESTFW_ASSERT_TRUE( passed );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
PerformEffectMaterialTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.EffectMaterials" );

    const GUCEF::CORE::CString noX11 = WhyNoX11Windows();
    const GUCEF::CORE::CString glPlugin = FindBuiltPlugin( "OgreNextRenderSystem_GL3Plus" );
    const GUCEF::CORE::CString exePath = GetTestAppPath();

    static const char* const checks[] = { "EM1.1", "EM1.2", "EM1.3", "EM1.4", "EM2.0", "EM2.1", "EM2.2", "EM3.1", "EM3.2", "EM3.3", "EM3.4", "EM3.5", "EM4.1", "EM4.2", GUCEF_NULL };

    GUCEF_TESTFW_TESTCASE( "GL: GL3Plus draws vertex coloured billboards and lines through HlmsUnlit, a tinted clone of an Unlit and of a PBS datablock beside the datablock it was cloned from, and a line behind a plane with and without the depth check, and the pixels are read back" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            RunHelperOfCase( "gl-glx", exePath, glPlugin, GUCEF::CORE::CString::Empty, checks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    static const char* const textChecks[] = { "OT1.1", "OT1.2", "OT2.0", "OT2.1", "OT2.2", "OT2.3", GUCEF_NULL };

    GUCEF_TESTFW_TESTCASE( "GL: the text of a TrueType font in an overlay is drawn in its colour, drawn anew when it changes and gone when the overlay is hidden" )
        const GUCEF::CORE::CString fontPath = FindFontFile();
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( fontPath.IsNULLOrEmpty(), "no font file: the application does not run in the source tree" );
        GUCEF::CORE::CString skipReason;
        try
        {
            RunHelperOfCase( "overlay-glx", exePath, glPlugin, fontPath, textChecks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
