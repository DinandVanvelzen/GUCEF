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

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#define GUCEF_VECTORGFX_CSHAPEPATH_H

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
 *  An outline: contours made of straight segments and quadratic and cubic curves, given as a list of commands and their points
 *  (Float64). Coordinates are those of the user, transformed when the path is flattened for drawing.
 *
 *  - A contour starts with MoveTo(). A segment added without a current point starts a contour at that point; one added after
 *    Close() starts a new contour at the start of the closed one, as SVG does.
 *  - ArcTo() takes the endpoint form of the SVG elliptical arc and stores it as cubic curves of at most 90 degrees.
 *  - Copying a path copies its lists.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CShapePath
{
    public:

    CShapePath( void );

    CShapePath( const CShapePath& src );

    ~CShapePath();

    CShapePath& operator=( const CShapePath& src );

    void Clear( void );

    bool IsEmpty( void ) const;

    void MoveTo( Float64 x, Float64 y );

    void LineTo( Float64 x, Float64 y );

    void QuadTo( Float64 controlX, Float64 controlY, Float64 x, Float64 y );

    void CubicTo( Float64 control1X, Float64 control1Y, Float64 control2X, Float64 control2Y, Float64 x, Float64 y );

    /**
     *  An elliptical arc from the current point to ( x, y ): radii, rotation of the ellipse in degrees and the two flags of SVG
     *  (the large arc and the sweep, which is the direction of increasing angle). Radii that are too small are scaled up
     *  until the arc exists; a radius of 0 gives a straight segment.
     */
    void ArcTo( Float64 radiusX, Float64 radiusY, Float64 rotationDegrees, bool largeArc, bool sweep, Float64 x, Float64 y );

    /** Closes the contour with a straight segment to its start. Nothing is added when no contour is open */
    void Close( void );

    /** Adds the contours of another path */
    void Append( const CShapePath& other );

    /** Transforms every point */
    void Transform( const SAffine2D& transform );

    UInt32 GetCommandCount( void ) const;

    TPathCommand GetCommand( UInt32 index ) const;

    /** The number of points the commands use: 1 for a move and a line, 2 for a quadratic, 3 for a cubic */
    UInt32 GetPointCount( void ) const;

    const UInt8* GetCommandData( void ) const;

    /** The points as x and y pairs, in the order the commands use them */
    const Float64* GetPointData( void ) const;

    /** The tight bounds of the outline (curves included, not their control polygon); false for an empty path */
    bool GetBounds( Float64& minX, Float64& minY, Float64& maxX, Float64& maxY ) const;

    /** The current point, where the next segment starts; false when there is none */
    bool GetCurrentPoint( Float64& x, Float64& y ) const;

    private:

    /** Starts a contour at the current point (or the origin) when none is open */
    void EnsureContour( void );

    void AddCommand( TPathCommand command );

    void AddPoint( Float64 x, Float64 y );

    private:

    GUCEF::vector< UInt8 > m_commands;
    GUCEF::vector< Float64 > m_points;
    Float64 m_currentX;
    Float64 m_currentY;
    Float64 m_startX;
    Float64 m_startY;
    bool m_hasCurrent;
    bool m_open;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */
