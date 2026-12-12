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

#ifndef GUCEF_VECTORGFX_ETYPES_H
#define GUCEF_VECTORGFX_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_ETYPES_H
#include "gucefMATH_ETypes.h"
#define GUCEF_MATH_ETYPES_H
#endif /* GUCEF_MATH_ETYPES_H ? */

#ifdef __cplusplus

#ifndef GUCEF_MATH_CTAFFINE2D_H
#include "gucefMATH_CTAffine2D.h"
#define GUCEF_MATH_CTAFFINE2D_H
#endif /* GUCEF_MATH_CTAFFINE2D_H ? */

#ifndef GUCEF_MATH_CTVECTOR2D_H
#include "gucefMATH_CTVector2D.h"
#define GUCEF_MATH_CTVECTOR2D_H
#endif /* GUCEF_MATH_CTVECTOR2D_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::UInt8 UInt8;
typedef MATH::UInt16 UInt16;
typedef MATH::UInt32 UInt32;
typedef MATH::UInt64 UInt64;
typedef MATH::Int32 Int32;
typedef MATH::Int64 Int64;
typedef MATH::Float32 Float32;
typedef MATH::Float64 Float64;

/** The transform of a drawing, a shape or a paint in the plane */
typedef MATH::CTAffine2D< Float64 > CAffine2D;

/** A point or direction in the plane */
typedef MATH::CTVector2D< Float64 > CVector2D;

/** A point or direction in space */
typedef MATH::CTVector3D< Float64 > CVector3D;

/** A linear map of space: a rotation, or a map of colours */
typedef MATH::CTMatrix3D< Float64 > CMatrix3D;

/** The commands of a shape path */
enum EPathCommand
{
    PATHCOMMAND_MOVE_TO = 0 ,   /**< starts a contour at a point (1 point) */
    PATHCOMMAND_LINE_TO     ,   /**< a straight segment to a point (1 point) */
    PATHCOMMAND_QUAD_TO     ,   /**< a quadratic curve: control point, end point (2 points) */
    PATHCOMMAND_CUBIC_TO    ,   /**< a cubic curve: two control points, end point (3 points) */
    PATHCOMMAND_CLOSE           /**< closes the contour with a straight segment to its start (0 points) */
};
typedef enum EPathCommand TPathCommand;

/** Which points a set of contours covers, by their winding number w */
enum EFillRule
{
    FILLRULE_NON_ZERO = 0 ,     /**< w is not 0 */
    FILLRULE_EVEN_ODD           /**< w is odd */
};
typedef enum EFillRule TFillRule;

/** What a gradient does beyond its ends */
enum ESpreadMode
{
    SPREAD_PAD = 0 ,            /**< the end colours continue */
    SPREAD_REPEAT  ,            /**< the gradient starts again */
    SPREAD_REFLECT              /**< the gradient runs back and forth */
};
typedef enum ESpreadMode TSpreadMode;

/** What a paint is */
enum EPaintKind
{
    PAINT_SOLID = 0       ,
    PAINT_LINEAR_GRADIENT ,
    PAINT_RADIAL_GRADIENT ,
    PAINT_NOISE                 /**< fractal value noise looked up in the gradient (see CPaint::SetNoise) */
};
typedef enum EPaintKind TPaintKind;

/** How two segments of a stroked path meet */
enum EJoinStyle
{
    JOIN_MITER = 0 ,            /**< the outer edges are extended to a point (up to the miter limit, then bevelled) */
    JOIN_ROUND     ,            /**< a circle around the corner */
    JOIN_BEVEL                  /**< the corner is cut straight */
};
typedef enum EJoinStyle TJoinStyle;

/** How an open stroked path ends */
enum ECapStyle
{
    CAP_BUTT = 0 ,              /**< square at the end point */
    CAP_ROUND    ,              /**< a half circle */
    CAP_SQUARE                  /**< square, extended by half the width */
};
typedef enum ECapStyle TCapStyle;

/** A colour with 8 bit channels and straight (not premultiplied) alpha */
struct SRgba8
{
    UInt8 r;
    UInt8 g;
    UInt8 b;
    UInt8 a;

    SRgba8( void ) : r( 0 ), g( 0 ), b( 0 ), a( 255 ) {}
    SRgba8( UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha = 255 ) : r( red ), g( green ), b( blue ), a( alpha ) {}
};

/** A soft shadow or glow of a shape: the shape's coverage, moved by the offset, blurred, and drawn in a colour below the shape */
struct SShadowEffect
{
    Float64 offsetX;        /**< how far the shadow lies to the right of the shape, in pixels */
    Float64 offsetY;        /**< how far the shadow lies below the shape, in pixels */
    Float32 blurSigma;      /**< the standard deviation of the blur in pixels; 0 is a hard shadow */
    SRgba8 colour;          /**< the colour; its alpha is the strength where the blurred coverage is full */
    Float32 gain;           /**< the blurred coverage is multiplied by this before it is used, and stops at full: more than 1 makes a glow reach further and stronger */

    SShadowEffect( void ) : offsetX( 0.0 ), offsetY( 0.0 ), blurSigma( 0.0f ), colour( 0, 0, 0, 128 ), gain( 1.0f ) {}
    SShadowEffect( Float64 x, Float64 y, Float32 sigma, const SRgba8& c ) : offsetX( x ), offsetY( y ), blurSigma( sigma ), colour( c ), gain( 1.0f ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_ETYPES_H ? */
