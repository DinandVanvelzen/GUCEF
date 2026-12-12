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

#ifndef GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#define GUCEF_VECTORGFX_FIELDFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_MATH_CSPLITMIX64_H
#include "gucefMATH_CSplitMix64.h"
#define GUCEF_MATH_CSPLITMIX64_H
#endif /* GUCEF_MATH_CSPLITMIX64_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTDIRECTIONVECTOR3D_H
#include "gucefMATH_CTDirectionVector3D.h"
#define GUCEF_MATH_CTDIRECTIONVECTOR3D_H
#endif /* GUCEF_MATH_CTDIRECTIONVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTRADIAN_H
#include "gucefMATH_CTRadian.h"
#define GUCEF_MATH_CTRADIAN_H
#endif /* GUCEF_MATH_CTRADIAN_H ? */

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

/*
 *  The functions the nodes of the field graph and its noise share: the random draws (their order is part of the format: a recipe gives the
 *  same field on every machine and in every version), clamps and small vector helpers
 */

static const Float64 FIELD_PI = 3.14159265358979323846;

/*
 *  The random draws of the field graph and the sphere shader come from CSplitMix64 as below; the order of the draws is part of the
 *  format (a recipe gives the same sphere on every machine and in every version)
 */
inline Float64
DrawUnit( MATH::CSplitMix64& rng )
{
    return (Float64) ( rng.NextUInt64() >> 11 ) * 1.1102230246251565404236316680908203125e-16;
}

inline Float64
DrawSigned( MATH::CSplitMix64& rng )
{
    return 2.0 * DrawUnit( rng ) - 1.0;
}

inline Float64
Clamp( Float64 v, Float64 lo, Float64 hi )
{
    return v < lo ? lo : ( v > hi ? hi : v );
}

inline Float64
Smooth( Float64 e0, Float64 e1, Float64 x )
{
    const Float64 t = Clamp( ( x - e0 ) / ( e1 - e0 ), 0.0, 1.0 );
    return t * t * ( 3.0 - 2.0 * t );
}

/** The point at 'packed' of points stored as x, y, z after one another */
inline CVector3D
LoadPoint( const Float64* packed )
{
    return CVector3D( packed[ 0 ], packed[ 1 ], packed[ 2 ] );
}

/** Stores a point at 'packed', as x, y, z after one another */
inline void
StorePoint( const CVector3D& point, Float64* packed )
{
    packed[ 0 ] = point.x;
    packed[ 1 ] = point.y;
    packed[ 2 ] = point.z;
}

/** The rotation about an axis of unit length by an angle in radians, by the right-hand rule */
inline CMatrix3D
RotationAboutAxis( const CVector3D& unitAxis, Float64 angle )
{
    return CMatrix3D::RotationAxisAngle( MATH::CTDirectionVector3D< Float64 >::FromNormalized( unitAxis ), MATH::CTRadian< Float64 >( angle ) );
}

/** The rotation of a quaternion (w, x, y, z) of four signed uniform draws; the identity for a quaternion near zero */
inline CMatrix3D
DrawRotation( MATH::CSplitMix64& rng )
{
    Float64 q[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
        q[ i ] = DrawSigned( rng );
    if ( q[ 0 ] * q[ 0 ] + q[ 1 ] * q[ 1 ] + q[ 2 ] * q[ 2 ] + q[ 3 ] * q[ 3 ] < 1e-12 )
        return CMatrix3D::Identity();
    return CMatrix3D::FromQuaternion( MATH::CTQuaternion< Float64 >::FromWXYZ( q[ 0 ], q[ 1 ], q[ 2 ], q[ 3 ] ) );
}

/** A direction: z uniform in -1..1 and an angle uniform around */
inline void
DrawDirection( MATH::CSplitMix64& rng, Float64* v )
{
    const Float64 z = DrawSigned( rng );
    const Float64 a = 2.0 * FIELD_PI * DrawUnit( rng );
    const Float64 r = sqrt( z * z < 1.0 ? 1.0 - z * z : 0.0 );
    v[ 0 ] = r * cos( a );
    v[ 1 ] = z;
    v[ 2 ] = r * sin( a );
}

/** The 27 cells around a cell, in the order the cells and craters visit them */
inline void
NeighbourOffset( UInt32 index, Int32& a, Int32& b, Int32& c )
{
    a = (Int32) ( index / 9 ) - 1;
    b = (Int32) ( ( index / 3 ) % 3 ) - 1;
    c = (Int32) ( index % 3 ) - 1;
}

inline Int32
FloorInt( Float64 v )
{
    return (Int32) floor( v );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_FIELDFUNCTIONS_H ? */
