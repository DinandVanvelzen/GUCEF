/*
 *  assetpluginBLEND: Orientation of the instances of vertices and faces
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
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#include "assetpluginBLEND_CBlendInstanceOrientation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTNumericTraits< Float32 > TNum;

MATH::TFloat32Quaternion
FromWV( Float32 w, Float32 x, Float32 y, Float32 z )
{
    return MATH::TFloat32Quaternion::FromWXYZ( w, x, y, z );
}

/** The part of the vector that Blender normalises: a zero vector stays zero */
MATH::TFloat32Vector3D
NormalizedOrZero( const MATH::TFloat32Vector3D& v )
{
    const Float32 length = v.GetLength();
    return length > 0.0f ? MATH::TFloat32Vector3D( v.x / length, v.y / length, v.z / length ) : v;
}

Float32
SafeAcos( Float32 value )
{
    return TNum::Acos( MATH::Clamp( value, -1.0f, 1.0f ) );
}

}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CBlendInstanceOrientation::VecToQuat( const MATH::TFloat32Vector3D& vec, Int64 track, Int64 up )
{GUCEF_TRACE;

    static const Float32 epsilon = 1e-4f;
    const Float32 length = vec.GetLength();
    if ( !( length > 0.0f ) || track < 0 || track > 5 || up < 0 || up > 2 )
        return MATH::TFloat32Quaternion();

    // a positive axis is turned along the vector, a negative axis turns away from it (the camera that tracks with -Z looks at the target)
    Int64 axis = track;
    MATH::TFloat32Vector3D t = vec;
    if ( axis > 2 )
    {
        axis -= 3;
        t = MATH::TFloat32Vector3D( -vec.x, -vec.y, -vec.z );
    }

    MATH::TFloat32Vector3D nor;
    Float32 co = 0.0f;
    if ( 0 == axis )
    {
        nor = MATH::TFloat32Vector3D( 0.0f, -t.z, t.y );
        if ( TNum::Abs( t.y ) + TNum::Abs( t.z ) < epsilon ) nor.y = 1.0f;
        co = t.x;
    }
    else
    if ( 1 == axis )
    {
        nor = MATH::TFloat32Vector3D( t.z, 0.0f, -t.x );
        if ( TNum::Abs( t.x ) + TNum::Abs( t.z ) < epsilon ) nor.z = 1.0f;
        co = t.y;
    }
    else
    {
        nor = MATH::TFloat32Vector3D( -t.y, t.x, 0.0f );
        if ( TNum::Abs( t.x ) + TNum::Abs( t.y ) < epsilon ) nor.x = 1.0f;
        co = t.z;
    }
    co /= length;
    nor = NormalizedOrZero( nor );

    Float32 angle = 0.5f * SafeAcos( co );
    Float32 si = TNum::Sin( angle );
    MATH::TFloat32Quaternion q = FromWV( TNum::Cos( angle ), nor.x * si, nor.y * si, nor.z * si );

    if ( axis != up )
    {
        // the roll about the tracked axis that keeps the up axis up: fp is the image of the Z axis
        const MATH::TFloat32Vector3D fp = q.Rotate( MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f ) );
        if ( 0 == axis )
            angle = 1 == up ? 0.5f * TNum::Atan2( fp.z, fp.y ) : -0.5f * TNum::Atan2( fp.y, fp.z );
        else
        if ( 1 == axis )
            angle = 0 == up ? -0.5f * TNum::Atan2( fp.z, fp.x ) : 0.5f * TNum::Atan2( fp.x, fp.z );
        else
            angle = 0 == up ? 0.5f * TNum::Atan2( -fp.y, -fp.x ) : -0.5f * TNum::Atan2( -fp.x, -fp.y );
        si = TNum::Sin( angle );
        const Float32 co2 = TNum::Cos( angle );
        const MATH::TFloat32Quaternion roll = 0 == axis ? FromWV( co2, si, 0.0f, 0.0f ) : ( 1 == axis ? FromWV( co2, 0.0f, si, 0.0f ) : FromWV( co2, 0.0f, 0.0f, si ) );
        q = q * roll;
    }
    return q;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CBlendInstanceOrientation::TriToQuat( const MATH::TFloat32Vector3D& v1, const MATH::TFloat32Vector3D& v2, const MATH::TFloat32Vector3D& normal )
{GUCEF_TRACE;

    // Z to the normal
    MATH::TFloat32Vector3D n = NormalizedOrZero( MATH::TFloat32Vector3D( normal.y, -normal.x, 0.0f ) );
    if ( 0.0f == n.x && 0.0f == n.y )
        n.x = 1.0f;
    Float32 angle = -0.5f * SafeAcos( normal.z );
    Float32 si = TNum::Sin( angle );
    const MATH::TFloat32Quaternion q1 = FromWV( TNum::Cos( angle ), n.x * si, n.y * si, 0.0f );

    // the first edge of the face, back in the space before the turn: its angle with the X axis
    MATH::TFloat32Vector3D edge = NormalizedOrZero( v2 - v1 );
    edge = q1.Conjugate().Rotate( edge );
    edge = NormalizedOrZero( MATH::TFloat32Vector3D( edge.x, edge.y, 0.0f ) );
    angle = 0.5f * TNum::Atan2( edge.y, edge.x );
    si = TNum::Sin( angle );
    const MATH::TFloat32Quaternion q2 = FromWV( TNum::Cos( angle ), 0.0f, 0.0f, si );
    return q1 * q2;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
