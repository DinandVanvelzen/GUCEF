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

#ifndef GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H
#define GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

#ifndef GUCEF_VECTORGFX_CCOVERAGEMASK_H
#include "gucefVECTORGFX_CCoverageMask.h"
#define GUCEF_VECTORGFX_CCOVERAGEMASK_H
#endif /* GUCEF_VECTORGFX_CCOVERAGEMASK_H ? */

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
 *  Turns polygons into anti-aliased coverage. Every edge adds, to the pixels it crosses, the signed area that it cuts off to its
 *  right (the accumulation method of the smooth rasterizers of font libraries); the sum along a row is the winding weighted
 *  coverage of each pixel. The result is exact for contours that do not overlap within a pixel, and for overlap a very small error
 *  at the overlapping pixels only.
 *
 *  - Use: Begin() with the region of device space, AddContour() or AddFlattened() for the polygons (contours are closed
 *    implicitly), Finish() with a fill rule. Coordinates are in device pixels; pixel ( 0, 0 ) of the device covers 0 .. 1.
 *  - Everything outside the region is cut off exactly: an edge left of the region still adds its winding to the rows it crosses.
 *  - The accumulation buffer is kept between uses and grows as needed, so after the first use at a size nothing allocates.
 *    One instance is for one thread.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CCoverageRasterizer
{
    public:

    CCoverageRasterizer( void );

    ~CCoverageRasterizer();

    /** Starts a rasterization of the region of device space with its top left pixel at ( left, top ) */
    void Begin( Int32 left, Int32 top, UInt32 width, UInt32 height );

    /** Adds a polygon of 'pointCount' points ( x and y pairs ); an edge runs from the last point back to the first */
    void AddContour( const Float64* points, UInt32 pointCount );

    /** Adds every contour of a flattened path; open ones are closed */
    void AddFlattened( const CFlattenedPath& path );

    /** Makes the coverage of what was added, according to the fill rule, in 'mask' (which is reset to the region) */
    void Finish( TFillRule rule, CCoverageMask& mask );

    private:

    CCoverageRasterizer( const CCoverageRasterizer& src );
    CCoverageRasterizer& operator=( const CCoverageRasterizer& src );

    void AddEdge( Float64 x0, Float64 y0, Float64 x1, Float64 y1 );

    /** An edge ( y0 < y1 ) inside the rows of the region, cut to the columns of the region */
    void AddClipped( Float64 x0, Float64 y0, Float64 x1, Float64 y1, Float32 direction );

    /** An edge ( y0 < y1 ) inside the rows and columns of the region */
    void Accumulate( Float64 x0, Float64 y0, Float64 x1, Float64 y1, Float32 direction );

    private:

    GUCEF::vector< Float32 > m_accumulation;
    Int32 m_left;
    Int32 m_top;
    UInt32 m_width;
    UInt32 m_height;
    size_t m_stride;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H ? */
