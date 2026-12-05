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

#ifndef GUCEF_VECTORGFX_CPATHFLATTENER_H
#define GUCEF_VECTORGFX_CPATHFLATTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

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
 *  Turns the curves of a shape path into straight segments. The number of segments of a curve follows from a closed form bound
 *  (the second differences of its control polygon, after Wang): the polyline stays within 'tolerance' of the curve, whatever the
 *  curve, without recursion. The path is transformed first, so the tolerance is in the units of the result (device pixels).
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CPathFlattener
{
    public:

    /** The tolerance of fills and of strokes, in device pixels */
    static Float64 FillTolerance( void ) { return 0.1; }
    static Float64 StrokeTolerance( void ) { return 0.25; }

    /** The most segments one curve is cut into */
    static UInt32 MaxSegmentsPerCurve( void ) { return 1000; }

    /** Flattens 'path' transformed by 'transform' into 'result' (which is emptied first) */
    static void Flatten( const CShapePath& path, const SAffine2D& transform, Float64 tolerance, CFlattenedPath& result );

    /** The number of segments for a quadratic and a cubic curve given by the points ( x and y pairs ), already in device space */
    static UInt32 CountQuadSegments( const Float64* p, Float64 tolerance );

    static UInt32 CountCubicSegments( const Float64* p, Float64 tolerance );

    private:

    CPathFlattener( void );
    ~CPathFlattener();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CPATHFLATTENER_H ? */
