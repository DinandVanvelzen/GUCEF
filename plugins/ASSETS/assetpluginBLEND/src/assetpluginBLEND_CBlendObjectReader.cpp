/*
 *  assetpluginBLEND: The objects of a Blender file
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

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

#include "assetpluginBLEND_CBlendObjectReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The Euler order of a rotation mode of Blender (1 XYZ, 2 XZY, 3 YXZ, 4 YZX, 5 ZXY, 6 ZYX) */
MATH::TFloat32Quaternion
FromEuler( const Float32* angles, Int64 mode )
{
    UInt32 a = 0, b = 0, c = 0;
    const MATH::TEulerOrder order = (MATH::TEulerOrder) ( mode - 1 );
    MATH::TFloat32EulerAngles::GetAxes( order, a, b, c );
    // Blender applies the rotation of the first axis of the order first about the fixed axes of its parent
    return MATH::TFloat32EulerAngles( MATH::CTRadian< Float32 >( angles[ a ] ), MATH::CTRadian< Float32 >( angles[ b ] ), MATH::CTRadian< Float32 >( angles[ c ] ), order, MATH::EULERFRAME_EXTRINSIC ).ToQuaternion();
}

/** The rotation of a set of fields: 'prefix' is "" for the rotation and "d" for the delta rotation */
MATH::TFloat32Quaternion
ReadRotation( const CBlendStructView& object, bool isDelta, Int64 mode )
{
    Float32 values[ 4 ] = { 0, 0, 0, 0 };
    if ( mode > 0 && mode <= 6 )
    {
        object.GetFloats( isDelta ? "drot" : "rot", values, 3 );
        return FromEuler( values, mode );
    }
    if ( mode < 0 )
    {
        // axis and angle
        Float32 axis[ 3 ] = { 0, 1, 0 };
        object.GetFloats( isDelta ? "drotAxis" : "rotAxis", axis, 3 );
        const Float32 angle = (Float32) object.GetFloat( isDelta ? "drotAngle" : "rotAngle", 0.0 );
        MATH::TFloat32Vector3D unit;
        if ( !MATH::TFloat32Vector3D( axis[ 0 ], axis[ 1 ], axis[ 2 ] ).TryNormalize( unit, 1.0e-12f ) )
            return MATH::TFloat32Quaternion();
        return MATH::TFloat32Quaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( unit ), MATH::CTRadian< Float32 >( angle ) );
    }
    // a quaternion in w, x, y, z order; the delta quaternion defaults to the identity
    values[ 0 ] = 1.0f;
    if ( 4 != object.GetFloats( isDelta ? "dquat" : "quat", values, 4 ) )
        return MATH::TFloat32Quaternion();
    return MATH::TFloat32Quaternion::FromWXYZ( values[ 0 ], values[ 1 ], values[ 2 ], values[ 3 ] ).Normalized();
}

}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CBlendObjectReader::EulerToQuaternion( const Float32* angles, Int64 mode )
{GUCEF_TRACE;

    return mode >= 1 && mode <= 6 ? FromEuler( angles, mode ) : MATH::TFloat32Quaternion();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CBlendObjectReader::AxisAngleToQuaternion( const Float32* axis, Float32 angle )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D unit;
    if ( !MATH::TFloat32Vector3D( axis[ 0 ], axis[ 1 ], axis[ 2 ] ).TryNormalize( unit, 1.0e-12f ) )
        return MATH::TFloat32Quaternion();
    return MATH::TFloat32Quaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( unit ), MATH::CTRadian< Float32 >( angle ) );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CBlendObjectReader::ReadMatrix( const CBlendStructView& object )
{GUCEF_TRACE;

    const Int64 mode = object.GetInt( "rotmode", 1 );
    Float32 location[ 3 ] = { 0, 0, 0 }, deltaLocation[ 3 ] = { 0, 0, 0 };
    Float32 scale[ 3 ] = { 1, 1, 1 }, deltaScale[ 3 ] = { 1, 1, 1 };
    object.GetFloats( "loc", location, 3 );
    object.GetFloats( "dloc", deltaLocation, 3 );
    object.GetFloats( object.Has( "scale" ) ? "scale" : "size", scale, 3 );
    object.GetFloats( "dscale", deltaScale, 3 );

    // the delta rotation is applied after the rotation
    const MATH::TFloat32Quaternion rotation = ReadRotation( object, true, mode ) * ReadRotation( object, false, mode );
    const MATH::TFloat32Vector3D t( location[ 0 ] + deltaLocation[ 0 ], location[ 1 ] + deltaLocation[ 1 ], location[ 2 ] + deltaLocation[ 2 ] );
    const MATH::TFloat32Vector3D s( scale[ 0 ] * deltaScale[ 0 ], scale[ 1 ] * deltaScale[ 1 ], scale[ 2 ] * deltaScale[ 2 ] );
    MATH::TFloat32Matrix4D basis = MATH::TFloat32Matrix4D::FromTRS( t, rotation, s );

    if ( 0 != object.GetPointer( "parent" ) )
    {
        Float32 inverse[ 16 ];
        if ( 16 == object.GetFloats( "parentinv", inverse, 16 ) )
            basis = MATH::TFloat32Matrix4D::FromColumnMajor( inverse ) * basis;
    }
    return basis;
}

/*-------------------------------------------------------------------------*/

void
CBlendObjectReader::ReadTransform( const CBlendStructView& object, MATH::TFloat32Transform3D& transform, bool& isApproximate )
{GUCEF_TRACE;

    const MATH::TFloat32Matrix4D matrix = ReadMatrix( object );
    isApproximate = !MATH::TFloat32Transform3D::FromMatrix( matrix, transform );
    if ( isApproximate )
    {
        // a shear: keep the position, and the rotation and scale as far as they can be taken from the basis of the object
        transform = MATH::TFloat32Transform3D();
        Float32 location[ 3 ] = { 0, 0, 0 };
        object.GetFloats( "loc", location, 3 );
        transform.position = MATH::TFloat32Transform3D::TPositionVector( location[ 0 ], location[ 1 ], location[ 2 ] );
    }
}

/*-------------------------------------------------------------------------*/

const char*
CBlendObjectReader::GetTypeName( Int64 type )
{GUCEF_TRACE;

    switch ( type )
    {
        case OBJECTTYPE_EMPTY: return "empty";
        case OBJECTTYPE_MESH: return "mesh";
        case OBJECTTYPE_CURVE: return "curve";
        case OBJECTTYPE_SURFACE: return "surface";
        case OBJECTTYPE_FONT: return "text";
        case OBJECTTYPE_METABALL: return "metaball";
        case OBJECTTYPE_LIGHT: return "light";
        case OBJECTTYPE_CAMERA: return "camera";
        case OBJECTTYPE_SPEAKER: return "speaker";
        case OBJECTTYPE_LIGHTPROBE: return "light probe";
        case OBJECTTYPE_ARMATURE: return "armature";
        case OBJECTTYPE_LATTICE: return "lattice";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendObjectReader::IsHiddenForRender( const CBlendStructView& object )
{GUCEF_TRACE;

    // OB_HIDE_RENDER, bit 2, in the render restriction of the object and in its visibility flags
    static const Int64 HideRender = 1 << 2;
    return 0 != ( object.GetInt( "restrictflag", 0 ) & HideRender ) || 0 != ( object.GetInt( "visibility_flag", 0 ) & HideRender );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
