/*
 *  guidriverImGuiOgreNext: gucefGUI driver drawing Dear ImGui through OgreNext, over the 3D scene of an OgreNext window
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

#include <stddef.h>
#include <string.h>
#include <math.h>

#include "OgreRenderSystem.h"
#include "OgreRenderPassDescriptor.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "OgreException.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"
#include "Vao/OgreIndexBufferPacked.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUIDRIVEROGRENEXT::COgreNextGuiMaterial TMaterial;

const UInt32 MinimumVertexCapacity = 5000;
const UInt32 MinimumIndexCapacity = 10000;

/** The most vertices a list can have for its indices to fit in 16 bits */
const UInt32 MaximumNarrowVertexCount = 65536;

/** The elements of ImDrawVert: position, texture coordinate, colour */
Ogre::VertexElement2Vec
MakeVertexElements( void )
{GUCEF_TRACE;

    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
    return elements;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImGuiOgreNextRenderer::CImGuiOgreNextRenderer( void )
    : m_material( TMaterial::BLENDMODE_STRAIGHT )
    , m_effects()
    , m_renderSystem( GUCEF_NULL )
    , m_activeDrawData( GUCEF_NULL )
    , m_activeTargetWidth( 0 )
    , m_activeTargetHeight( 0 )
    , m_skippedEffectDraws( 0 )
    , m_textures()
    , m_vertexBuffer( GUCEF_NULL )
    , m_indexBuffer( GUCEF_NULL )
    , m_vao( GUCEF_NULL )
    , m_vertexCapacity( 0 )
    , m_indexCapacity( 0 )
    , m_verticesInFrame( 0 )
    , m_indicesInFrame( 0 )
    , m_verticesDemand( 0 )
    , m_indicesDemand( 0 )
    , m_bufferFrame( 0 )
    , m_bufferFrameValid( false )
    , m_vertices( GUCEF_NULL )
    , m_indices( GUCEF_NULL )
    , m_index16( false )
    , m_narrowIndices( true )
    , m_wideIndicesNeeded( false )
    , m_passEnded( false )
    , m_textureCounter( 0 )
    , m_texturesCreated( 0 )
    , m_texturesUpdated( 0 )
    , m_texturesDestroyed( 0 )
    , m_drawCalls( 0 )
    , m_totalDrawCalls( 0 )
    , m_growCount( 0 )
    , m_lastRenderFailed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImGuiOgreNextRenderer::~CImGuiOgreNextRenderer()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::Initialize( Ogre::RenderSystem* renderSystem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( m_material.IsInitialized() )
        return true;
    if ( GUCEF_NULL == renderSystem || !m_material.Initialize( renderSystem ) )
        return false;
    m_material.SetNearestFiltering( false );
    m_renderSystem = renderSystem;
    if ( m_effects.Initialise( m_material ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext GUI effects: " << m_effects.GetNote() );
    }
    else
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext GUI effects are not drawn: " << m_effects.GetNote() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::AreEffectsAvailable( void ) const
{GUCEF_TRACE;

    return m_effects.IsAvailable();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImGuiOgreNextRenderer::GetEffectNote( void ) const
{GUCEF_TRACE;

    return m_effects.GetNote();
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::PrepareEffect( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    return m_effects.IsAvailable() && m_effects.Prepare( context, effectName, parameters );
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::CollectUnusedEffects( GUI::CGUIContext& context )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    m_effects.CollectUnused( context );
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiOgreNextRenderer::GetEffectProgramCount( void ) const
{GUCEF_TRACE;

    return m_effects.GetProgramCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiOgreNextRenderer::GetEffectTextureCount( void ) const
{GUCEF_TRACE;

    return m_effects.GetTextureCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiOgreNextRenderer::GetSkippedEffectDrawCount( void ) const
{GUCEF_TRACE;

    return m_skippedEffectDraws;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::MakeScissor( const ImDrawData& drawData, const ImDrawCmd& command, Int32 targetWidth, Int32 targetHeight,
                                     Int32& x, Int32& y, Int32& width, Int32& height )
{GUCEF_TRACE;

    // the clip rectangle in pixels of the target, to the pixels whose centre is inside it (left and top edges
    // included, right and bottom edges not: the rule of the fills) and cut to the target
    long scissorLeft = (long) ceilf( ( command.ClipRect.x - drawData.DisplayPos.x ) * drawData.FramebufferScale.x - 0.5f );
    long scissorTop = (long) ceilf( ( command.ClipRect.y - drawData.DisplayPos.y ) * drawData.FramebufferScale.y - 0.5f );
    long scissorRight = (long) ceilf( ( command.ClipRect.z - drawData.DisplayPos.x ) * drawData.FramebufferScale.x - 0.5f );
    long scissorBottom = (long) ceilf( ( command.ClipRect.w - drawData.DisplayPos.y ) * drawData.FramebufferScale.y - 0.5f );
    if ( scissorLeft < 0 ) scissorLeft = 0;
    if ( scissorTop < 0 ) scissorTop = 0;
    if ( scissorRight > (long) targetWidth ) scissorRight = (long) targetWidth;
    if ( scissorBottom > (long) targetHeight ) scissorBottom = (long) targetHeight;
    if ( scissorRight <= scissorLeft || scissorBottom <= scissorTop )
        return false;
    x = (Int32) scissorLeft;
    y = (Int32) scissorTop;
    width = (Int32) ( scissorRight - scissorLeft );
    height = (Int32) ( scissorBottom - scissorTop );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::DrawEffect( GUI::CGUIContext& context, const CORE::CString& effect, const GUI::CEffectParameters& parameters,
                                    float left, float top, float right, float bottom, float width, float height, float scale, float opacity,
                                    const ImDrawCmd& command )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_activeDrawData || !m_effects.IsAvailable() )
        return false;
    Int32 x = 0, y = 0, w = 0, h = 0;
    if ( !MakeScissor( *m_activeDrawData, command, m_activeTargetWidth, m_activeTargetHeight, x, y, w, h ) )
        return false;
    m_material.SetScissor( true, x, y, w, h );
    if ( m_effects.DrawRectangle( context, effect, parameters, left, top, right, bottom, width, height, scale, opacity ) )
        return true;
    ++m_skippedEffectDraws;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_material.IsInitialized();
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::Release( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        if ( !m_textures.empty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: Released while " << (UInt32) m_textures.size() << " textures of Dear ImGui still exist" );
            TTextureSet textures = m_textures;
            for ( TTextureSet::iterator i = textures.begin(); i != textures.end(); ++i )
                DestroyTexture( *i );
        }
        m_effects.Release();
        ReleaseBuffers();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: Release failed: " << e.getFullDescription().c_str() );
    }
    m_material.Release();
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::ReleaseBuffers( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_renderSystem )
    {
        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
        if ( GUCEF_NULL != m_vao )
            vaoManager->destroyVertexArrayObject( m_vao );
        // the persistent mapping of a dynamic buffer is kept until it is released here
        if ( GUCEF_NULL != m_indexBuffer )
        {
            if ( Ogre::MS_UNMAPPED != m_indexBuffer->getMappingState() )
                m_indexBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyIndexBuffer( m_indexBuffer );
        }
        if ( GUCEF_NULL != m_vertexBuffer )
        {
            if ( Ogre::MS_UNMAPPED != m_vertexBuffer->getMappingState() )
                m_vertexBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyVertexBuffer( m_vertexBuffer );
        }
    }
    m_vao = GUCEF_NULL;
    m_indexBuffer = GUCEF_NULL;
    m_vertexBuffer = GUCEF_NULL;
    m_vertices = GUCEF_NULL;
    m_indices = GUCEF_NULL;
    m_vertexCapacity = 0;
    m_indexCapacity = 0;
    m_verticesInFrame = 0;
    m_indicesInFrame = 0;
    m_verticesDemand = 0;
    m_indicesDemand = 0;
    m_bufferFrameValid = false;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::MakeBuffers( UInt32 vertexCapacity, UInt32 indexCapacity, bool index16 )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    const UInt32 verticesDemand = m_verticesDemand;
    const UInt32 indicesDemand = m_indicesDemand;
    ReleaseBuffers();
    m_verticesDemand = verticesDemand;
    m_indicesDemand = indicesDemand;
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    try
    {
        m_vertexBuffer = vaoManager->createVertexBuffer( MakeVertexElements(), vertexCapacity, Ogre::BT_DYNAMIC_PERSISTENT_COHERENT, GUCEF_NULL, false );
        m_indexBuffer = vaoManager->createIndexBuffer( index16 ? Ogre::IndexBufferPacked::IT_16BIT : Ogre::IndexBufferPacked::IT_32BIT,
                                                       indexCapacity, Ogre::BT_DYNAMIC_PERSISTENT_COHERENT, GUCEF_NULL, false );
        Ogre::VertexBufferPackedVec vertexBuffers;
        vertexBuffers.push_back( m_vertexBuffer );
        m_vao = vaoManager->createVertexArrayObject( vertexBuffers, m_indexBuffer, Ogre::OT_TRIANGLE_LIST );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: The buffers cannot be made: " << e.getFullDescription().c_str() );
        if ( GUCEF_NULL != m_indexBuffer )
            vaoManager->destroyIndexBuffer( m_indexBuffer );
        if ( GUCEF_NULL != m_vertexBuffer )
            vaoManager->destroyVertexBuffer( m_vertexBuffer );
        m_indexBuffer = GUCEF_NULL;
        m_vertexBuffer = GUCEF_NULL;
        m_vao = GUCEF_NULL;
        return false;
    }
    m_vertexCapacity = vertexCapacity;
    m_indexCapacity = indexCapacity;
    m_index16 = index16;
    m_passEnded = true;
    ++m_growCount;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::EnsureBuffers( UInt32 vertexCount, UInt32 indexCount, bool index16 )
{GUCEF_TRACE;

    // a new frame of the VAO manager: the buffers are mapped once, with the slice of this frame
    const UInt32 frame = m_renderSystem->getVaoManager()->getFrameCount();
    if ( m_bufferFrameValid && m_bufferFrame != frame )
        m_bufferFrameValid = false;
    if ( !m_bufferFrameValid )
    {
        m_verticesInFrame = 0;
        m_indicesInFrame = 0;
        m_verticesDemand = 0;
        m_indicesDemand = 0;
    }
    m_verticesDemand += vertexCount;
    m_indicesDemand += indexCount;

    const bool fits = GUCEF_NULL != m_vao && m_index16 == index16 &&
                      m_verticesInFrame + vertexCount <= m_vertexCapacity && m_indicesInFrame + indexCount <= m_indexCapacity;
    if ( !fits )
    {
        // the part of the frame that is drawn already stays valid: the manager lets a destroyed buffer live until the frames in flight are done.
        // The room is for everything this frame asked for, so that the next frame with the same draws fits
        UInt32 vertexCapacity = m_vertexCapacity + m_vertexCapacity / 2;
        UInt32 indexCapacity = m_indexCapacity + m_indexCapacity / 2;
        if ( vertexCapacity < m_verticesDemand )
            vertexCapacity = m_verticesDemand;
        if ( vertexCapacity < MinimumVertexCapacity )
            vertexCapacity = MinimumVertexCapacity;
        if ( indexCapacity < m_indicesDemand )
            indexCapacity = m_indicesDemand;
        if ( indexCapacity < MinimumIndexCapacity )
            indexCapacity = MinimumIndexCapacity;
        if ( !MakeBuffers( vertexCapacity, indexCapacity, index16 ) )
            return false;
        m_bufferFrameValid = false;
        m_verticesInFrame = 0;
        m_indicesInFrame = 0;
    }

    if ( !m_bufferFrameValid )
    {
        m_bufferFrame = frame;
        m_bufferFrameValid = true;
        m_vertices = static_cast< UInt8* >( m_vertexBuffer->map( 0, m_vertexBuffer->getNumElements() ) );
        m_vertexBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );
        m_indices = static_cast< UInt8* >( m_indexBuffer->map( 0, m_indexBuffer->getNumElements() ) );
        m_indexBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );
    }
    return GUCEF_NULL != m_vertices && GUCEF_NULL != m_indices;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::IsRetiredTexture( Ogre::TextureGpu* texture, const GUCEF::vector< Ogre::TextureGpu* >* retiredTextures )
{GUCEF_TRACE;

    if ( GUCEF_NULL == texture || GUCEF_NULL == retiredTextures )
        return false;
    for ( size_t i=0; i<retiredTextures->size(); ++i )
        if ( (*retiredTextures)[ i ] == texture )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CImGuiOgreNextRenderer::GetOgreTexture( ImTextureID textureId )
{GUCEF_TRACE;

    if ( ImTextureID_Invalid == textureId )
        return GUCEF_NULL;
    return reinterpret_cast< Ogre::TextureGpu* >( (size_t) textureId );
}

/*-------------------------------------------------------------------------*/

ImTextureID
CImGuiOgreNextRenderer::GetTextureId( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    if ( GUCEF_NULL == texture )
        return ImTextureID_Invalid;
    return (ImTextureID) reinterpret_cast< size_t >( texture );
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::UploadPixels( Ogre::TextureGpu* texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    const Ogre::PixelFormatGpu format = texture->getPixelFormat();
    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, format );
    if ( GUCEF_NULL == stagingTexture )
        return false;
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, format );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        return false;
    }
    box.copyFrom( rgba, width, height, (UInt32) rowBytes );
    stagingTexture->stopMapRegion();

    Ogre::TextureBox destination = box;
    destination.x = x;
    destination.y = y;
    destination.z = 0;
    stagingTexture->upload( box, texture, 0, GUCEF_NULL, &destination, true );
    textureManager->removeStagingTexture( stagingTexture );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CImGuiOgreNextRenderer::CreateTexture( UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem || 0 == width || 0 == height )
        return GUCEF_NULL;

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    const CORE::CString name = "ImGuiOgreNext/" + CORE::PointerToString( this ) + "/Texture/" + CORE::UInt32ToString( ++m_textureCounter );
    Ogre::TextureGpu* texture = textureManager->createTexture( Ogre::String( name.C_String() ), Ogre::GpuPageOutStrategy::Discard,
                                                               Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    try
    {
        texture->setResolution( width, height );
        texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
        texture->setNumMipmaps( 1u );
        texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
        if ( UploadPixels( texture, 0, 0, width, height, rgba, rowBytes ) )
        {
            m_passEnded = true;
            return texture;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: No staging texture for " << width << "x" << height << " pixels" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: A texture cannot be made: " << e.getFullDescription().c_str() );
    }
    textureManager->destroyTexture( texture );
    m_passEnded = true;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::DestroyTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    if ( GUCEF_NULL == texture )
        return;

    // a draw that has not reached the GPU yet may still use it: the texture manager keeps it until the frame is done
    if ( m_textures.erase( texture ) > 0 && GUCEF_NULL != m_renderSystem )
        m_renderSystem->getTextureGpuManager()->destroyTexture( texture );
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::ServeTextureRequests( ImDrawData& drawData )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == drawData.Textures || GUCEF_NULL == m_renderSystem )
        return true;

    bool success = true;
    for ( int i=0; i<drawData.Textures->Size; ++i )
    {
        ImTextureData* texture = (*drawData.Textures)[ i ];
        if ( GUCEF_NULL == texture || ImTextureStatus_OK == texture->Status || ImTextureStatus_Destroyed == texture->Status )
            continue;

        try
        {
            if ( ImTextureStatus_WantCreate == texture->Status )
            {
                if ( ImTextureFormat_RGBA32 != texture->Format )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: A texture of Dear ImGui has a format other than RGBA32, it is not shown" );
                    texture->SetStatus( ImTextureStatus_OK );
                    success = false;
                    continue;
                }

                Ogre::TextureGpu* ogreTexture = CreateTexture( (UInt32) texture->Width, (UInt32) texture->Height,
                                                               static_cast< const UInt8* >( texture->GetPixels() ), (size_t) texture->Width * 4 );
                if ( GUCEF_NULL == ogreTexture )
                {
                    success = false;
                    texture->SetStatus( ImTextureStatus_Destroyed );
                    continue;
                }
                m_textures.insert( ogreTexture );
                texture->SetTexID( GetTextureId( ogreTexture ) );
                texture->SetStatus( ImTextureStatus_OK );
                ++m_texturesCreated;
            }
            else if ( ImTextureStatus_WantUpdates == texture->Status )
            {
                Ogre::TextureGpu* ogreTexture = GetOgreTexture( texture->TexID );
                if ( GUCEF_NULL != ogreTexture && m_textures.find( ogreTexture ) != m_textures.end() )
                {
                    // the rectangles that changed, from the pixels of the Dear ImGui texture (its rows are as wide as the texture)
                    for ( int r=0; r<texture->Updates.Size; ++r )
                    {
                        const ImTextureRect& rect = texture->Updates[ r ];
                        if ( !UploadPixels( ogreTexture, rect.x, rect.y, rect.w, rect.h, static_cast< const UInt8* >( texture->GetPixelsAt( rect.x, rect.y ) ), (size_t) texture->Width * 4 ) )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: No staging texture for " << (UInt32) rect.w << "x" << (UInt32) rect.h << " pixels" );
                            success = false;
                        }
                    }
                    m_passEnded = true;
                    ++m_texturesUpdated;
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: The OgreNext texture of a texture of Dear ImGui to update is gone" );
                    success = false;
                }
                texture->SetStatus( ImTextureStatus_OK );
            }
            else if ( ImTextureStatus_WantDestroy == texture->Status && texture->UnusedFrames > 0 )
            {
                DestroyTexture( GetOgreTexture( texture->TexID ) );
                texture->SetTexID( ImTextureID_Invalid );
                texture->SetStatus( ImTextureStatus_Destroyed );
                ++m_texturesDestroyed;
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: A texture request of Dear ImGui failed: " << e.getFullDescription().c_str() );
            success = false;
            if ( ImTextureStatus_WantCreate == texture->Status )
                texture->SetStatus( ImTextureStatus_Destroyed );
            else
                texture->SetStatus( ImTextureStatus_OK );
        }
    }
    if ( m_material.IsDrawing() && m_passEnded )
    {
        m_material.RestartRenderPass();
        m_passEnded = false;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::DestroyTextures( ImVector< ImTextureData* >& textures )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    for ( int i=0; i<textures.Size; ++i )
    {
        ImTextureData* texture = textures[ i ];
        if ( GUCEF_NULL == texture || ImTextureID_Invalid == texture->TexID )
            continue;
        try
        {
            DestroyTexture( GetOgreTexture( texture->TexID ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: A texture cannot be destroyed: " << e.getFullDescription().c_str() );
        }
        texture->SetTexID( ImTextureID_Invalid );
        texture->SetStatus( ImTextureStatus_Destroyed );
        ++m_texturesDestroyed;
    }
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderer::Render( const GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext, const ImDrawData& drawData, const GUCEF::vector< Ogre::TextureGpu* >* retiredTextures )
{GUCEF_TRACE;

    m_drawCalls = 0;
    m_lastRenderFailed = false;
    if ( !m_material.IsInitialized() )
        return false;
    // a frame of effects alone has no vertices: its draw lists only hold callbacks
    if ( drawData.CmdLists.Size <= 0 )
        return true;
    const Int32 targetWidth = (Int32) drawContext.GetTargetWidth();
    const Int32 targetHeight = (Int32) drawContext.GetTargetHeight();
    if ( targetWidth <= 0 || targetHeight <= 0 )
    {
        m_lastRenderFailed = true;
        return false;
    }

    try
    {
        // the width of the indices of this frame
        bool index16 = 2 == sizeof( ImDrawIdx );
        if ( !index16 && m_narrowIndices && !m_wideIndicesNeeded )
        {
            index16 = true;
            for ( int i=0; i<drawData.CmdLists.Size && index16; ++i )
                index16 = (UInt32) drawData.CmdLists[ i ]->VtxBuffer.Size <= MaximumNarrowVertexCount;

            // a list that does not fit keeps the buffer wide: draws of different widths in the frames would make the buffer again at every change
            m_wideIndicesNeeded = !index16;
        }

        if ( !EnsureBuffers( drawData.TotalVtxCount > 0 ? (UInt32) drawData.TotalVtxCount : 1, drawData.TotalIdxCount > 0 ? (UInt32) drawData.TotalIdxCount : 1, index16 ) )
        {
            m_lastRenderFailed = true;
            return false;
        }

        // all the lists into the part of the two buffers that is for this call, one after the other
        UInt8* vertices = m_vertices + (size_t) m_verticesInFrame * sizeof( ImDrawVert );
        UInt8* indices = m_indices + (size_t) m_indicesInFrame * ( index16 ? 2 : 4 );
        for ( int i=0; i<drawData.CmdLists.Size; ++i )
        {
            const ImDrawList* drawList = drawData.CmdLists[ i ];
            if ( drawList->VtxBuffer.Size > 0 )
                memcpy( vertices, drawList->VtxBuffer.Data, (size_t) drawList->VtxBuffer.Size * sizeof( ImDrawVert ) );
            vertices += (size_t) drawList->VtxBuffer.Size * sizeof( ImDrawVert );
            if ( index16 && 4 == sizeof( ImDrawIdx ) )
            {
                UInt16* target = reinterpret_cast< UInt16* >( indices );
                for ( int n=0; n<drawList->IdxBuffer.Size; ++n )
                    target[ n ] = (UInt16) drawList->IdxBuffer.Data[ n ];
                indices += (size_t) drawList->IdxBuffer.Size * 2;
            }
            else
            {
                if ( drawList->IdxBuffer.Size > 0 )
                    memcpy( indices, drawList->IdxBuffer.Data, (size_t) drawList->IdxBuffer.Size * sizeof( ImDrawIdx ) );
                indices += (size_t) drawList->IdxBuffer.Size * sizeof( ImDrawIdx );
            }
        }

        if ( !m_material.BeginDrawing( drawContext ) )
        {
            m_lastRenderFailed = true;
            return false;
        }
        if ( m_passEnded )
        {
            m_material.RestartRenderPass();
            m_passEnded = false;
        }

        // the logical picture where the mapping of the draw data puts it on the target
        const float scaleX = drawData.FramebufferScale.x;
        const float scaleY = drawData.FramebufferScale.y;
        const float offsetX = -drawData.DisplayPos.x * scaleX;
        const float offsetY = -drawData.DisplayPos.y * scaleY;
        const bool flip = drawContext.GetRenderSystem()->getCurrentPassDescriptor()->requiresTextureFlipping();
        m_material.SetProjection( TMaterial::MakeProjection( offsetX, offsetY, scaleX, scaleY, (UInt32) targetWidth, (UInt32) targetHeight, flip ) );

        m_material.SetNearestFiltering( false );
        m_activeDrawData = &drawData;
        m_activeTargetWidth = targetWidth;
        m_activeTargetHeight = targetHeight;
        const UInt32 vertexFrameBase = m_verticesInFrame;
        const UInt32 indexFrameBase = m_indicesInFrame;
        UInt32 vertexBase = 0, indexBase = 0;

        for ( int i=0; i<drawData.CmdLists.Size; ++i )
        {
            const ImDrawList* drawList = drawData.CmdLists[ i ];
            for ( int c=0; c<drawList->CmdBuffer.Size; ++c )
            {
                const ImDrawCmd& command = drawList->CmdBuffer[ c ];
                if ( GUCEF_NULL != command.UserCallback )
                {
                    if ( command.UserCallback == &ResetRenderStateCallback )
                    {
                        m_material.SetNearestFiltering( false );
                        m_material.SetScissor( false, 0, 0, 0, 0 );
                    }
                    else if ( command.UserCallback == &SetSamplerNearestCallback )
                    {
                        m_material.SetNearestFiltering( true );
                    }
                    else if ( command.UserCallback == &SetSamplerLinearCallback )
                    {
                        m_material.SetNearestFiltering( false );
                    }
                    else
                    {
                        command.UserCallback( drawList, &command );
                    }
                    continue;
                }
                if ( 0 == command.ElemCount )
                    continue;

                Int32 scissorX = 0, scissorY = 0, scissorWidth = 0, scissorHeight = 0;
                if ( !MakeScissor( drawData, command, targetWidth, targetHeight, scissorX, scissorY, scissorWidth, scissorHeight ) )
                    continue;
                m_material.SetScissor( true, scissorX, scissorY, scissorWidth, scissorHeight );

                Ogre::TextureGpu* commandTexture = GetOgreTexture( command.GetTexID() );
                if ( IsRetiredTexture( commandTexture, retiredTextures ) )
                {
                    // the application replaced or destroyed the texture after the draw data was made: the next frame names the new one
                    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: A draw command names a texture that was replaced and is not drawn" );
                    continue;
                }
                m_material.SetTexture( commandTexture );
                if ( m_material.Render( m_vao, indexFrameBase + indexBase + command.IdxOffset, command.ElemCount, vertexFrameBase + vertexBase + command.VtxOffset ) )
                {
                    ++m_drawCalls;
                    ++m_totalDrawCalls;
                }
            }
            vertexBase += (UInt32) drawList->VtxBuffer.Size;
            indexBase += (UInt32) drawList->IdxBuffer.Size;
        }
        m_verticesInFrame += (UInt32) drawData.TotalVtxCount;
        m_indicesInFrame += (UInt32) drawData.TotalIdxCount;

        m_activeDrawData = GUCEF_NULL;
        m_material.SetScissor( false, 0, 0, 0, 0 );
        m_material.SetNearestFiltering( false );
        m_material.EndDrawing();
    }
    catch ( const Ogre::Exception& e )
    {
        m_activeDrawData = GUCEF_NULL;
        if ( m_material.IsDrawing() )
            m_material.EndDrawing();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextRenderer: Drawing failed: " << e.getFullDescription().c_str() );
        m_lastRenderFailed = true;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::SetSamplerLinearCallback( const ImDrawList* drawList, const ImDrawCmd* command )
{GUCEF_TRACE;

    // an identifier: Render() recognizes the callback
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::SetSamplerNearestCallback( const ImDrawList* drawList, const ImDrawCmd* command )
{GUCEF_TRACE;

    // an identifier: Render() recognizes the callback
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::ResetRenderStateCallback( const ImDrawList* drawList, const ImDrawCmd* command )
{GUCEF_TRACE;

    // an identifier: Render() recognizes the callback
}

/*-------------------------------------------------------------------------*/

void
CImGuiOgreNextRenderer::SetIndexNarrowingEnabled( bool enabled )
{GUCEF_TRACE;

    m_narrowIndices = enabled;
    m_wideIndicesNeeded = false;
}

bool
CImGuiOgreNextRenderer::GetIndexNarrowingEnabled( void ) const
{GUCEF_TRACE;

    return m_narrowIndices;
}

bool
CImGuiOgreNextRenderer::IsIndexBuffer16Bit( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_indexBuffer && m_index16;
}

UInt32
CImGuiOgreNextRenderer::GetTexturesCreated( void ) const
{GUCEF_TRACE;

    return m_texturesCreated;
}

UInt32
CImGuiOgreNextRenderer::GetTexturesUpdated( void ) const
{GUCEF_TRACE;

    return m_texturesUpdated;
}

UInt32
CImGuiOgreNextRenderer::GetTexturesDestroyed( void ) const
{GUCEF_TRACE;

    return m_texturesDestroyed;
}

UInt32
CImGuiOgreNextRenderer::GetTextureCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_textures.size();
}

UInt32
CImGuiOgreNextRenderer::GetDrawCallCount( void ) const
{GUCEF_TRACE;

    return m_drawCalls;
}

UInt32
CImGuiOgreNextRenderer::GetTotalDrawCallCount( void ) const
{GUCEF_TRACE;

    return m_totalDrawCalls;
}

UInt32
CImGuiOgreNextRenderer::GetVertexBufferCapacity( void ) const
{GUCEF_TRACE;

    return m_vertexCapacity;
}

UInt32
CImGuiOgreNextRenderer::GetIndexBufferCapacity( void ) const
{GUCEF_TRACE;

    return m_indexCapacity;
}

UInt32
CImGuiOgreNextRenderer::GetBufferGrowCount( void ) const
{GUCEF_TRACE;

    return m_growCount;
}

bool
CImGuiOgreNextRenderer::GetLastRenderFailed( void ) const
{GUCEF_TRACE;

    return m_lastRenderFailed;
}

const GUIDRIVEROGRENEXT::COgreNextGuiMaterial&
CImGuiOgreNextRenderer::GetMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
