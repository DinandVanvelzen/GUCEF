/*
 *  guidriverOgre_TestApp: Test application for the window backend Ogre (guidriverOgre)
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

#include <string.h>
#include <algorithm>

#include <Ogre.h>
#include <OgreCodec.h>
#include <OgreRenderWindow.h>
#include <OgreRenderTargetListener.h>
#include <OgreWorkQueue.h>

#if ( defined( __linux__ ) )
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#endif

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H
#include "guidriverOgre_CIOgreWindowOverlay.h"
#define GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#include "TestForeignEglContext.h"
#include "TestOgreSupport.h"
#include "TestOgreWindow.h"
#include "TestOgreWorkQueueWindow.h"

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

typedef GUCEF::vector< CORE::CString > TStepVector;

/** Writes down the steps of a frame as the application, a GUI context and an overlay see them */
class CFrameRecorder : public Ogre::FrameListener                ,
                       public Ogre::RenderTargetListener         ,
                       public CORE::CObserver                    ,
                       public GUIDRIVEROGRE::CIOgreWindowOverlay
{
    public:

    explicit CFrameRecorder( Int32 order ) : m_order( order ), steps() {}
    virtual ~CFrameRecorder() { UnsubscribeAllFromObserver(); }

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { steps.push_back( "frameStarted" ); return true; }
    virtual bool frameRenderingQueued( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { steps.push_back( "frameRenderingQueued" ); return true; }
    virtual bool frameEnded( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { steps.push_back( "frameEnded" ); return true; }
    virtual void preViewportUpdate( const Ogre::RenderTargetViewportEvent& evt ) GUCEF_VIRTUAL_OVERRIDE { steps.push_back( "viewport" ); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUI::CWindowContext::WindowContextRedrawEvent == eventId )
            steps.push_back( "redraw" );
        else
        if ( GUI::CWindowContext::WindowContextSizeEvent == eventId )
            steps.push_back( "size" );
        else
        if ( GUI::CWindowContext::WindowContextCloseRequestEvent == eventId )
            steps.push_back( "closeRequest" );
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CFrameRecorder";
        return classTypeName;
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_order; }

    virtual void RenderOverlay( Ogre::RenderSystem& renderSystem, Ogre::Viewport& viewport, Ogre::SceneManager* sceneManager, bool isCapture ) GUCEF_VIRTUAL_OVERRIDE
    {
        steps.push_back( CORE::CString( isCapture ? "capture" : "overlay" ) + CORE::Int32ToString( m_order ) );
        if ( GUCEF_NULL != sceneManager )
            steps.push_back( "sceneManager" );
    }

    CORE::CString Joined( void ) const
    {
        CORE::CString text;
        for ( size_t i=0; i<steps.size(); ++i )
            text += ( 0 == i ? "" : "," ) + steps[ i ];
        return text;
    }

    Int32 m_order;
    TStepVector steps;
};

/*-------------------------------------------------------------------------*/

/** Draws quads with the GUI material of guidriverOgre, optionally textured */
class CQuadOverlay : public GUIDRIVEROGRE::CIOgreWindowOverlay
{
    public:

    CQuadOverlay( GUIDRIVEROGRE::COgreGuiMaterial::TBlendMode blendMode, Int32 order )
        : m_material( blendMode ), m_order( order ), m_batch(), m_texture(), m_drawn( 0 ) {}

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_order; }

    virtual void RenderOverlay( Ogre::RenderSystem& renderSystem, Ogre::Viewport& viewport, Ogre::SceneManager* sceneManager, bool isCapture ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Ogre::Matrix4 projection = GUIDRIVEROGRE::COgreGuiMaterial::MakeProjection( 0.0f, 0.0f, 1.0f, 1.0f,
            (UInt32) viewport.getActualWidth(), (UInt32) viewport.getActualHeight(), viewport.getTarget()->requiresTextureFlipping() );
        m_material.BeginDrawing( renderSystem, projection );
        m_material.SetTexture( renderSystem, m_texture );
        m_material.Render( renderSystem, m_batch.GetOperation() );
        ++m_drawn;
    }

    GUIDRIVEROGRE::COgreGuiMaterial m_material;
    Int32 m_order;
    CTestQuadBatch m_batch;
    Ogre::TexturePtr m_texture;
    UInt32 m_drawn;
};

/*-------------------------------------------------------------------------*/

/**
 *  Draws a quad, then makes the vertex buffers of a second quad and a texture for it, then draws that: in the middle of
 *  drawing, as a GUI that makes its geometry and its font textures while it draws does (RmlUi)
 */
class CMidFrameUploadOverlay : public GUIDRIVEROGRE::CIOgreWindowOverlay
{
    public:

    CMidFrameUploadOverlay( void )
        : m_material( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED ), m_first(), m_later(), m_texture(), m_frames( 0 ) {}

    virtual ~CMidFrameUploadOverlay()
    {
        for ( UInt32 i=0; i<(UInt32)m_later.size(); ++i )
            delete m_later[ i ];
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }

    virtual void RenderOverlay( Ogre::RenderSystem& renderSystem, Ogre::Viewport& viewport, Ogre::SceneManager* sceneManager, bool isCapture ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Ogre::Matrix4 projection = GUIDRIVEROGRE::COgreGuiMaterial::MakeProjection( 0.0f, 0.0f, 1.0f, 1.0f,
            (UInt32) viewport.getActualWidth(), (UInt32) viewport.getActualHeight(), viewport.getTarget()->requiresTextureFlipping() );
        m_material.BeginDrawing( renderSystem, projection );
        m_material.SetTexture( renderSystem, Ogre::TexturePtr() );
        m_material.Render( renderSystem, m_first.GetOperation() );

        // new geometry and a new texture of this frame, uploaded between the draws
        CTestQuadBatch* later = new CTestQuadBatch();
        later->AddQuad( 200.0f, 100.0f, 40.0f, 40.0f, 255, 255, 255, 255 );
        later->Build();
        m_later.push_back( later );
        if ( !m_texture )
            m_texture = MakeSolidTexture( "OgreTest/MidFrame", 4, 4, 255, 0, 255, 255 );

        m_material.SetTexture( renderSystem, m_texture );
        m_material.Render( renderSystem, later->GetOperation() );
        ++m_frames;
    }

    GUIDRIVEROGRE::COgreGuiMaterial m_material;
    CTestQuadBatch m_first;
    GUCEF::vector< CTestQuadBatch* > m_later;
    Ogre::TexturePtr m_texture;
    UInt32 m_frames;
};

/*-------------------------------------------------------------------------*/

/** The image codec of the test: "OGW1" and the four bytes of a colour become a 4 x 4 RGBA picture of that colour */
class CTestTextureCodec : public IMAGE::CIImageCodec
{
    public:

    CTestTextureCodec( void ) : IMAGE::CIImageCodec() {}
    virtual ~CTestTextureCodec() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Encode( const IMAGE::CImage& inputImage, CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput, CORE::CValueList& metaData ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Encode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Decode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_CODEC_CAPABILITY_DECODE; }
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ogwtex"; }
    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ImageCodec"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CTestTextureCodec(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CTestTextureCodec";
        return classTypeName;
    }

    virtual bool Decode( CORE::CIOAccess& encodedInput, IMAGE::CImage& outputImage ) GUCEF_VIRTUAL_OVERRIDE
    {
        char header[ 8 ];
        if ( 8 != encodedInput.Read( header, 1, 8 ) || 0 != memcmp( header, "OGW1", 4 ) )
            return false;
        UInt8 pixels[ 4 * 4 * 4 ];
        for ( UInt32 i=0; i<16; ++i )
            memcpy( pixels + i*4, header + 4, 4 );
        outputImage.Assign( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( pixels, 4, 4, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) ) );
        return true;
    }
};

typedef CORE::CTSharedPtr< CTestTextureCodec, MT::CMutex > TTestTextureCodecPtr;

/*-------------------------------------------------------------------------*/

struct SFrameCountAbove
{
    const GUIDRIVEROGRE::COgreWindowContext* window;
    UInt64 count;
    SFrameCountAbove( const GUIDRIVEROGRE::COgreWindowContext* w, UInt64 c ) : window( w ), count( c ) {}
    bool operator()( void ) const { return window->GetFrameCount() > count; }
};

struct SRenderWindowWidth
{
    const GUIDRIVEROGRE::COgreWindowContext* window;
    UInt32 width;
    SRenderWindowWidth( const GUIDRIVEROGRE::COgreWindowContext* w, UInt32 wd ) : window( w ), width( wd ) {}
    bool operator()( void ) const { return GUCEF_NULL != window->GetOgreRenderWindow() && window->GetOgreRenderWindow()->getWidth() == width; }
};

struct SHasStep
{
    const CFrameRecorder& recorder;
    CORE::CString step;
    SHasStep( const CFrameRecorder& r, const CORE::CString& s ) : recorder( r ), step( s ) {}
    bool operator()( void ) const
    {
        for ( size_t i=0; i<recorder.steps.size(); ++i )
            if ( recorder.steps[ i ] == step )
                return true;
        return false;
    }
};

/** A scene manager with a camera and a viewport of one colour over the whole window */
Ogre::Viewport*
AddColourViewport( Ogre::RenderWindow* window, const char* name, const Ogre::ColourValue& colour )
{
    Ogre::Root& root = Ogre::Root::getSingleton();
    Ogre::SceneManager* sceneManager = root.hasSceneManager( name ) ? root.getSceneManager( name ) : root.createSceneManager( "DefaultSceneManager", name );
    Ogre::Camera* camera = sceneManager->hasCamera( name ) ? sceneManager->getCamera( name ) : sceneManager->createCamera( name );
    if ( GUCEF_NULL == camera->getParentSceneNode() )
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( camera );
    Ogre::Viewport* viewport = window->addViewport( camera );
    viewport->setBackgroundColour( colour );
    viewport->setOverlaysEnabled( false );
    return viewport;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreWindowTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "guidriverOgre" );

    bool setUp = false;
    GUCEF_TESTFW_TESTCASE( "Backend: the support library, the Ogre plugins and the window backend Ogre load" )
    try
    {
        // the image codec of the texture test is in gucefIMAGE before the codec plugin of Ogre starts
        TTestTextureCodecPtr codec( GUCEF_NEW CTestTextureCodec() );
        IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry().TryRegister( "ogwtex", codec );

        setUp = SetUpOgreForTests();
        ASSERT_TRUE( setUp );
        ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    if ( !setUp )
        return;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );

    GUCEF_TESTFW_TESTCASE( "Backend: Ogre windows take no GraphicsApi value, and an unknown platform backend gives no window" )
    try
    {
        ASSERT_FALSE( backend->IsGraphicsApiSupported( GUI::CWindowManagerBackend::GraphicsApiGL ) );
        ASSERT_FALSE( backend->IsGraphicsApiSupported( GUI::CWindowManagerBackend::GraphicsApiNone ) );
        CORE::CValueList gl;
        gl.Set( GUI::CWindowManagerBackend::GraphicsApiParameterName, "GL" );
        ASSERT_TRUE( backend->CreateWindowContext( "OgreTest", 64, 48, false, gl ).IsNULL() );
        CORE::CValueList unknown;
        unknown.Set( GUIDRIVEROGRE::COgreWindowContext::PlatformBackendParameterName, "DoesNotExist" );
        ASSERT_TRUE( backend->CreateWindowContext( "OgreTest", 64, 48, false, unknown ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Renderers: the backend offers the render systems of the configuration that are loaded and can draw here, by renderer name, in the configured order" )
    try
    {
        PLUGINGLUE::OGRE::COgreRootSetup& rootSetup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
        ASSERT_TRUE( "Vulkan" == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( "Vulkan Rendering Subsystem" ) );
        ASSERT_TRUE( "OpenGL" == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( "OpenGL 3+ Rendering Subsystem" ) );
        ASSERT_TRUE( "OpenGL ES" == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( "OpenGL ES 2.x Rendering Subsystem" ) );
        ASSERT_TRUE( "Direct3D 11" == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( "Direct3D11 Rendering Subsystem" ) );
        ASSERT_TRUE( "Some Rendering Subsystem" == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( "Some Rendering Subsystem" ) );

        CORE::CString::StringVector renderers;
        backend->GetAvailableRenderers( renderers );
        CORE::CString::StringVector fromRootSetup;
        rootSetup.GetAvailableRenderers( fromRootSetup );
        ASSERT_TRUE( renderers == fromRootSetup );
        ASSERT_TRUE( !renderers.empty() && "OpenGL" == renderers.front() );

        // Vulkan is offered when its render system is loaded and found a Vulkan device. With only the driver of a GPU
        // that is not there (VK_DRIVER_FILES naming it) the render system cannot list devices and does not load; without a
        // driver (VK_DRIVER_FILES naming none) it loads without a Vulkan instance and has no device option
        Ogre::RenderSystem* vulkan = Ogre::Root::getSingleton().getRenderSystemByName( "Vulkan Rendering Subsystem" );
        const bool vulkanOffered = renderers.end() != std::find( renderers.begin(), renderers.end(), CORE::CString( "Vulkan" ) );
        ASSERT_TRUE( vulkanOffered == ( GUCEF_NULL != vulkan && PLUGINGLUE::OGRE::COgreRootSetup::IsRenderSystemUsable( *vulkan ) ) );
        if ( GUCEF_NULL != vulkan )
        {
            const Ogre::ConfigOptionMap& options = vulkan->getConfigOptions();
            Ogre::ConfigOptionMap::const_iterator device = options.find( "Device" );
            const UInt32 devices = device == options.end() ? 0 : (UInt32) (*device).second.possibleValues.size();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: the Vulkan render system found " << devices << " Vulkan devices"
                << ( device == options.end() ? " (it has no Vulkan instance)" : "" ) );
            ASSERT_TRUE( vulkanOffered == ( devices > 0 ) );
        }

        // the configured order, which can name renderers as well; render systems that are not loaded are left out
        CORE::CString::StringVector configured = rootSetup.GetRenderSystems();
        CORE::CString::StringVector byRendererName;
        byRendererName.push_back( "vulkan" );
        byRendererName.push_back( "No Such Rendering Subsystem" );
        byRendererName.push_back( "OpenGL" );
        rootSetup.SetRenderSystems( byRendererName );
        CORE::CString::StringVector reordered;
        backend->GetAvailableRenderers( reordered );
        rootSetup.SetRenderSystems( configured );
        ASSERT_TRUE( reordered.size() == renderers.size() );
        ASSERT_TRUE( "OpenGL" == reordered.back() );
        if ( vulkanOffered )
            ASSERT_TRUE( "Vulkan" == reordered.front() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: renderers " << CORE::CString().Combine( renderers, ',' ) << ", the test windows ask for "
            << GetTestRenderer() << " and get " << GetExpectedTestRenderer() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const ETestWindowMode mode = GetTestWindowMode();
    const CORE::CString skipReason = GetNoWindowReason();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: window mode " << (Int32) mode << ( TESTWINDOWMODE_NONE == mode ? GetNoWindowReason() : CORE::CString() ) );

    GUIDRIVEROGRE::COgreWindowContext* window = GUCEF_NULL;
    GUCEF_TESTFW_TESTCASE( "Window: an Ogre render window on the platform window, with typed accessors and the properties of the platform window" )
    if ( TESTWINDOWMODE_NONE == mode )
        GUCEF_TESTFW_SKIP( skipReason.C_String() );
    try
    {
        const UInt32 threadsBefore = CountProcessThreads();
        GUI::TWindowContextPtr windowPtr = GetMainTestWindow();
        window = AsOgreWindow( windowPtr );
        ASSERT_TRUE( GUCEF_NULL != window );
        if ( GUCEF_NULL != window )
        {
            const UInt32 threadsAfter = CountProcessThreads();
            // the work queue of the Root starts with the first render window, on the GUCEF thread pool: Ogre makes no
            // worker threads of its own (it names them "[Ogre] Worker")
            const UInt32 ogreWorkers = CountProcessThreadsNamed( "[Ogre] Worker" );
            const UInt32 poolWorkers = CountProcessThreadsNamed( "OgreWork" );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: threads before the first render window " << threadsBefore << ", after it " << threadsAfter
                << "; worker threads of Ogre: " << ogreWorkers << ", of the GUCEF thread pool of the work queue: " << poolWorkers );
            #if ( defined( __linux__ ) )
            ASSERT_TRUE( 0 == ogreWorkers );
            ASSERT_TRUE( poolWorkers >= 2 );
            #endif
            ASSERT_TRUE( GUCEF_NULL != PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().GetTaskWorkQueue() );

            ASSERT_TRUE( GUCEF_NULL != window->GetOgreRenderWindow() );
            ASSERT_TRUE( GUCEF_NULL != window->GetOgreRoot() && window->GetOgreRoot()->isInitialised() );
            // the renderer of the video settings of the window when it is available, the first of the configuration otherwise
            ASSERT_TRUE( !GetExpectedTestRenderer().IsNULLOrEmpty() );
            ASSERT_TRUE( GetExpectedTestRenderer() == window->GetProperty( "RENDERER" ) );
            ASSERT_TRUE( GetExpectedTestRenderer() == PLUGINGLUE::OGRE::COgreRootSetup::GetRendererName( window->GetOgreRoot()->getRenderSystem()->getName().c_str() ) );
            ASSERT_TRUE( 320 == window->GetWidth() && 240 == window->GetHeight() );
            ASSERT_TRUE( 320 == window->GetOgreRenderWindow()->getWidth() && 240 == window->GetOgreRenderWindow()->getHeight() );
            ASSERT_FALSE( window->GetOgreRenderWindow()->isAutoUpdated() );
            ASSERT_TRUE( GUIDRIVEROGRE::COgreWindowContext::GraphicsApiName == window->GetProperty( "GRAPHICS_API" ) );
            ASSERT_TRUE( window->GetProperty( "GL_GETPROCADDRESS" ).IsNULLOrEmpty() );
            ASSERT_TRUE( window->GetProperty( "GL_API" ).IsNULLOrEmpty() );
            if ( TESTWINDOWMODE_X11 == mode )
            {
                // the platform window has no GL context of its own; input drivers attach to its handles through the Ogre window
                ASSERT_TRUE( "XWinGL" == window->GetPlatformBackendName() );
                ASSERT_FALSE( window->GetPlatformWindowContext().IsNULL() );
                ASSERT_TRUE( "None" == window->GetPlatformWindowContext()->GetProperty( "GRAPHICS_API" ) );
                ASSERT_TRUE( 0 != CORE::StringToUInt32( window->GetProperty( "WINDOW" ), 0 ) );
                ASSERT_TRUE( window->GetPlatformWindowContext()->GetProperty( "WINDOW" ) == window->GetProperty( "WINDOW" ) );
                ASSERT_TRUE( GUCEF_NULL != CORE::StringToPointer( window->GetProperty( "DISPLAY" ) ) );
            }
            else
            if ( TESTWINDOWMODE_WAYLAND == mode )
            {
                // Ogre's wl_egl_window is on the surface of the platform window, made on the connection of pluginglueWAYLAND
                ASSERT_TRUE( "Wayland" == window->GetPlatformBackendName() );
                ASSERT_FALSE( window->GetPlatformWindowContext().IsNULL() );
                ASSERT_TRUE( "None" == window->GetPlatformWindowContext()->GetProperty( "GRAPHICS_API" ) );
                ASSERT_TRUE( GUCEF_NULL != CORE::StringToPointer( window->GetProperty( "WL_SURFACE" ) ) );
                ASSERT_TRUE( GUCEF_NULL != CORE::StringToPointer( window->GetProperty( "DISPLAY" ) ) );
            }
            else
            {
                ASSERT_TRUE( GUIDRIVEROGRE::COgreWindowContext::OffscreenPlatformBackend == window->GetPlatformBackendName() );
                ASSERT_TRUE( window->GetPlatformWindowContext().IsNULL() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    if ( GUCEF_NULL == window )
    {
        TearDownOgreForTests();
        return;
    }
    Ogre::RenderWindow* renderWindow = window->GetOgreRenderWindow();

    GUCEF_TESTFW_TESTCASE( "Frames: a redraw runs the frame listeners, the GUI contexts, the viewports, the overlays in their order, then ends the frame" )
    try
    {
        Ogre::Viewport* viewport = AddColourViewport( renderWindow, "FrameOrder", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        CFrameRecorder recorder( 5 );
        CFrameRecorder lower( -3 );
        Ogre::Root::getSingleton().addFrameListener( &recorder );
        renderWindow->addListener( &recorder );
        recorder.SubscribeTo( window );
        window->RegisterOverlay( &recorder );
        window->RegisterOverlay( &lower );
        ASSERT_TRUE( 2 == window->GetOverlayCount() );

        const UInt64 frames = window->GetFrameCount();
        ASSERT_TRUE( window->RenderFrame() );
        ASSERT_TRUE( frames + 1 == window->GetFrameCount() );

        // each recorder keeps its own steps; the order between overlays is the next test
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: frame steps " << recorder.Joined() );
        ASSERT_TRUE( "frameStarted,redraw,viewport,overlay5,sceneManager,frameRenderingQueued,frameEnded" == recorder.Joined() );
        ASSERT_TRUE( "overlay-3,sceneManager" == lower.Joined() );

        // the application does not draw the window: Root::renderOneFrame() leaves it alone
        recorder.steps.clear();
        Ogre::Root::getSingleton().renderOneFrame();
        ASSERT_TRUE( "frameStarted,frameRenderingQueued,frameEnded" == recorder.Joined() );

        window->UnregisterOverlay( &recorder );
        window->UnregisterOverlay( &lower );
        ASSERT_TRUE( 0 == window->GetOverlayCount() );
        recorder.UnsubscribeAllFromObserver();
        renderWindow->removeListener( &recorder );
        Ogre::Root::getSingleton().removeFrameListener( &recorder );
        renderWindow->removeViewport( viewport->getZOrder() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Frames: overlays draw from the lowest order up, equal orders in the order they were registered" )
    try
    {
        // one shared list: each overlay writes into it
        CFrameRecorder a( 2 ), b( 1 ), c( 2 );
        window->RegisterOverlay( &a );
        window->RegisterOverlay( &b );
        window->RegisterOverlay( &c );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame() );
        ASSERT_TRUE( 1 == a.steps.size() && 1 == b.steps.size() && 1 == c.steps.size() );
        window->UnregisterOverlay( &a );
        window->UnregisterOverlay( &b );
        window->UnregisterOverlay( &c );

        // the order itself: a sequence counter shared through the steps
        class COrderOverlay : public GUIDRIVEROGRE::CIOgreWindowOverlay
        {
            public:
            COrderOverlay( Int32 order, const char* name, CORE::CString& log ) : m_order( order ), m_name( name ), m_log( log ) {}
            virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_order; }
            virtual void RenderOverlay( Ogre::RenderSystem&, Ogre::Viewport&, Ogre::SceneManager*, bool ) GUCEF_VIRTUAL_OVERRIDE { m_log += m_name; }
            Int32 m_order;
            const char* m_name;
            CORE::CString& m_log;
        };
        CORE::CString log;
        COrderOverlay first( 2, "A", log ), second( 1, "B", log ), third( 2, "C", log ), fourth( -1, "D", log );
        window->RegisterOverlay( &first );
        window->RegisterOverlay( &second );
        window->RegisterOverlay( &third );
        window->RegisterOverlay( &fourth );
        ASSERT_TRUE( window->RenderFrame() );
        ASSERT_TRUE( "DBAC" == log );
        log = CORE::CString();
        first.m_order = 3;
        ASSERT_TRUE( window->RenderFrame() );
        ASSERT_TRUE( "DBCA" == log );
        window->UnregisterOverlay( &first );
        window->UnregisterOverlay( &second );
        window->UnregisterOverlay( &third );
        window->UnregisterOverlay( &fourth );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: the viewport of the application, a GUI material quad and a textured quad over it, read back from the window" )
    try
    {
        Ogre::Viewport* viewport = AddColourViewport( renderWindow, "Pixels", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        CQuadOverlay quads( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( quads.m_material.Initialize() );
        quads.m_batch.AddQuad( 10.0f, 20.0f, 100.0f, 50.0f, 255, 0, 0, 255 );
        // half transparent green, premultiplied: half of it over the blue
        quads.m_batch.AddQuad( 200.0f, 100.0f, 40.0f, 40.0f, 0, 128, 0, 128 );
        ASSERT_TRUE( quads.m_batch.Build() );
        window->RegisterOverlay( &quads );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && 320 == pixels->GetWidthInPixels() && 240 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 300, 230, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 10, 20, 255, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 109, 69, 255, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 110, 69, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 109, 70, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 9, 20, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 220, 120, 0, 128, 127 ) );

        // a texture times the white vertex colour, through the same material
        window->UnregisterOverlay( &quads );
        CQuadOverlay textured( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( textured.m_material.Initialize() );
        textured.m_batch.AddQuad( 50.0f, 50.0f, 64.0f, 32.0f, 255, 255, 255, 255 );
        ASSERT_TRUE( textured.m_batch.Build() );
        textured.m_texture = MakeSolidTexture( "OgreTest/Yellow", 4, 4, 255, 255, 0, 255 );
        window->RegisterOverlay( &textured );
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( PixelIs( pixels, 60, 60, 255, 255, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 49, 60, 0, 0, 255 ) );
        window->UnregisterOverlay( &textured );
        Ogre::TextureManager::getSingleton().remove( textured.m_texture );
        textured.m_texture.reset();

        renderWindow->removeViewport( viewport->getZOrder() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Context: an OpenGL context of other code made current between two frames does not change the pixels of the next frame" )
    if ( TESTWINDOWMODE_NONE == mode )
        GUCEF_TESTFW_SKIP( skipReason.C_String() );
    CTestForeignEglContext foreign;
    GUCEF_TESTFW_SKIP_IF( window->GetOgreRoot()->getRenderSystem()->getName().find( "OpenGL" ) == Ogre::String::npos, "the render system of the test window is not OpenGL" );
    GUCEF_TESTFW_SKIP_IF( !foreign.Create(), "no EGL OpenGL context can be made for the test" );
    try
    {
        CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();

        Ogre::Viewport* viewport = AddColourViewport( renderWindow, "ContextScope", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        CQuadOverlay quads( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( quads.m_material.Initialize() );
        quads.m_batch.AddQuad( 10.0f, 20.0f, 100.0f, 50.0f, 255, 0, 0, 255 );
        ASSERT_TRUE( quads.m_batch.Build() );
        window->RegisterOverlay( &quads );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 10, 20, 255, 0, 0 ) );

        // other code takes the thread-current context between two frames, as the arbiter is told
        ASSERT_TRUE( arbiter.RegisterOwner( &foreign ) );
        arbiter.Activate( &foreign );
        ASSERT_TRUE( foreign.MakeCurrent() );
        ASSERT_TRUE( foreign.IsCurrent() );
        const UInt32 releasesBefore = foreign.GetReleaseCount();

        // a frame without read back: the frame itself runs on the context of the Ogre line
        ASSERT_TRUE( window->RenderFrame( GUCEF_NULL ) );
        ASSERT_TRUE( foreign.GetReleaseCount() == releasesBefore + 1 );
        ASSERT_FALSE( foreign.IsCurrent() );
        ASSERT_TRUE( arbiter.GetActiveOwner() != &foreign );

        // a frame with read back, after the other code took the context once more
        arbiter.Activate( &foreign );
        ASSERT_TRUE( foreign.MakeCurrent() );
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( foreign.GetReleaseCount() == releasesBefore + 2 );
        ASSERT_FALSE( foreign.IsCurrent() );
        ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 255 ) );
        ASSERT_TRUE( PixelIs( pixels, 10, 20, 255, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 109, 69, 255, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 110, 69, 0, 0, 255 ) );

        // and again after the other code took the context once more, now for the capture of an overlay
        arbiter.Activate( &foreign );
        ASSERT_TRUE( foreign.MakeCurrent() );
        IMAGE::TPixelMapPtr captured;
        ASSERT_TRUE( window->CaptureOverlay( quads, 320, 240, true, captured ) );
        ASSERT_FALSE( foreign.IsCurrent() );
        ASSERT_TRUE( PixelIs( captured, 10, 20, 255, 0, 0 ) );

        arbiter.UnregisterOwner( &foreign );
        window->UnregisterOverlay( &quads );
        renderWindow->removeViewport( viewport->getZOrder() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RTSS: materials without programs are drawn with generated shaders, unlit and lit, in depth order, and the scene managers are tracked" )
    try
    {
        PLUGINGLUE::OGRE::COgreRootSetup& rootSetup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
        ASSERT_TRUE( rootSetup.IsShaderGeneratorStarted() );
        PLUGINGLUE::OGRE::COgreShaderGeneratorSceneTracker* tracker = rootSetup.GetShaderGeneratorSceneTracker();
        PLUGINGLUE::OGRE::COgreShaderTechniqueResolver* resolver = rootSetup.GetShaderTechniqueResolver();
        ASSERT_TRUE( GUCEF_NULL != tracker && GUCEF_NULL != resolver );

        const UInt32 trackedBefore = tracker->GetTrackedSceneManagerCount();
        Ogre::Viewport* viewport = AddColourViewport( renderWindow, "Rtss", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().getSceneManager( "Rtss" );
        Ogre::Camera* camera = sceneManager->getCamera( "Rtss" );
        camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        camera->setOrthoWindow( 4.0f, 3.0f );
        camera->setNearClipDistance( 0.1f );
        camera->setFarClipDistance( 100.0f );
        camera->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
        camera->setAspectRatio( 4.0f / 3.0f );

        // unlit: the colour of the vertices; lit: the diffuse colour of the material under a white light from the camera
        Ogre::MaterialPtr unlit = Ogre::MaterialManager::getSingleton().create( "RtssTest/Unlit", Ogre::RGN_DEFAULT );
        unlit->getTechnique( 0 )->getPass( 0 )->setLightingEnabled( false );
        unlit->getTechnique( 0 )->getPass( 0 )->setVertexColourTracking( Ogre::TVC_DIFFUSE );
        Ogre::MaterialPtr lit = Ogre::MaterialManager::getSingleton().create( "RtssTest/Lit", Ogre::RGN_DEFAULT );
        lit->getTechnique( 0 )->getPass( 0 )->setLightingEnabled( true );
        lit->getTechnique( 0 )->getPass( 0 )->setAmbient( 0.0f, 0.0f, 0.0f );
        lit->getTechnique( 0 )->getPass( 0 )->setDiffuse( 0.0f, 1.0f, 0.0f, 1.0f );
        lit->getTechnique( 0 )->getPass( 0 )->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
        sceneManager->setAmbientLight( Ogre::ColourValue::Black );
        Ogre::Light* light = sceneManager->createLight( "RtssLight", Ogre::Light::LT_DIRECTIONAL );
        light->setDiffuseColour( Ogre::ColourValue::White );
        light->setSpecularColour( Ogre::ColourValue::Black );
        Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        lightNode->attachObject( light );
        lightNode->setDirection( Ogre::Vector3( 0.0f, 0.0f, -1.0f ), Ogre::Node::TS_WORLD );

        // a red unlit quad in front over the left two thirds, a lit quad behind over the right two thirds: the middle
        // third shows whether the depth test keeps the nearer one
        Ogre::ManualObject* front = sceneManager->createManualObject( "RtssFront" );
        front->begin( "RtssTest/Unlit", Ogre::RenderOperation::OT_TRIANGLE_LIST );
        front->position( -2.0f, -1.5f, 0.0f ); front->colour( 1.0f, 0.0f, 0.0f );
        front->position( 0.6667f, -1.5f, 0.0f ); front->colour( 1.0f, 0.0f, 0.0f );
        front->position( 0.6667f, 1.5f, 0.0f ); front->colour( 1.0f, 0.0f, 0.0f );
        front->position( -2.0f, 1.5f, 0.0f ); front->colour( 1.0f, 0.0f, 0.0f );
        front->quad( 0, 1, 2, 3 );
        front->end();
        Ogre::ManualObject* back = sceneManager->createManualObject( "RtssBack" );
        back->begin( "RtssTest/Lit", Ogre::RenderOperation::OT_TRIANGLE_LIST );
        back->position( -0.6667f, -1.5f, -2.0f ); back->normal( 0.0f, 0.0f, 1.0f );
        back->position( 2.0f, -1.5f, -2.0f ); back->normal( 0.0f, 0.0f, 1.0f );
        back->position( 2.0f, 1.5f, -2.0f ); back->normal( 0.0f, 0.0f, 1.0f );
        back->position( -0.6667f, 1.5f, -2.0f ); back->normal( 0.0f, 0.0f, 1.0f );
        back->quad( 0, 1, 2, 3 );
        back->end();
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( front );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( back );

        const UInt32 techniquesBefore = resolver->GetTechniquesCreated();
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && 320 == pixels->GetWidthInPixels() && 240 == pixels->GetHeightInPixels() );

        // the scene manager made after the start was added at the start of the frame, both materials got a technique
        ASSERT_TRUE( tracker->GetTrackedSceneManagerCount() == trackedBefore + 1 );
        ASSERT_TRUE( resolver->GetTechniquesCreated() >= techniquesBefore + 2 );

        ASSERT_TRUE( PixelIs( pixels, 40, 120, 255, 0, 0 ) );       // the front quad alone
        ASSERT_TRUE( PixelIs( pixels, 160, 120, 255, 0, 0 ) );      // both: the front one is nearer
        ASSERT_TRUE( PixelIs( pixels, 280, 120, 0, 255, 0, 8 ) );   // the lit quad alone, facing the light
        ASSERT_TRUE( PixelIs( pixels, 160, 5, 255, 0, 0 ) );

        renderWindow->removeViewport( viewport->getZOrder() );
        Ogre::MaterialManager::getSingleton().remove( unlit );
        Ogre::MaterialManager::getSingleton().remove( lit );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );

        // the generator let go of the destroyed scene manager
        ASSERT_TRUE( tracker->GetTrackedSceneManagerCount() == trackedBefore );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: viewports that only clear clear their own area, and what an earlier viewport of the frame drew stays under the later ones and under the GUI" )
    try
    {
        // nothing is drawn in either viewport: the clears alone must show, the second one on the left half only, and the
        // GUI quad over them is drawn after the viewports, in a pass of its own on Vulkan, which must keep both
        Ogre::Viewport* back = AddColourViewport( renderWindow, "ClearBack", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        Ogre::Root& root = Ogre::Root::getSingleton();
        Ogre::SceneManager* leftScene = root.hasSceneManager( "ClearLeft" ) ? root.getSceneManager( "ClearLeft" ) : root.createSceneManager( "DefaultSceneManager", "ClearLeft" );
        Ogre::Camera* leftCamera = leftScene->hasCamera( "ClearLeft" ) ? leftScene->getCamera( "ClearLeft" ) : leftScene->createCamera( "ClearLeft" );
        if ( GUCEF_NULL == leftCamera->getParentSceneNode() )
            leftScene->getRootSceneNode()->createChildSceneNode()->attachObject( leftCamera );
        Ogre::Viewport* left = renderWindow->addViewport( leftCamera, back->getZOrder() + 1, 0.0f, 0.0f, 0.5f, 1.0f );
        left->setBackgroundColour( Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ) );
        left->setOverlaysEnabled( false );

        CQuadOverlay quad( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( quad.m_material.Initialize() );
        quad.m_batch.AddQuad( 20.0f, 20.0f, 40.0f, 40.0f, 0, 255, 0, 255 );
        ASSERT_TRUE( quad.m_batch.Build() );
        window->RegisterOverlay( &quad );

        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 frame=0; frame<2; ++frame )
        {
            ASSERT_TRUE( window->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 30, 30, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 200, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 159, 120, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 161, 120, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 300, 230, 0, 0, 255 ) );
        }

        // without the GUI as well: only the clears
        window->UnregisterOverlay( &quad );
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( PixelIs( pixels, 30, 30, 255, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 300, 230, 0, 0, 255 ) );

        renderWindow->removeViewport( left->getZOrder() );
        renderWindow->removeViewport( back->getZOrder() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: geometry and a texture made in the middle of drawing the GUI, between two of its draws, keep what was drawn before them" )
    try
    {
        Ogre::Viewport* viewport = AddColourViewport( renderWindow, "MidFrame", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
        CMidFrameUploadOverlay overlay;
        ASSERT_TRUE( overlay.m_material.Initialize() );
        overlay.m_first.AddQuad( 10.0f, 20.0f, 100.0f, 50.0f, 255, 0, 0, 255 );
        ASSERT_TRUE( overlay.m_first.Build() );
        window->RegisterOverlay( &overlay );

        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 frame=0; frame<2; ++frame )
        {
            ASSERT_TRUE( window->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 40, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 220, 120, 255, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 300, 230, 0, 0, 255 ) );
        }
        ASSERT_TRUE( 2 == overlay.m_frames );

        window->UnregisterOverlay( &overlay );
        renderWindow->removeViewport( viewport->getZOrder() );
        Ogre::TextureManager::getSingleton().remove( overlay.m_texture );
        overlay.m_texture.reset();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: a window without viewports is cleared to black under its overlays" )
    try
    {
        CQuadOverlay quads( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_STRAIGHT, 0 );
        ASSERT_TRUE( quads.m_material.Initialize() );
        // straight alpha: the colour is weighted by its alpha
        quads.m_batch.AddQuad( 0.0f, 0.0f, 32.0f, 32.0f, 255, 255, 255, 128 );
        ASSERT_TRUE( quads.m_batch.Build() );
        window->RegisterOverlay( &quads );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( PixelIs( pixels, 100, 100, 0, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 10, 10, 128, 128, 128 ) );
        window->UnregisterOverlay( &quads );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pixels: a texture loaded through the GucefVFS archive and decoded by gucefIMAGE through OgreCodec_GucefIMAGE" )
    if ( !Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) || !Ogre::Codec::isCodecRegistered( "ogwtex" ) )
        GUCEF_TESTFW_SKIP( "OgrePlugin_GucefVFS or OgreCodec_GucefIMAGE is not loaded" );
    try
    {
        const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "guidriverOgre_TestApp_Textures" );
        CORE::DeleteDir( dir, true );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );
        {
            CORE::CFileAccess file( CORE::CombinePath( dir, "magenta.ogwtex" ), "wb" );
            const UInt8 data[ 8 ] = { 'O', 'G', 'W', '1', 255, 0, 255, 255 };
            ASSERT_TRUE( file.IsValid() && 1 == file.Write( data, 8, 1 ) );
        }
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, "guidriverOgreTestTextures", false, false, "/ogretest" ) );

        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        groups.createResourceGroup( "OgreWindowTest", false );
        groups.addResourceLocation( "/ogretest", "GucefVFS", "OgreWindowTest", false, true );
        groups.initialiseResourceGroup( "OgreWindowTest" );
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().load( "magenta.ogwtex", "OgreWindowTest" );
        ASSERT_TRUE( texture && 4 == texture->getWidth() );

        CQuadOverlay textured( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( textured.m_material.Initialize() );
        textured.m_batch.AddQuad( 20.0f, 20.0f, 40.0f, 40.0f, 255, 255, 255, 255 );
        ASSERT_TRUE( textured.m_batch.Build() );
        textured.m_texture = texture;
        window->RegisterOverlay( &textured );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
        ASSERT_TRUE( PixelIs( pixels, 30, 30, 255, 0, 255 ) );
        window->UnregisterOverlay( &textured );
        textured.m_texture.reset();
        texture.reset();
        groups.destroyResourceGroup( "OgreWindowTest" );
        vfs.UnmountArchiveByName( "guidriverOgreTestTextures" );
        CORE::DeleteDir( dir, true );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "guidriverOgre_TestApp: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Capture: an overlay drawn alone into a render texture, on opaque or transparent black" )
    try
    {
        CQuadOverlay quads( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
        ASSERT_TRUE( quads.m_material.Initialize() );
        quads.m_batch.AddQuad( 2.0f, 3.0f, 10.0f, 6.0f, 0, 255, 0, 255 );
        ASSERT_TRUE( quads.m_batch.Build() );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->CaptureOverlay( quads, 40, 30, true, pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && 40 == pixels->GetWidthInPixels() && 30 == pixels->GetHeightInPixels() );
        UInt8 rgba[ 4 ];
        GetPixel( pixels, 0, 0, rgba );
        ASSERT_TRUE( 0 == rgba[ 0 ] && 0 == rgba[ 1 ] && 0 == rgba[ 2 ] && 255 == rgba[ 3 ] );
        // the top row of the quad is the third row of the picture: rows from the top, as in a window
        ASSERT_TRUE( PixelIs( pixels, 2, 3, 0, 255, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 11, 8, 0, 255, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 12, 8, 0, 0, 0 ) );
        ASSERT_TRUE( PixelIs( pixels, 2, 2, 0, 0, 0 ) );
        ASSERT_TRUE( window->CaptureOverlay( quads, 40, 30, false, pixels ) );
        GetPixel( pixels, 0, 0, rgba );
        ASSERT_TRUE( 0 == rgba[ 3 ] );
        GetPixel( pixels, 5, 5, rgba );
        ASSERT_TRUE( 255 == rgba[ 3 ] );
        ASSERT_TRUE( 2 == quads.m_drawn );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Video settings: vsync is applied to the render window and reported back with the size and anti aliasing" )
    try
    {
        GUI::TWindowContextPtr windowPtr = GetMainTestWindow();
        GUI::CVideoSettings settings = window->GetVideoSettings();
        ASSERT_TRUE( 320 == settings.GetResolutionWidthInPixels() && 240 == settings.GetResolutionHeightInPixels() );
        ASSERT_FALSE( settings.GetVSyncState() );
        settings.SetVSyncState( true );
        ASSERT_TRUE( backend->ApplyVideoSettings( windowPtr, settings ) );
        // on Wayland the frame callbacks of the platform window are the vertical sync: Ogre's swap does not wait
        if ( TESTWINDOWMODE_WAYLAND == mode )
            ASSERT_FALSE( renderWindow->isVSyncEnabled() );
        else
            ASSERT_TRUE( renderWindow->isVSyncEnabled() );
        ASSERT_TRUE( window->GetVideoSettings().GetVSyncState() );
        ASSERT_TRUE( window->GetVideoSettings().GetAntiAliasingFactor() == renderWindow->getFSAA() );
        settings.SetVSyncState( false );
        ASSERT_TRUE( backend->ApplyVideoSettings( windowPtr, settings ) );
        ASSERT_FALSE( renderWindow->isVSyncEnabled() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Platform window: its redraws pace the frames, its size changes resize the render window, its close requests are passed on" )
    if ( TESTWINDOWMODE_X11 != mode && TESTWINDOWMODE_WAYLAND != mode )
        GUCEF_TESTFW_SKIP( "the window has no platform window" );
    try
    {
        GUI::TWindowContextPtr windowPtr = GetMainTestWindow();
        CFrameRecorder recorder( 0 );
        recorder.SubscribeTo( window );

        // the redraws of the platform window come with the pulses of the application (on Wayland when the compositor showed the frame before)
        const UInt64 frames = window->GetFrameCount();
        ASSERT_TRUE( PulseUntil( SFrameCountAbove( window, frames ) ) );

        // a new size through the platform window, the render window (Ogre's child window) follows
        GUI::CVideoSettings settings = window->GetVideoSettings();
        settings.SetResolution( 400, 300, 32 );
        ASSERT_TRUE( backend->ApplyVideoSettings( windowPtr, settings ) );
        ASSERT_TRUE( PulseUntil( SRenderWindowWidth( window, 400 ) ) );
        ASSERT_TRUE( 400 == window->GetWidth() && 300 == window->GetHeight() );
        ASSERT_TRUE( 300 == renderWindow->getHeight() );
        ASSERT_TRUE( SHasStep( recorder, "size" )() );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) && 400 == pixels->GetWidthInPixels() );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        // the window manager's close request: WM_DELETE_WINDOW to the platform window
        if ( TESTWINDOWMODE_X11 == mode )
        {
            ::Display* display = (::Display*) CORE::StringToPointer( window->GetProperty( "DISPLAY" ) );
            const ::Window xwindow = (::Window) CORE::StringToUInt32( window->GetProperty( "WINDOW" ), 0 );
            ASSERT_TRUE( GUCEF_NULL != display && 0 != xwindow );
            if ( GUCEF_NULL != display && 0 != xwindow )
            {
                ::XEvent event;
                memset( &event, 0, sizeof( event ) );
                event.xclient.type = ClientMessage;
                event.xclient.window = xwindow;
                event.xclient.message_type = ::XInternAtom( display, "WM_PROTOCOLS", False );
                event.xclient.format = 32;
                event.xclient.data.l[ 0 ] = (long) ::XInternAtom( display, "WM_DELETE_WINDOW", False );
                event.xclient.data.l[ 1 ] = CurrentTime;
                ::XSendEvent( display, xwindow, False, NoEventMask, &event );
                ::XFlush( display );
                ASSERT_TRUE( PulseUntil( SHasStep( recorder, "closeRequest" ) ) );
            }
        }
        #endif

        settings.SetResolution( 320, 240, 32 );
        ASSERT_TRUE( backend->ApplyVideoSettings( windowPtr, settings ) );
        ASSERT_TRUE( PulseUntil( SRenderWindowWidth( window, 320 ) ) );
        recorder.UnsubscribeAllFromObserver();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Windows: a second Ogre window draws and goes while the first stays, with the renderer of the first whatever its video settings ask for" )
    try
    {
        // the Root has its renderer: another one in the settings of the second window is used from the next start
        GUI::CVideoSettings settings;
        settings.SetResolution( 100, 80, 32 );
        settings.SetFrequency( TESTWINDOWMODE_OFFSCREEN == mode ? 0 : 60 );
        settings.SetRenderer( "OpenGL" == GetExpectedTestRenderer() ? "Vulkan" : "OpenGL" );
        CORE::CValueList params = GetTestWindowParams();
        GUI::TWindowContextPtr secondPtr = backend->CreateWindowContext( "OgreTest", settings, &params );
        GUIDRIVEROGRE::COgreWindowContext* second = AsOgreWindow( secondPtr );
        ASSERT_TRUE( GUCEF_NULL != second );
        if ( GUCEF_NULL != second )
        {
            ASSERT_TRUE( second->GetOgreRenderWindow() != renderWindow );
            ASSERT_TRUE( GetExpectedTestRenderer() == second->GetProperty( "RENDERER" ) );
            Ogre::Viewport* viewport = AddColourViewport( second->GetOgreRenderWindow(), "Second", Ogre::ColourValue( 1.0f, 1.0f, 0.0f, 1.0f ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( second->RenderFrame( &pixels ) );
            ASSERT_TRUE( !pixels.IsNULL() && 100 == pixels->GetWidthInPixels() );
            ASSERT_TRUE( PixelIs( pixels, 50, 40, 255, 255, 0 ) );
            second->GetOgreRenderWindow()->removeViewport( viewport->getZOrder() );
            backend->DestroyWindowContext( secondPtr );
            ASSERT_TRUE( GUCEF_NULL == second->GetOgreRenderWindow() );
        }
        // the first one still draws
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( window->RenderFrame( &pixels ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Buffers: what is copied from one vertex buffer to another is read back from the other, with and without a copy in memory" )
    try
    {
        const Ogre::HardwareBuffer::Usage usages[ 3 ] = { Ogre::HBU_GPU_ONLY, Ogre::HBU_CPU_TO_GPU, Ogre::HBU_GPU_TO_CPU };
        const size_t count = 64;
        GUCEF::vector< Float32 > values( count );
        for ( size_t i=0; i<count; ++i )
            values[ i ] = 0.5f + (Float32) i;
        const GUCEF::vector< Float32 > before( count, -7.0f );
        for ( UInt32 v=0; v<12; ++v )
        {
            const bool sourceShadow = 0 != ( v & 1 );
            const bool targetShadow = 0 != ( v & 2 );
            const Ogre::HardwareBuffer::Usage usage = usages[ v >> 2 ];
            Ogre::HardwareVertexBufferPtr source = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( sizeof( Float32 ), count, usage, sourceShadow );
            Ogre::HardwareVertexBufferPtr target = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( sizeof( Float32 ), count, usage, targetShadow );
            source->writeData( 0, count * sizeof( Float32 ), &values[ 0 ], true );
            target->writeData( 0, count * sizeof( Float32 ), &before[ 0 ], true );

            // the first half of the source to the second half of the target
            const size_t half = count / 2;
            target->copyData( *source, 0, half * sizeof( Float32 ), half * sizeof( Float32 ), false );
            GUCEF::vector< Float32 > read( count, 0.0f );
            target->readData( 0, count * sizeof( Float32 ), &read[ 0 ] );
            UInt32 wrong = 0;
            for ( size_t i=0; i<count; ++i )
                wrong += read[ i ] == ( i < half ? before[ i ] : values[ i - half ] ) ? 0 : 1;
            if ( 0 != wrong )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Buffers: " << wrong << " values of the target are wrong after a copy of a part (source with a copy in memory: " << sourceShadow << ", target: " << targetShadow << ", usage " << (UInt32) usage << ")" );
            ASSERT_TRUE( 0 == wrong );

            // all of it
            target->copyData( *source );
            target->readData( 0, count * sizeof( Float32 ), &read[ 0 ] );
            ASSERT_TRUE( read == values );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // Ogre's work queue on the GUCEF thread pool, with this window
    PerformOgreWorkQueueWindowTests( window );

    GUCEF_TESTFW_TESTCASE( "Windows: a window made after the last one was closed draws, with the textures and materials made before, and so does one after that" )
    try
    {
        Ogre::TexturePtr survivor = MakeSolidTexture( "OgreTest/Survivor", 4, 4, 255, 0, 255, 255 );
        ReleaseMainTestWindow();
        window = GUCEF_NULL;
        for ( UInt32 w=0; w<2; ++w )
        {
            GUI::CVideoSettings settings;
            settings.SetResolution( 100 + 20 * w, 80, 32 );
            settings.SetFrequency( TESTWINDOWMODE_OFFSCREEN == mode ? 0 : 60 );
            settings.SetRenderer( GetExpectedTestRenderer() );
            CORE::CValueList params = GetTestWindowParams();
            GUI::TWindowContextPtr nextPtr = backend->CreateWindowContext( "OgreTest", settings, &params );
            GUIDRIVEROGRE::COgreWindowContext* next = AsOgreWindow( nextPtr );
            ASSERT_TRUE( GUCEF_NULL != next );
            if ( GUCEF_NULL == next )
                break;
            Ogre::Viewport* viewport = AddColourViewport( next->GetOgreRenderWindow(), "Next", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) );
            CQuadOverlay textured( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED, 0 );
            ASSERT_TRUE( textured.m_material.Initialize() );
            textured.m_batch.AddQuad( 20.0f, 20.0f, 40.0f, 40.0f, 255, 255, 255, 255 );
            ASSERT_TRUE( textured.m_batch.Build() );
            textured.m_texture = survivor;
            next->RegisterOverlay( &textured );
            IMAGE::TPixelMapPtr pixels;
            for ( UInt32 f=0; f<3; ++f )
                ASSERT_TRUE( next->RenderFrame( &pixels ) );
            ASSERT_TRUE( !pixels.IsNULL() && 100 + 20 * w == pixels->GetWidthInPixels() );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 40, 40, 255, 0, 255 ) );
            next->UnregisterOverlay( &textured );
            next->GetOgreRenderWindow()->removeViewport( viewport->getZOrder() );
            backend->DestroyWindowContext( nextPtr );
            ASSERT_TRUE( GUCEF_NULL == next->GetOgreRenderWindow() );
        }
        Ogre::TextureManager::getSingleton().remove( survivor );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Shutdown: the window goes, then the plugins and the Root" )
    try
    {
        ReleaseMainTestWindow();
        TearDownOgreForTests();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        ASSERT_TRUE( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
