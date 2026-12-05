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

#include "gucefVECTORGFX_CCoverageRasterizer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCoverageRasterizer::CCoverageRasterizer( void )
    : m_accumulation() ,
      m_left( 0 )      ,
      m_top( 0 )       ,
      m_width( 0 )     ,
      m_height( 0 )    ,
      m_stride( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCoverageRasterizer::~CCoverageRasterizer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::Begin( Int32 left, Int32 top, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_left = left;
    m_top = top;
    m_width = width;
    m_height = height;
    // two cells more per row than pixels: the area right of the last pixel lands there
    m_stride = (size_t) width + 2;
    const size_t needed = m_stride * height;
    if ( m_accumulation.size() < needed )
        m_accumulation.resize( needed );
    for ( size_t i=0; i<needed; ++i )
        m_accumulation[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::AddContour( const Float64* points, UInt32 pointCount )
{GUCEF_TRACE;

    if ( pointCount < 2 || GUCEF_NULL == points || 0 == m_width || 0 == m_height )
        return;
    const Float64 ox = (Float64) m_left, oy = (Float64) m_top;
    for ( UInt32 i=0; i<pointCount; ++i )
    {
        const UInt32 next = i + 1 == pointCount ? 0 : i + 1;
        AddEdge( points[ i * 2 ] - ox, points[ i * 2 + 1 ] - oy, points[ next * 2 ] - ox, points[ next * 2 + 1 ] - oy );
    }
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::AddFlattened( const CFlattenedPath& path )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<path.GetContourCount(); ++c )
        AddContour( path.GetPoints() + (size_t) path.GetContourStart( c ) * 2, path.GetContourPointCount( c ) );
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::AddEdge( Float64 x0, Float64 y0, Float64 x1, Float64 y1 )
{GUCEF_TRACE;

    // only finite coordinates can be drawn
    if ( !( x0 - x0 == 0.0 ) || !( y0 - y0 == 0.0 ) || !( x1 - x1 == 0.0 ) || !( y1 - y1 == 0.0 ) )
        return;
    if ( y0 == y1 )
        return;
    Float32 direction = 1.0f;
    if ( y0 > y1 )
    {
        Float64 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
        direction = -1.0f;
    }
    const Float64 height = (Float64) m_height;
    if ( y1 <= 0.0 || y0 >= height )
        return;
    // cut to the rows of the region
    const Float64 dxdy = ( x1 - x0 ) / ( y1 - y0 );
    if ( y0 < 0.0 )
    {
        x0 -= y0 * dxdy;
        y0 = 0.0;
    }
    if ( y1 > height )
    {
        x1 = x0 + ( height - y0 ) * dxdy;
        y1 = height;
    }
    AddClipped( x0, y0, x1, y1, direction );
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::AddClipped( Float64 x0, Float64 y0, Float64 x1, Float64 y1, Float32 direction )
{GUCEF_TRACE;

    const Float64 width = (Float64) m_width;
    // what lies left or right of the region only keeps its winding: a vertical edge at the border of the region
    if ( x0 <= 0.0 && x1 <= 0.0 )
    {
        Accumulate( 0.0, y0, 0.0, y1, direction );
        return;
    }
    if ( x0 >= width && x1 >= width )
    {
        Accumulate( width, y0, width, y1, direction );
        return;
    }
    const Float64 slope = ( y1 - y0 ) / ( x1 - x0 );
    if ( x0 < 0.0 )
    {
        Float64 yc = y0 + ( 0.0 - x0 ) * slope;
        if ( yc < y0 ) yc = y0;
        if ( yc > y1 ) yc = y1;
        Accumulate( 0.0, y0, 0.0, yc, direction );
        AddClipped( 0.0, yc, x1, y1, direction );
        return;
    }
    if ( x1 < 0.0 )
    {
        Float64 yc = y0 + ( 0.0 - x0 ) * slope;
        if ( yc < y0 ) yc = y0;
        if ( yc > y1 ) yc = y1;
        AddClipped( x0, y0, 0.0, yc, direction );
        Accumulate( 0.0, yc, 0.0, y1, direction );
        return;
    }
    if ( x0 > width )
    {
        Float64 yc = y0 + ( width - x0 ) * slope;
        if ( yc < y0 ) yc = y0;
        if ( yc > y1 ) yc = y1;
        Accumulate( width, y0, width, yc, direction );
        AddClipped( width, yc, x1, y1, direction );
        return;
    }
    if ( x1 > width )
    {
        Float64 yc = y0 + ( width - x0 ) * slope;
        if ( yc < y0 ) yc = y0;
        if ( yc > y1 ) yc = y1;
        AddClipped( x0, y0, width, yc, direction );
        Accumulate( width, yc, width, y1, direction );
        return;
    }
    Accumulate( x0, y0, x1, y1, direction );
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::Accumulate( Float64 x0, Float64 y0, Float64 x1, Float64 y1, Float32 direction )
{GUCEF_TRACE;

    if ( !( y1 > y0 ) )
        return;
    const Float64 width = (Float64) m_width;
    const Float64 dxdy = ( x1 - x0 ) / ( y1 - y0 );
    Int32 firstRow = (Int32) floor( y0 );
    Int32 endRow = (Int32) ceil( y1 );
    if ( firstRow < 0 ) firstRow = 0;
    if ( endRow > (Int32) m_height ) endRow = (Int32) m_height;
    for ( Int32 y=firstRow; y<endRow; ++y )
    {
        const Float64 top = y0 > (Float64) y ? y0 : (Float64) y;
        const Float64 bottom = y1 < (Float64) ( y + 1 ) ? y1 : (Float64) ( y + 1 );
        const Float64 rowHeight = bottom - top;
        if ( !( rowHeight > 0.0 ) )
            continue;
        const Float64 xa = x0 + ( top - y0 ) * dxdy;
        const Float64 xb = x0 + ( bottom - y0 ) * dxdy;
        Float64 left = xa < xb ? xa : xb;
        Float64 right = xa < xb ? xb : xa;
        if ( left < 0.0 ) left = 0.0;
        if ( right > width ) right = width;
        if ( right < left ) right = left;
        const Float32 d = (Float32) rowHeight * direction;
        Float32* row = &m_accumulation[ (size_t) y * m_stride ];
        const Int32 il = (Int32) floor( left );
        const Int32 ir = (Int32) ceil( right );
        if ( ir <= il + 1 )
        {
            // inside one pixel column: the area to the right of the edge is split between this pixel and the next
            const Float32 mean = (Float32) ( 0.5 * ( left + right ) - (Float64) il );
            row[ il ] += d * ( 1.0f - mean );
            row[ il + 1 ] += d * mean;
        }
        else
        {
            // across several pixels
            const Float64 s = 1.0 / ( right - left );
            const Float64 x0f = left - (Float64) il;
            const Float64 a0 = 0.5 * s * ( 1.0 - x0f ) * ( 1.0 - x0f );
            const Float64 x1f = right - (Float64) ( ir - 1 );
            const Float64 am = 0.5 * s * x1f * x1f;
            row[ il ] += d * (Float32) a0;
            if ( ir == il + 2 )
            {
                row[ il + 1 ] += d * (Float32) ( 1.0 - a0 - am );
            }
            else
            {
                const Float64 a1 = s * ( 1.5 - x0f );
                row[ il + 1 ] += d * (Float32) ( a1 - a0 );
                for ( Int32 x=il+2; x<ir-1; ++x )
                    row[ x ] += d * (Float32) s;
                const Float64 a2 = a1 + (Float64) ( ir - il - 3 ) * s;
                row[ ir - 1 ] += d * (Float32) ( 1.0 - a2 - am );
            }
            row[ ir ] += d * (Float32) am;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CCoverageRasterizer::Finish( TFillRule rule, CCoverageMask& mask )
{GUCEF_TRACE;

    mask.Reset( m_left, m_top, m_width, m_height );
    if ( 0 == m_width || 0 == m_height )
        return;
    for ( UInt32 y=0; y<m_height; ++y )
    {
        const Float32* row = &m_accumulation[ (size_t) y * m_stride ];
        UInt8* out = mask.GetRow( y );
        Float32 sum = 0.0f;
        for ( UInt32 x=0; x<m_width; ++x )
        {
            sum += row[ x ];
            Float32 v = sum < 0.0f ? -sum : sum;
            if ( FILLRULE_EVEN_ODD == rule )
            {
                // the winding folded into 0 .. 1 and back: odd windings are inside
                v = v - 2.0f * floorf( v * 0.5f );
                if ( v > 1.0f )
                    v = 2.0f - v;
            }
            else
            if ( v > 1.0f )
                v = 1.0f;
            out[ x ] = (UInt8) ( v * 255.0f + 0.5f );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
