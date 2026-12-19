/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGSPLINE_H
#define GUCEF_ANIMATION_CRIGSPLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTBSPLINE_H
#include "gucefMATH_CTBSpline.h"
#define GUCEF_MATH_CTBSPLINE_H
#endif /* GUCEF_MATH_CTBSPLINE_H ? */

#ifndef GUCEF_MATH_CTCATMULLROMSPLINE_H
#include "gucefMATH_CTCatmullRomSpline.h"
#define GUCEF_MATH_CTCATMULLROMSPLINE_H
#endif /* GUCEF_MATH_CTCATMULLROMSPLINE_H ? */

#ifndef GUCEF_MATH_CTARCLENGTHTABLE_H
#include "gucefMATH_CTArcLengthTable.h"
#define GUCEF_MATH_CTARCLENGTHTABLE_H
#endif /* GUCEF_MATH_CTARCLENGTHTABLE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A spline through or along a list of points, as a rig program uses it: the value of the spline units. Two modes: a
 *  B-spline (clamped, degree 3 for four points or more; it starts and ends at the first and last point and is pulled
 *  towards the points between) and a Hermite one (a Catmull-Rom curve that passes through every point). Positions are
 *  asked by the normalised parameter u in [ 0, 1 ] over the whole curve, or by the fraction of the arc length.
 *  Build() allocates; the queries do not.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigSpline
{
    public:

    typedef MATH::TFloat32Vector3D TPoint;

    CRigSpline( void );

    CRigSpline( const CRigSpline& src );

    ~CRigSpline();

    CRigSpline& operator=( const CRigSpline& src );

    /** Makes the spline of the points; false, the spline is empty, for fewer than two points */
    bool Build( const TPoint* points, UInt32 count, bool isBSpline );

    bool IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool IsBSpline( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetPointCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The length of the curve */
    Float32 GetLength( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The position at the normalised parameter, clamped to [ 0, 1 ] */
    TPoint GetPositionAt( Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The direction of the curve at the normalised parameter, unit length; zero for a spline that is not valid */
    TPoint GetTangentAt( Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The normalised parameter at which the length so far is 'fraction' (0..1) of the whole length */
    Float32 GetParameterAtLengthFraction( Float32 fraction ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef MATH::CTBSpline< TPoint > TBSpline;
    typedef MATH::CTCatmullRomSpline< TPoint > TCatmullRom;
    typedef MATH::CTArcLengthTable< Float32 > TLengthTable;

    void Rebuild( void );

    template < typename TCurve > Float32 ToCurveParameter( const TCurve& curve, Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    GUCEF::vector< TPoint > m_points;
    bool m_isBSpline;
    bool m_isValid;
    TBSpline m_bspline;
    TCatmullRom m_catmullRom;
    TLengthTable m_lengths;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGSPLINE_H ? */
