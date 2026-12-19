/*
 *  guidriverRmlUI: GUI backend using RmlUi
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

#include <RmlUi/Core/Mesh.h>
#include <RmlUi/Core/RenderManager.h>

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H
#include "guidriverRmlUI_CRmlUIContext.h"
#define GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H
#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H ? */

#include "guidriverRmlUI_CRmlUIWidgetElement.h"

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#include "guidriverRmlUI_CRmlUIEffectDraw.h"
#define GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace guidriverRmlUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline UInt32
Scaled( UInt32 alpha, Float32 opacity )
{
    if ( opacity >= 1.0f )
        return alpha;
    if ( opacity <= 0.0f )
        return 0;
    return (UInt32) ( (Float32) alpha * opacity + 0.5f );
}

/*-------------------------------------------------------------------------*/

inline Rml::ColourbPremultiplied
Premultiplied( const GUI::CColour& colour, UInt32 alpha )
{
    return Rml::ColourbPremultiplied( (Rml::byte) ( ( colour.r * alpha + 127 ) / 255 ),
                                      (Rml::byte) ( ( colour.g * alpha + 127 ) / 255 ),
                                      (Rml::byte) ( ( colour.b * alpha + 127 ) / 255 ),
                                      (Rml::byte) alpha );
}

/*-------------------------------------------------------------------------*/

bool
SameCommand( const GUI::CDrawSurface::TCommand& a, const GUI::CDrawSurface::TCommand& b )
{
    if ( a.type != b.type || !( a.rect == b.rect ) || !( a.colour == b.colour ) )
        return false;
    switch ( a.type )
    {
        case GUI::CDrawSurface::COMMAND_STROKERECT:
            return a.thickness == b.thickness;
        case GUI::CDrawSurface::COMMAND_LINE:
            return a.x0 == b.x0 && a.y0 == b.y0 && a.x1 == b.x1 && a.y1 == b.y1 && a.thickness == b.thickness;
        case GUI::CDrawSurface::COMMAND_IMAGE:
            return a.source == b.source && a.image == b.image;
        case GUI::CDrawSurface::COMMAND_VECTOR:
            return a.x0 == b.x0 && a.y0 == b.y0 && a.image == b.image && a.text == b.text;
        case GUI::CDrawSurface::COMMAND_EFFECT:
            return a.image == b.image && a.effect == b.effect;
        case GUI::CDrawSurface::COMMAND_TEXT:
            return a.x0 == b.x0 && a.y0 == b.y0 && a.font == b.font && a.text == b.text;
        case GUI::CDrawSurface::COMMAND_POINTS:
        {
            if ( a.points.size() != b.points.size() )
                return false;
            for ( size_t i=0; i<a.points.size(); ++i )
                if ( a.points[ i ].x != b.points[ i ].x || a.points[ i ].y != b.points[ i ].y )
                    return false;
            return true;
        }
        default:
            return true;
    }
}

}

/*-------------------------------------------------------------------------*/

/**
 *  Turns drawing commands into rectangles of one colour or of a part of a texture, clipped to the
 *  current clip rectangle, in batches that share a texture. The rectangles cover the same pixels
 *  the software renderer of gucefGUI fills, and textures are sampled at the same pixel centres.
 */
class CRmlUIQuadBuilder
{
    public:

    CRmlUIQuadBuilder( CRmlUIContext& context, Rml::RenderManager& renderManager, CRmlUIWidgetElement::TBatchVector& batches )
        : m_context( context )
        , m_renderManager( renderManager )
        , m_batches( batches )
        , m_mesh()
        , m_texture()
        , m_isFont( false )
        , m_textureWidth( 0 )
        , m_textureHeight( 0 )
        , m_density( 1 )
        , m_scale( (Int32) context.GetRenderScale() )
    {
    }

    void UseColour( void )
    {
        Use( CString::Empty, false, 0, 0, 1 );
    }

    void Use( const CString& texture, bool isFont, Int32 width, Int32 height, UInt32 density )
    {
        if ( texture != m_texture || isFont != m_isFont || width != m_textureWidth || height != m_textureHeight || density != m_density )
        {
            Flush();
            m_texture = texture;
            m_isFont = isFont;
            m_textureWidth = width;
            m_textureHeight = height;
            m_density = density;
        }
    }

    /** A rectangle in logical pixels in the pixels of the frame, which is drawn at the render scale */
    GUI::CRect ToFrame( const GUI::CRect& rect ) const
    {
        return GUI::CRect( rect.left * m_scale, rect.top * m_scale, rect.width * m_scale, rect.height * m_scale );
    }

    /** A rectangle of one colour */
    void Fill( const GUI::CRect& rect, const GUI::CRect& clip, Rml::ColourbPremultiplied colour )
    {
        GUI::CRect area = rect.Intersection( clip );
        if ( area.IsEmpty() || 0 == colour.alpha )
            return;
        UseColour();
        AddQuad( (float) area.left, (float) area.top, (float) area.Right(), (float) area.Bottom(), 0.0f, 0.0f, 0.0f, 0.0f, colour );
    }

    /** The 'source' part of the current texture stretched over 'destination' */
    void Image( const GUI::CRect& destination, const GUI::CRect& source, const GUI::CRect& clip, Rml::ColourbPremultiplied colour )
    {
        GUI::CRect area = destination.Intersection( clip );
        if ( area.IsEmpty() || source.IsEmpty() || destination.IsEmpty() || 0 == colour.alpha || m_textureWidth <= 0 || m_textureHeight <= 0 )
            return;

        // the texture coordinate at a pixel edge, so pixel centres land on the texels the software renderer takes
        float scaleX = (float) source.width / (float) destination.width;
        float scaleY = (float) source.height / (float) destination.height;
        float u0 = ( source.left + ( area.left - destination.left ) * scaleX ) / (float) m_textureWidth;
        float u1 = ( source.left + ( area.Right() - destination.left ) * scaleX ) / (float) m_textureWidth;
        float v0 = ( source.top + ( area.top - destination.top ) * scaleY ) / (float) m_textureHeight;
        float v1 = ( source.top + ( area.Bottom() - destination.top ) * scaleY ) / (float) m_textureHeight;
        AddQuad( (float) area.left, (float) area.top, (float) area.Right(), (float) area.Bottom(), u0, v0, u1, v1, colour );
    }

    /**
     *  The triangles of a mesh of a vector drawing (positions in pixels of the frame from the origin, straight colours), in the untextured batch: the
     *  colours multiplied by the tint and the opacity and premultiplied as RmlUi has them. A mesh that lies inside the clip is taken as it is; triangles that
     *  cross the clip are cut to it and the ones outside it are left out
     */
    void Vector( const VECTORGFX::CTessellatedMesh& mesh, Int32 originX, Int32 originY, const GUI::CRect& clip, const GUI::CColour& tint, Float32 opacity );

    void Flush( void )
    {
        if ( m_mesh.indices.empty() )
            return;
        CRmlUIWidgetElement::TBatch batch;
        batch.geometry = m_renderManager.MakeGeometry( std::move( m_mesh ) );
        batch.texture = m_texture;
        batch.isFont = m_isFont;
        batch.textureWidth = m_textureWidth;
        batch.textureHeight = m_textureHeight;
        batch.density = m_density;
        m_batches.push_back( std::move( batch ) );
        m_mesh = Rml::Mesh();
    }

    void Execute( const GUI::CDrawSurface::TCommandVector& commands, const GUI::CRect& clip, Float32 opacity, Int32 offsetX, Int32 offsetY );

    /**
     *  A GUI effect over 'destination' (pixels of the frame), cut to the clip, in a batch of its own that is drawn with the shader the
     *  render interface compiles for it: the texture coordinates are the uv of the effect over the whole destination
     */
    void Effect( const GUI::CDrawSurface::TCommand& command, const GUI::CRect& destination, const GUI::CRect& clip, Rml::ColourbPremultiplied colour );

    private:

    void AddQuad( float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, Rml::ColourbPremultiplied colour )
    {
        int base = (int) m_mesh.vertices.size();
        Rml::Vertex vertex;
        vertex.colour = colour;
        vertex.position = Rml::Vector2f( x0, y0 ); vertex.tex_coord = Rml::Vector2f( u0, v0 ); m_mesh.vertices.push_back( vertex );
        vertex.position = Rml::Vector2f( x1, y0 ); vertex.tex_coord = Rml::Vector2f( u1, v0 ); m_mesh.vertices.push_back( vertex );
        vertex.position = Rml::Vector2f( x1, y1 ); vertex.tex_coord = Rml::Vector2f( u1, v1 ); m_mesh.vertices.push_back( vertex );
        vertex.position = Rml::Vector2f( x0, y1 ); vertex.tex_coord = Rml::Vector2f( u0, v1 ); m_mesh.vertices.push_back( vertex );
        m_mesh.indices.push_back( base );
        m_mesh.indices.push_back( base + 1 );
        m_mesh.indices.push_back( base + 2 );
        m_mesh.indices.push_back( base );
        m_mesh.indices.push_back( base + 2 );
        m_mesh.indices.push_back( base + 3 );
    }

    void Line( Int32 x0, Int32 y0, Int32 x1, Int32 y1, Int32 thickness, const GUI::CRect& clip, Rml::ColourbPremultiplied colour );

    /** A triangle cut to a rectangle (what is left is a fan of up to five triangles) in the untextured mesh */
    void ClippedTriangle( const float* a, const float* b, const float* c, const GUI::CRect& clip );

    void Glyphs( const CString& font, const CString& text, Int32 x, Int32 y, const GUI::CRect& clip, const GUI::CColour& colour, Float32 opacity );

    private:

    CRmlUIContext& m_context;
    Rml::RenderManager& m_renderManager;
    CRmlUIWidgetElement::TBatchVector& m_batches;
    Rml::Mesh m_mesh;
    CString m_texture;
    bool m_isFont;
    Int32 m_textureWidth;
    Int32 m_textureHeight;
    UInt32 m_density;
    Int32 m_scale;
};

/*-------------------------------------------------------------------------*/

namespace {

/** A vertex while it is cut: x, y and the four premultiplied colour channels as floats */
const UInt32 CutStride = 6;

/** Keeps the part of a polygon on one side of an edge of the clip rectangle; 'axis' 0 is x and 1 is y, 'keepGreater' says which side stays */
UInt32
CutPolygon( const float* in, UInt32 count, float* out, UInt32 axis, float limit, bool keepGreater )
{
    UInt32 produced = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const float* current = in + i * CutStride;
        const float* next = in + ( ( i + 1 ) % count ) * CutStride;
        const bool currentInside = keepGreater ? current[ axis ] >= limit : current[ axis ] <= limit;
        const bool nextInside = keepGreater ? next[ axis ] >= limit : next[ axis ] <= limit;
        if ( currentInside )
        {
            for ( UInt32 k=0; k<CutStride; ++k )
                out[ produced * CutStride + k ] = current[ k ];
            ++produced;
        }
        if ( currentInside != nextInside )
        {
            const float t = ( limit - current[ axis ] ) / ( next[ axis ] - current[ axis ] );
            for ( UInt32 k=0; k<CutStride; ++k )
                out[ produced * CutStride + k ] = current[ k ] + ( next[ k ] - current[ k ] ) * t;
            ++produced;
        }
    }
    return produced;
}

}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::ClippedTriangle( const float* a, const float* b, const float* c, const GUI::CRect& clip )
{
    // the polygon of a triangle cut by four edges has at most seven corners
    float bufferA[ 8 * CutStride ], bufferB[ 8 * CutStride ];
    for ( UInt32 k=0; k<CutStride; ++k )
    {
        bufferA[ k ] = a[ k ]; bufferA[ CutStride + k ] = b[ k ]; bufferA[ 2 * CutStride + k ] = c[ k ];
    }
    UInt32 count = 3;
    count = CutPolygon( bufferA, count, bufferB, 0, (float) clip.left, true );
    if ( count < 3 ) return;
    count = CutPolygon( bufferB, count, bufferA, 0, (float) clip.Right(), false );
    if ( count < 3 ) return;
    count = CutPolygon( bufferA, count, bufferB, 1, (float) clip.top, true );
    if ( count < 3 ) return;
    count = CutPolygon( bufferB, count, bufferA, 1, (float) clip.Bottom(), false );
    if ( count < 3 ) return;

    const int base = (int) m_mesh.vertices.size();
    for ( UInt32 i=0; i<count; ++i )
    {
        const float* v = bufferA + i * CutStride;
        Rml::Vertex vertex;
        vertex.position = Rml::Vector2f( v[ 0 ], v[ 1 ] );
        vertex.tex_coord = Rml::Vector2f( 0.0f, 0.0f );
        vertex.colour = Rml::ColourbPremultiplied( (Rml::byte) ( v[ 2 ] + 0.5f ), (Rml::byte) ( v[ 3 ] + 0.5f ), (Rml::byte) ( v[ 4 ] + 0.5f ), (Rml::byte) ( v[ 5 ] + 0.5f ) );
        m_mesh.vertices.push_back( vertex );
    }
    for ( UInt32 i=1; i+1<count; ++i )
    {
        m_mesh.indices.push_back( base );
        m_mesh.indices.push_back( base + (int) i );
        m_mesh.indices.push_back( base + (int) i + 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::Vector( const VECTORGFX::CTessellatedMesh& mesh, Int32 originX, Int32 originY, const GUI::CRect& clip, const GUI::CColour& tint, Float32 opacity )
{
    if ( 0 == mesh.GetTriangleCount() || clip.IsEmpty() )
        return;
    float minX, minY, maxX, maxY;
    if ( !mesh.GetBounds( minX, minY, maxX, maxY ) )
        return;
    minX += (float) originX; maxX += (float) originX; minY += (float) originY; maxY += (float) originY;
    if ( maxX <= (float) clip.left || minX >= (float) clip.Right() || maxY <= (float) clip.top || minY >= (float) clip.Bottom() )
        return;
    const UInt32 alphaScale = Scaled( tint.a, opacity );
    if ( 0 == alphaScale )
        return;

    UseColour();
    const VECTORGFX::CTessellatedMesh::TVertexVector& vertices = mesh.GetVertices();
    const VECTORGFX::CTessellatedMesh::TIndexVector& indices = mesh.GetIndices();

    // a vertex as premultiplied floats: the straight colour times the tint, its alpha times the alpha of the tint and the opacity
    const float scaleA = (float) alphaScale / 255.0f / 255.0f;
    const bool inside = minX >= (float) clip.left && maxX <= (float) clip.Right() && minY >= (float) clip.top && maxY <= (float) clip.Bottom();
    if ( inside )
    {
        const int base = (int) m_mesh.vertices.size();
        m_mesh.vertices.reserve( m_mesh.vertices.size() + vertices.size() );
        m_mesh.indices.reserve( m_mesh.indices.size() + indices.size() );
        for ( size_t i=0; i<vertices.size(); ++i )
        {
            const VECTORGFX::STessellatedVertex& v = vertices[ i ];
            const float alpha = (float) v.a * scaleA;
            Rml::Vertex vertex;
            vertex.position = Rml::Vector2f( v.x + (float) originX, v.y + (float) originY );
            vertex.tex_coord = Rml::Vector2f( 0.0f, 0.0f );
            vertex.colour = Rml::ColourbPremultiplied( (Rml::byte) ( (float) v.r * tint.r / 255.0f * alpha + 0.5f ), (Rml::byte) ( (float) v.g * tint.g / 255.0f * alpha + 0.5f ),
                                                       (Rml::byte) ( (float) v.b * tint.b / 255.0f * alpha + 0.5f ), (Rml::byte) ( alpha * 255.0f + 0.5f ) );
            m_mesh.vertices.push_back( vertex );
        }
        for ( size_t i=0; i<indices.size(); ++i )
            m_mesh.indices.push_back( base + (int) indices[ i ] );
        return;
    }

    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        float corner[ 3 ][ CutStride ];
        for ( UInt32 k=0; k<3; ++k )
        {
            const VECTORGFX::STessellatedVertex& v = vertices[ indices[ t + k ] ];
            const float alpha = (float) v.a * scaleA;
            corner[ k ][ 0 ] = v.x + (float) originX;
            corner[ k ][ 1 ] = v.y + (float) originY;
            corner[ k ][ 2 ] = (float) v.r * tint.r / 255.0f * alpha;
            corner[ k ][ 3 ] = (float) v.g * tint.g / 255.0f * alpha;
            corner[ k ][ 4 ] = (float) v.b * tint.b / 255.0f * alpha;
            corner[ k ][ 5 ] = alpha * 255.0f;
        }
        ClippedTriangle( corner[ 0 ], corner[ 1 ], corner[ 2 ], clip );
    }
}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::Line( Int32 x0, Int32 y0, Int32 x1, Int32 y1, Int32 thickness, const GUI::CRect& clip, Rml::ColourbPremultiplied colour )
{
    // the same steps as the software renderer; single pixel lines are merged into runs along a row
    Int32 dx = x1 > x0 ? x1 - x0 : x0 - x1;
    Int32 dy = y1 > y0 ? y0 - y1 : y1 - y0;
    Int32 sx = x0 < x1 ? 1 : -1;
    Int32 sy = y0 < y1 ? 1 : -1;
    Int32 error = dx + dy;
    Int32 half = thickness > 1 ? thickness / 2 : 0;

    bool runOpen = false;
    Int32 runY = 0, runFrom = 0, runTo = 0;
    while ( true )
    {
        if ( 0 == half )
        {
            if ( runOpen && y0 == runY && ( x0 == runTo + 1 || x0 == runFrom - 1 ) )
            {
                if ( x0 > runTo ) runTo = x0; else runFrom = x0;
            }
            else
            {
                if ( runOpen )
                    Fill( GUI::CRect( runFrom, runY, runTo - runFrom + 1, 1 ), clip, colour );
                runOpen = true;
                runY = y0;
                runFrom = runTo = x0;
            }
        }
        else
        {
            Fill( GUI::CRect( x0 - half, y0 - half, thickness, thickness ), clip, colour );
        }
        if ( x0 == x1 && y0 == y1 )
            break;
        Int32 e2 = 2 * error;
        if ( e2 >= dy )
        {
            error += dy;
            x0 += sx;
        }
        if ( e2 <= dx )
        {
            error += dx;
            y0 += sy;
        }
    }
    if ( runOpen )
        Fill( GUI::CRect( runFrom, runY, runTo - runFrom + 1, 1 ), clip, colour );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::Glyphs( const CString& font, const CString& text, Int32 x, Int32 y, const GUI::CRect& clip, const GUI::CColour& colour, Float32 opacity )
{
    GUI::TBitmapFontPtr bitmapFont = m_context.GetBitmapFont( font );
    if ( bitmapFont.IsNULL() || bitmapFont->GetAtlas().IsNULL() )
        return;
    Int32 width = 0, height = 0;
    if ( !m_context.HasFontTexture( font, width, height ) )
        return;
    const Int32 density = (Int32) bitmapFont->GetDensity();
    Use( font, true, width, height, (UInt32) density );

    Rml::ColourbPremultiplied tint = Premultiplied( colour, Scaled( colour.a, opacity ) );
    GUI::TCodePointVector codePoints;
    GUI::DecodeUtf8( text, codePoints );
    Float64 pen = (Float64) x;
    bool first = true;
    UInt32 previous = 0;
    for ( UInt32 i=0; i<(UInt32)codePoints.size(); ++i )
    {
        const GUI::CBitmapFont::TGlyph* glyph = bitmapFont->ResolveGlyph( codePoints[ i ] );
        if ( GUCEF_NULL == glyph )
            continue;
        if ( !first )
            pen += (Float64) bitmapFont->GetPairAdjustment( previous, codePoints[ i ] );
        first = false;
        previous = codePoints[ i ];
        // the pen moves in exact logical pixels; the glyph covers its source size divided by the density of the font, placed
        // on whole pixels of the frame drawn at the render scale
        Int32 left = 0, top = 0;
        GUI::CBitmapFont::GetGlyphFramePosition( *glyph, pen, y, m_scale, left, top );
        GUI::CRect destination( left, top, glyph->source.width * m_scale / density, glyph->source.height * m_scale / density );
        Image( destination, glyph->source, clip, tint );
        pen += GUI::CBitmapFont::GetExactAdvance( *glyph );
    }
}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::Effect( const GUI::CDrawSurface::TCommand& command, const GUI::CRect& destination, const GUI::CRect& clip, Rml::ColourbPremultiplied colour )
{
    const GUI::CRect area = destination.Intersection( clip );
    if ( area.IsEmpty() || destination.IsEmpty() || 0 == colour.alpha || !m_context.IsEffectAvailable( command.image ) )
        return;
    const GUI::CGuiEffect* effect = m_context.GetEffect( command.image );
    if ( GUCEF_NULL == effect || !effect->IsValid( command.effect ) )
        return;

    CRmlUIEffectDraw draw;
    draw.SetContext( &m_context );
    draw.SetEffect( command.image );
    draw.SetParameters( command.effect );
    draw.SetWidth( (float) destination.width );
    draw.SetHeight( (float) destination.height );
    draw.SetScale( (float) m_scale );
    Rml::Dictionary parameters;
    parameters[ RmlUIEffectDrawParameter ] = Rml::Variant( (void*) &draw );
    Rml::CompiledShader shader = m_renderManager.CompileShader( RmlUIEffectShaderName, parameters );
    if ( !shader )
        return;

    Flush();
    const float u0 = (float) ( area.left - destination.left ) / (float) destination.width;
    const float u1 = (float) ( area.Right() - destination.left ) / (float) destination.width;
    const float v0 = (float) ( area.top - destination.top ) / (float) destination.height;
    const float v1 = (float) ( area.Bottom() - destination.top ) / (float) destination.height;
    AddQuad( (float) area.left, (float) area.top, (float) area.Right(), (float) area.Bottom(), u0, v0, u1, v1, colour );

    CRmlUIWidgetElement::TBatch batch;
    batch.geometry = m_renderManager.MakeGeometry( std::move( m_mesh ) );
    batch.isFont = false;
    batch.textureWidth = 0;
    batch.textureHeight = 0;
    batch.density = 1;
    batch.effect = command.image;
    batch.shader = std::move( shader );
    m_batches.push_back( std::move( batch ) );
    m_mesh = Rml::Mesh();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIQuadBuilder::Execute( const GUI::CDrawSurface::TCommandVector& commands, const GUI::CRect& clip, Float32 opacity, Int32 offsetX, Int32 offsetY )
{
    // the commands are in logical pixels, the frame is drawn at the render scale (as the software renderer does)
    GUCEF::vector< GUI::CRect > clips;
    clips.push_back( ToFrame( clip ) );
    for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
    {
        const GUI::CDrawSurface::TCommand& command = commands[ i ];
        const GUI::CRect current = clips.back();
        GUI::CRect rect( command.rect.left + offsetX, command.rect.top + offsetY, command.rect.width, command.rect.height );
        Rml::ColourbPremultiplied colour = Premultiplied( command.colour, Scaled( command.colour.a, opacity ) );
        switch ( command.type )
        {
            case GUI::CDrawSurface::COMMAND_FILLRECT:
            {
                Fill( ToFrame( rect ), current, colour );
                break;
            }
            case GUI::CDrawSurface::COMMAND_STROKERECT:
            {
                Int32 t = command.thickness < 1 ? 1 : command.thickness;
                Fill( ToFrame( GUI::CRect( rect.left, rect.top, rect.width, t ) ), current, colour );
                Fill( ToFrame( GUI::CRect( rect.left, rect.Bottom() - t, rect.width, t ) ), current, colour );
                Fill( ToFrame( GUI::CRect( rect.left, rect.top + t, t, rect.height - 2*t ) ), current, colour );
                Fill( ToFrame( GUI::CRect( rect.Right() - t, rect.top + t, t, rect.height - 2*t ) ), current, colour );
                break;
            }
            case GUI::CDrawSurface::COMMAND_LINE:
            {
                Line( ( command.x0 + offsetX ) * m_scale, ( command.y0 + offsetY ) * m_scale, ( command.x1 + offsetX ) * m_scale, ( command.y1 + offsetY ) * m_scale,
                      command.thickness * m_scale, current, colour );
                break;
            }
            case GUI::CDrawSurface::COMMAND_POINTS:
            {
                for ( UInt32 p=0; p<(UInt32)command.points.size(); ++p )
                    Fill( ToFrame( GUI::CRect( command.points[ p ].x + offsetX, command.points[ p ].y + offsetY, 1, 1 ) ), current, colour );
                break;
            }
            case GUI::CDrawSurface::COMMAND_IMAGE:
            {
                // the source is in logical pixels of the image: its pixels divided by its density. A part of another image is drawn
                // from the texture of that image, in the rectangle where the part is
                GUI::CRect part;
                const CString textureAlias = m_context.GetImageTextureSource( command.image, part );
                Int32 width = 0, height = 0;
                if ( m_context.HasImageTexture( textureAlias, width, height ) )
                {
                    const UInt32 density = m_context.GetImageDensity( textureAlias );
                    Use( textureAlias, false, width, height, density );
                    const GUI::CRect whole = part.IsEmpty() ? GUI::CRect( 0, 0, width, height ) : part;
                    GUI::CRect source = whole;
                    if ( !command.source.IsEmpty() )
                        source = GUI::CRect( whole.left + command.source.left * (Int32) density, whole.top + command.source.top * (Int32) density,
                                             command.source.width * (Int32) density, command.source.height * (Int32) density );
                    Image( ToFrame( rect ), source, current, colour );
                }
                break;
            }
            case GUI::CDrawSurface::COMMAND_VECTOR:
            {
                // the mesh of the drawing at the real size of the rectangle, in pixels of the frame from its top left
                VECTORGFX::TTessellatedMeshNoLockPtr mesh = m_context.GetVectorMesh( command.image, command.text, (GUI::CDrawSurface::EVectorFit) command.x0, command.rect.width, command.rect.height );
                if ( !mesh.IsNULL() )
                    Vector( *mesh, rect.left * m_scale, rect.top * m_scale, current, command.colour, opacity );
                break;
            }
            case GUI::CDrawSurface::COMMAND_EFFECT:
            {
                Effect( command, ToFrame( rect ), current, colour );
                break;
            }
            case GUI::CDrawSurface::COMMAND_TEXT:
            {
                Glyphs( command.font, command.text, command.x0 + offsetX, command.y0 + offsetY, current, command.colour, opacity );
                break;
            }
            case GUI::CDrawSurface::COMMAND_PUSHCLIP:
            {
                clips.push_back( current.Intersection( ToFrame( rect ) ) );
                break;
            }
            case GUI::CDrawSurface::COMMAND_POPCLIP:
            {
                if ( clips.size() > 1 )
                    clips.pop_back();
                break;
            }
        }
    }
    Flush();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CRmlUIWidgetElement::TagName = "gucefwidget";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRmlUIWidgetElement::CRmlUIWidgetElement( const Rml::String& tag )
    : Rml::Element( tag )
    , m_context( GUCEF_NULL )
    , m_widget( GUCEF_NULL )
    , m_overlay( false )
    , m_valid( false )
    , m_commands()
    , m_clip()
    , m_opacity( 1.0f )
    , m_renderScale( 1 )
    , m_effectsRevision( 0 )
    , m_batches()
    , m_buildCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIWidgetElement::~CRmlUIWidgetElement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRmlUIWidgetElement::SetWidget( CRmlUIContext* context, GUI::CWidget* widget, bool overlay )
{GUCEF_TRACE;

    m_context = context;
    m_widget = widget;
    m_overlay = overlay;
    Invalidate();
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CRmlUIWidgetElement::GetWidget( void ) const
{GUCEF_TRACE;

    return m_widget;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIWidgetElement::Invalidate( void )
{GUCEF_TRACE;

    m_valid = false;
    m_batches.clear();
    m_commands.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIWidgetElement::GetBuildCount( void ) const
{GUCEF_TRACE;

    return m_buildCount;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIWidgetElement::IsUpToDate( const GUI::CDrawSurface::TCommandVector& commands, const GUI::CRect& clip, Float32 opacity ) const
{GUCEF_TRACE;

    if ( !m_valid || !( clip == m_clip ) || opacity != m_opacity || commands.size() != m_commands.size() || m_context->GetRenderScale() != m_renderScale )
        return false;
    for ( size_t i=0; i<commands.size(); ++i )
        if ( !SameCommand( commands[ i ], m_commands[ i ] ) )
            return false;
    // an effect left out or drawn before may be drawn differently now that effects changed
    if ( m_context->GetEffectsRevision() != m_effectsRevision )
        for ( size_t i=0; i<commands.size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_EFFECT == commands[ i ].type )
                return false;

    // a picture that changed size moves its texture coordinates
    for ( size_t i=0; i<m_batches.size(); ++i )
    {
        const TBatch& batch = m_batches[ i ];
        // an effect that was registered again or switched off is compiled anew or left out
        if ( !batch.effect.IsNULLOrEmpty() && !m_context->IsEffectAvailable( batch.effect ) )
            return false;
        if ( batch.texture.IsNULLOrEmpty() )
            continue;
        Int32 width = 0, height = 0;
        bool known = batch.isFont ? m_context->HasFontTexture( batch.texture, width, height ) : m_context->HasImageTexture( batch.texture, width, height );
        if ( !known || width != batch.textureWidth || height != batch.textureHeight )
            return false;
        // a density that changed moves the texture coordinates too
        UInt32 density = 1;
        if ( batch.isFont )
        {
            GUI::TBitmapFontPtr font = m_context->GetBitmapFont( batch.texture );
            density = font.IsNULL() ? 1 : font->GetDensity();
        }
        else
        {
            density = m_context->GetImageDensity( batch.texture );
        }
        if ( density != batch.density )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIWidgetElement::Build( const GUI::CDrawSurface::TCommandVector& commands, const GUI::CRect& clip, Float32 opacity )
{GUCEF_TRACE;

    m_batches.clear();
    Rml::RenderManager* renderManager = GetRenderManager();
    if ( GUCEF_NULL == renderManager )
        return;

    // the widget's commands are relative to the widget, the overlay's to the context
    Int32 offsetX = 0, offsetY = 0;
    if ( GUCEF_NULL != m_widget )
    {
        offsetX = m_widget->GetRect().left;
        offsetY = m_widget->GetRect().top;
    }
    CRmlUIQuadBuilder builder( *m_context, *renderManager, m_batches );
    builder.Execute( commands, clip, opacity, offsetX, offsetY );

    m_commands = commands;
    m_clip = clip;
    m_opacity = opacity;
    m_renderScale = m_context->GetRenderScale();
    m_effectsRevision = m_context->GetEffectsRevision();
    m_valid = true;
    ++m_buildCount;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIWidgetElement::OnRender( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context || ( GUCEF_NULL == m_widget && !m_overlay ) )
        return;

    GUI::CDrawSurface::TCommandVector commands;
    GUI::CRect clip( 0, 0, (Int32) m_context->GetLogicalWidth(), (Int32) m_context->GetLogicalHeight() );
    Float32 opacity = 1.0f;
    if ( m_overlay )
    {
        GUI::CWidgetPainter::PaintOverlay( *m_context, commands );
    }
    else
    {
        // what the widget may draw in: its own rectangle, within every ancestor that clips its children,
        // at the opacity of the whole chain
        GUCEF::vector< const GUI::CWidget* > chain;
        for ( const GUI::CWidget* w=m_widget; GUCEF_NULL != w; w=w->GetParentWidget() )
        {
            if ( !w->IsVisible() )
                return;
            chain.push_back( w );
        }
        for ( size_t i=chain.size(); i>1; --i )
        {
            const GUI::CWidget* ancestor = chain[ i-1 ];
            if ( !ancestor->AreChildrenShown() )
                return;
            opacity *= ancestor->GetFloatProperty( GUI::EWidgetProperty_Opacity );
            if ( ancestor->GetBoolProperty( GUI::EWidgetProperty_Clip ) )
                clip = clip.Intersection( ancestor->GetRect() );
        }
        opacity *= m_widget->GetFloatProperty( GUI::EWidgetProperty_Opacity );
        clip = clip.Intersection( m_widget->GetRect() );
        if ( clip.IsEmpty() || opacity <= 0.0f )
            return;
        GUI::CWidgetPainter::Paint( *m_widget, *m_context, commands );
    }

    if ( !IsUpToDate( commands, clip, opacity ) )
        Build( commands, clip, opacity );

    for ( size_t i=0; i<m_batches.size(); ++i )
    {
        const TBatch& batch = m_batches[ i ];
        if ( !batch.effect.IsNULLOrEmpty() )
        {
            if ( batch.shader && m_context->IsEffectAvailable( batch.effect ) )
                batch.geometry.Render( Rml::Vector2f( 0.0f, 0.0f ), Rml::Texture(), batch.shader );
        }
        else if ( batch.texture.IsNULLOrEmpty() )
        {
            batch.geometry.Render( Rml::Vector2f( 0.0f, 0.0f ) );
        }
        else
        {
            Rml::Texture texture = batch.isFont ? m_context->GetFontTexture( batch.texture ) : m_context->GetImageTexture( batch.texture );
            if ( texture )
                batch.geometry.Render( Rml::Vector2f( 0.0f, 0.0f ), texture );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace guidriverRmlUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
