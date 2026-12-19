/*
 *  guidriverRmlUIOgreNext_TestApp: Test application for the GUI driver RmlUiOgreNext (guidriverRmlUIOgreNext)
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

#include <RmlUi/Core/Vertex.h>
#include <RmlUi/Core/Matrix4.h>
#include <RmlUi/Core/Rectangle.h>
#include <RmlUi/Core/Span.h>
#include <RmlUi/Core/Variant.h>
#include <RmlUi/Core/Dictionary.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"
#include "OgreArchiveManager.h"
#include "OgreCodec.h"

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

#include "guidriverRmlUIOgreNext_CRmlUIOgreNextRenderInterface.h"

#include "TestRmlUiOgreNextSupport.h"
#include "TestRmlUiOgreNextRenderInterface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace RmlUiOgreNextTestSupport;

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

typedef GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderInterface TRenderer;

typedef GUCEF::vector< Rml::Vertex > TVertexVector;
typedef GUCEF::vector< int > TIndexVector;

/** Adds a quad of one premultiplied colour, texture coordinates over the whole texture */
void
AddQuad( TVertexVector& vertices, TIndexVector& indices, float x, float y, float width, float height, Rml::ColourbPremultiplied colour )
{GUCEF_TRACE;

    const int first = (int) vertices.size();
    const float xs[ 4 ] = { x, x + width, x + width, x };
    const float ys[ 4 ] = { y, y, y + height, y + height };
    const float us[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
    const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
    for ( int i=0; i<4; ++i )
    {
        Rml::Vertex vertex;
        vertex.position = Rml::Vector2f( xs[ i ], ys[ i ] );
        vertex.colour = colour;
        vertex.tex_coord = Rml::Vector2f( us[ i ], vs[ i ] );
        vertices.push_back( vertex );
    }
    const int quad[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    for ( int i=0; i<6; ++i )
        indices.push_back( first + quad[ i ] );
}

Rml::CompiledGeometryHandle
Compile( TRenderer& renderer, const TVertexVector& vertices, const TIndexVector& indices )
{GUCEF_TRACE;

    return renderer.CompileGeometry( Rml::Span< const Rml::Vertex >( vertices.empty() ? GUCEF_NULL : &vertices[ 0 ], vertices.size() ),
                                     Rml::Span< const int >( indices.empty() ? GUCEF_NULL : &indices[ 0 ], indices.size() ) );
}

/*-------------------------------------------------------------------------*/

/** What a test draws through the render interface into a capture */
class CDrawing
{
    public:

    virtual ~CDrawing() {}
    virtual void Draw( TRenderer& renderer ) = 0;
};

/** Draws the geometry as it is */
class CDrawGeometry : public CDrawing
{
    public:

    CDrawGeometry( Rml::CompiledGeometryHandle geometry, Rml::TextureHandle texture = 0 ) : m_geometry( geometry ), m_texture( texture ), translation( 0.0f, 0.0f ) {}

    virtual void Draw( TRenderer& renderer ) GUCEF_VIRTUAL_OVERRIDE
    {
        renderer.RenderGeometry( m_geometry, translation, m_texture );
    }

    Rml::CompiledGeometryHandle m_geometry;
    Rml::TextureHandle m_texture;
    Rml::Vector2f translation;
};

/*-------------------------------------------------------------------------*/

/** Lets the render interface draw in the GUI pass of a window */
class CRendererOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    CRendererOverlay( void )
        : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
        , m_renderer( GUCEF_NULL )
        , m_drawing( GUCEF_NULL )
        , m_offsetX( 0.0f )
        , m_offsetY( 0.0f )
        , m_scaleX( 1.0f )
        , m_scaleY( 1.0f )
        , drawCalls( 0 )
        , beginFailures( 0 )
        , frames( 0 )
    {
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++frames;
        if ( GUCEF_NULL == m_renderer || GUCEF_NULL == m_drawing )
            return;
        if ( !m_renderer->BeginFrame( drawContext, m_offsetX, m_offsetY, m_scaleX, m_scaleY ) )
        {
            ++beginFailures;
            return;
        }
        m_drawing->Draw( *m_renderer );
        drawCalls = m_renderer->GetDrawCallCount();
        m_renderer->EndFrame();
    }

    TRenderer* m_renderer;
    CDrawing* m_drawing;
    float m_offsetX;
    float m_offsetY;
    float m_scaleX;
    float m_scaleY;
    UInt32 drawCalls;
    UInt32 beginFailures;
    UInt32 frames;
};

/*-------------------------------------------------------------------------*/

/** A window with an overlay that draws through a render interface: made and taken down with the cases */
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
        if ( GUCEF_NULL != m_renderer )
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
            GUCEF_DELETE m_renderer;
            m_renderer = GUCEF_NULL;
        }
        DestroyWindow( m_window );
        m_context = GUCEF_NULL;
    }

    /** Draws the drawing in a frame and reads the picture back */
    bool Capture( CDrawing& drawing, IMAGE::TPixelMapPtr& pixels, UInt32& drawCalls )
    {
        m_overlay.m_drawing = &drawing;
        const bool captured = m_context->RenderFrame( &pixels ) && 0 == m_overlay.beginFailures;
        m_overlay.m_drawing = GUCEF_NULL;
        drawCalls = m_overlay.drawCalls;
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

/** Draws a scissored quad */
class CScissored : public CDrawing
{
    public:

    explicit CScissored( Rml::CompiledGeometryHandle g ) : m_geometry( g ) {}

    virtual void Draw( TRenderer& r ) GUCEF_VIRTUAL_OVERRIDE
    {
        r.SetScissorRegion( Rml::Rectanglei::FromPositionSize( Rml::Vector2i( 5, 6 ), Rml::Vector2i( 10, 8 ) ) );
        r.EnableScissorRegion( true );
        r.RenderGeometry( m_geometry, Rml::Vector2f( 0.0f, 0.0f ), 0 );
        r.EnableScissorRegion( false );
    }

    Rml::CompiledGeometryHandle m_geometry;
};

/** Draws a quad with a transform of RmlUi in effect */
class CTransformed : public CDrawing
{
    public:

    explicit CTransformed( Rml::CompiledGeometryHandle g ) : m_geometry( g ) {}

    virtual void Draw( TRenderer& r ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Rml::Matrix4f transform = Rml::Matrix4f::Translate( 20.0f, 10.0f, 0.0f ) * Rml::Matrix4f::Scale( 2.0f, 2.0f, 1.0f );
        r.SetTransform( &transform );
        r.RenderGeometry( m_geometry, Rml::Vector2f( 1.0f, 1.0f ), 0 );
        r.SetTransform( GUCEF_NULL );
    }

    Rml::CompiledGeometryHandle m_geometry;
};

/** Fills the target through one or two clip masks */
class CMasked : public CDrawing
{
    public:

    CMasked( Rml::CompiledGeometryHandle m, Rml::CompiledGeometryHandle m2, Rml::CompiledGeometryHandle f, Rml::ClipMaskOperation op, bool intersect )
        : m_mask( m ), m_mask2( m2 ), m_fill( f ), m_op( op ), m_intersect( intersect ), m_transformed( false ) {}

    virtual void Draw( TRenderer& r ) GUCEF_VIRTUAL_OVERRIDE
    {
        const Rml::Matrix4f transform = Rml::Matrix4f::Translate( 4.0f, 0.0f, 0.0f );
        if ( m_transformed )
            r.SetTransform( &transform );
        r.EnableClipMask( true );
        r.RenderToClipMask( m_op, m_mask, Rml::Vector2f( 0.0f, 0.0f ) );
        if ( m_intersect )
            r.RenderToClipMask( Rml::ClipMaskOperation::Intersect, m_mask2, Rml::Vector2f( 0.0f, 0.0f ) );
        r.SetTransform( GUCEF_NULL );
        r.RenderGeometry( m_fill, Rml::Vector2f( 0.0f, 0.0f ), 0 );
        r.EnableClipMask( false );
    }

    Rml::CompiledGeometryHandle m_mask, m_mask2, m_fill;
    Rml::ClipMaskOperation m_op;
    bool m_intersect;
    bool m_transformed;
};

/** Makes geometry and a texture while the render pass is open and draws them at once, as RmlUi does at its first frame */
class CMadeWhileDrawing : public CDrawing
{
    public:

    CMadeWhileDrawing( void ) : geometry( 0 ), texture( 0 ), after( 0 ) {}

    virtual void Draw( TRenderer& r ) GUCEF_VIRTUAL_OVERRIDE
    {
        // before: a draw that is already in the pass
        TVertexVector vertices;
        TIndexVector indices;
        AddQuad( vertices, indices, 0.0f, 0.0f, 10.0f, 10.0f, Rml::ColourbPremultiplied( 255, 0, 0, 255 ) );
        Rml::CompiledGeometryHandle first = Compile( r, vertices, indices );
        r.RenderGeometry( first, Rml::Vector2f( 0.0f, 0.0f ), 0 );
        r.ReleaseGeometry( first );

        const Rml::byte data[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                       0, 0, 255, 255,   255, 255, 255, 255 };
        texture = r.GenerateTexture( Rml::Span< const Rml::byte >( data, 16 ), Rml::Vector2i( 2, 2 ) );
        TVertexVector vertices2;
        TIndexVector indices2;
        AddQuad( vertices2, indices2, 20.0f, 0.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
        geometry = Compile( r, vertices2, indices2 );
        r.RenderGeometry( geometry, Rml::Vector2f( 0.0f, 0.0f ), texture );

        // after: a draw that follows the new resources
        TVertexVector vertices3;
        TIndexVector indices3;
        AddQuad( vertices3, indices3, 0.0f, 30.0f, 10.0f, 10.0f, Rml::ColourbPremultiplied( 0, 0, 255, 255 ) );
        after = Compile( r, vertices3, indices3 );
        r.RenderGeometry( after, Rml::Vector2f( 0.0f, 0.0f ), 0 );
    }

    Rml::CompiledGeometryHandle geometry;
    Rml::TextureHandle texture;
    Rml::CompiledGeometryHandle after;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestRenderInterfaceCases( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode )
{GUCEF_TRACE;

    const CORE::CString label = CORE::CString( rendererName ) + ( WINDOWMODE_OFFSCREEN == mode ? " offscreen" : " on XWinGL" );
    const CORE::CString prefix = CORE::CString( "RmlUiOgreNextRenderInterface " ) + label + ": ";
    CWindowSystems systems;
    CORE::CString reasonText;
    const bool ready = systems.SetUp( rendererName, renderSystemPlugin, mode, reasonText );
    const char* reason = reasonText.C_String();

    // the GL3Plus render system keeps its main context in the first window it made: a Root whose last window is closed
    // cannot take a new one, so the first window stays for all cases
    GUI::TWindowContextPtr primaryWindow;
    if ( ready )
        primaryWindow = MakeWindow( rendererName, mode, 32, 32 );

    GUCEF_TESTFW_TESTCASE( ( prefix + "the render interface starts with the GUI material of guidriverOgreNext and refuses a missing render system" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();
            ASSERT_TRUE( renderer.IsInitialized() );
            ASSERT_FALSE( renderer.IsDrawing() );
            ASSERT_TRUE( 0 == renderer.GetGeometryCount() && 0 == renderer.GetTextureCount() );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetMaterial().GetWhiteTexture() );
            ASSERT_TRUE( GUIDRIVEROGRENEXT::COgreNextGuiMaterial::BLENDMODE_PREMULTIPLIED == renderer.GetMaterial().GetBlendMode() );
            ASSERT_TRUE( renderer.GetMaterial().GetNearestFiltering() );

            TRenderer unmade;
            ASSERT_FALSE( unmade.Initialize( GUCEF_NULL ) );
            ASSERT_FALSE( unmade.IsInitialized() );

            // no GUI pass is current here: there is nothing to begin drawing in
            GUIDRIVEROGRENEXT::COgreNextGuiDrawContext noContext;
            ASSERT_FALSE( renderer.BeginFrame( noContext, 0.0f, 0.0f, 1.0f, 1.0f ) );
            ASSERT_FALSE( renderer.IsDrawing() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "geometry is compiled into buffers with all vertices and indices, an empty geometry draws nothing, release counts down" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 10.0f, 10.0f, Rml::ColourbPremultiplied( 255, 0, 0, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            ASSERT_TRUE( 0 != geometry && 1 == renderer.GetGeometryCount() );
            UInt32 vertexCount = 0, indexCount = 0;
            ASSERT_TRUE( TRenderer::GetGeometryCounts( geometry, vertexCount, indexCount ) );
            ASSERT_TRUE( 4 == vertexCount && 6 == indexCount );

            TVertexVector noVertices;
            TIndexVector noIndices;
            Rml::CompiledGeometryHandle empty = Compile( renderer, noVertices, noIndices );
            ASSERT_TRUE( 0 != empty && 2 == renderer.GetGeometryCount() );
            ASSERT_TRUE( TRenderer::GetGeometryCounts( empty, vertexCount, indexCount ) );
            ASSERT_TRUE( 0 == vertexCount && 0 == indexCount );
            CDrawGeometry drawEmpty( empty );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 99;
            ASSERT_TRUE( rig.Capture( drawEmpty, pixels, drawCalls ) );
            ASSERT_TRUE( 0 == drawCalls );

            renderer.ReleaseGeometry( empty );
            renderer.ReleaseGeometry( geometry );
            ASSERT_TRUE( 0 == renderer.GetGeometryCount() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "one compiled geometry of several quads is one draw call, translated by the translation of the call" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 2.0f, 2.0f, 8.0f, 8.0f, Rml::ColourbPremultiplied( 255, 0, 0, 255 ) );
            AddQuad( vertices, indices, 20.0f, 10.0f, 6.0f, 4.0f, Rml::ColourbPremultiplied( 0, 0, 255, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( 1 == drawCalls );
            ASSERT_TRUE( PixelIs( pixels, 2, 2, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 9, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 22, 12, 0, 0, 255 ) );

            draw.translation = Rml::Vector2f( 30.0f, 20.0f );
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 35, 25, 255, 0, 0 ) );
            renderer.ReleaseGeometry( geometry );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "premultiplied colours are blended with ONE, ONE_MINUS_SOURCE_ALPHA" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 64.0f, 48.0f, Rml::ColourbPremultiplied( 0, 0, 200, 255 ) );
            AddQuad( vertices, indices, 10.0f, 10.0f, 10.0f, 10.0f, Rml::ColourbPremultiplied( 100, 0, 0, 128 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            // 100 + 0 * 127/255, 0, 0 + 200 * 127/255
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 100, 0, 100, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 200 ) );
            renderer.ReleaseGeometry( geometry );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the scissor region cuts the drawing off, and maps onto the target with the offset and scale of the frame" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 64.0f, 48.0f, Rml::ColourbPremultiplied( 0, 255, 0, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CScissored draw( geometry );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 6, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 14, 13, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 4, 6, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 13, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 14, 14, 0, 0, 0 ) );
            renderer.ReleaseGeometry( geometry );

            // the region in pixels of the target for a frame drawn at an offset and twice as large
            class CMapping : public CDrawing
            {
                public:
                CMapping( void ) : left( -1 ), top( -1 ), right( -1 ), bottom( -1 ), enabled( false ) {}
                virtual void Draw( TRenderer& r ) GUCEF_VIRTUAL_OVERRIDE
                {
                    r.SetScissorRegion( Rml::Rectanglei::FromCorners( Rml::Vector2i( 1, 2 ), Rml::Vector2i( 3, 4 ) ) );
                    r.EnableScissorRegion( true );
                    enabled = r.GetTargetScissor( left, top, right, bottom );
                }
                Int32 left, top, right, bottom;
                bool enabled;
            };
            CMapping mapping;
            rig.m_overlay.m_offsetX = 10.0f;
            rig.m_overlay.m_offsetY = 20.0f;
            rig.m_overlay.m_scaleX = 2.0f;
            rig.m_overlay.m_scaleY = 2.0f;
            ASSERT_TRUE( rig.Capture( mapping, pixels, drawCalls ) );
            ASSERT_TRUE( mapping.enabled );
            ASSERT_TRUE( 12 == mapping.left && 24 == mapping.top && 16 == mapping.right && 28 == mapping.bottom );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the matrix of RmlUi is applied before the projection, and none means identity" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            const Rml::Matrix4f translate = Rml::Matrix4f::Translate( 20.0f, 10.0f, 0.0f );
            renderer.SetTransform( &translate );
            ASSERT_TRUE( 20.0f == renderer.GetTransform()[ 0 ][ 3 ] && 10.0f == renderer.GetTransform()[ 1 ][ 3 ] );
            ASSERT_TRUE( 1.0f == renderer.GetTransform()[ 0 ][ 0 ] && 0.0f == renderer.GetTransform()[ 3 ][ 0 ] );
            renderer.SetTransform( GUCEF_NULL );
            ASSERT_TRUE( Ogre::Matrix4::IDENTITY == renderer.GetTransform() );

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 4.0f, 4.0f, Rml::ColourbPremultiplied( 255, 255, 0, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CTransformed draw( geometry );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            // (0..4 + 1) * 2 + (20, 10): x 22..30, y 12..20
            ASSERT_TRUE( PixelIs( pixels, 22, 12, 255, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 29, 19, 255, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 21, 12, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 30, 19, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 2, 2, 0, 0, 0 ) );
            renderer.ReleaseGeometry( geometry );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the clip mask limits drawing to the mask, its inverse and the intersection of two masks, and a mask replaces the one before it" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector maskVertices, maskVertices2, fillVertices;
            TIndexVector maskIndices, maskIndices2, fillIndices;
            AddQuad( maskVertices, maskIndices, 10.0f, 10.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
            AddQuad( maskVertices2, maskIndices2, 20.0f, 20.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
            AddQuad( fillVertices, fillIndices, 0.0f, 0.0f, 64.0f, 48.0f, Rml::ColourbPremultiplied( 255, 0, 255, 255 ) );
            Rml::CompiledGeometryHandle mask = Compile( renderer, maskVertices, maskIndices );
            Rml::CompiledGeometryHandle mask2 = Compile( renderer, maskVertices2, maskIndices2 );
            Rml::CompiledGeometryHandle fill = Compile( renderer, fillVertices, fillIndices );

            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            CMasked set( mask, mask2, fill, Rml::ClipMaskOperation::Set, false );
            ASSERT_TRUE( rig.Capture( set, pixels, drawCalls ) );
            ASSERT_TRUE( 1 == drawCalls );
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 255, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 35, 35, 0, 0, 0 ) );

            CMasked inverse( mask, mask2, fill, Rml::ClipMaskOperation::SetInverse, false );
            ASSERT_TRUE( rig.Capture( inverse, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 255 ) );

            CMasked intersect( mask, mask2, fill, Rml::ClipMaskOperation::Set, true );
            ASSERT_TRUE( rig.Capture( intersect, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 25, 25, 255, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 0, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 35, 35, 0, 0, 0 ) );

            // a transform in effect while the mask is made moves the mask, and the mask of a frame is not there in the next frame
            CMasked moved( mask, mask2, fill, Rml::ClipMaskOperation::Set, false );
            moved.m_transformed = true;
            ASSERT_TRUE( rig.Capture( moved, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 15, 255, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 12, 15, 0, 0, 0 ) );

            renderer.ReleaseGeometry( mask );
            renderer.ReleaseGeometry( mask2 );
            renderer.ReleaseGeometry( fill );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "textures made from premultiplied pixels are drawn with point sampling, updated in a region and removed on release" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            // 2 x 2: red, green / blue, half transparent white (premultiplied)
            const Rml::byte data[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                           0, 0, 255, 255,   128, 128, 128, 128 };
            Rml::TextureHandle texture = renderer.GenerateTexture( Rml::Span< const Rml::byte >( data, 16 ), Rml::Vector2i( 2, 2 ) );
            ASSERT_TRUE( 0 != texture && 1 == renderer.GetTextureCount() );
            ASSERT_TRUE( texture == renderer.GetLastGeneratedTexture() );
            Ogre::TextureGpu* ogreTexture = TRenderer::GetOgreTexture( texture );
            ASSERT_TRUE( GUCEF_NULL != ogreTexture );
            ASSERT_TRUE( 2 == ogreTexture->getWidth() && 2 == ogreTexture->getHeight() );
            const Ogre::String ogreTextureName = ogreTexture->getNameStr();
            ASSERT_TRUE( TextureExists( ogreTextureName.c_str() ) );

            // a quad of 20 x 20 shows each texel as a block of 10 x 10 (point sampling, as the OpenGL renderer)
            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry, texture );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 9, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 9, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 10, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 128, 128, 128 ) );

            // the green texel becomes yellow, the others stay
            const Rml::byte yellow[ 4 ] = { 255, 255, 0, 255 };
            ASSERT_TRUE( renderer.UpdateTextureRegion( texture, 1, 0, 1, 1, yellow, 4 ) );
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 9, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 9, 255, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 9, 10, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 15, 15, 128, 128, 128 ) );

            // regions that are not in the texture, and bad rows, are refused
            ASSERT_FALSE( renderer.UpdateTextureRegion( texture, 2, 0, 1, 1, yellow, 4 ) );
            ASSERT_FALSE( renderer.UpdateTextureRegion( texture, 0, 0, 1, 1, yellow, 3 ) );
            ASSERT_FALSE( renderer.UpdateTextureRegion( texture, 0, 0, 1, 1, GUCEF_NULL, 4 ) );
            ASSERT_FALSE( renderer.UpdateTextureRegion( 0, 0, 0, 1, 1, yellow, 4 ) );
            renderer.ReleaseGeometry( geometry );

            renderer.ReleaseTexture( texture );
            ASSERT_TRUE( 0 == renderer.GetTextureCount() );
            ASSERT_TRUE( 0 == renderer.GetLastGeneratedTexture() );
            // the texture manager lets go of a destroyed texture when the frame is done
            ASSERT_TRUE( rig.m_context->RenderFrame() );
            ASSERT_TRUE( rig.m_context->RenderFrame() );
            ASSERT_FALSE( TextureExists( ogreTextureName.c_str() ) );

            // bad input gives no texture
            ASSERT_TRUE( 0 == renderer.GenerateTexture( Rml::Span< const Rml::byte >( data, 4 ), Rml::Vector2i( 2, 2 ) ) );
            ASSERT_TRUE( 0 == renderer.GenerateTexture( Rml::Span< const Rml::byte >( data, 16 ), Rml::Vector2i( 0, 2 ) ) );
            ASSERT_TRUE( 0 == renderer.GetTextureCount() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture of the application is shown without a copy and stays after the release, the texture is not ours to write" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            Ogre::TextureGpu* own = MakeSolidTexture( "RmlUiOgreNextTest/Own", 8, 8, 0, 200, 0, 255 );
            ASSERT_TRUE( GUCEF_NULL != own );
            renderer.SetNextGeneratedTexture( own );
            Rml::TextureHandle wrapped = renderer.GenerateTexture( Rml::Span< const Rml::byte >(), Rml::Vector2i( 1, 1 ) );
            ASSERT_TRUE( 0 != wrapped && TRenderer::GetOgreTexture( wrapped ) == own );

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry, wrapped );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 200, 0 ) );
            renderer.ReleaseGeometry( geometry );

            const Rml::byte yellow[ 4 ] = { 255, 255, 0, 255 };
            ASSERT_FALSE( renderer.UpdateTextureRegion( wrapped, 0, 0, 1, 1, yellow, 4 ) );
            renderer.ReleaseTexture( wrapped );
            ASSERT_TRUE( rig.m_context->RenderFrame() );
            ASSERT_TRUE( TextureExists( "RmlUiOgreNextTest/Own" ) );
            DestroyTexture( own );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "an image file is read through the GucefVFS archive and the codecs of OgreNext, premultiplied, and a missing file gives no texture" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        if ( !Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) || !Ogre::Codec::isCodecRegistered( "ogwtex" ) )
            GUCEF_TESTFW_SKIP( "OgreNextPlugin_GucefVFS or OgreNextCodec_GucefIMAGE is not loaded" );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "guidriverRmlUIOgreNext_TestApp_Textures" );
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            {
                CORE::CFileAccess file( CORE::CombinePath( dir, "red.ogwtex" ), "wb" );
                const UInt8 bytes[ 8 ] = { 'O', 'G', 'W', '1', 200, 100, 0, 128 };
                ASSERT_TRUE( file.IsValid() && 1 == file.Write( bytes, 8, 1 ) );
            }
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "guidriverRmlUIOgreNextTestTextures", false, false, "/rmlogrenexttest" ) );

            Rml::Vector2i dimensions( 0, 0 );
            Rml::TextureHandle texture = renderer.LoadTexture( dimensions, "/rmlogrenexttest/red.ogwtex" );
            ASSERT_TRUE( 0 != texture );
            ASSERT_TRUE( 4 == dimensions.x && 4 == dimensions.y );
            ASSERT_TRUE( 1 == renderer.GetTextureCount() );

            // 200 * 128 / 255, 100 * 128 / 255, 0, 128: drawn with the colour of the vertex white over black the pixel is the premultiplied colour
            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 0.0f, 0.0f, 20.0f, 20.0f, Rml::ColourbPremultiplied( 255, 255, 255, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry, texture );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 100, 50, 0, 3 ) );
            renderer.ReleaseGeometry( geometry );
            renderer.ReleaseTexture( texture );
            ASSERT_TRUE( 0 == renderer.GetTextureCount() );

            Rml::Vector2i missing( 0, 0 );
            ASSERT_TRUE( 0 == renderer.LoadTexture( missing, "/rmlogrenexttest/missing.ogwtex" ) );
            ASSERT_TRUE( 0 == renderer.GetTextureCount() );
            vfs.UnmountArchiveByName( "guidriverRmlUIOgreNextTestTextures" );
            CORE::DeleteDir( dir, true );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "geometry and textures made while the render pass is open are drawn in the same frame, and the pass is begun again for them" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            CMadeWhileDrawing draw;
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            const UInt32 restartsBefore = renderer.GetMaterial().GetRenderPassRestartCount();
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            ASSERT_TRUE( 3 == drawCalls );
            ASSERT_TRUE( renderer.GetMaterial().GetRenderPassRestartCount() > restartsBefore );
            ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 25, 5, 255, 0, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 35, 5, 0, 255, 0 ) );
            ASSERT_TRUE( PixelIs( pixels, 25, 15, 0, 0, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 35, 15, 255, 255, 255 ) );
            ASSERT_TRUE( PixelIs( pixels, 5, 35, 0, 0, 255 ) );

            renderer.ReleaseGeometry( draw.geometry );
            renderer.ReleaseGeometry( draw.after );
            renderer.ReleaseTexture( draw.texture );
            ASSERT_TRUE( 0 == renderer.GetGeometryCount() && 0 == renderer.GetTextureCount() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "later frames of the same drawing make no pipeline state object and no buffer growth, effects are refused for other shaders" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CRenderWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, mode ) );
            TRenderer& renderer = rig.Renderer();

            TVertexVector vertices;
            TIndexVector indices;
            AddQuad( vertices, indices, 2.0f, 2.0f, 8.0f, 8.0f, Rml::ColourbPremultiplied( 255, 0, 0, 255 ) );
            Rml::CompiledGeometryHandle geometry = Compile( renderer, vertices, indices );
            CDrawGeometry draw( geometry );
            IMAGE::TPixelMapPtr pixels;
            UInt32 drawCalls = 0;
            ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
            const UInt32 psoCount = renderer.GetMaterial().GetNumPipelineStateObjects();
            ASSERT_TRUE( psoCount > 0 );
            for ( UInt32 frame=0; frame<4; ++frame )
            {
                ASSERT_TRUE( rig.Capture( draw, pixels, drawCalls ) );
                ASSERT_TRUE( PixelIs( pixels, 5, 5, 255, 0, 0 ) );
            }
            ASSERT_TRUE( psoCount == renderer.GetMaterial().GetNumPipelineStateObjects() );
            ASSERT_TRUE( 0 == renderer.GetMaterial().GetGrowCount() );
            ASSERT_TRUE( renderer.GetMaterial().GetDrawCallCount() >= 5 );

            // shaders other than the effect shader of the GUI are not supported
            Rml::Dictionary parameters;
            ASSERT_TRUE( 0 == renderer.CompileShader( "linear-gradient", parameters ) );
            ASSERT_TRUE( 0 == renderer.CompileShader( "gucef-effect", parameters ) );
            ASSERT_TRUE( renderer.AreEffectsAvailable() == ( GUIDRIVEROGRENEXT::COgreNextGuiEffects::IsShadingLanguageSupported( GUIDRIVEROGRENEXT::COgreNextGuiMaterial::GetShadingLanguage() ) ) );
            renderer.ReleaseGeometry( geometry );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    DestroyWindow( primaryWindow );
}

}

/*-------------------------------------------------------------------------*/

void
PerformRmlUiOgreNextRenderInterfaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "guidriverRmlUIOgreNext.RenderInterface" );

    const EWindowMode mode = GetWindowMode();
    if ( WINDOWMODE_NONE == mode )
    {
        GUCEF_TESTFW_TESTCASE( "RmlUiOgreNextRenderInterface: windows are made only with GUCEF_TEST_X11_WINDOWS=1 on a display (a server for tests such as Xvfb), or without a display" )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0, no GUCEF_TEST_X11_WINDOWS=1 or not a Linux build" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    // one Root per render system: the Root keeps the render system and the interface (GLX or headless EGL) it was made with
    TestRenderInterfaceCases( "OpenGL", "OgreNextRenderSystem_GL3Plus", mode );
    TestRenderInterfaceCases( "Vulkan", "OgreNextRenderSystem_Vulkan", mode );
}

/*-------------------------------------------------------------------------*/
