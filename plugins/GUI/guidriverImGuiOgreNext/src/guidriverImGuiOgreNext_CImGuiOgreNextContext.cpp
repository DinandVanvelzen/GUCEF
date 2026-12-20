/*
 *  guidriverImGuiOgreNext: gucefGUI driver ImGuiOgreNext: Dear ImGui drawn through OgreNext over the 3D scene of an OgreNext window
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpu.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#ifndef GUIDRIVERIMGUI_CIMGUICONTEXTSCOPE_H
#include "guidriverImGui_CImGuiContextScope.h"
#define GUIDRIVERIMGUI_CIMGUICONTEXTSCOPE_H
#endif /* GUIDRIVERIMGUI_CIMGUICONTEXTSCOPE_H ? */

#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderer.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CImGuiOgreNextContext::ClassTypeName = "GUCEF::GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextContext";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImGuiOgreNextContext::CImGuiOgreNextContext( GUIDRIVERIMGUI::CImGuiDriver* driver, GUI::TWindowContextPtr windowContext )
    : GUIDRIVERIMGUI::CImGuiContext( driver, windowContext )
    , GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
    , m_renderer( GUCEF_NULL )
    , m_ogreNextTextures()
    , m_retiredTextures()
    , m_drawData( GUCEF_NULL )
    , m_overlayDrawCount( 0 )
    , m_registered( false )
{GUCEF_TRACE;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* window = GetOgreNextWindowContext();
    if ( !IsReady() || GUCEF_NULL == window )
        return;
    Ogre::Root* root = window->GetOgreNextRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return;

    m_renderer = GUCEF_NEW CImGuiOgreNextRenderer();
    if ( !m_renderer->Initialize( root->getRenderSystem() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextContext: The GUI material of OgreNext could not be made" );
        GUCEF_DELETE m_renderer;
        m_renderer = GUCEF_NULL;
        return;
    }

    // the standard draw callbacks of this renderer: the retained painter adds them to its draw lists, Render() recognizes them
    GUIDRIVERIMGUI::CImGuiContextScope scope( GetImGuiContext() );
    ImGuiIO& io = ImGui::GetIO();
    io.BackendRendererName = "gucefGUI OgreNext";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    ImGuiPlatformIO& platformIO = ImGui::GetPlatformIO();
    platformIO.DrawCallback_SetSamplerLinear = &CImGuiOgreNextRenderer::SetSamplerLinearCallback;
    platformIO.DrawCallback_SetSamplerNearest = &CImGuiOgreNextRenderer::SetSamplerNearestCallback;
    platformIO.DrawCallback_ResetRenderState = &CImGuiOgreNextRenderer::ResetRenderStateCallback;

    if ( m_renderer->AreEffectsAvailable() )
        SetGpuEffectsSupported( true, m_renderer->GetEffectNote() );

    m_registered = window->RegisterOverlay( this );
    if ( !m_registered )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextContext: The OgreNext window did not take the overlay" );
    }
}

/*-------------------------------------------------------------------------*/

CImGuiOgreNextContext::~CImGuiOgreNextContext()
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // no more drawing in the window, then the widgets, the textures and the buffers, then the base releases the rest
    if ( m_registered )
    {
        GUIDRIVEROGRENEXT::COgreNextWindowContext* window = GetOgreNextWindowContext();
        if ( GUCEF_NULL != window )
            window->UnregisterOverlay( this );
        m_registered = false;
    }
    m_drawData = GUCEF_NULL;
    DestroyAllWidgets();
    ShutdownRenderer();
    m_ogreNextTextures.clear();
    GUCEF_DELETE m_renderer;
    m_renderer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImGuiOgreNextContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::IsRendererReady( void ) const
{GUCEF_TRACE;

    return m_registered && GUCEF_NULL != m_renderer && m_renderer->IsInitialized();
}

/*-------------------------------------------------------------------------*/

CImGuiOgreNextRenderer*
CImGuiOgreNextContext::GetRenderer( void ) const
{GUCEF_TRACE;

    return m_renderer;
}

/*-------------------------------------------------------------------------*/

GUIDRIVEROGRENEXT::COgreNextWindowContext*
CImGuiOgreNextContext::GetOgreNextWindowContext( void ) const
{GUCEF_TRACE;

    GUI::TWindowContextPtr window = GetWindowContext();
    if ( window.IsNULL() || GUIDRIVEROGRENEXT::COgreNextWindowContext::ClassTypeName != window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< GUIDRIVEROGRENEXT::COgreNextWindowContext* >( window.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

ImTextureRef
CImGuiOgreNextContext::GetTextureRef( Ogre::TextureGpu* texture ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == texture )
        return ImTextureRef();
    return ImTextureRef( CImGuiOgreNextRenderer::GetTextureId( texture ) );
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::RegisterOgreNextTexture( const CORE::CString& alias, Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( alias.IsNULLOrEmpty() || GUCEF_NULL == texture )
        return false;

    TOgreNextTextureMap::iterator existing = m_ogreNextTextures.find( alias );
    const bool known = existing != m_ogreNextTextures.end();
    if ( known && existing->second != texture )
        RetireTexture( existing->second );
    // a texture that is made at the place of a retired one is not the retired one
    for ( size_t i=0; i<m_retiredTextures.size(); ++i )
    {
        if ( m_retiredTextures[ i ] == texture )
        {
            m_retiredTextures.erase( m_retiredTextures.begin() + i );
            break;
        }
    }
    m_ogreNextTextures[ alias ] = texture;
    if ( known )
        return UpdateImage( alias );

    // the image the drawing commands name: one pixel, so the whole texture is its source rectangle (0, 0, 1, 1)
    IMAGE::TPixelMapPtr placeholder( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( placeholder->GetDataPtr() );
    data[ 0 ] = data[ 1 ] = data[ 2 ] = 0;
    data[ 3 ] = 255;
    if ( !RegisterImage( alias, placeholder ) )
    {
        m_ogreNextTextures.erase( alias );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::UnregisterOgreNextTexture( const CORE::CString& alias )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    TOgreNextTextureMap::iterator i = m_ogreNextTextures.find( alias );
    if ( i == m_ogreNextTextures.end() )
        return false;
    RetireTexture( (*i).second );
    m_ogreNextTextures.erase( i );
    return UnregisterImage( alias );
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextContext::RetireTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_retiredTextures.size(); ++i )
        if ( m_retiredTextures[ i ] == texture )
            return;
    m_retiredTextures.push_back( texture );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CImGuiOgreNextContext::GetRegisteredOgreNextTexture( const CORE::CString& alias ) const
{GUCEF_TRACE;

    TOgreNextTextureMap::const_iterator i = m_ogreNextTextures.find( alias );
    if ( i == m_ogreNextTextures.end() )
        return GUCEF_NULL;
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::GetBackendImageTextureRef( const CORE::CString& reference, ImTextureRef& textureRef ) const
{GUCEF_TRACE;

    if ( m_ogreNextTextures.empty() )
        return false;
    TOgreNextTextureMap::const_iterator i = m_ogreNextTextures.find( reference );
    if ( i == m_ogreNextTextures.end() )
        return false;
    textureRef = GetTextureRef( (*i).second );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextContext::GetSampledRenderTextures( TTextureGpuVector& textures ) const
{GUCEF_TRACE;

    TOgreNextTextureMap::const_iterator i = m_ogreNextTextures.begin();
    while ( i != m_ogreNextTextures.end() )
    {
        textures.push_back( (*i).second );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiOgreNextContext::GetOverlayDrawCount( void ) const
{GUCEF_TRACE;

    return m_overlayDrawCount;
}

/*-------------------------------------------------------------------------*/

Int32
CImGuiOgreNextContext::GetOverlayOrder( void ) const
{GUCEF_TRACE;

    return GetLayer();
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::OnRendererNewFrame( void )
{GUCEF_TRACE;

    // the draw data of the last frame goes with the new frame
    m_drawData = GUCEF_NULL;
    return IsRendererReady();
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::RenderDrawData( ImDrawData& drawData )
{GUCEF_TRACE;

    if ( !IsRendererReady() )
        return false;

    // the textures and the programs of effects now, outside of a render pass; the drawing when the window draws its
    // overlays; the logical picture goes to the present rectangle
    const bool served = m_renderer->ServeTextureRequests( drawData );
    if ( m_renderer->AreEffectsAvailable() )
    {
        for ( int i=0; i<drawData.CmdLists.Size; ++i )
        {
            const ImDrawList* drawList = drawData.CmdLists[ i ];
            for ( int c=0; c<drawList->CmdBuffer.Size; ++c )
            {
                const ImDrawCmd& command = drawList->CmdBuffer[ c ];
                if ( &CImGuiContext::EffectDrawCallback != command.UserCallback || GUCEF_NULL == command.UserCallbackData )
                    continue;
                const CEffectDraw* draw = static_cast< const CEffectDraw* >( command.UserCallbackData );
                if ( GUCEF_NULL != draw->GetContext() )
                    m_renderer->PrepareEffect( *draw->GetContext(), draw->GetEffect(), draw->GetParameters() );
            }
        }
    }
    SetDrawDataMapping( drawData, GetPresentMapping() );
    m_drawData = &drawData;
    return served;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextContext::RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( !IsRendererReady() || GUCEF_NULL == m_drawData || !m_drawData->Valid )
        return;

    m_renderer->Render( drawContext, *m_drawData, &m_retiredTextures );
    m_retiredTextures.clear();
    m_renderer->CollectUnusedEffects( *this );
    if ( !drawContext.IsCapture() )
        ++m_overlayDrawCount;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::RenderDrawDataOffscreen( ImDrawData& drawData, UInt32 width, UInt32 height, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* window = GetOgreNextWindowContext();
    if ( !IsRendererReady() || GUCEF_NULL == window )
        return false;

    // this draw data alone into a render texture, on opaque black; the mapping to the target is set
    const ImDrawData* previous = m_drawData;
    m_drawData = &drawData;
    const bool captured = window->CaptureOverlay( *this, width, height, true, pixels );
    m_drawData = previous;
    return captured;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextContext::CapturePresentedFrame( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* window = GetOgreNextWindowContext();
    if ( GUCEF_NULL == window )
        return false;
    return window->RenderFrame( &pixels );
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextContext::OnEffectDraw( const CEffectDraw& draw, const ::ImDrawCmd& command )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_renderer && GUCEF_NULL != draw.GetContext() )
        m_renderer->DrawEffect( *draw.GetContext(), draw.GetEffect(), draw.GetParameters(), draw.GetLeft(), draw.GetTop(), draw.GetRight(), draw.GetBottom(), draw.GetWidth(), draw.GetHeight(), draw.GetScale(), draw.GetOpacity(), command );
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextContext::ReleaseRenderer( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == m_renderer )
        return;
    m_drawData = GUCEF_NULL;
    m_renderer->DestroyTextures( ImGui::GetPlatformIO().Textures );
    m_renderer->Release();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
