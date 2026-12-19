/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#include "assetpluginUSD_CUsdAttributeReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H ? */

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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#include "assetpluginUSD_CUsdXformReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

MATH::TFloat64Matrix4D
CUsdXformReader::MatrixFromNumbers( const Float64* numbers )
{GUCEF_TRACE;

    return MATH::TFloat64Matrix4D::FromColumnMajor( numbers );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat64Matrix4D
CUsdXformReader::MatrixFromValue( const CUsdValue& value, UInt32 element )
{GUCEF_TRACE;

    Float64 numbers[ 16 ];
    for ( UInt32 i=0; i<16; ++i )
        numbers[ i ] = value.GetReal( element * 16 + i );
    return MatrixFromNumbers( numbers );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat64Matrix4D
CUsdXformReader::RotationDegrees( UInt32 axis, Float64 degrees )
{GUCEF_TRACE;

    const MATH::TFloat64Degree angleDegrees( degrees );
    const MATH::TFloat64Radian angle( angleDegrees );
    if ( 0 == axis )
        return MATH::TFloat64Matrix4D::RotationX( angle );
    if ( 1 == axis )
        return MATH::TFloat64Matrix4D::RotationY( angle );
    return MATH::TFloat64Matrix4D::RotationZ( angle );
}

/*-------------------------------------------------------------------------*/

/** The matrix of one operation: 'name' is the attribute name without the inversion marker */
static bool
ReadOperation( const CUsdPrim& prim, const CORE::CString& name, Float64 time, MATH::TFloat64Matrix4D& matrix )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !CUsdAttributeReader::GetValueAt( prim, name, time, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() )
        return false;
    // the type of the operation is the part after "xformOp:": the name of an operation may have a suffix after a second colon
    CORE::CString type = name.SubstrFromRange( 8, name.Length() );
    const Int32 colon = type.HasChar( ':' );
    if ( colon >= 0 )
        type = type.SubstrFromRange( 0, (UInt32) colon );

    if ( type == "translate" )
    {
        if ( value.GetNumberCount() < 3 )
            return false;
        matrix = MATH::TFloat64Matrix4D::Translation( MATH::TFloat64Vector3D( value.GetReal( 0 ), value.GetReal( 1 ), value.GetReal( 2 ) ) );
        return true;
    }
    if ( type == "scale" )
    {
        if ( value.GetNumberCount() < 3 )
            return false;
        matrix = MATH::TFloat64Matrix4D::Scale( MATH::TFloat64Vector3D( value.GetReal( 0 ), value.GetReal( 1 ), value.GetReal( 2 ) ) );
        return true;
    }
    if ( type == "rotateX" || type == "rotateY" || type == "rotateZ" )
    {
        if ( value.GetNumberCount() < 1 )
            return false;
        matrix = CUsdXformReader::RotationDegrees( (UInt32) ( type[ 6 ] - 'X' ), value.GetReal( 0 ) );
        return true;
    }
    if ( type.StartsWith( "rotate" ) && 9 == type.Length() )
    {
        // rotateXYZ turns about x first, then y, then z: the matrix for column vectors is Rz * Ry * Rx
        if ( value.GetNumberCount() < 3 )
            return false;
        MATH::TFloat64Matrix4D result;
        for ( UInt32 letter=0; letter<3; ++letter )
        {
            const UInt32 axis = (UInt32) ( type[ 6 + letter ] - 'X' );
            if ( axis > 2 )
                return false;
            result = CUsdXformReader::RotationDegrees( axis, value.GetReal( axis ) ) * result;
        }
        matrix = result;
        return true;
    }
    if ( type == "orient" )
    {
        if ( value.GetNumberCount() < 4 )
            return false;
        // the numbers are the real part first
        const MATH::TFloat64Quaternion rotation = MATH::TFloat64Quaternion::FromXYZW( value.GetReal( 1 ), value.GetReal( 2 ), value.GetReal( 3 ), value.GetReal( 0 ) ).Normalized();
        matrix = MATH::TFloat64Matrix4D::FromQuaternion( rotation );
        return true;
    }
    if ( type == "transform" )
    {
        if ( value.GetNumberCount() < 16 )
            return false;
        matrix = CUsdXformReader::MatrixFromValue( value, 0 );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdXformReader::ReadLocalMatrix( const CUsdPrim& prim, Float64 time, MATH::TFloat64Matrix4D& local, bool& resetsStack )
{GUCEF_TRACE;

    local = MATH::TFloat64Matrix4D();
    resetsStack = false;
    CORE::CString::StringVector order;
    if ( !CUsdAttributeReader::GetTexts( prim, "xformOpOrder", order ) )
        return true;

    bool complete = true;
    for ( size_t i=0; i<order.size(); ++i )
    {
        CORE::CString name = order[ i ];
        if ( name == "!resetXformStack!" )
        {
            // the operations before the marker are dropped
            local = MATH::TFloat64Matrix4D();
            resetsStack = true;
            continue;
        }
        bool inverted = false;
        if ( name.StartsWith( "!invert!" ) )
        {
            inverted = true;
            name = name.SubstrFromRange( 8, name.Length() );
        }
        MATH::TFloat64Matrix4D operation;
        if ( !name.StartsWith( "xformOp:" ) || !ReadOperation( prim, name, time, operation ) )
        {
            complete = false;
            continue;
        }
        if ( inverted )
        {
            MATH::TFloat64Matrix4D inverse;
            if ( !operation.TryInverse( inverse, 1.0e-12 ) )
            {
                complete = false;
                continue;
            }
            operation = inverse;
        }
        local = local * operation;
    }
    return complete;
}

/*-------------------------------------------------------------------------*/

void
CUsdXformReader::GetSampleTimes( const CUsdPrim& prim, GUCEF::vector< Float64 >& times )
{GUCEF_TRACE;

    times.clear();
    CORE::CString::StringVector order;
    if ( !CUsdAttributeReader::GetTexts( prim, "xformOpOrder", order ) )
        return;
    for ( size_t i=0; i<order.size(); ++i )
    {
        CORE::CString name = order[ i ];
        if ( name.StartsWith( "!invert!" ) )
            name = name.SubstrFromRange( 8, name.Length() );
        GUCEF::vector< Float64 > operationTimes;
        CUsdAttributeReader::GetSampleTimes( prim, name, operationTimes );
        CUsdAttributeReader::MergeTimes( operationTimes, times );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdXformReader::IsAnimated( const CUsdPrim& prim )
{GUCEF_TRACE;

    GUCEF::vector< Float64 > times;
    GetSampleTimes( prim, times );
    return times.size() > 1;
}

/*-------------------------------------------------------------------------*/

bool
CUsdXformReader::ToTransform( const MATH::TFloat64Matrix4D& matrix, MATH::TFloat32Transform3D& out )
{GUCEF_TRACE;

    MATH::TFloat64Vector3D translation;
    MATH::TFloat64Quaternion rotation;
    MATH::TFloat64Vector3D scale;
    if ( matrix.Decompose( translation, rotation, scale ) )
    {
        out = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( (Float32) translation.x, (Float32) translation.y, (Float32) translation.z ),
                                         MATH::TFloat32Quaternion( rotation ),
                                         MATH::TFloat32Vector3D( (Float32) scale.x, (Float32) scale.y, (Float32) scale.z ) );
        return true;
    }

    // shear or a degenerate scale: the translation and the lengths of the axes
    const MATH::TFloat64Vector3D axisX( matrix( 0, 0 ), matrix( 1, 0 ), matrix( 2, 0 ) );
    const MATH::TFloat64Vector3D axisY( matrix( 0, 1 ), matrix( 1, 1 ), matrix( 2, 1 ) );
    const MATH::TFloat64Vector3D axisZ( matrix( 0, 2 ), matrix( 1, 2 ), matrix( 2, 2 ) );
    out = MATH::TFloat32Transform3D( MATH::TFloat32Vector3D( (Float32) matrix( 0, 3 ), (Float32) matrix( 1, 3 ), (Float32) matrix( 2, 3 ) ),
                                     MATH::TFloat32Quaternion::Identity(),
                                     MATH::TFloat32Vector3D( (Float32) axisX.GetLength(), (Float32) axisY.GetLength(), (Float32) axisZ.GetLength() ) );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
