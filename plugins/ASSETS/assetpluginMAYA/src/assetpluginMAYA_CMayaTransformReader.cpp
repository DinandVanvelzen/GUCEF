/*
 *  assetpluginMAYA: CMayaTransformReader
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

#ifndef GUCEF_MATH_CTRADIAN_H
#include "gucefMATH_CTRadian.h"
#define GUCEF_MATH_CTRADIAN_H
#endif /* GUCEF_MATH_CTRADIAN_H ? */

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "assetpluginMAYA_CMayaTransformReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static MATH::TFloat64Matrix4D
AxisRotation( UInt32 axis, Float64 radians )
{
    const MATH::TFloat64Radian angle( radians );
    if ( 0 == axis )
        return MATH::TFloat64Matrix4D::RotationX( angle );
    if ( 1 == axis )
        return MATH::TFloat64Matrix4D::RotationY( angle );
    return MATH::TFloat64Matrix4D::RotationZ( angle );
}

// the rotate orders of Maya: xyz, yzx, zxy, xzy, yxz and zyx; the first axis is applied first
static const UInt32 RotateOrders[ 6 ][ 3 ] = { { 0, 1, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 0, 2, 1 }, { 1, 0, 2 }, { 2, 1, 0 } };

static MATH::TFloat64Matrix4D
EulerMatrix( const Float64* angles, Float64 radiansPerUnit, UInt32 order )
{
    MATH::TFloat64Matrix4D result = MATH::TFloat64Matrix4D::Identity();
    for ( UInt32 k=0; k<3; ++k )
    {
        const UInt32 axis = RotateOrders[ order ][ k ];
        result = AxisRotation( axis, angles[ axis ] * radiansPerUnit ) * result;
    }
    return result;
}

static MATH::TFloat64Matrix4D
Translate( const Float64* v )
{
    return MATH::TFloat64Matrix4D::Translation( MATH::TFloat64Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] ) );
}

}

/*-------------------------------------------------------------------------*/

CMayaTransformReader::CMayaTransformReader( const CMayaScene& scene )
    : m_scene( scene )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaTransformReader::~CMayaTransformReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaTransformReader::IsTransformType( const CORE::CString& type )
{GUCEF_TRACE;

    return type == "transform" || type == "joint";
}

/*-------------------------------------------------------------------------*/

void
CMayaTransformReader::ReadVector3( const CMayaNode& node, const char* compound, const char* x, const char* y, const char* z, Float64* out )
{GUCEF_TRACE;

    node.GetVector( compound, 0, 3, out );
    out[ 0 ] = node.GetNumber( x, out[ 0 ] );
    out[ 1 ] = node.GetNumber( y, out[ 1 ] );
    out[ 2 ] = node.GetNumber( z, out[ 2 ] );
}

/*-------------------------------------------------------------------------*/

bool
CMayaTransformReader::HasShear( const CMayaNode& node )
{GUCEF_TRACE;

    Float64 shear[ 3 ] = { 0.0, 0.0, 0.0 };
    ReadVector3( node, "sh", "shxy", "shxz", "shyz", shear );
    return 0.0 != shear[ 0 ] || 0.0 != shear[ 1 ] || 0.0 != shear[ 2 ];
}

/*-------------------------------------------------------------------------*/

MATH::TFloat64Matrix4D
CMayaTransformReader::ReadMatrix( const CMayaNode& node, const Float64* translate, const Float64* rotate, const Float64* scale ) const
{GUCEF_TRACE;

    Float64 t[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 r[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 s[ 3 ] = { 1.0, 1.0, 1.0 };
    Float64 rp[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 sp[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 rpt[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 spt[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 sh[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 ra[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 jo[ 3 ] = { 0.0, 0.0, 0.0 };
    ReadVector3( node, "t", "tx", "ty", "tz", t );
    ReadVector3( node, "r", "rx", "ry", "rz", r );
    ReadVector3( node, "s", "sx", "sy", "sz", s );
    ReadVector3( node, "rp", "rpx", "rpy", "rpz", rp );
    ReadVector3( node, "sp", "spx", "spy", "spz", sp );
    ReadVector3( node, "rpt", "rptx", "rpty", "rptz", rpt );
    ReadVector3( node, "spt", "sptx", "spty", "sptz", spt );
    ReadVector3( node, "sh", "shxy", "shxz", "shyz", sh );
    ReadVector3( node, "ra", "rax", "ray", "raz", ra );
    ReadVector3( node, "jo", "jox", "joy", "joz", jo );
    if ( GUCEF_NULL != translate )
        memcpy( t, translate, sizeof( t ) );
    if ( GUCEF_NULL != rotate )
        memcpy( r, rotate, sizeof( r ) );
    if ( GUCEF_NULL != scale )
        memcpy( s, scale, sizeof( s ) );

    Float64 orderValue = node.GetNumber( "ro", 0.0 );
    UInt32 order = orderValue >= 0.0 && orderValue < 6.0 ? (UInt32) orderValue : 0;
    const Float64 radiansPerUnit = m_scene.GetRadiansPerAngleUnit();

    // the rotation: the joint orient after the rotation, the rotate axis before it
    MATH::TFloat64Matrix4D rotation = EulerMatrix( r, radiansPerUnit, order ) * EulerMatrix( ra, radiansPerUnit, 0 );
    if ( node.GetType() == "joint" )
        rotation = EulerMatrix( jo, radiansPerUnit, 0 ) * rotation;

    MATH::TFloat64Matrix4D shear = MATH::TFloat64Matrix4D::Identity();
    shear( 0, 1 ) = sh[ 0 ];
    shear( 0, 2 ) = sh[ 1 ];
    shear( 1, 2 ) = sh[ 2 ];

    Float64 negativeRp[ 3 ] = { -rp[ 0 ], -rp[ 1 ], -rp[ 2 ] };
    Float64 negativeSp[ 3 ] = { -sp[ 0 ], -sp[ 1 ], -sp[ 2 ] };
    const MATH::TFloat64Matrix4D scaling = MATH::TFloat64Matrix4D::Scale( MATH::TFloat64Vector3D( s[ 0 ], s[ 1 ], s[ 2 ] ) );

    return Translate( t ) * Translate( rpt ) * Translate( rp ) * rotation * Translate( negativeRp ) * Translate( spt ) * Translate( sp ) * shear * scaling * Translate( negativeSp );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
