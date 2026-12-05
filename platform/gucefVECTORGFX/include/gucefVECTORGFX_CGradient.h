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

#ifndef GUCEF_VECTORGFX_CGRADIENT_H
#define GUCEF_VECTORGFX_CGRADIENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

/** A colour at a position of a gradient */
struct SGradientStop
{
    Float32 offset;         /**< 0 at the start of the gradient, 1 at its end */
    SRgba8 colour;

    SGradientStop( void ) : offset( 0.0f ), colour() {}
    SGradientStop( Float32 position, const SRgba8& c ) : offset( position ), colour( c ) {}
};

/**
 *  The colours of a gradient: stops with an offset between 0 and 1 and a colour. Between two stops the colours are interpolated as
 *  premultiplied sRGB values (a transparent stop does not tint its neighbours); before the first stop and after the last the end
 *  colour continues. The gradient is turned into a lookup table of 16 bit premultiplied values for drawing.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CGradient
{
    public:

    /** The number of entries of a lookup table */
    static UInt32 TableSize( void ) { return 1024; }

    CGradient( void );

    ~CGradient();

    void Clear( void );

    /** Adds a stop; the offset is limited to 0 .. 1. Stops may be added in any order, those with equal offsets keep the order they were added in */
    void AddStop( Float32 offset, const SRgba8& colour );

    UInt32 GetStopCount( void ) const;

    const SGradientStop& GetStop( UInt32 index ) const;

    /**
     *  Fills 'table' with TableSize() entries of four 16 bit values (red, green, blue, alpha, premultiplied) for the offsets
     *  0 .. 1 in equal steps, all scaled by 'opacity' ( 0 .. 1 ). 'table' must hold 4 * TableSize() values.
     */
    void BuildTable( UInt16* table, Float32 opacity ) const;

    private:

    GUCEF::vector< SGradientStop > m_stops;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CGRADIENT_H ? */
