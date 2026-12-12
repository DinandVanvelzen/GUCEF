/*
 *  assetpluginUNREAL: Rotator, quaternion and node transform helpers of the Unreal converters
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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnrealTransformMath::RotatorToQuat( Float64 pitch, Float64 yaw, Float64 roll, Float64 quat[ 4 ] )
{GUCEF_TRACE;

    // FRotator::Quaternion is the intrinsic Z-Y-X product of yaw, -pitch and -roll
    const MATH::TFloat64Quaternion rotation = MATH::TFloat64EulerAngles( MATH::TFloat64Radian( MATH::Degrees( yaw ) ), MATH::TFloat64Radian( MATH::Degrees( -pitch ) ),
                                                                        MATH::TFloat64Radian( MATH::Degrees( -roll ) ), MATH::EULERORDER_ZYX, MATH::EULERFRAME_INTRINSIC ).ToQuaternion();
    quat[ 0 ] = rotation.x;
    quat[ 1 ] = rotation.y;
    quat[ 2 ] = rotation.z;
    quat[ 3 ] = rotation.w;
}

/*-------------------------------------------------------------------------*/

void
CUnrealTransformMath::QuatMultiply( const Float64 a[ 4 ], const Float64 b[ 4 ], Float64 out[ 4 ] )
{GUCEF_TRACE;

    const MATH::TFloat64Quaternion product = MATH::TFloat64Quaternion::FromXYZW( a[ 0 ], a[ 1 ], a[ 2 ], a[ 3 ] ) *
                                             MATH::TFloat64Quaternion::FromXYZW( b[ 0 ], b[ 1 ], b[ 2 ], b[ 3 ] );
    out[ 0 ] = product.x;
    out[ 1 ] = product.y;
    out[ 2 ] = product.z;
    out[ 3 ] = product.w;
}

/*-------------------------------------------------------------------------*/

void
CUnrealTransformMath::SetNodeTransform( ASSETCONVERTER::CAssetNode& node, const Float64 translation[ 3 ], const Float64 quat[ 4 ], const Float64 scale[ 3 ] )
{GUCEF_TRACE;

    node.transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) translation[ 0 ], (Float32) translation[ 1 ], (Float32) translation[ 2 ] );
    node.transform.rotation.x = (Float32) quat[ 0 ];
    node.transform.rotation.y = (Float32) quat[ 1 ];
    node.transform.rotation.z = (Float32) quat[ 2 ];
    node.transform.rotation.w = (Float32) quat[ 3 ];
    node.transform.scale.x = (Float32) scale[ 0 ];
    node.transform.scale.y = (Float32) scale[ 1 ];
    node.transform.scale.z = (Float32) scale[ 2 ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTransformMath::ReadVector( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 out[ 3 ], const Float64 defaults[ 3 ] )
{GUCEF_TRACE;

    const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
    const Float64* fallback = GUCEF_NULL != defaults ? defaults : zero;
    const bool present = GUCEF_NULL != properties.Find( path );
    out[ 0 ] = present ? properties.GetComponent( path, "x", fallback[ 0 ] ) : fallback[ 0 ];
    out[ 1 ] = present ? properties.GetComponent( path, "y", fallback[ 1 ] ) : fallback[ 1 ];
    out[ 2 ] = present ? properties.GetComponent( path, "z", fallback[ 2 ] ) : fallback[ 2 ];
    return present;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTransformMath::ReadRotatorAsQuat( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 quat[ 4 ] )
{GUCEF_TRACE;

    if ( GUCEF_NULL == properties.Find( path ) )
    {
        quat[ 0 ] = 0.0; quat[ 1 ] = 0.0; quat[ 2 ] = 0.0; quat[ 3 ] = 1.0;
        return false;
    }
    RotatorToQuat( properties.GetComponent( path, "pitch", 0.0 ), properties.GetComponent( path, "yaw", 0.0 ), properties.GetComponent( path, "roll", 0.0 ), quat );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
