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

#include <string.h>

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

/*-------------------------------------------------------------------------*/

bool
CUnrealTransformMath::ReadQuat( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 quat[ 4 ] )
{GUCEF_TRACE;

    quat[ 0 ] = 0.0; quat[ 1 ] = 0.0; quat[ 2 ] = 0.0; quat[ 3 ] = 1.0;
    if ( GUCEF_NULL == properties.Find( path ) )
        return false;
    quat[ 0 ] = properties.GetComponent( path, "x", 0.0 );
    quat[ 1 ] = properties.GetComponent( path, "y", 0.0 );
    quat[ 2 ] = properties.GetComponent( path, "z", 0.0 );
    quat[ 3 ] = properties.GetComponent( path, "w", 1.0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTransformMath::ReadTransformList( const CUnrealObjectProperties& properties, const CORE::CString& path, GUCEF::vector< Float64 >& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* array = properties.Find( path );
    if ( GUCEF_NULL == array )
        return true;
    if ( !array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        const UInt32 count = array->GetNrOfDirectChildNodes();
        values.reserve( (size_t) count * 10 );
        for ( UInt32 i=0; i<count; ++i )
        {
            Float64 translation[ 3 ], quat[ 4 ], scale[ 3 ];
            ReadTransform( properties, path + "/" + CORE::UInt32ToString( i ), translation, quat, scale );
            values.insert( values.end(), translation, translation + 3 );
            values.insert( values.end(), quat, quat + 4 );
            values.insert( values.end(), scale, scale + 3 );
        }
        return true;
    }

    const UInt32 count = array->GetAttributeValue( "count" ).AsUInt32( 0, true );
    const UInt32 elementBytes = array->GetAttributeValue( "elementBytes" ).AsUInt32( 0, true );
    const CORE::CVariant& block = array->GetValue();
    const UInt8* data = static_cast< const UInt8* >( block.AsVoidPtr() );
    const UInt32 size = block.ByteSize( false );
    if ( 0 == count )
        return true;
    if ( GUCEF_NULL == data || ( 40 != elementBytes && 80 != elementBytes ) || (UInt64) count * elementBytes > size )
        return false;
    const UInt32 memberBytes = elementBytes / 10;
    values.reserve( (size_t) count * 10 );
    for ( UInt32 i=0; i<count; ++i )
    {
        // rotation (x, y, z, w), translation, scale in the file
        Float64 member[ 10 ];
        for ( UInt32 m=0; m<10; ++m )
        {
            const UInt8* at = data + (size_t) i * elementBytes + (size_t) m * memberBytes;
            if ( 4 == memberBytes )
            {
                Float32 v = 0.0f;
                memcpy( &v, at, 4 );
                member[ m ] = v;
            }
            else
            {
                Float64 v = 0.0;
                memcpy( &v, at, 8 );
                member[ m ] = v;
            }
        }
        values.insert( values.end(), member + 4, member + 7 );
        values.insert( values.end(), member, member + 4 );
        values.insert( values.end(), member + 7, member + 10 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTransformMath::ReadTransform( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 translation[ 3 ], Float64 quat[ 4 ], Float64 scale[ 3 ] )
{GUCEF_TRACE;

    static const Float64 unitScale[ 3 ] = { 1.0, 1.0, 1.0 };
    const bool present = GUCEF_NULL != properties.Find( path );
    ReadVector( properties, path + ( GUCEF_NULL != properties.Find( path + "/Translation" ) ? "/Translation" : "/translation" ), translation, GUCEF_NULL );
    ReadQuat( properties, path + ( GUCEF_NULL != properties.Find( path + "/Rotation" ) ? "/Rotation" : "/rotation" ), quat );
    ReadVector( properties, path + ( GUCEF_NULL != properties.Find( path + "/Scale3D" ) ? "/Scale3D" : "/scale3D" ), scale, unitScale );
    return present;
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
