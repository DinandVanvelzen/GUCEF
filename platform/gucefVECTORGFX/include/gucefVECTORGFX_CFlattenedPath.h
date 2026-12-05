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

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_SAFFINE2D_H
#include "gucefVECTORGFX_SAffine2D.h"
#define GUCEF_VECTORGFX_SAFFINE2D_H
#endif /* GUCEF_VECTORGFX_SAFFINE2D_H ? */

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

/**
 *  A path made of straight segments only: contours of points (Float64, x and y pairs) in device space, each open or closed. The
 *  result of flattening a shape path; what the rasterizer and the stroker take. Reusing one instance for many paths keeps its
 *  buffers, so after warm-up nothing allocates.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFlattenedPath
{
    public:

    CFlattenedPath( void );

    ~CFlattenedPath();

    /** Empties the path and keeps the buffers */
    void Clear( void );

    /** Starts a contour; the points added next belong to it */
    void BeginContour( void );

    void AddPoint( Float64 x, Float64 y );

    /** Ends the contour that was begun; a contour with fewer than 2 points is dropped */
    void EndContour( bool closed );

    UInt32 GetContourCount( void ) const;

    /** The index of the first point of a contour, and how many it has */
    UInt32 GetContourStart( UInt32 contour ) const;

    UInt32 GetContourPointCount( UInt32 contour ) const;

    bool IsContourClosed( UInt32 contour ) const;

    UInt32 GetPointCount( void ) const;

    /** All points, x and y pairs, contour after contour */
    const Float64* GetPoints( void ) const;

    /** The bounds of all points; false when there are none */
    bool GetBounds( Float64& minX, Float64& minY, Float64& maxX, Float64& maxY ) const;

    /** Becomes a copy of 'src' with every point moved by the transform */
    void AssignTransformed( const CFlattenedPath& src, const SAffine2D& transform );

    private:

    GUCEF::vector< Float64 > m_points;
    GUCEF::vector< UInt32 > m_starts;
    GUCEF::vector< UInt8 > m_closed;
    UInt32 m_openStart;
    bool m_inContour;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */
