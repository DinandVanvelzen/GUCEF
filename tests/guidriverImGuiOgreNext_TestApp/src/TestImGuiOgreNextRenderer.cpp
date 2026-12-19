/*
 *  guidriverImGuiOgreNext_TestApp: Test application for the GUI driver ImGuiOgreNext (guidriverImGuiOgreNext)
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
#include <string.h>

#include "imgui.h"
#include "imgui_internal.h"

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVERIMGUI_CIMGUIFONTLOADER_H
#include "guidriverImGui_CImGuiFontLoader.h"
#define GUIDRIVERIMGUI_CIMGUIFONTLOADER_H
#endif /* GUIDRIVERIMGUI_CIMGUIFONTLOADER_H ? */

#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderer.h"

#include "TestImGuiOgreNextSupport.h"
#include "TestImGuiOgreNextRenderer.h"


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

using namespace ImGuiOgreNextTestSupport;

typedef GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextRenderer TRenderer;

/*-------------------------------------------------------------------------*/

/** What a scene of a test draws into the background draw list of a Dear ImGui frame */
typedef void (*TSceneFunction)( ImDrawList& list, void* userData );

/** The parameters of the scenes that need some */
class CSceneData
{
    public:

    CSceneData( void ) : count( 0 ), left( 0.0f ), top( 0.0f ), right( 0.0f ), bottom( 0.0f ), textureRef(), second() {}

    UInt32 count;
    float left, top, right, bottom;
    ImTextureRef textureRef;
    ImTextureRef second;
};

/*-------------------------------------------------------------------------*/

void
SceneEmpty( ImDrawList& list, void* userData )
{GUCEF_TRACE;

}

void
SceneText( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    list.AddText( ImVec2( 2.0f, 2.0f ), IM_COL32( 255, 255, 255, 255 ), "Hi" );
}

void
SceneRectangles( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    list.AddRectFilled( ImVec2( 2.0f, 2.0f ), ImVec2( 12.0f, 12.0f ), IM_COL32( 255, 0, 0, 255 ) );
    list.AddRectFilled( ImVec2( 20.0f, 2.0f ), ImVec2( 30.0f, 12.0f ), IM_COL32( 0, 255, 0, 128 ) );
    list.AddRectFilled( ImVec2( 40.0f, 2.0f ), ImVec2( 50.0f, 12.0f ), IM_COL32( 0, 0, 255, 255 ) );
    list.AddRectFilled( ImVec2( 45.0f, 2.0f ), ImVec2( 55.0f, 12.0f ), IM_COL32( 0, 255, 0, 128 ) );
}

void
SceneClipped( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    list.PushClipRect( ImVec2( 5.0f, 5.0f ), ImVec2( 15.0f, 15.0f ), true );
    list.AddRectFilled( ImVec2( 0.0f, 0.0f ), ImVec2( 30.0f, 30.0f ), IM_COL32( 0, 255, 0, 255 ) );
    list.PopClipRect();
}

void
SceneImage( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    const CSceneData* data = static_cast< const CSceneData* >( userData );
    list.AddImage( data->textureRef, ImVec2( data->left, data->top ), ImVec2( data->right, data->bottom ) );
}

/** A red rectangle at the start, 'count' small rectangles in the corner and a blue rectangle at the end: the indices of the last one are the largest */
void
SceneManyRectangles( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    const CSceneData* data = static_cast< const CSceneData* >( userData );
    list.AddRectFilled( ImVec2( 2.0f, 2.0f ), ImVec2( 10.0f, 10.0f ), IM_COL32( 255, 0, 0, 255 ) );
    for ( UInt32 i=0; i<data->count; ++i )
        list.AddRectFilled( ImVec2( 60.0f, 44.0f ), ImVec2( 61.0f, 45.0f ), IM_COL32( 0, 255, 0, 255 ) );
    list.AddRectFilled( ImVec2( 20.0f, 20.0f ), ImVec2( 30.0f, 30.0f ), IM_COL32( 0, 0, 255, 255 ) );
}

void
SceneSamplers( ImDrawList& list, void* userData )
{GUCEF_TRACE;

    const CSceneData* data = static_cast< const CSceneData* >( userData );
    list.AddCallback( &TRenderer::SetSamplerNearestCallback, GUCEF_NULL );
    list.AddImage( data->textureRef, ImVec2( 0.0f, 0.0f ), ImVec2( 20.0f, 20.0f ) );
    list.AddCallback( &TRenderer::SetSamplerLinearCallback, GUCEF_NULL );
    list.AddImage( data->textureRef, ImVec2( 30.0f, 0.0f ), ImVec2( 50.0f, 20.0f ) );
    list.AddCallback( &TRenderer::ResetRenderStateCallback, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

/** A Dear ImGui context of its own that makes the draw data of a test, with the textures it holds destroyed through the renderer */
class CImGuiScene
{
    public:

    CImGuiScene( void ) : m_context( GUCEF_NULL ), m_renderer( GUCEF_NULL ), m_fontLoader( GUCEF_NULL ) {}

    ~CImGuiScene()
    {
        Shutdown();
    }

    bool Create( TRenderer* renderer )
    {
        m_renderer = renderer;
        m_context = ImGui::CreateContext();
        if ( GUCEF_NULL == m_context )
            return false;
        ImGui::SetCurrentContext( m_context );
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = GUCEF_NULL;
        io.LogFilename = GUCEF_NULL;
        io.DisplaySize = ImVec2( 64.0f, 48.0f );
        io.DeltaTime = 1.0f / 60.0f;
        io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures | ImGuiBackendFlags_RendererHasVtxOffset;

        // the default font through the font rasterizers of gucefGUI, as the GUI driver makes it
        GUI::CFontRasterizerRegistry& rasterizers = GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry();
        if ( GUCEF_NULL == rasterizers.Get( "FreeType" ) )
            return false;
        m_fontLoader = GUCEF_NEW GUIDRIVERIMGUI::CImGuiFontLoader( rasterizers );
        m_fontLoader->Attach( *io.Fonts );
        return GUCEF_NULL != io.Fonts->AddFontDefaultBitmap();
    }

    /** One frame of the context: the scene draws into the background draw list */
    ImDrawData* Build( TSceneFunction scene, void* userData )
    {
        ImGui::SetCurrentContext( m_context );
        ImGui::NewFrame();
        scene( *ImGui::GetBackgroundDrawList(), userData );
        ImGui::Render();
        return ImGui::GetDrawData();
    }

    /** A user texture of RGBA pixels, one colour, that the renderer makes at its next ServeTextureRequests() */
    ImTextureData* MakeTexture( UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
    {
        ImGui::SetCurrentContext( m_context );
        ImTextureData* texture = IM_NEW( ImTextureData )();
        texture->Create( ImTextureFormat_RGBA32, (int) width, (int) height );
        texture->UseColors = true;
        texture->UsedRect.x = 0;
        texture->UsedRect.y = 0;
        texture->UsedRect.w = (unsigned short) width;
        texture->UsedRect.h = (unsigned short) height;
        FillRectangle( *texture, 0, 0, width, height, r, g, b, a );
        ImGui::RegisterUserTexture( texture );
        return texture;
    }

    static void FillRectangle( ImTextureData& texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
    {
        for ( UInt32 row=y; row<y+height; ++row )
        {
            UInt8* pixel = static_cast< UInt8* >( texture.GetPixelsAt( (int) x, (int) row ) );
            for ( UInt32 column=0; column<width; ++column )
            {
                pixel[ column * 4 ] = r;
                pixel[ column * 4 + 1 ] = g;
                pixel[ column * 4 + 2 ] = b;
                pixel[ column * 4 + 3 ] = a;
            }
        }
    }

    /** Changes a rectangle of a texture that was made: the renderer updates just that rectangle */
    void UpdateRectangle( ImTextureData& texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
    {
        FillRectangle( texture, x, y, width, height, r, g, b, a );
        ImTextureRect update;
        update.x = (unsigned short) x;
        update.y = (unsigned short) y;
        update.w = (unsigned short) width;
        update.h = (unsigned short) height;
        texture.UpdateRect = update;
        texture.Updates.resize( 0 );
        texture.Updates.push_back( update );
        texture.SetStatus( ImTextureStatus_WantUpdates );
    }

    /** Asks for the destruction of a texture that was made, as Dear ImGui does for a texture that is not used any more: the next frame requests it */
    void ScheduleDestroy( ImTextureData& texture )
    {
        texture.WantDestroyNextFrame = true;
        texture.UnusedFrames = 1;
    }

    /** Takes a texture whose destruction was served out of the context */
    void DropTexture( ImTextureData* texture )
    {
        ImGui::SetCurrentContext( m_context );
        ImGui::UnregisterUserTexture( texture );
        // the platform list is rebuilt by the next frame, until then it would name the deleted texture
        ImGui::GetPlatformIO().Textures.find_erase( texture );
        IM_DELETE( texture );
    }

    void Shutdown( void )
    {
        if ( GUCEF_NULL == m_context )
            return;
        ImGui::SetCurrentContext( m_context );
        if ( GUCEF_NULL != m_renderer )
            m_renderer->DestroyTextures( ImGui::GetPlatformIO().Textures );
        ImGui::DestroyContext( m_context );
        m_context = GUCEF_NULL;
        GUCEF_DELETE m_fontLoader;
        m_fontLoader = GUCEF_NULL;
    }

    private:

    ImGuiContext* m_context;
    TRenderer* m_renderer;
    GUIDRIVERIMGUI::CImGuiFontLoader* m_fontLoader;
};

/*-------------------------------------------------------------------------*/

/** Lets the renderer draw the draw data in the GUI pass of a window */
class CRendererOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    typedef GUCEF::vector< ImDrawData* > TDrawDataVector;

    CRendererOverlay( void )
        : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
        , m_renderer( GUCEF_NULL )
        , m_drawData()
        , m_serveInOverlay( true )
        , renderFailures( 0 )
        , frames( 0 )
        , drawCalls( 0 )
    {
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++frames;
        if ( GUCEF_NULL == m_renderer )
            return;
        drawCalls = 0;
        for ( size_t i=0; i<m_drawData.size(); ++i )
        {
            if ( m_serveInOverlay )
                m_renderer->ServeTextureRequests( *m_drawData[ i ] );
            if ( !m_renderer->Render( drawContext, *m_drawData[ i ] ) )
                ++renderFailures;
            drawCalls += m_renderer->GetDrawCallCount();
        }
    }

    TRenderer* m_renderer;
    TDrawDataVector m_drawData;
    bool m_serveInOverlay;
    UInt32 renderFailures;
    UInt32 frames;
    UInt32 drawCalls;
};

/*-------------------------------------------------------------------------*/

/** A window with an overlay that draws through a renderer: made and taken down with the cases */
class CRenderWindow
{
    public:

    CRenderWindow( void ) : m_window(), m_context( GUCEF_NULL ), m_overlay(), m_renderer( GUCEF_NULL ), m_registered( false ) {}

    ~CRenderWindow()
    {
        TearDown();
    }

    bool SetUp( const char* rendererName, EWindowMode mode, UInt32 width = 64, UInt32 height = 48 )
    {
        m_window = MakeWindow( rendererName, mode, width, height );
        m_context = AsContext( m_window );
        if ( GUCEF_NULL == m_context )
            return false;
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
            m_renderer = GUCEF_NEW TRenderer();
            if ( !m_renderer->Initialize( Ogre::Root::getSingleton().getRenderSystem() ) )
                return false;
        }
        m_overlay.m_renderer = m_renderer;
        m_registered = m_context->RegisterOverlay( &m_overlay );
        return m_registered;
    }

    void TearDown( void )
    {
        if ( m_registered && GUCEF_NULL != m_context )
            m_context->UnregisterOverlay( &m_overlay );
        m_registered = false;
        m_overlay.m_renderer = GUCEF_NULL;
        m_overlay.m_drawData.clear();
        if ( GUCEF_NULL != m_renderer )
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
            GUCEF_DELETE m_renderer;
            m_renderer = GUCEF_NULL;
        }
        DestroyWindow( m_window );
        m_context = GUCEF_NULL;
    }

    /** Draws the draw data in a frame and reads the picture back */
    bool Capture( ImDrawData* first, IMAGE::TPixelMapPtr& pixels, ImDrawData* second = GUCEF_NULL )
    {
        m_overlay.m_drawData.clear();
        if ( GUCEF_NULL != first )
            m_overlay.m_drawData.push_back( first );
        if ( GUCEF_NULL != second )
            m_overlay.m_drawData.push_back( second );
        const UInt32 failuresBefore = m_overlay.renderFailures;
        const bool captured = m_context->RenderFrame( &pixels ) && failuresBefore == m_overlay.renderFailures;
        m_overlay.m_drawData.clear();
        return captured;
    }

    TRenderer& Renderer( void ) { return *m_renderer; }

    GUI::TWindowContextPtr m_window;
    TWindowContext* m_context;
    CRendererOverlay m_overlay;

    private:

    TRenderer* m_renderer;
    bool m_registered;
};

/*-------------------------------------------------------------------------*/

/** Number of pixels of the rectangle of the picture whose red channel is at least 'minimum' */
UInt32
CountBright( const IMAGE::TPixelMapPtr& pixels, UInt32 left, UInt32 top, UInt32 right, UInt32 bottom, UInt8 minimum )
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( pixels.IsNULL() )
        return 0;
    for ( UInt32 y=top; y<bottom && y<pixels->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=left; x<right && x<pixels->GetWidthInPixels(); ++x )
        {
            const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
            if ( data[ 0 ] >= minimum )
                ++count;
        }
    }
    return count;
}

/** The channel of a pixel of the picture, 0 for red, 1 for green, 2 for blue */
UInt32
GetChannel( const IMAGE::TPixelMapPtr& pixels, UInt32 x, UInt32 y, UInt32 channel )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return data[ channel ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestRendererCases( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode )
{GUCEF_TRACE;

    const CORE::CString label = CORE::CString( rendererName ) + ( WINDOWMODE_OFFSCREEN == mode ? " offscreen" : " on XWinGL" );
    const CORE::CString prefix = CORE::CString( "ImGuiOgreNextRenderer " ) + label + ": ";
    CWindowSystems systems;
    CORE::CString reasonText;
    const bool ready = systems.SetUp( rendererName, renderSystemPlugin, mode, reasonText );
    const char* reason = reasonText.C_String();
    if ( ready )
        LoadBesideApplication( "fontpluginFREETYPE", FontPluginGroup );

    // the GL3Plus render system keeps its main context in the first window it made: a Root whose last window is closed
    // cannot take a new one, so the first window stays for all cases
    GUI::TWindowContextPtr primaryWindow;
    if ( ready )
        primaryWindow = MakeWindow( rendererName, mode, 32, 32 );

    GUCEF_TESTFW_TESTCASE( ( prefix + "the renderer starts with the straight alpha GUI material of guidriverOgreNext and refuses a missing render system" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            ASSERT_TRUE( renderer.IsInitialized() );
            ASSERT_TRUE( GUIDRIVEROGRENEXT::COgreNextGuiMaterial::BLENDMODE_STRAIGHT == renderer.GetMaterial().GetBlendMode() );
            ASSERT_FALSE( renderer.GetMaterial().GetNearestFiltering() );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetMaterial().GetWhiteTexture() );
            ASSERT_TRUE( renderer.GetIndexNarrowingEnabled() );
            ASSERT_TRUE( 0 == renderer.GetTextureCount() && 0 == renderer.GetBufferGrowCount() );

            TRenderer unmade;
            ASSERT_FALSE( unmade.Initialize( GUCEF_NULL ) );
            ASSERT_FALSE( unmade.IsInitialized() );
            GUIDRIVEROGRENEXT::COgreNextGuiDrawContext noContext;
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &unmade ) );
            ImDrawData* drawData = scene.Build( &SceneRectangles, GUCEF_NULL );
            ASSERT_FALSE( unmade.Render( noContext, *drawData ) );
            ASSERT_TRUE( unmade.ServeTextureRequests( *drawData ) );

            // no GUI pass is current here: there is nothing to begin drawing in
            ASSERT_FALSE( renderer.Render( noContext, *drawData ) );
            ASSERT_TRUE( renderer.GetLastRenderFailed() );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the font atlas is made as a texture while the render pass is open, text is drawn from it, later frames make nothing new, the atlas is destroyed with the context" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            {
                CImGuiScene scene;
                ASSERT_TRUE( scene.Create( &renderer ) );

                ImDrawData* drawData = scene.Build( &SceneText, GUCEF_NULL );
                ASSERT_TRUE( 1 == drawData->Textures->Size && ImTextureStatus_WantCreate == (*drawData->Textures)[ 0 ]->Status );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( rig.Capture( drawData, pixels ) );
                ASSERT_TRUE( 1 == renderer.GetTexturesCreated() && 1 == renderer.GetTextureCount() );
                ASSERT_TRUE( ImTextureStatus_OK == (*drawData->Textures)[ 0 ]->Status );
                ASSERT_TRUE( ImTextureID_Invalid != (*drawData->Textures)[ 0 ]->TexID );
                ASSERT_TRUE( renderer.GetDrawCallCount() >= 1 );
                ASSERT_TRUE( CountBright( pixels, 0, 0, 24, 18, 128 ) >= 8 );
                ASSERT_TRUE( 0 == CountBright( pixels, 0, 24, 64, 48, 8 ) );

                const UInt32 psoCount = renderer.GetMaterial().GetNumPipelineStateObjects();
                const UInt32 growCount = renderer.GetBufferGrowCount();
                for ( UInt32 frame=0; frame<4; ++frame )
                {
                    drawData = scene.Build( &SceneText, GUCEF_NULL );
                    ASSERT_TRUE( rig.Capture( drawData, pixels ) );
                    ASSERT_TRUE( CountBright( pixels, 0, 0, 24, 18, 128 ) >= 8 );
                }
                ASSERT_TRUE( 1 == renderer.GetTexturesCreated() && 0 == renderer.GetTexturesUpdated() );
                ASSERT_TRUE( psoCount == renderer.GetMaterial().GetNumPipelineStateObjects() );
                ASSERT_TRUE( growCount == renderer.GetBufferGrowCount() );
                ASSERT_TRUE( 0 == rig.m_overlay.renderFailures );
            }
            ASSERT_TRUE( 0 == renderer.GetTextureCount() && 1 == renderer.GetTexturesDestroyed() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "colours are blended with straight alpha, over each other in the order of the draw list" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &rig.Renderer() ) );
            ImDrawData* drawData = scene.Build( &SceneRectangles, GUCEF_NULL );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( 1 == rig.Renderer().GetDrawCallCount() );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 12, 5, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 25, 5, 0, 128, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 42, 5, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 47, 5, 0, 128, 128, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 52, 5, 0, 128, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 20, 0, 0, 0 ) );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the clip rectangle of a draw command is the scissor of its draw call, the right and bottom edges excluded" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &rig.Renderer() ) );
            ImDrawData* drawData = scene.Build( &SceneClipped, GUCEF_NULL );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 14, 14, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 4, 10, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 4, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 10, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 15, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 20, 0, 0, 0 ) );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture is made with its pixels, a rectangle that changed is the only part that is uploaded again, and a texture that is not used is destroyed" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            rig.m_overlay.m_serveInOverlay = false;
            TRenderer& renderer = rig.Renderer();
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &renderer ) );

            ImTextureData* texture = scene.MakeTexture( 8, 8, 255, 0, 0, 255 );
            CSceneData data;
            data.textureRef = texture->GetTexRef();
            data.left = 0.0f;
            data.top = 0.0f;
            data.right = 16.0f;
            data.bottom = 16.0f;
            ImDrawData* drawData = scene.Build( &SceneImage, &data );
            const UInt32 createdBefore = renderer.GetTexturesCreated();
            ASSERT_TRUE( renderer.ServeTextureRequests( *drawData ) );
            // the texture and the font atlas of the context
            ASSERT_TRUE( createdBefore + 2 == renderer.GetTexturesCreated() && 2 == renderer.GetTextureCount() );
            ASSERT_TRUE( ImTextureStatus_OK == texture->Status && ImTextureID_Invalid != texture->TexID );
            ASSERT_TRUE( TRenderer::GetTextureId( TRenderer::GetOgreTexture( texture->TexID ) ) == texture->TexID );
            ASSERT_TRUE( 8 == TRenderer::GetOgreTexture( texture->TexID )->getWidth() && 8 == TRenderer::GetOgreTexture( texture->TexID )->getHeight() );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 8, 8, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 2, 2, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 14, 14, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 8, 0, 0, 0 ) );

            // the texels 2..5 of both axes change: the picture is twice as large
            scene.UpdateRectangle( *texture, 2, 2, 4, 4, 0, 0, 255, 255 );
            drawData = scene.Build( &SceneImage, &data );
            ASSERT_TRUE( renderer.ServeTextureRequests( *drawData ) );
            ASSERT_TRUE( 1 == renderer.GetTexturesUpdated() && createdBefore + 2 == renderer.GetTexturesCreated() && ImTextureStatus_OK == texture->Status );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 8, 8, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 6, 6, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 8, 2, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 8, 13, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 2, 8, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 13, 8, 255, 0, 0 ) );

            // the texture that is not used any more
            const UInt32 existing = renderer.GetTextureCount();
            scene.ScheduleDestroy( *texture );
            drawData = scene.Build( &SceneEmpty, GUCEF_NULL );
            ASSERT_TRUE( ImTextureStatus_WantDestroy == texture->Status );
            ASSERT_TRUE( renderer.ServeTextureRequests( *drawData ) );
            ASSERT_TRUE( 1 == renderer.GetTexturesDestroyed() && ImTextureStatus_Destroyed == texture->Status && ImTextureID_Invalid == texture->TexID );
            ASSERT_TRUE( existing - 1 == renderer.GetTextureCount() );
            scene.DropTexture( texture );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture of the application is shown with the id of its pointer and is not owned by the renderer" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            Ogre::TextureGpu* own = MakeSolidTexture( "ImGuiOgreNextTest/Own", 8, 8, 0, 200, 0, 255 );
            ASSERT_TRUE( GUCEF_NULL != own );
            {
                CImGuiScene scene;
                ASSERT_TRUE( scene.Create( &renderer ) );
                CSceneData data;
                data.textureRef = ImTextureRef( TRenderer::GetTextureId( own ) );
                data.left = 0.0f;
                data.top = 0.0f;
                data.right = 20.0f;
                data.bottom = 20.0f;
                ASSERT_TRUE( TRenderer::GetOgreTexture( data.textureRef._TexID ) == own );
                ImDrawData* drawData = scene.Build( &SceneImage, &data );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( rig.Capture( drawData, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 200, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 25, 10, 0, 0, 0 ) );
                ASSERT_TRUE( GUCEF_NULL == TRenderer::GetOgreTexture( ImTextureID_Invalid ) );
            }
            ASSERT_TRUE( 0 == renderer.GetTextureCount() );
            rig.TearDown();
            ASSERT_TRUE( TextureExists( "ImGuiOgreNextTest/Own" ) );
            DestroyTexture( own );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "indices are 16 bits wide when the lists fit and 32 bits wide when a list has more than 65536 vertices or narrowing is off, with every draw right" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &renderer ) );
            IMAGE::TPixelMapPtr pixels;
            CSceneData small;
            small.count = 20;
            CSceneData large;
            large.count = 17000;

            ImDrawData* drawData = scene.Build( &SceneManyRectangles, &small );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( renderer.IsIndexBuffer16Bit() );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) && PixelIs( pixels, 25, 25, 0, 0, 255 ) && PixelIs( pixels, 60, 44, 0, 255, 0 ) );

            // more than 65536 vertices in the list: the last indices do not fit in 16 bits
            drawData = scene.Build( &SceneManyRectangles, &large );
            ASSERT_TRUE( drawData->TotalVtxCount > 65536 );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_FALSE( renderer.IsIndexBuffer16Bit() );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) && PixelIs( pixels, 25, 25, 0, 0, 255 ) && PixelIs( pixels, 60, 44, 0, 255, 0 ) );

            // the buffer stays wide for the small lists that follow, until narrowing is asked for again
            const UInt32 growCount = renderer.GetBufferGrowCount();
            drawData = scene.Build( &SceneManyRectangles, &small );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_FALSE( renderer.IsIndexBuffer16Bit() );
            ASSERT_TRUE( growCount == renderer.GetBufferGrowCount() );
            ASSERT_TRUE( PixelIs( pixels, 25, 25, 0, 0, 255 ) );

            renderer.SetIndexNarrowingEnabled( true );
            drawData = scene.Build( &SceneManyRectangles, &small );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( renderer.IsIndexBuffer16Bit() );
            ASSERT_TRUE( PixelIs( pixels, 25, 25, 0, 0, 255 ) );

            renderer.SetIndexNarrowingEnabled( false );
            ASSERT_FALSE( renderer.GetIndexNarrowingEnabled() );
            drawData = scene.Build( &SceneManyRectangles, &small );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_FALSE( renderer.IsIndexBuffer16Bit() );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) && PixelIs( pixels, 25, 25, 0, 0, 255 ) && PixelIs( pixels, 60, 44, 0, 255, 0 ) );
            ASSERT_TRUE( 0 == rig.m_overlay.renderFailures );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "two draws in one frame use their own part of the buffers, a buffer that is too small is made again in the frame and later frames do not grow it" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            CImGuiScene sceneA;
            CImGuiScene sceneB;
            ASSERT_TRUE( sceneA.Create( &renderer ) );
            ASSERT_TRUE( sceneB.Create( &renderer ) );
            CSceneData large;
            large.count = 17000;
            IMAGE::TPixelMapPtr pixels;

            ImDrawData* drawA = sceneA.Build( &SceneRectangles, GUCEF_NULL );
            ImDrawData* drawB = sceneB.Build( &SceneManyRectangles, &large );
            ASSERT_TRUE( rig.Capture( drawA, pixels, drawB ) );
            ASSERT_TRUE( renderer.GetBufferGrowCount() >= 2 );
            ASSERT_TRUE( renderer.GetVertexBufferCapacity() >= (UInt32) ( drawB->TotalVtxCount ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) );      // the first draw is red in both
            ASSERT_TRUE( PixelIs( pixels, 25, 25, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 47, 5, 0, 128, 128, 3 ) );

            // the same two draws in later frames fit
            const UInt32 growCount = renderer.GetBufferGrowCount();
            const UInt32 psoCount = renderer.GetMaterial().GetNumPipelineStateObjects();
            for ( UInt32 frame=0; frame<3; ++frame )
            {
                drawA = sceneA.Build( &SceneRectangles, GUCEF_NULL );
                drawB = sceneB.Build( &SceneManyRectangles, &large );
                ASSERT_TRUE( rig.Capture( drawA, pixels, drawB ) );
                ASSERT_TRUE( PixelIs( pixels, 25, 25, 0, 0, 255 ) );
                ASSERT_TRUE( PixelIs( pixels, 47, 5, 0, 128, 128, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 60, 44, 0, 255, 0 ) );
            }
            ASSERT_TRUE( growCount == renderer.GetBufferGrowCount() );
            ASSERT_TRUE( psoCount == renderer.GetMaterial().GetNumPipelineStateObjects() );
            ASSERT_TRUE( 0 == rig.m_overlay.renderFailures );
            sceneA.Shutdown();
            sceneB.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the sampler callbacks switch between point and linear sampling, and the state is linear again after the draw" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            CImGuiScene scene;
            ASSERT_TRUE( scene.Create( &renderer ) );

            // two texels wide: red on the left, blue on the right
            ImTextureData* texture = scene.MakeTexture( 2, 2, 255, 0, 0, 255 );
            CImGuiScene::FillRectangle( *texture, 1, 0, 1, 2, 0, 0, 255, 255 );
            CSceneData data;
            data.textureRef = texture->GetTexRef();
            ImDrawData* drawData = scene.Build( &SceneSamplers, &data );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 10, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 0, 255 ) );
            ASSERT_TRUE( GetChannel( pixels, 39, 10, 2 ) > 40 && GetChannel( pixels, 39, 10, 0 ) > 40 );
            ASSERT_TRUE( GetChannel( pixels, 40, 10, 2 ) > 40 && GetChannel( pixels, 40, 10, 0 ) > 40 );
            ASSERT_FALSE( renderer.GetMaterial().GetNearestFiltering() );

            scene.ScheduleDestroy( *texture );
            drawData = scene.Build( &SceneEmpty, GUCEF_NULL );
            ASSERT_TRUE( rig.Capture( drawData, pixels ) );
            ASSERT_TRUE( ImTextureStatus_Destroyed == texture->Status );
            scene.DropTexture( texture );
            scene.Shutdown();
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    DestroyWindow( primaryWindow );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( FontPluginGroup );
}

}

/*-------------------------------------------------------------------------*/

void
PerformImGuiOgreNextRendererTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "guidriverImGuiOgreNext.Renderer" );

    const EWindowMode mode = GetWindowMode();
    if ( WINDOWMODE_NONE == mode )
    {
        GUCEF_TESTFW_TESTCASE( "ImGuiOgreNextRenderer: windows are made only with GUCEF_TEST_X11_WINDOWS=1 on a display (a server for tests such as Xvfb), or without a display" )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0, no GUCEF_TEST_X11_WINDOWS=1 or not a Linux build" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    // one Root per render system: the Root keeps the render system and the interface (GLX or headless EGL) it was made with
    TestRendererCases( "OpenGL", "OgreNextRenderSystem_GL3Plus", mode );
    TestRendererCases( "Vulkan", "OgreNextRenderSystem_Vulkan", mode );
}

/*-------------------------------------------------------------------------*/
