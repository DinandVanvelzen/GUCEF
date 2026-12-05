/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CPathRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsColourTarget( const IMAGE::CPixelMap& map )
{
    return GUCEF::DATATYPE_UINT8 == map.GetPixelComponentDataType() && ( IMAGE::PSF_RGBA == map.GetPixelStorageFormat() || IMAGE::PSF_BGRA == map.GetPixelStorageFormat() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPathRenderer::CPathRenderer( void )
    : m_flat()       ,
      m_moved()      ,
      m_rasterizer() ,
      m_mask()       ,
      m_layer()      ,
      m_blur()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPathRenderer::~CPathRenderer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPathRenderer::FillPath( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CShapePath& path, const SAffine2D& userToDevice,
                         TFillRule rule, const CPaint& paint, Float32 opacity, const CCoverageMask* clip, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    if ( !IsColourTarget( target ) )
        return false;
    // flattened in the space of the target: the coordinates stay small however far the target lies from the origin of the device
    const SAffine2D toTarget = SAffine2D::Translation( -(Float64) originX, -(Float64) originY ).Multiply( userToDevice );
    CPathFlattener::Flatten( path, toTarget, CPathFlattener::FillTolerance(), m_flat );
    return FillFlattened( target, originX, originY, m_flat, userToDevice, rule, paint, opacity, clip, policy );
}

/*-------------------------------------------------------------------------*/

bool
CPathRenderer::FillFlattened( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, const SAffine2D& userToDevice,
                              TFillRule rule, const CPaint& paint, Float32 opacity, const CCoverageMask* clip, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    if ( !IsColourTarget( target ) )
        return false;
    if ( !( opacity > 0.0f ) )
        return true;
    if ( opacity > 1.0f )
        opacity = 1.0f;

    // the region to rasterize is what the shape covers, cut to the target and to the clip
    Float64 minX, minY, maxX, maxY;
    if ( !path.GetBounds( minX, minY, maxX, maxY ) )
        return true;
    Int64 left = (Int64) floor( minX ), top = (Int64) floor( minY );
    Int64 right = (Int64) ceil( maxX ), bottom = (Int64) ceil( maxY );
    if ( left < 0 ) left = 0;
    if ( top < 0 ) top = 0;
    if ( right > (Int64) target.GetWidthInPixels() ) right = target.GetWidthInPixels();
    if ( bottom > (Int64) target.GetHeightInPixels() ) bottom = target.GetHeightInPixels();
    if ( GUCEF_NULL != clip )
    {
        const Int64 cl = (Int64) clip->GetLeft() - originX, ct = (Int64) clip->GetTop() - originY;
        if ( left < cl ) left = cl;
        if ( top < ct ) top = ct;
        if ( right > cl + (Int64) clip->GetWidth() ) right = cl + clip->GetWidth();
        if ( bottom > ct + (Int64) clip->GetHeight() ) bottom = ct + clip->GetHeight();
    }
    if ( right <= left || bottom <= top )
        return true;
    const UInt32 width = (UInt32) ( right - left ), height = (UInt32) ( bottom - top );

    m_rasterizer.Begin( (Int32) left, (Int32) top, width, height );
    m_rasterizer.AddFlattened( path );
    m_rasterizer.Finish( rule, m_mask );
    if ( GUCEF_NULL != clip )
    {
        // the clip is in device space: the mask is placed there for the intersection (its values stay)
        m_mask.SetPosition( (Int32) left + originX, (Int32) top + originY );
        m_mask.IntersectWith( *clip );
    }

    IMAGE::CPixelMap* maskMap = m_mask.GetPixelMap();
    if ( PAINT_SOLID == paint.GetKind() )
    {
        paint.Prepare( userToDevice );
        const SRgba8 colour = paint.GetSolidColour();
        // the paint with its own opacity, then the opacity of the shape: both scale the colour
        const Float32 alpha = (Float32) colour.a / 255.0f * paint.GetOpacity() * opacity;
        const UInt8 a = (UInt8) ( alpha * 255.0f + 0.5f );
        const UInt8 r = (UInt8) ( (Float32) colour.r * alpha + 0.5f );
        const UInt8 g = (UInt8) ( (Float32) colour.g * alpha + 0.5f );
        const UInt8 b = (UInt8) ( (Float32) colour.b * alpha + 0.5f );
        return IMAGE::CPixelMapCompositor::FillMasked( target, (Int32) left, (Int32) top, *maskMap, 0, 0, width, height, r, g, b, a, policy );
    }

    // a gradient: the colours of the covered area are made in a layer of the target's size (reused), the layer is then drawn through the mask
    if ( m_layer.IsNULL() || m_layer->GetWidthInPixels() < width || m_layer->GetHeightInPixels() < height )
    {
        const UInt32 layerWidth = m_layer.IsNULL() || m_layer->GetWidthInPixels() < width ? width : m_layer->GetWidthInPixels();
        const UInt32 layerHeight = m_layer.IsNULL() || m_layer->GetHeightInPixels() < height ? height : m_layer->GetHeightInPixels();
        m_layer = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, layerWidth, layerHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    }
    paint.Prepare( userToDevice );
    for ( UInt32 y=0; y<height; ++y )
        paint.FillRow( static_cast< UInt8* >( m_layer->GetDataAtScanLine( y ) ), (Int32) left + originX, (Int32) top + originY + (Int32) y, width );
    const UInt8 weight = (UInt8) ( opacity * 255.0f + 0.5f );
    return IMAGE::CPixelMapCompositor::BlitMasked( *m_layer, 0, 0, width, height, target, (Int32) left, (Int32) top, *maskMap, 0, 0, weight, policy );
}

void
CPathRenderer::RasterizeMask( Int32 left, Int32 top, UInt32 width, UInt32 height, const CFlattenedPath& path, TFillRule rule, CCoverageMask& mask )
{GUCEF_TRACE;

    m_rasterizer.Begin( left, top, width, height );
    m_rasterizer.AddFlattened( path );
    m_rasterizer.Finish( rule, mask );
}

/*-------------------------------------------------------------------------*/

bool
CPathRenderer::DrawShadow( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, TFillRule rule, const SShadowEffect& effect,
                           Float32 opacity, const CCoverageMask* clip, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    if ( !IsColourTarget( target ) )
        return false;
    if ( !( opacity > 0.0f ) || 0 == effect.colour.a )
        return true;
    if ( opacity > 1.0f )
        opacity = 1.0f;

    // the shape moved to where the shadow lies
    m_moved.Clear();
    for ( UInt32 i=0; i<path.GetContourCount(); ++i )
    {
        const Float64* xy = path.GetPoints() + (size_t) path.GetContourStart( i ) * 2;
        const UInt32 count = path.GetContourPointCount( i );
        m_moved.BeginContour();
        for ( UInt32 p=0; p<count; ++p )
            m_moved.AddPoint( xy[ p * 2 ] + effect.offsetX, xy[ p * 2 + 1 ] + effect.offsetY );
        m_moved.EndContour( path.IsContourClosed( i ) );
    }
    Float64 minX, minY, maxX, maxY;
    if ( !m_moved.GetBounds( minX, minY, maxX, maxY ) )
        return true;

    // what the blur reaches: the window of the passes on each side
    const UInt32 passes = 3;
    const UInt32 radius = effect.blurSigma > 0.0f ? IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( effect.blurSigma, passes ) : 0;
    const Int64 margin = (Int64) radius * passes;
    // the region is the shadow with its blur, cut to what can reach the target (the target and the margin around it)
    Int64 left = (Int64) floor( minX ) - margin, top = (Int64) floor( minY ) - margin;
    Int64 right = (Int64) ceil( maxX ) + margin, bottom = (Int64) ceil( maxY ) + margin;
    const Int64 reachLeft = -margin, reachTop = -margin;
    const Int64 reachRight = (Int64) target.GetWidthInPixels() + margin, reachBottom = (Int64) target.GetHeightInPixels() + margin;
    if ( left < reachLeft ) left = reachLeft;
    if ( top < reachTop ) top = reachTop;
    if ( right > reachRight ) right = reachRight;
    if ( bottom > reachBottom ) bottom = reachBottom;
    if ( right <= left || bottom <= top )
        return true;
    const UInt32 width = (UInt32) ( right - left ), height = (UInt32) ( bottom - top );

    m_rasterizer.Begin( (Int32) left, (Int32) top, width, height );
    m_rasterizer.AddFlattened( m_moved );
    m_rasterizer.Finish( rule, m_mask );
    if ( radius > 0 )
        m_blur.BoxBlurRect( *m_mask.GetPixelMap(), 0, 0, width, height, radius, radius, passes, IMAGE::BLUREDGE_TRANSPARENT );
    if ( effect.gain != 1.0f && effect.gain >= 0.0f )
    {
        // the coverage times the gain, up to full
        for ( UInt32 y=0; y<height; ++y )
        {
            UInt8* row = m_mask.GetRow( y );
            for ( UInt32 x=0; x<width; ++x )
            {
                const Float32 v = (Float32) row[ x ] * effect.gain + 0.5f;
                row[ x ] = v >= 255.0f ? 255 : (UInt8) v;
            }
        }
    }
    if ( GUCEF_NULL != clip )
    {
        m_mask.SetPosition( (Int32) left + originX, (Int32) top + originY );
        m_mask.IntersectWith( *clip );
    }

    // only the part of the region that lies on the target is drawn
    const Float32 alpha = (Float32) effect.colour.a / 255.0f * opacity;
    const UInt8 a = (UInt8) ( alpha * 255.0f + 0.5f );
    const UInt8 r = (UInt8) ( (Float32) effect.colour.r * alpha + 0.5f );
    const UInt8 g = (UInt8) ( (Float32) effect.colour.g * alpha + 0.5f );
    const UInt8 b = (UInt8) ( (Float32) effect.colour.b * alpha + 0.5f );
    Int64 drawLeft = left < 0 ? 0 : left, drawTop = top < 0 ? 0 : top;
    Int64 drawRight = right > (Int64) target.GetWidthInPixels() ? (Int64) target.GetWidthInPixels() : right;
    Int64 drawBottom = bottom > (Int64) target.GetHeightInPixels() ? (Int64) target.GetHeightInPixels() : bottom;
    if ( drawRight <= drawLeft || drawBottom <= drawTop )
        return true;
    return IMAGE::CPixelMapCompositor::FillMasked( target, (Int32) drawLeft, (Int32) drawTop, *m_mask.GetPixelMap(), (Int32) ( drawLeft - left ), (Int32) ( drawTop - top ),
                                                    (UInt32) ( drawRight - drawLeft ), (UInt32) ( drawBottom - drawTop ), r, g, b, a, policy );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
