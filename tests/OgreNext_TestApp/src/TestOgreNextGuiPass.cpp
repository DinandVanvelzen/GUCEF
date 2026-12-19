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
#include <string.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreWindow.h"
#include "OgreStringConverter.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"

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
#include "OgreNextTest_CGuiPassRig.h"
#include "TestOgreNextGuiPass.h"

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
static const char* const VulkanPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_VULKAN_PLUGIN";
static const char* const GlRenderSystemName = "OpenGL 3+ Rendering Subsystem";
static const char* const VulkanRenderSystemName = "Vulkan Rendering Subsystem";
static const char* const HelperPrefix = "guipass-";
static const int HelperExitPass = 0;
static const int HelperExitFail = 3;
static const int HelperExitSkip = 6;

static const GUCEF::UInt32 TargetWidth = 256;
static const GUCEF::UInt32 TargetHeight = 128;
static const GUCEF::UInt32 FramesPerScenario = 3;

/// the colour of the clear pass of the workspace: blue
static const float BackgroundBlue = 0.5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE HELPER PROCESS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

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

static GUCEF::CORE::CString
ColourText( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    return GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.r * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.g * 255.0f + 0.5f ) ) + "," +
           GUCEF::CORE::UInt32ToString( (GUCEF::UInt32) ( colour.b * 255.0f + 0.5f ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsColour( const Ogre::ColourValue& colour, float r, float g, float b )
{GUCEF_TRACE;

    return fabsf( colour.r - r ) < 0.02f && fabsf( colour.g - g ) < 0.02f && fabsf( colour.b - b ) < 0.02f;
}

/*-------------------------------------------------------------------------*/

static bool
HasStencil( Ogre::Window* window )
{GUCEF_TRACE;

    return GUCEF_NULL != window->getDepthBuffer() && Ogre::PixelFormatGpuUtils::isStencil( window->getDepthBuffer()->getPixelFormat() );
}

/*-------------------------------------------------------------------------*/

/** One entry of a table of expected pixels, set up with aggregate initialisation */
struct SExpectedPixel
{
    GUCEF::UInt32 x;
    GUCEF::UInt32 y;
    float r;
    float g;
    float b;
};

#define PX_BG( x, y )     { x, y, 0.0f, 0.0f, BackgroundBlue }
#define PX_RGB( x, y, r, g, b ) { x, y, r, g, b }

/*-------------------------------------------------------------------------*/

/** Compares the pixels of the last frame with the table; returns the number of pixels that differ and adds the first ones to 'detail' */
static GUCEF::UInt32
CheckPixels( const CGuiPassRig& rig, const SExpectedPixel* table, GUCEF::UInt32 count, GUCEF::CORE::CString& detail )
{GUCEF_TRACE;

    GUCEF::UInt32 bad = 0;
    for ( GUCEF::UInt32 i=0; i<count; ++i )
    {
        Ogre::ColourValue colour;
        const bool read = rig.GetPixel( table[ i ].x, table[ i ].y, colour );
        if ( !read || !IsColour( colour, table[ i ].r, table[ i ].g, table[ i ].b ) )
        {
            if ( bad < 4 )
            {
                detail += " (" + GUCEF::CORE::UInt32ToString( table[ i ].x ) + "," + GUCEF::CORE::UInt32ToString( table[ i ].y ) + ": got " +
                          ( read ? ColourText( colour ) : GUCEF::CORE::CString( "no pixel" ) ) + " want " +
                          ColourText( Ogre::ColourValue( table[ i ].r, table[ i ].g, table[ i ].b ) ) + ")";
            }
            ++bad;
        }
    }
    return bad;
}

/*-------------------------------------------------------------------------*/

/** The command table entries are made by this builder: an opaque quad, white texture, premultiplied blend, no scissor, no stencil */
static SGuiDrawCommand
MakeQuad( float x0, float y0, float x1, float y1, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::UInt8 a = 255 )
{GUCEF_TRACE;

    SGuiDrawCommand command;
    memset( &command, 0, sizeof( command ) );
    command.x0 = x0;
    command.y0 = y0;
    command.x1 = x1;
    command.y1 = y1;
    command.r = r;
    command.g = g;
    command.b = b;
    command.a = a;
    command.u0 = 0.0f;
    command.v0 = 0.0f;
    command.u1 = 1.0f;
    command.v1 = 1.0f;
    command.blendMode = GUIBLENDMODE_PREMULTIPLIED;
    command.stencilMode = GUISTENCILMODE_OFF;
    command.colourWrite = true;
    return command;
}

/*-------------------------------------------------------------------------*/

static SGuiDrawCommand
WithScissor( SGuiDrawCommand command, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::Int32 width, GUCEF::Int32 height )
{GUCEF_TRACE;

    command.scissorX = x;
    command.scissorY = y;
    command.scissorWidth = width;
    command.scissorHeight = height;
    return command;
}

/*-------------------------------------------------------------------------*/

static SGuiDrawCommand
WithStencil( SGuiDrawCommand command, EGuiStencilMode mode, GUCEF::UInt32 ref, bool colourWrite )
{GUCEF_TRACE;

    command.stencilMode = mode;
    command.stencilRef = ref;
    command.colourWrite = colourWrite;
    return command;
}

/*-------------------------------------------------------------------------*/

/** Renders FramesPerScenario frames of the table and compares the pixels of the first and of the last with the expected ones */
static bool
RunScenario( CGuiPassRig& rig, const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands, const SExpectedPixel* expected, GUCEF::UInt32 numExpected, GUCEF::CORE::CString& detail )
{GUCEF_TRACE;

    rig.SetCommands( commands, numCommands );
    bool passed = true;
    for ( GUCEF::UInt32 frame=1; frame<=FramesPerScenario; ++frame )
    {
        if ( !rig.RenderFrame() )
        {
            detail += " (frame " + GUCEF::CORE::UInt32ToString( frame ) + " failed)";
            return false;
        }
        if ( 1 == frame || FramesPerScenario == frame )
        {
            GUCEF::CORE::CString frameDetail;
            if ( 0 != CheckPixels( rig, expected, numExpected, frameDetail ) )
            {
                detail += " frame " + GUCEF::CORE::UInt32ToString( frame ) + ":" + frameDetail;
                passed = false;
            }
        }
    }
    return passed;
}

/*-------------------------------------------------------------------------*/

/** Whether the pixel the quad of the probe covers is lit: the quad covers the top left quarter, a probe point in it and one in the bottom left quarter */
static bool
ProbeLit( const CGuiPassRig& rig, GUCEF::UInt32 x, GUCEF::UInt32 y, float r, float g, float b )
{GUCEF_TRACE;

    Ogre::ColourValue colour;
    return rig.GetPixel( x, y, colour ) && IsColour( colour, r, g, b );
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/**
 *  The struct that the Vulkan X11 window reads its native handles from. It is only read while the window is made, so
 *  it is overwritten when that call is done.
 */
class CGuiNativeHandles
{
    public:

    ::Display* display;
    ::Window window;
};

/*-------------------------------------------------------------------------*/

/** Whether a pixel of the X window is the colour, within 2 steps of each channel (the clear colour is 127.5 of 255) */
static bool
IsRgbNear( GUCEF::UInt32 rgb, GUCEF::UInt32 r, GUCEF::UInt32 g, GUCEF::UInt32 b )
{GUCEF_TRACE;

    const GUCEF::Int32 dr = (GUCEF::Int32) ( ( rgb >> 16 ) & 0xFF ) - (GUCEF::Int32) r;
    const GUCEF::Int32 dg = (GUCEF::Int32) ( ( rgb >> 8 ) & 0xFF ) - (GUCEF::Int32) g;
    const GUCEF::Int32 db = (GUCEF::Int32) ( rgb & 0xFF ) - (GUCEF::Int32) b;
    return abs( dr ) <= 2 && abs( dg ) <= 2 && abs( db ) <= 2;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

enum EGuiApi
{
    GUIAPI_GL3PLUS = 0,
    GUIAPI_VULKAN
};

enum EGuiWindowKind
{
    GUIWINDOWKIND_X11 = 0,  ///< a window on a native X window of a stand-in for the window backend
    GUIWINDOWKIND_NULL      ///< no native window: the Vulkan null window
};

/*-------------------------------------------------------------------------*/

/**
 *  Makes the programs again without setReplaceVersionMacro( true ) and draws once. The pipeline state object is made at the
 *  first draw and the shader compiler rejects the version line; the draw fails.
 */
static void
CheckProgramWithoutVersionMacro( CGuiPassRig& rig, const GUCEF::CORE::CString& language )
{GUCEF_TRACE;

    CGuiMaterial& material = rig.GetMaterial();
    material.SetReplaceVersionMacro( false );
    GUCEF::CORE::CString failure;
    material.Shutdown();
    const bool made = material.Initialize( rig.GetFixture().GetRenderSystem(), language, failure );
    bool rejected = !made;
    GUCEF::CORE::CString text = made ? "" : "does not load: " + failure;
    if ( made )
    {
        const SGuiDrawCommand quad[ 1 ] = { MakeQuad( 0, 0, 256, 128, 255, 0, 0 ) };
        rig.SetCommands( quad, 1 );
        rejected = !rig.RenderFrame();
        text = rejected ? "loads and the first draw fails" : "loads and draws";
    }
    Check( "GUI1.6", rejected, "programs made in code without setReplaceVersionMacro( true ): " + text );
    material.SetReplaceVersionMacro( true );
}

/*-------------------------------------------------------------------------*/

/**
 *  The helper of one case.
 *  @param standInWindow    the stand-in of the window backend, null for the Vulkan null window
 */
static int
RunGuiCase( EGuiApi api, EGuiWindowKind windowKind )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    CX11StandInWindow standIn;
    if ( GUIWINDOWKIND_X11 == windowKind )
    {
        if ( !standIn.Create( "OgreNextTestStandIn", 100, 100, TargetWidth, TargetHeight ) )
            return Skip( "no X server to make a native window on" );
    }

    const GUCEF::CORE::CString pluginPath = GUCEF::CORE::GetEnv( GUIAPI_GL3PLUS == api ? GlPluginEnvironmentVariable : VulkanPluginEnvironmentVariable );
    if ( pluginPath.IsNULLOrEmpty() )
        return Skip( "the render system library is not built" );

    CGuiPassRig rig;
    GUCEF::CORE::CString failure;
    const GUCEF::CORE::CString language = GUIAPI_GL3PLUS == api ? "glsl" : "glslvk";
    if ( !rig.Setup( pluginPath, GUIAPI_GL3PLUS == api ? GlRenderSystemName : VulkanRenderSystemName, language, failure ) )
        return Skip( "the render system does not start here: " + failure );

    // the window
    ::Display* nativeDisplay = GUCEF_NULL;
    ::Window nativeWindow = 0;
    ::Window presentedWindow = 0;
    Ogre::NameValuePairList parameters;
    parameters[ "vsync" ] = "false";
    if ( GUIWINDOWKIND_NULL == windowKind )
    {
        parameters[ "windowType" ] = "null";
    }
    else
    {
        nativeDisplay = (::Display*) GUCEF::CORE::StringToPointer( standIn.GetProperty( "DISPLAY" ) );
        nativeWindow = (::Window) GUCEF::CORE::StringToUInt32( standIn.GetProperty( "WINDOW" ), 0 );
        if ( GUIAPI_GL3PLUS == api )
            parameters[ "parentWindowHandle" ] = Ogre::StringConverter::toString( (unsigned long) nativeWindow );
    }

    CGuiNativeHandles* handles = GUCEF_NULL;
    if ( GUIAPI_VULKAN == api && GUIWINDOWKIND_X11 == windowKind )
    {
        handles = new CGuiNativeHandles();
        handles->display = nativeDisplay;
        handles->window = nativeWindow;
        parameters[ "SDL2x11" ] = Ogre::StringConverter::toString( (unsigned long) handles );
    }
    Ogre::Window* window = rig.CreateWindow( "guipass", TargetWidth, TargetHeight, parameters, failure );
    if ( GUCEF_NULL != handles )
    {
        // the window must not read the struct again
        memset( handles, 0xAB, sizeof( CGuiNativeHandles ) );
        delete handles;
    }
    Check( "GUI1.1", GUCEF_NULL != window, "a window of " + GUCEF::CORE::CString( GUIAPI_GL3PLUS == api ? "GL3Plus" : "Vulkan" ) + " is made: " + failure );
    if ( GUCEF_NULL == window )
        return HelperExitFail;
    Fact( "window: " + rig.GetFixture().DescribeWindow( window ) );
    Fact( "colour texture of the window: renderWindowSpecific=" + GUCEF::CORE::CString( window->getTexture()->isRenderWindowSpecific() ? "yes" : "no" ) +
          " requiresTextureFlipping=" + GUCEF::CORE::CString( window->getTexture()->requiresTextureFlipping() ? "yes" : "no" ) );
    if ( GUIAPI_GL3PLUS == api )
    {
        window->getCustomAttribute( "WINDOW", &presentedWindow );
    }
    else
        presentedWindow = nativeWindow;

    Check( "GUI1.3", HasStencil( window ) && window->getTexture()->getWidth() == TargetWidth && window->getTexture()->getHeight() == TargetHeight,
           "the window has the size of the tests and a depth target with a stencil: " + rig.GetFixture().DescribeWindow( window ) );

    // the material: programs with the prefab root layout, blocks, textures, buffers; the provider and the workspace
    const bool started = rig.Start( window, failure );
    Check( "GUI1.2", started, "the GUI material is made (programs compile, blocks, textures and buffers): " + failure );
    if ( !started )
        return HelperExitFail;
    CGuiMaterial& material = rig.GetMaterial();
    Fact( "draw path of the render queue: " + GUCEF::CORE::UInt32ToString( material.GetDrawPath() ) + " (2 device indirect buffer, 1 emulated with base instance, 0 emulated without)" );

    const Ogre::ColourValue background( 0.0f, 0.0f, BackgroundBlue, 1.0f );
    Check( "GUI1.4", rig.SetWorkspaceKind( GUIWORKSPACEKIND_LOAD, background, failure ), "the workspace with two clear passes and the GUI pass is made: " + failure );
    const bool sharedDepth = rig.PassesShareDepthStencil();
    if ( GUIWINDOWKIND_X11 == windowKind )
        Check( "GUI1.7", sharedDepth, "the clear passes and the GUI pass render into the same depth and stencil texture" );
    else
        Fact( "the clear passes and the GUI pass of a window without a native surface render into " + GUCEF::CORE::CString( sharedDepth ? "the same" : "different" ) + " depth and stencil textures" );

    // orientation: a quad in the top left quarter, found where it lands; then a scissor rectangle the same way
    {
        const SGuiDrawCommand quad[ 1 ] = { MakeQuad( 0, 0, 128, 64, 255, 0, 0 ) };
        static const SExpectedPixel nothing[ 1 ] = { PX_BG( 255, 127 ) };
        bool found = false;
        bool flipProjection = false;
        for ( int attempt=0; attempt<2 && !found; ++attempt )
        {
            flipProjection = 1 == attempt;
            material.SetOrientation( flipProjection, false );
            GUCEF::CORE::CString detail;
            RunScenario( rig, quad, 1, nothing, 1, detail );
            found = ProbeLit( rig, 10, 10, 1.0f, 0.0f, 0.0f ) && ProbeLit( rig, 10, 117, 0.0f, 0.0f, BackgroundBlue ) &&
                    ProbeLit( rig, 200, 10, 0.0f, 0.0f, BackgroundBlue );
        }
        Fact( "projection: pixel rows with the origin at the top left need flipProjectionY=" + GUCEF::CORE::CString( flipProjection ? "true" : "false" ) );
        Check( "GUI2.1", found, "a quad in the top left quarter of the target lands in the top left quarter of the image" );

        const SGuiDrawCommand scissored[ 1 ] = { WithScissor( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), 0, 0, 128, 64 ) };
        bool scissorFound = false;
        bool flipScissor = false;
        for ( int attempt=0; attempt<2 && !scissorFound; ++attempt )
        {
            flipScissor = 1 == attempt;
            material.SetOrientation( flipProjection, flipScissor );
            GUCEF::CORE::CString detail;
            RunScenario( rig, scissored, 1, nothing, 1, detail );
            scissorFound = ProbeLit( rig, 10, 10, 0.0f, 1.0f, 0.0f ) && ProbeLit( rig, 10, 117, 0.0f, 0.0f, BackgroundBlue ) &&
                           ProbeLit( rig, 200, 10, 0.0f, 0.0f, BackgroundBlue );
        }
        Fact( "scissor: rectangles with the origin at the top left need flipScissorY=" + GUCEF::CORE::CString( flipScissor ? "true" : "false" ) );
        Check( "GUI2.2", scissorFound, "a scissor rectangle in the top left quarter of the target limits the draw to the top left quarter of the image" );
        material.SetOrientation( flipProjection, flipScissor );

        // the window as the X server shows it: the same quad in the same place
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        if ( GUIWINDOWKIND_X11 == windowKind )
        {
            GUCEF::CORE::CString detail;
            RunScenario( rig, quad, 1, nothing, 1, detail );
            standIn.PumpEvents();
            GUCEF::UInt32 top = 0, bottom = 0;
            const bool readTop = standIn.ReadPixel( presentedWindow, 10, 10, top );
            const bool readBottom = standIn.ReadPixel( presentedWindow, 10, 117, bottom );
            Check( "GUI2.3", readTop && readBottom && IsRgbNear( top, 255, 0, 0 ) && IsRgbNear( bottom, 0, 0, 128 ),
                   "the presented window shows the quad at the top, as the readback does: top 0x" + GUCEF::CORE::UInt32ToString( top ) +
                   " bottom 0x" + GUCEF::CORE::UInt32ToString( bottom ) + " (decimal)" );
        }
        #endif
    }

    // two draws with two scissors in one pass, and a third with the whole target again
    {
        const SGuiDrawCommand commands[ 3 ] = {
            WithScissor( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), 16, 16, 96, 48 ),
            WithScissor( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), 144, 64, 96, 48 ),
            MakeQuad( 224, 0, 256, 32, 255, 255, 255 ) };
        static const SExpectedPixel expected[] = {
            PX_RGB( 60, 40, 1, 0, 0 ), PX_RGB( 16, 40, 1, 0, 0 ), PX_RGB( 111, 40, 1, 0, 0 ), PX_RGB( 60, 16, 1, 0, 0 ), PX_RGB( 60, 63, 1, 0, 0 ),
            PX_BG( 15, 40 ), PX_BG( 112, 40 ), PX_BG( 60, 15 ), PX_BG( 60, 64 ), PX_BG( 30, 100 ),
            PX_RGB( 190, 90, 0, 1, 0 ), PX_RGB( 144, 90, 0, 1, 0 ), PX_RGB( 239, 90, 0, 1, 0 ), PX_RGB( 190, 64, 0, 1, 0 ), PX_RGB( 190, 111, 0, 1, 0 ),
            PX_BG( 143, 90 ), PX_BG( 240, 90 ), PX_BG( 190, 63 ), PX_BG( 190, 112 ),
            PX_RGB( 240, 10, 1, 1, 1 ), PX_RGB( 255, 0, 1, 1, 1 ), PX_RGB( 224, 31, 1, 1, 1 ), PX_BG( 240, 40 ), PX_BG( 223, 10 ) };

        const GUCEF::UInt32 psosBefore = material.GetNumPipelineStateObjects();
        const GUCEF::UInt32 changesBefore = material.GetScissorChangeCount();
        const GUCEF::UInt32 framesBefore = rig.GetGuiPassExecuteCount();
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, commands, 3, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        Check( "GUI3.1", passed, "red in the first scissor, green in the second, white in the corner outside both with the whole target as scissor, the background kept" +
               ( passed ? GUCEF::CORE::CString() : detail ) );
        Check( "GUI3.2", material.GetScissorChangeCount() - changesBefore == 3 * FramesPerScenario && rig.GetGuiPassExecuteCount() - framesBefore == FramesPerScenario,
               "each of the three draws begins the render pass descriptor again: " + GUCEF::CORE::UInt32ToString( material.GetScissorChangeCount() - changesBefore ) + " scissor changes in " +
               GUCEF::CORE::UInt32ToString( rig.GetGuiPassExecuteCount() - framesBefore ) + " frames" );
        Check( "GUI3.3", material.GetNumPipelineStateObjects() - psosBefore <= 1, "the three draws use at most one new pipeline state object: " +
               GUCEF::CORE::UInt32ToString( material.GetNumPipelineStateObjects() - psosBefore ) + " made" );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        if ( GUIWINDOWKIND_X11 == windowKind )
        {
            standIn.PumpEvents();
            GUCEF::UInt32 red = 0, green = 0, white = 0, outside = 0;
            const bool read = standIn.ReadPixel( presentedWindow, 60, 40, red ) && standIn.ReadPixel( presentedWindow, 190, 90, green ) &&
                              standIn.ReadPixel( presentedWindow, 240, 10, white ) && standIn.ReadPixel( presentedWindow, 15, 40, outside );
            Check( "GUI3.4", read && IsRgbNear( red, 255, 0, 0 ) && IsRgbNear( green, 0, 255, 0 ) && IsRgbNear( white, 255, 255, 255 ) && IsRgbNear( outside, 0, 0, 128 ),
                   "the presented window shows the same: red 0x" + GUCEF::CORE::UInt32ToString( red ) + " green 0x" + GUCEF::CORE::UInt32ToString( green ) +
                   " white 0x" + GUCEF::CORE::UInt32ToString( white ) + " outside 0x" + GUCEF::CORE::UInt32ToString( outside ) + " (decimal)" );
        }
        #endif
    }

    // stencil: a write masks later draws
    {
        const SGuiDrawCommand commands[ 3 ] = {
            WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ),
            WithStencil( MakeQuad( 0, 0, 256, 128, 255, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 1, true ),
            WithStencil( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), GUISTENCILMODE_NOTEQUAL_REF, 1, true ) };
        static const SExpectedPixel expected[] = {
            PX_RGB( 128, 64, 1, 1, 0 ), PX_RGB( 96, 32, 1, 1, 0 ), PX_RGB( 159, 95, 1, 1, 0 ), PX_RGB( 100, 90, 1, 1, 0 ),
            PX_RGB( 95, 64, 1, 0, 0 ), PX_RGB( 160, 64, 1, 0, 0 ), PX_RGB( 128, 31, 1, 0, 0 ), PX_RGB( 128, 96, 1, 0, 0 ), PX_RGB( 10, 10, 1, 0, 0 ), PX_RGB( 250, 120, 1, 0, 0 ) };
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, commands, 3, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        Check( "GUI4.1", passed, "a stencil write without colour masks the draws after it: yellow inside the mask, red outside it" + ( passed ? GUCEF::CORE::CString() : detail ) );
        Check( "GUI4.2", material.GetNumPipelineStateObjects() >= 2, "the stencil modes and the colour write mask make pipeline state objects of their own: " +
               GUCEF::CORE::UInt32ToString( material.GetNumPipelineStateObjects() ) + " in total" );
    }

    // stencil: the mask survives the scissor changes
    {
        const SGuiDrawCommand commands[ 3 ] = {
            WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ),
            WithScissor( WithStencil( MakeQuad( 0, 0, 256, 128, 255, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 1, true ), 0, 0, 128, 128 ),
            WithScissor( WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 255 ), GUISTENCILMODE_EQUAL_REF, 1, true ), 128, 0, 128, 128 ) };
        static const SExpectedPixel expected[] = {
            PX_RGB( 110, 64, 1, 1, 0 ), PX_RGB( 127, 64, 1, 1, 0 ), PX_RGB( 96, 32, 1, 1, 0 ),
            PX_RGB( 128, 64, 0, 1, 1 ), PX_RGB( 140, 64, 0, 1, 1 ), PX_RGB( 159, 95, 0, 1, 1 ),
            PX_BG( 50, 64 ), PX_BG( 200, 64 ), PX_BG( 110, 20 ), PX_BG( 110, 100 ), PX_BG( 140, 20 ) };
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, commands, 3, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        Check( "GUI4.3", passed, "the stencil mask is kept when the render pass descriptor is begun again for a scissor: yellow left of x=128, cyan right of it, only inside the mask" + ( passed ? GUCEF::CORE::CString() : detail ) );
    }

    // stencil: the clear pass leaves 0 where the earlier scenarios wrote 1, and the first clear pass leaves nothing else
    {
        const SGuiDrawCommand commands[ 2 ] = {
            WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 0, true ),
            WithStencil( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), GUISTENCILMODE_EQUAL_REF, 5, true ) };
        static const SExpectedPixel expected[] = {
            PX_RGB( 10, 10, 0, 1, 0 ), PX_RGB( 128, 64, 0, 1, 0 ), PX_RGB( 250, 120, 0, 1, 0 ), PX_RGB( 96, 32, 0, 1, 0 ), PX_RGB( 159, 95, 0, 1, 0 ) };
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, commands, 2, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        if ( !sharedDepth )
            Fact( "stencil clear pass before the GUI pass: " + GUCEF::CORE::CString( passed ? "clears the stencil of the GUI pass although the textures differ" : "does not reach the stencil of the GUI pass (different textures)" ) );
        else
        Check( "GUI4.4", passed, "the stencil is 0 at the start of the GUI pass (the stencil-only clear after a clear to 5, and after frames that wrote 1) and a test against 5 passes nowhere" + ( passed ? GUCEF::CORE::CString() : detail ) );
    }

    // blend modes and a texture
    {
        const SGuiDrawCommand commands[ 2 ] = {
            MakeQuad( 16, 16, 112, 112, 128, 128, 128, 128 ),
            MakeQuad( 144, 16, 240, 112, 255, 255, 255, 128 ) };
        SGuiDrawCommand blended[ 2 ] = { commands[ 0 ], commands[ 1 ] };
        blended[ 1 ].blendMode = GUIBLENDMODE_STRAIGHT;
        static const SExpectedPixel expected[] = { PX_BG( 8, 8 ), PX_BG( 128, 64 ), PX_BG( 248, 120 ) };
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, blended, 2, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        Ogre::ColourValue premultiplied, straight;
        const bool read = rig.GetPixel( 60, 60, premultiplied ) && rig.GetPixel( 190, 60, straight );
        Fact( "blend of half transparent white over the background: premultiplied " + ColourText( premultiplied ) + ", straight " + ColourText( straight ) );
        const bool equal = read && fabsf( premultiplied.r - straight.r ) < 0.02f && fabsf( premultiplied.g - straight.g ) < 0.02f && fabsf( premultiplied.b - straight.b ) < 0.02f;
        Check( "GUI5.1", passed && equal && premultiplied.r > 0.3f && premultiplied.r < 0.8f && premultiplied.b > premultiplied.r,
               "half transparent white (premultiplied 128,128,128,128 and straight 255,255,255,128) gives the same colour, between the background and white" + ( passed ? GUCEF::CORE::CString() : detail ) );
    }
    {
        SGuiDrawCommand texture[ 1 ] = { MakeQuad( 32, 16, 224, 112, 255, 255, 255 ) };
        texture[ 0 ].textureIndex = 1;
        static const SExpectedPixel expected[] = {
            PX_RGB( 64, 40, 1, 0, 0 ), PX_RGB( 190, 40, 0, 1, 0 ), PX_RGB( 64, 90, 0, 0, 1 ), PX_RGB( 190, 90, 1, 1, 0 ),
            PX_BG( 31, 64 ), PX_BG( 224, 64 ), PX_BG( 128, 15 ), PX_BG( 128, 112 ) };
        GUCEF::CORE::CString detail;
        const bool passed = RunScenario( rig, texture, 1, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
        Check( "GUI5.2", passed, "a texture of 2x2 texels (red, green / blue, yellow; point sampling) shows with the first row on top" + ( passed ? GUCEF::CORE::CString() : detail ) );
    }

    // the facts about state that is not put back
    {
        material.SetRestoreStencilState( false );
        const SGuiDrawCommand mask[ 3 ] = {
            WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ),
            WithStencil( MakeQuad( 0, 0, 256, 128, 255, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 1, true ),
            WithStencil( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), GUISTENCILMODE_NOTEQUAL_REF, 1, true ) };
        static const SExpectedPixel nothing[ 1 ] = { PX_RGB( 255, 127, 1, 0, 0 ) };
        GUCEF::CORE::CString detail;
        RunScenario( rig, mask, 3, nothing, 1, detail );
        const SGuiDrawCommand clearCheck[ 1 ] = { WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 0, true ) };
        // the frame draws the stencil state of the last draw of the frame before it ( mask 0, refused writes ): does the stencil clear of this frame still clear the mask?
        rig.SetCommands( clearCheck, 1 );
        const bool rendered = rig.RenderFrame();
        Ogre::ColourValue insideMask, outsideMask;
        const bool read = rig.GetPixel( 128, 64, insideMask ) && rig.GetPixel( 10, 10, outsideMask );
        Fact( "stencil state of the last draw left in the render system (write mask 0): the stencil clear of the next frame " +
              GUCEF::CORE::CString( rendered && read && IsColour( insideMask, 0, 1, 0 ) ? "still clears the mask" : "does not clear the mask" ) +
              " (inside the old mask " + ColourText( insideMask ) + ", outside " + ColourText( outsideMask ) + ")" +
              ( sharedDepth ? GUCEF::CORE::CString() : GUCEF::CORE::CString( "; the passes of this window do not share a stencil texture" ) ) );
        material.SetRestoreStencilState( true );
        // one frame that restores it
        RunScenario( rig, clearCheck, 1, nothing, 1, detail );
    }

    // a Clear load action clears again each time the render pass descriptor is begun again
    {
        GUCEF::CORE::CString workspaceFailure;
        const bool made = rig.SetWorkspaceKind( GUIWORKSPACEKIND_CLEAR, Ogre::ColourValue( 0.5f, 0.5f, 0.0f, 1.0f ), workspaceFailure );
        Check( "GUI6.1", made, "a workspace with the GUI pass alone and Clear for its load actions is made: " + workspaceFailure );
        if ( made )
        {
            const SGuiDrawCommand commands[ 3 ] = {
                WithScissor( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), 16, 16, 96, 48 ),
                WithScissor( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), 144, 64, 96, 48 ),
                MakeQuad( 224, 0, 256, 32, 255, 255, 255 ) };
            static const SExpectedPixel expected[] = {
                PX_RGB( 60, 40, 0.5f, 0.5f, 0 ), PX_RGB( 190, 90, 0.5f, 0.5f, 0 ), PX_RGB( 128, 64, 0.5f, 0.5f, 0 ), PX_RGB( 240, 10, 1, 1, 1 ) };
            GUCEF::CORE::CString detail;
            const bool passed = RunScenario( rig, commands, 3, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), detail );
            Check( "GUI6.2", passed, "every begin of the render pass descriptor clears the whole target again: only the last draw is left" + ( passed ? GUCEF::CORE::CString() : detail ) );

            // the stencil of the frame before is cleared by the Clear load action of the pass
            const SGuiDrawCommand maskFrame[ 1 ] = { WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ) };
            static const SExpectedPixel nothing[ 1 ] = { PX_RGB( 255, 127, 0.5f, 0.5f, 0 ) };
            GUCEF::CORE::CString maskDetail;
            RunScenario( rig, maskFrame, 1, nothing, 1, maskDetail );
            const SGuiDrawCommand testFrame[ 1 ] = { WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 0, true ) };
            static const SExpectedPixel everywhere[] = { PX_RGB( 128, 64, 0, 1, 0 ), PX_RGB( 96, 32, 0, 1, 0 ), PX_RGB( 159, 95, 0, 1, 0 ), PX_RGB( 10, 10, 0, 1, 0 ) };
            GUCEF::CORE::CString clearDetail;
            const bool cleared = RunScenario( rig, testFrame, 1, everywhere, sizeof( everywhere ) / sizeof( everywhere[ 0 ] ), clearDetail );
            Check( "GUI6.3", cleared, "the Clear load action of the stencil of the GUI pass clears the mask that the frame before wrote" + ( cleared ? GUCEF::CORE::CString() : clearDetail ) );
        }
    }

    // the same mask and test frames with a workspace of one clear pass
    {
        GUCEF::CORE::CString workspaceFailure;
        const bool made = rig.SetWorkspaceKind( GUIWORKSPACEKIND_LOAD_ONE_CLEAR, background, workspaceFailure );
        Check( "GUI4.5", made, "a workspace with one clear pass (colour, depth, stencil 0) and the GUI pass is made: " + workspaceFailure );
        if ( made )
        {
            const SGuiDrawCommand maskFrame[ 1 ] = { WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ) };
            static const SExpectedPixel nothing[ 1 ] = { PX_BG( 255, 127 ) };
            GUCEF::CORE::CString maskDetail;
            RunScenario( rig, maskFrame, 1, nothing, 1, maskDetail );
            const SGuiDrawCommand testFrame[ 1 ] = { WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 0, true ) };
            static const SExpectedPixel everywhere[] = { PX_RGB( 128, 64, 0, 1, 0 ), PX_RGB( 96, 32, 0, 1, 0 ), PX_RGB( 159, 95, 0, 1, 0 ), PX_RGB( 10, 10, 0, 1, 0 ) };
            GUCEF::CORE::CString clearDetail;
            const bool cleared = RunScenario( rig, testFrame, 1, everywhere, sizeof( everywhere ) / sizeof( everywhere[ 0 ] ), clearDetail );
            if ( !sharedDepth )
                Fact( "one clear pass before the GUI pass: " + GUCEF::CORE::CString( cleared ? "clears the stencil of the GUI pass although the textures differ" : "does not reach the stencil of the GUI pass (different textures)" ) );
            else
            Check( "GUI4.6", cleared, "one clear pass for colour, depth and stencil clears the mask that the frame before wrote" + ( cleared ? GUCEF::CORE::CString() : clearDetail ) );
        }
    }

    // the stencil cleared by the load action of the GUI pass itself, colour and depth loaded
    {
        GUCEF::CORE::CString workspaceFailure;
        const bool made = rig.SetWorkspaceKind( GUIWORKSPACEKIND_LOAD_STENCIL_CLEAR, background, workspaceFailure );
        Check( "GUI4.7", made, "a workspace with a clear pass for colour and depth, and a GUI pass that loads colour and depth and clears the stencil, is made: " + workspaceFailure );
        if ( made )
        {
            const SGuiDrawCommand maskFrame[ 1 ] = { WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ) };
            static const SExpectedPixel nothing[ 1 ] = { PX_BG( 255, 127 ) };
            GUCEF::CORE::CString maskDetail;
            RunScenario( rig, maskFrame, 1, nothing, 1, maskDetail );
            const SGuiDrawCommand testFrame[ 3 ] = {
                WithStencil( MakeQuad( 0, 0, 256, 128, 0, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 0, true ),
                WithScissor( WithStencil( MakeQuad( 0, 0, 256, 128, 255, 0, 0 ), GUISTENCILMODE_EQUAL_REF, 5, true ), 32, 32, 64, 64 ),
                WithStencil( MakeQuad( 224, 0, 256, 32, 255, 255, 255 ), GUISTENCILMODE_EQUAL_REF, 0, true ) };
            static const SExpectedPixel expected[] = {
                PX_RGB( 128, 64, 0, 1, 0 ), PX_RGB( 96, 32, 0, 1, 0 ), PX_RGB( 159, 95, 0, 1, 0 ), PX_RGB( 10, 10, 0, 1, 0 ),
                PX_RGB( 50, 50, 0, 1, 0 ), PX_RGB( 240, 10, 1, 1, 1 ) };
            GUCEF::CORE::CString testDetail;
            const bool passed = RunScenario( rig, testFrame, 3, expected, sizeof( expected ) / sizeof( expected[ 0 ] ), testDetail );
            Check( "GUI4.8", passed, "the stencil clear of the load actions of the GUI pass clears the mask of the frame before and nothing else, colour kept, also with a scissor change in the frame" + ( passed ? GUCEF::CORE::CString() : testDetail ) );

            // a mask written in the frame does not survive the begin again of a descriptor that clears the stencil
            const SGuiDrawCommand wiped[ 2 ] = {
                WithStencil( MakeQuad( 96, 32, 160, 96, 255, 255, 255 ), GUISTENCILMODE_WRITE_REF, 1, false ),
                WithScissor( WithStencil( MakeQuad( 0, 0, 256, 128, 255, 255, 0 ), GUISTENCILMODE_EQUAL_REF, 1, true ), 0, 0, 128, 128 ) };
            static const SExpectedPixel nothingDrawn[] = { PX_BG( 110, 64 ), PX_BG( 127, 64 ), PX_BG( 50, 50 ) };
            GUCEF::CORE::CString wipedDetail;
            const bool wipedMask = RunScenario( rig, wiped, 2, nothingDrawn, sizeof( nothingDrawn ) / sizeof( nothingDrawn[ 0 ] ), wipedDetail );
            Check( "GUI4.9", wipedMask, "a stencil mask written in the frame is cleared by the next begin of a descriptor with a Clear stencil load action, so the stencil must not be cleared by the GUI pass when the pass changes the scissor" + ( wipedMask ? GUCEF::CORE::CString() : wipedDetail ) );
        }
    }

    CheckProgramWithoutVersionMacro( rig, language );

    // shut down in the order of the window backend: the render window goes before the Root, the native window stays
    rig.Shutdown();
    if ( GUIWINDOWKIND_X11 == windowKind )
    {
        standIn.PumpEvents();
        Check( "GUI1.5", standIn.WindowExists( nativeWindow ), "the native window outlives the Root" );
    }
    else
        Check( "GUI1.5", true, "no native window in this case" );
    return 0 == g_failedChecks ? HelperExitPass : HelperExitFail;

    #else
    return Skip( "the GUI pass cases run on Linux only" );
    #endif
}

/*-------------------------------------------------------------------------*/

int
RunGuiPassHelper( const GUCEF::CORE::CString& mode )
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
        if ( "gl-glx" == name )
            result = RunGuiCase( GUIAPI_GL3PLUS, GUIWINDOWKIND_X11 );
        else
        if ( "vk-xcb" == name )
            result = RunGuiCase( GUIAPI_VULKAN, GUIWINDOWKIND_X11 );
        else
        if ( "vk-null" == name )
            result = RunGuiCase( GUIAPI_VULKAN, GUIWINDOWKIND_NULL );
        else
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Unknown GUI pass helper: " << mode );
            result = Skip( "no such GUI pass helper: " + mode );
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

/** Runs a helper and reads its log. Returns false when the helper could not run or did not end in time */
static bool
RunGuiPassHelperProcess( const GUCEF::CORE::CString& name                           ,
                         const GUCEF::CORE::CProcess::TStringMap& extraEnvironment  ,
                         GUCEF::Int32& exitCode                                     ,
                         GUCEF::CORE::CString& log                                  ,
                         GUCEF::CORE::CString& output                               )
{GUCEF_TRACE;

    const GUCEF::CORE::CString exePath = GetTestAppPath();
    const GUCEF::CORE::CString workDir = GetTestWorkDir( "G_" + name );
    const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );

    GUCEF::CORE::CProcess::TStringMap environment = extraEnvironment;
    environment[ HelperEnvironmentVariable ] = HelperPrefix + name;
    environment[ HelperLogEnvironmentVariable ] = logPath;
    environment[ GlPluginEnvironmentVariable ] = FindBuiltPlugin( "OgreNextRenderSystem_GL3Plus" );
    environment[ VulkanPluginEnvironmentVariable ] = FindBuiltPlugin( "OgreNextRenderSystem_Vulkan" );
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";

    const bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 240000 );
    log = ReadTextFile( logPath );
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "GUI pass helper " << name << ": exit code " << exitCode << ", log:\n" << log << "\noutput: " << output );
    RemoveTestWorkDir( "G_" + name );
    return ran;
}

/*-------------------------------------------------------------------------*/

/**
 *  Asserts what every case asserts of its helper: it ran, it ended with a pass, and the checks that are named passed.
 *  When the helper skipped itself, 'skipReason' tells why and nothing else is asserted.
 */
static void
AssertGuiHelperChecks( const char* caseName               ,
                       bool ran                           ,
                       GUCEF::Int32 exitCode              ,
                       const GUCEF::CORE::CString& log    ,
                       const char* const* checkIds        ,
                       GUCEF::CORE::CString& skipReason   )
{GUCEF_TRACE;

    GUCEF_TESTFW_ASSERT_TRUE( ran );
    if ( !ran )
        return;

    if ( HelperExitSkip == exitCode )
    {
        skipReason = GetSkipReason( log );
        if ( skipReason.IsNULLOrEmpty() )
            skipReason = "the helper skipped the case";
        return;
    }

    GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );
    for ( size_t i=0; GUCEF_NULL != checkIds[ i ]; ++i )
    {
        const bool passed = HasPassedCheck( log, checkIds[ i ] );
        if ( !passed )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, caseName << ": check " << checkIds[ i ] << " did not pass" );
        }
        GUCEF_TESTFW_ASSERT_TRUE( passed );
    }
}

/*-------------------------------------------------------------------------*/

void
PerformGuiPassTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.GuiPass" );

    const GUCEF::CORE::CString noRendering = WhyNoRendering();
    const GUCEF::CORE::CString noX11 = WhyNoX11Windows();
    const GUCEF::CORE::CString lavapipe = FindLavapipeDriver();
    const GUCEF::CORE::CString glPlugin = FindBuiltPlugin( "OgreNextRenderSystem_GL3Plus" );
    const GUCEF::CORE::CString vulkanPlugin = FindBuiltPlugin( "OgreNextRenderSystem_Vulkan" );
    const GUCEF::CORE::CString exePath = GetTestAppPath();

    static const char* const checks[] = { "GUI1.1", "GUI1.2", "GUI1.3", "GUI1.4", "GUI1.5", "GUI1.6", "GUI2.1", "GUI2.2",
                                          "GUI3.1", "GUI3.2", "GUI3.3", "GUI4.1", "GUI4.2", "GUI4.3", "GUI4.5", "GUI4.7", "GUI4.8", "GUI4.9",
                                          "GUI5.1", "GUI5.2", "GUI6.1", "GUI6.2", "GUI6.3", GUCEF_NULL };
    static const char* const x11Checks[] = { "GUI1.1", "GUI1.2", "GUI1.3", "GUI1.4", "GUI1.5", "GUI1.6", "GUI1.7", "GUI2.1", "GUI2.2", "GUI2.3",
                                             "GUI3.1", "GUI3.2", "GUI3.3", "GUI3.4", "GUI4.1", "GUI4.2", "GUI4.3", "GUI4.4", "GUI4.5", "GUI4.6", "GUI4.7", "GUI4.8", "GUI4.9",
                                             "GUI5.1", "GUI5.2", "GUI6.1", "GUI6.2", "GUI6.3", GUCEF_NULL };

    GUCEF_TESTFW_TESTCASE( "GL: GL3Plus draws a custom compositor pass of low-level programs and pipeline state objects with two scissors by beginning the render pass descriptor again, a stencil mask that survives it, blend modes, a texture, a Clear load action that clears again, and the pixels are read back" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( glPlugin.IsNULLOrEmpty(), "the GL3Plus render system library is not built" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            // the GL client software renders: the result does not depend on the video card of the machine
            environment[ "LIBGL_ALWAYS_SOFTWARE" ] = "1";
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunGuiPassHelperProcess( "gl-glx", environment, exitCode, log, output );
            AssertGuiHelperChecks( "GL", ran, exitCode, log, x11Checks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK1: Vulkan on a native X window draws the same custom compositor pass with the same results, on the lavapipe software driver" )
        GUCEF_TESTFW_SKIP_IF( !noX11.IsNULLOrEmpty(), noX11.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "VK_DRIVER_FILES" ] = lavapipe;
            environment[ "VK_ICD_FILENAMES" ] = lavapipe;
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunGuiPassHelperProcess( "vk-xcb", environment, exitCode, log, output );
            AssertGuiHelperChecks( "VK1", ran, exitCode, log, x11Checks, skipReason );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_SKIP_IF( !skipReason.IsNULLOrEmpty(), skipReason.C_String() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "VK2: Vulkan on a null window draws the same custom compositor pass with the same results, without a display" )
        GUCEF_TESTFW_SKIP_IF( !noRendering.IsNULLOrEmpty(), noRendering.C_String() );
        GUCEF_TESTFW_SKIP_IF( vulkanPlugin.IsNULLOrEmpty(), "the Vulkan render system library is not built" );
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        GUCEF::CORE::CString skipReason;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "VK_DRIVER_FILES" ] = lavapipe;
            environment[ "VK_ICD_FILENAMES" ] = lavapipe;
            environment[ "DISPLAY" ] = "";
            environment[ "WAYLAND_DISPLAY" ] = "";
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString log, output;
            const bool ran = RunGuiPassHelperProcess( "vk-null", environment, exitCode, log, output );
            AssertGuiHelperChecks( "VK2", ran, exitCode, log, checks, skipReason );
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
