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

#include <string.h>

#ifndef GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#include "gucefIMAGE_CPixelMapCompositor.h"
#define GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#endif /* GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H ? */

#include "gucefVECTORGFX_CCoverageMask.h"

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

CCoverageMask::CCoverageMask( void )
    : m_pixels()   ,
      m_left( 0 )  ,
      m_top( 0 )   ,
      m_width( 0 ) ,
      m_height( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCoverageMask::~CCoverageMask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCoverageMask::Reset( Int32 left, Int32 top, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_left = left;
    m_top = top;
    m_width = width;
    m_height = height;
    if ( 0 == width || 0 == height )
        return;
    const UInt32 haveWidth = m_pixels.IsNULL() ? 0 : m_pixels->GetWidthInPixels();
    const UInt32 haveHeight = m_pixels.IsNULL() ? 0 : m_pixels->GetHeightInPixels();
    if ( haveWidth < width || haveHeight < height )
    {
        // grows to the largest size asked for in each direction, so repeated use at one size allocates once
        const UInt32 newWidth = haveWidth > width ? haveWidth : width;
        const UInt32 newHeight = haveHeight > height ? haveHeight : height;
        m_pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, newWidth, newHeight, IMAGE::PSF_SINGLE_CHANNEL_ALPHA, GUCEF::DATATYPE_UINT8 ) );
        return;
    }
    for ( UInt32 y=0; y<height; ++y )
        memset( GetRow( y ), 0, width );
}

/*-------------------------------------------------------------------------*/

void
CCoverageMask::SetPosition( Int32 left, Int32 top )
{
    m_left = left;
    m_top = top;
}

/*-------------------------------------------------------------------------*/

Int32 CCoverageMask::GetLeft( void ) const { return m_left; }
Int32 CCoverageMask::GetTop( void ) const { return m_top; }
UInt32 CCoverageMask::GetWidth( void ) const { return m_width; }
UInt32 CCoverageMask::GetHeight( void ) const { return m_height; }

/*-------------------------------------------------------------------------*/

IMAGE::CPixelMap*
CCoverageMask::GetPixelMap( void )
{
    return m_pixels.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

const IMAGE::CPixelMap*
CCoverageMask::GetPixelMap( void ) const
{
    return const_cast< IMAGE::TPixelMapPtr& >( m_pixels ).GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

UInt8*
CCoverageMask::GetRow( UInt32 y )
{
    return static_cast< UInt8* >( m_pixels->GetDataAtScanLine( y ) );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CCoverageMask::GetRow( UInt32 y ) const
{
    return static_cast< const UInt8* >( m_pixels->GetDataAtScanLine( y ) );
}

/*-------------------------------------------------------------------------*/

UInt8
CCoverageMask::GetCoverageAt( Int32 x, Int32 y ) const
{
    const Int64 px = (Int64) x - m_left, py = (Int64) y - m_top;
    if ( px < 0 || py < 0 || px >= (Int64) m_width || py >= (Int64) m_height || m_pixels.IsNULL() )
        return 0;
    return GetRow( (UInt32) py )[ px ];
}

/*-------------------------------------------------------------------------*/

void
CCoverageMask::IntersectWith( const CCoverageMask& other )
{GUCEF_TRACE;

    if ( 0 == m_width || 0 == m_height )
        return;
    if ( 0 == other.m_width || 0 == other.m_height )
    {
        for ( UInt32 y=0; y<m_height; ++y )
            memset( GetRow( y ), 0, m_width );
        return;
    }
    // what the other mask does not cover is cleared, the rest multiplied
    for ( UInt32 y=0; y<m_height; ++y )
    {
        const Int64 oy = (Int64) m_top + y - other.m_top;
        UInt8* row = GetRow( y );
        if ( oy < 0 || oy >= (Int64) other.m_height )
        {
            memset( row, 0, m_width );
            continue;
        }
        const UInt8* otherRow = other.GetRow( (UInt32) oy );
        for ( UInt32 x=0; x<m_width; ++x )
        {
            const Int64 ox = (Int64) m_left + x - other.m_left;
            if ( ox < 0 || ox >= (Int64) other.m_width )
            {
                row[ x ] = 0;
                continue;
            }
            const UInt32 v = (UInt32) row[ x ] * otherRow[ ox ] + 128;
            row[ x ] = (UInt8) ( ( v + ( v >> 8 ) ) >> 8 );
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
