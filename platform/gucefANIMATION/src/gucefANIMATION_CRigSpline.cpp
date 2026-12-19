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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefANIMATION_CRigSpline.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigSpline::CRigSpline( void )
    : m_points()
    , m_isBSpline( true )
    , m_isValid( false )
    , m_bspline()
    , m_catmullRom( MATH::CATMULLROM_UNIFORM )
    , m_lengths()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigSpline::CRigSpline( const CRigSpline& src )
    : m_points()
    , m_isBSpline( true )
    , m_isValid( false )
    , m_bspline()
    , m_catmullRom( MATH::CATMULLROM_UNIFORM )
    , m_lengths()
{GUCEF_TRACE;

    *this = src;
}

/*-------------------------------------------------------------------------*/

CRigSpline::~CRigSpline()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigSpline&
CRigSpline::operator=( const CRigSpline& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_points = src.m_points;
        m_isBSpline = src.m_isBSpline;
        if ( src.m_isValid )
            Rebuild();
        else
            m_isValid = false;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CRigSpline::Build( const TPoint* points, UInt32 count, bool isBSpline )
{GUCEF_TRACE;

    m_isBSpline = isBSpline;
    m_points.assign( points, points + count );
    Rebuild();
    return m_isValid;
}

/*-------------------------------------------------------------------------*/

void
CRigSpline::Rebuild( void )
{GUCEF_TRACE;

    m_isValid = false;
    const UInt32 count = static_cast< UInt32 >( m_points.size() );
    if ( count < 2 )
        return;
    if ( m_isBSpline )
    {
        const UInt32 degree = count > 3 ? 3 : count - 1;
        if ( !m_bspline.Initialize( degree, &m_points[ 0 ], count ) )
            return;
        m_isValid = m_lengths.BuildPiecewise( m_bspline );
    }
    else
    {
        m_catmullRom.SetPoints( &m_points[ 0 ], count );
        m_isValid = m_lengths.BuildPiecewise( m_catmullRom );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigSpline::IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_isValid;
}

/*-------------------------------------------------------------------------*/

bool
CRigSpline::IsBSpline( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_isBSpline;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigSpline::GetPointCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_points.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CRigSpline::GetLength( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_isValid ? m_lengths.GetLength() : 0.0f;
}

/*-------------------------------------------------------------------------*/

template < typename TCurve >
Float32
CRigSpline::ToCurveParameter( const TCurve& curve, Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 clamped = u < 0.0f ? 0.0f : ( u > 1.0f ? 1.0f : u );
    return curve.GetMinParameter() + ( curve.GetMaxParameter() - curve.GetMinParameter() ) * clamped;
}

/*-------------------------------------------------------------------------*/

CRigSpline::TPoint
CRigSpline::GetPositionAt( Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_isValid )
        return m_points.empty() ? TPoint() : m_points[ 0 ];
    return m_isBSpline ? m_bspline.Evaluate( ToCurveParameter( m_bspline, u ) ) : m_catmullRom.Evaluate( ToCurveParameter( m_catmullRom, u ) );
}

/*-------------------------------------------------------------------------*/

CRigSpline::TPoint
CRigSpline::GetTangentAt( Float32 u ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_isValid )
        return TPoint();
    const TPoint derivative = m_isBSpline ? m_bspline.GetDerivative( ToCurveParameter( m_bspline, u ) ) : m_catmullRom.GetDerivative( ToCurveParameter( m_catmullRom, u ) );
    const Float32 length = derivative.GetLength();
    return length > 1e-12f ? derivative * ( 1.0f / length ) : TPoint();
}

/*-------------------------------------------------------------------------*/

Float32
CRigSpline::GetParameterAtLengthFraction( Float32 fraction ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_isValid )
        return 0.0f;
    const Float32 clamped = fraction < 0.0f ? 0.0f : ( fraction > 1.0f ? 1.0f : fraction );
    const Float32 distance = clamped * m_lengths.GetLength();
    if ( m_isBSpline )
    {
        const Float32 t = m_lengths.GetParameterAtDistance( m_bspline, distance );
        const Float32 range = m_bspline.GetMaxParameter() - m_bspline.GetMinParameter();
        return range > 0.0f ? ( t - m_bspline.GetMinParameter() ) / range : 0.0f;
    }
    const Float32 t = m_lengths.GetParameterAtDistance( m_catmullRom, distance );
    const Float32 range = m_catmullRom.GetMaxParameter() - m_catmullRom.GetMinParameter();
    return range > 0.0f ? ( t - m_catmullRom.GetMinParameter() ) / range : 0.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
