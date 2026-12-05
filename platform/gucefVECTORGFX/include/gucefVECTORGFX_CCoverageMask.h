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

#ifndef GUCEF_VECTORGFX_CCOVERAGEMASK_H
#define GUCEF_VECTORGFX_CCOVERAGEMASK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A rectangle of 8 bit coverage values (0 nothing, 255 everything) placed somewhere in device space: what the rasterizer makes and
 *  what drawing and clipping take. The coverage is a one channel pixel map, so it works with the pixel blocks of gucefIMAGE.
 *
 *  The pixel map is only reallocated when a larger size than ever before is asked for, so reusing one mask for tiles of one size,
 *  or smaller, allocates nothing after the first use. The map can be larger than the mask: use GetWidth() and GetHeight() for the
 *  size of the mask and the width and height parameters of the pixel blocks.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CCoverageMask
{
    public:

    CCoverageMask( void );

    ~CCoverageMask();

    /** Sets the position and size of the mask and clears it to 0 coverage */
    void Reset( Int32 left, Int32 top, UInt32 width, UInt32 height );

    /** Moves the mask in device space without changing its values */
    void SetPosition( Int32 left, Int32 top );

    Int32 GetLeft( void ) const;
    Int32 GetTop( void ) const;
    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;

    /** The pixel map that holds the values (at least GetWidth() by GetHeight() large, row 0 first); NULL before the first Reset() */
    IMAGE::CPixelMap* GetPixelMap( void );
    const IMAGE::CPixelMap* GetPixelMap( void ) const;

    /** The values of a row (GetWidth() of them) */
    UInt8* GetRow( UInt32 y );
    const UInt8* GetRow( UInt32 y ) const;

    /** The coverage at a device position; 0 outside the mask */
    UInt8 GetCoverageAt( Int32 x, Int32 y ) const;

    /** Multiplies by the coverage of another mask where they overlap and clears the rest: the intersection of two clips */
    void IntersectWith( const CCoverageMask& other );

    private:

    CCoverageMask( const CCoverageMask& src );
    CCoverageMask& operator=( const CCoverageMask& src );

    private:

    IMAGE::TPixelMapPtr m_pixels;
    Int32 m_left;
    Int32 m_top;
    UInt32 m_width;
    UInt32 m_height;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CCOVERAGEMASK_H ? */
