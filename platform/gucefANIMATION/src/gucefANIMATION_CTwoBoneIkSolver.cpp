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

#include <math.h>

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CTwoBoneIkSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static GUCEF_ANIMATION_REALTIME_CONTEXT Float32
SafeAcos( Float32 value )
{
    if ( value <= -1.0f )
        return 3.14159265358979f;
    if ( value >= 1.0f )
        return 0.0f;
    return acosf( value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTwoBoneIkSolver::SResult::SResult( void )
    : upperDelta()
    , midDelta()
    , midPosition()
    , endPosition()
    , reachable( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTwoBoneIkSolver::Solve( const TVector& upper  ,
                         const TVector& mid    ,
                         const TVector& end    ,
                         const TVector& target ,
                         const TVector* pole   ,
                         Float32 softness      ,
                         SResult& result       ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    result.upperDelta = TQuaternion();
    result.midDelta = TQuaternion();
    result.midPosition = mid;
    result.endPosition = end;
    result.reachable = false;

    const TVector ab = mid - upper;
    const TVector bc = end - mid;
    const TVector ac = end - upper;
    const TVector at = target - upper;
    const Float32 lab = ab.GetLength();
    const Float32 lcb = bc.GetLength();
    const Float32 lac = ac.GetLength();
    Float32 distance = at.GetLength();
    const Float32 eps = 1.0e-6f;
    if ( lab < eps || lcb < eps || lac < eps || distance < eps )
        return false;

    const Float32 reach = lab + lcb;
    result.reachable = distance <= reach;
    const TVector towards = at * ( 1.0f / distance );

    // soft reach: the last share of the reach eases in
    Float32 soft = softness > 0.0f ? ( softness < 0.5f ? softness : 0.5f ) * reach : 0.0f;
    if ( soft > 0.0f )
    {
        const Float32 start = reach - soft;
        if ( distance > start )
            distance = start + soft * ( 1.0f - expf( -( distance - start ) / soft ) );
    }
    const Float32 shortest = fabsf( lab - lcb ) * 1.0001f + eps;
    const Float32 longest = reach * ( 1.0f - 1.0e-6f );
    distance = distance < shortest ? shortest : ( distance > longest ? longest : distance );

    // the bend plane: the current one, else the pole, else any
    const TVector acUnit = ac * ( 1.0f / lac );
    TVector bendAxis = acUnit.Cross( ab );
    if ( bendAxis.GetSquaredLength() < 1.0e-10f * lab * lab )
    {
        if ( GUCEF_NULL != pole )
            bendAxis = acUnit.Cross( *pole - upper );
        if ( bendAxis.GetSquaredLength() < 1.0e-12f )
            bendAxis = acUnit.Cross( TVector( 0.0f, 0.0f, 1.0f ) );
        if ( bendAxis.GetSquaredLength() < 1.0e-12f )
            bendAxis = acUnit.Cross( TVector( 1.0f, 0.0f, 0.0f ) );
    }
    bendAxis = bendAxis.Normalized();

    // the angles of the triangle now and wanted
    const Float32 upperAngleNow = SafeAcos( acUnit.Dot( ab * ( 1.0f / lab ) ) );
    const Float32 midAngleNow = SafeAcos( ( ab * ( -1.0f / lab ) ).Dot( bc * ( 1.0f / lcb ) ) );
    const Float32 upperAngle = SafeAcos( ( lcb * lcb - lab * lab - distance * distance ) / ( -2.0f * lab * distance ) );
    const Float32 midAngle = SafeAcos( ( distance * distance - lab * lab - lcb * lcb ) / ( -2.0f * lab * lcb ) );
    const TQuaternion r0 = CProceduralSetup::AxisAngle( bendAxis, upperAngle - upperAngleNow );
    const TQuaternion r1 = CProceduralSetup::AxisAngle( bendAxis, midAngle - midAngleNow );

    // the whole chain onto the line to the target
    const TVector bentMid = upper + r0.Rotate( ab );
    const TVector bentEnd = bentMid + ( r0 * r1 ).Rotate( bc );
    const TQuaternion r2 = CProceduralSetup::FromTo( CProceduralSetup::Unit( bentEnd - upper, towards ), towards );
    TQuaternion upperDelta = ( r2 * r0 ).Normalized();

    // the middle joint towards the pole, about the line to the target
    if ( GUCEF_NULL != pole )
    {
        const TVector midNow = upperDelta.Rotate( ab );
        const TVector toPole = *pole - upper;
        const TVector midSide = midNow - towards * midNow.Dot( towards );
        const TVector poleSide = toPole - towards * toPole.Dot( towards );
        if ( midSide.GetSquaredLength() > 1.0e-12f && poleSide.GetSquaredLength() > 1.0e-12f )
        {
            const TVector from = midSide.Normalized();
            const TVector to = poleSide.Normalized();
            // opposite sides: a half turn about the line itself
            const TQuaternion r3 = from.Dot( to ) < -0.9999f ? CProceduralSetup::AxisAngle( towards, 3.14159265358979f ) : CProceduralSetup::FromTo( from, to );
            upperDelta = ( r3 * upperDelta ).Normalized();
        }
    }
    result.upperDelta = upperDelta;
    result.midDelta = ( upperDelta * r1 ).Normalized();
    result.midPosition = upper + upperDelta.Rotate( ab );
    result.endPosition = result.midPosition + result.midDelta.Rotate( bc );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
