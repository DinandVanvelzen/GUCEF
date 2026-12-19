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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_ANIMATION_CSWINGTWIST_H
#include "gucefANIMATION_CSwingTwist.h"
#define GUCEF_ANIMATION_CSWINGTWIST_H
#endif /* GUCEF_ANIMATION_CSWINGTWIST_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsMath.h"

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

typedef MATH::CTNumericTraits< Float64 > TNum;
typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32EulerAngles TEuler;

enum EMathOp
{
    OP_ADD = 0, OP_SUB, OP_MUL, OP_DIV, OP_POW, OP_MIN, OP_MAX, OP_GREATER, OP_LESS, OP_GREATEREQUAL, OP_LESSEQUAL, OP_EQUALS, OP_NOTEQUALS,
    OP_NEGATE, OP_ABS, OP_SIGN, OP_FLOOR, OP_CEIL, OP_SQRT, OP_SQUARE, OP_EXP, OP_CLAMP, OP_REMAP, OP_LERP, OP_TOFLOAT,
    OP_BOOL_AND, OP_BOOL_OR, OP_BOOL_NOT,
    OP_VEC_ADD, OP_VEC_SUB, OP_VEC_MUL, OP_VEC_SCALE, OP_VEC_NEGATE, OP_VEC_LENGTH, OP_VEC_DISTANCE, OP_VEC_DOT, OP_VEC_CROSS, OP_VEC_LERP, OP_VEC_UNIT,
    OP_QUAT_MUL, OP_QUAT_INVERSE, OP_QUAT_SLERP, OP_QUAT_SWINGTWIST, OP_QUAT_FROMEULER, OP_QUAT_TOEULER, OP_QUAT_FROMROTATOR, OP_QUAT_TOROTATOR, OP_QUAT_ROTATEVECTOR,
    OP_XFORM_MUL, OP_XFORM_INVERSE, OP_XFORM_LERP, OP_XFORM_MAKERELATIVE, OP_XFORM_MAKEABSOLUTE
};

#define RIGMATH_F2   "A:float=;B:float="
#define RIGMATH_F1   "Value:float="
#define RIGMATH_FR   "Result:float"
#define RIGMATH_BR   "Result:bool"
#define RIGMATH_I2   "A:int=;B:int="
#define RIGMATH_I1   "Value:int="
#define RIGMATH_IR   "Result:int"
#define RIGMATH_B2   "A:bool=;B:bool="
#define RIGMATH_B1   "Value:bool="
#define RIGMATH_V2   "A:vector=;B:vector="
#define RIGMATH_V1   "Value:vector="
#define RIGMATH_VR   "Result:vector"
#define RIGMATH_Q2   "A:quat=;B:quat="
#define RIGMATH_Q1   "Value:quat="
#define RIGMATH_QR   "Result:quat"
#define RIGMATH_T2   "A:transform=;B:transform="
#define RIGMATH_T1   "Value:transform="
#define RIGMATH_TR   "Result:transform"

/** name, operation, input pins, output pins: the units of the class; the MathFloat units are also the MathDouble units */
#define RIGMATH_UNITS( X ) \
    X( "MathFloatAdd", OP_ADD, RIGMATH_F2, RIGMATH_FR ) X( "MathFloatSub", OP_SUB, RIGMATH_F2, RIGMATH_FR ) \
    X( "MathFloatMul", OP_MUL, RIGMATH_F2, RIGMATH_FR ) X( "MathFloatDiv", OP_DIV, RIGMATH_F2, RIGMATH_FR ) \
    X( "MathFloatPow", OP_POW, "Base:float=;Exponent:float=", RIGMATH_FR ) \
    X( "MathFloatMin", OP_MIN, RIGMATH_F2, RIGMATH_FR ) X( "MathFloatMax", OP_MAX, RIGMATH_F2, RIGMATH_FR ) \
    X( "MathFloatGreater", OP_GREATER, RIGMATH_F2, RIGMATH_BR ) X( "MathFloatLess", OP_LESS, RIGMATH_F2, RIGMATH_BR ) \
    X( "MathFloatGreaterEqual", OP_GREATEREQUAL, RIGMATH_F2, RIGMATH_BR ) X( "MathFloatLessEqual", OP_LESSEQUAL, RIGMATH_F2, RIGMATH_BR ) \
    X( "MathFloatEquals", OP_EQUALS, RIGMATH_F2, RIGMATH_BR ) X( "MathFloatNotEquals", OP_NOTEQUALS, RIGMATH_F2, RIGMATH_BR ) \
    X( "MathFloatNegate", OP_NEGATE, RIGMATH_F1, RIGMATH_FR ) X( "MathFloatAbs", OP_ABS, RIGMATH_F1, RIGMATH_FR ) \
    X( "MathFloatSign", OP_SIGN, RIGMATH_F1, RIGMATH_FR ) X( "MathFloatFloor", OP_FLOOR, RIGMATH_F1, RIGMATH_FR ) \
    X( "MathFloatCeil", OP_CEIL, RIGMATH_F1, RIGMATH_FR ) X( "MathFloatSqrt", OP_SQRT, RIGMATH_F1, RIGMATH_FR ) \
    X( "MathFloatSquare", OP_SQUARE, RIGMATH_F1, RIGMATH_FR ) X( "MathFloatExponential", OP_EXP, RIGMATH_F1, RIGMATH_FR ) \
    X( "MathFloatClamp", OP_CLAMP, "Value:float=;Minimum:float=;Maximum:float=1", RIGMATH_FR ) \
    X( "MathFloatRemap", OP_REMAP, "Value:float=;SourceMinimum:float=;SourceMaximum:float=1;TargetMinimum:float=;TargetMaximum:float=1;bClamp:bool=true", RIGMATH_FR ) \
    X( "MathFloatLerp", OP_LERP, "A:float=;B:float=1;T:float=", RIGMATH_FR ) \
    X( "MathIntAdd", OP_ADD, RIGMATH_I2, RIGMATH_IR ) X( "MathIntSub", OP_SUB, RIGMATH_I2, RIGMATH_IR ) \
    X( "MathIntMul", OP_MUL, RIGMATH_I2, RIGMATH_IR ) X( "MathIntDiv", OP_DIV, RIGMATH_I2, RIGMATH_IR ) \
    X( "MathIntMin", OP_MIN, RIGMATH_I2, RIGMATH_IR ) X( "MathIntMax", OP_MAX, RIGMATH_I2, RIGMATH_IR ) \
    X( "MathIntGreater", OP_GREATER, RIGMATH_I2, RIGMATH_BR ) X( "MathIntLess", OP_LESS, RIGMATH_I2, RIGMATH_BR ) \
    X( "MathIntGreaterEqual", OP_GREATEREQUAL, RIGMATH_I2, RIGMATH_BR ) X( "MathIntLessEqual", OP_LESSEQUAL, RIGMATH_I2, RIGMATH_BR ) \
    X( "MathIntEquals", OP_EQUALS, RIGMATH_I2, RIGMATH_BR ) X( "MathIntNotEquals", OP_NOTEQUALS, RIGMATH_I2, RIGMATH_BR ) \
    X( "MathIntNegate", OP_NEGATE, RIGMATH_I1, RIGMATH_IR ) X( "MathIntAbs", OP_ABS, RIGMATH_I1, RIGMATH_IR ) \
    X( "MathIntClamp", OP_CLAMP, "Value:int=;Minimum:int=;Maximum:int=1", RIGMATH_IR ) \
    X( "MathIntToFloat", OP_TOFLOAT, RIGMATH_I1, RIGMATH_FR ) \
    X( "MathBoolAnd", OP_BOOL_AND, RIGMATH_B2, RIGMATH_BR ) X( "MathBoolOr", OP_BOOL_OR, RIGMATH_B2, RIGMATH_BR ) \
    X( "MathBoolNot", OP_BOOL_NOT, RIGMATH_B1, RIGMATH_BR ) X( "MathBoolEquals", OP_EQUALS, RIGMATH_B2, RIGMATH_BR ) X( "MathBoolNotEquals", OP_NOTEQUALS, RIGMATH_B2, RIGMATH_BR ) \
    X( "MathVectorAdd", OP_VEC_ADD, RIGMATH_V2, RIGMATH_VR ) X( "MathVectorSub", OP_VEC_SUB, RIGMATH_V2, RIGMATH_VR ) \
    X( "MathVectorMul", OP_VEC_MUL, RIGMATH_V2, RIGMATH_VR ) X( "MathVectorScale", OP_VEC_SCALE, "Value:vector=;Factor:float=", RIGMATH_VR ) \
    X( "MathVectorNegate", OP_VEC_NEGATE, RIGMATH_V1, RIGMATH_VR ) X( "MathVectorLength", OP_VEC_LENGTH, RIGMATH_V1, RIGMATH_FR ) \
    X( "MathVectorDistance", OP_VEC_DISTANCE, RIGMATH_V2, RIGMATH_FR ) X( "MathVectorDot", OP_VEC_DOT, RIGMATH_V2, RIGMATH_FR ) \
    X( "MathVectorCross", OP_VEC_CROSS, RIGMATH_V2, RIGMATH_VR ) X( "MathVectorLerp", OP_VEC_LERP, "A:vector=;B:vector=;T:float=", RIGMATH_VR ) \
    X( "MathVectorUnit", OP_VEC_UNIT, RIGMATH_V1, RIGMATH_VR ) \
    X( "MathQuaternionMul", OP_QUAT_MUL, RIGMATH_Q2, RIGMATH_QR ) X( "MathQuaternionInverse", OP_QUAT_INVERSE, RIGMATH_Q1, RIGMATH_QR ) \
    X( "MathQuaternionSlerp", OP_QUAT_SLERP, "A:quat=;B:quat=;T:float=", RIGMATH_QR ) \
    X( "MathQuaternionSwingTwist", OP_QUAT_SWINGTWIST, "Input:quat=;TwistAxis:vector:dir=(X=1,Y=0,Z=0)", "Swing:quat;Twist:quat" ) \
    X( "MathQuaternionFromEuler", OP_QUAT_FROMEULER, "Euler:vector=", RIGMATH_QR ) X( "MathQuaternionToEuler", OP_QUAT_TOEULER, RIGMATH_Q1, RIGMATH_VR ) \
    X( "MathQuaternionFromRotator", OP_QUAT_FROMROTATOR, "Rotator:vector=", RIGMATH_QR ) X( "MathQuaternionFromRotatorV2", OP_QUAT_FROMROTATOR, "Rotator:vector=", RIGMATH_QR ) \
    X( "MathQuaternionToRotator", OP_QUAT_TOROTATOR, RIGMATH_Q1, RIGMATH_VR ) \
    X( "MathQuaternionRotateVector", OP_QUAT_ROTATEVECTOR, "Quaternion:quat=;Vector:vector=", RIGMATH_VR ) \
    X( "MathTransformMul", OP_XFORM_MUL, RIGMATH_T2, RIGMATH_TR ) X( "MathTransformInverse", OP_XFORM_INVERSE, RIGMATH_T1, RIGMATH_TR ) \
    X( "MathTransformLerp", OP_XFORM_LERP, "A:transform=;B:transform=;T:float=", RIGMATH_TR ) \
    X( "MathTransformMakeRelative", OP_XFORM_MAKERELATIVE, "Global:transform=;Parent:transform=", "Local:transform" ) \
    X( "MathTransformMakeAbsolute", OP_XFORM_MAKEABSOLUTE, "Local:transform=;Parent:transform=", "Global:transform" )

#define RIGMATH_NAME( name, op, in, out ) name,
#define RIGMATH_OP( name, op, in, out ) op,
#define RIGMATH_IN( name, op, in, out ) in,
#define RIGMATH_OUT( name, op, in, out ) out,

static const char* const MathUnitNames[] = { RIGMATH_UNITS( RIGMATH_NAME ) };
static const Int32 MathUnitOps[] = { RIGMATH_UNITS( RIGMATH_OP ) };
static const char* const MathUnitInputs[] = { RIGMATH_UNITS( RIGMATH_IN ) };
static const char* const MathUnitOutputs[] = { RIGMATH_UNITS( RIGMATH_OUT ) };
static const UInt32 MathUnitCount = sizeof( MathUnitNames ) / sizeof( MathUnitNames[ 0 ] );

/*-------------------------------------------------------------------------*/

static Float32
DegreesToRadians( Float64 degrees )
{GUCEF_TRACE;

    return MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( static_cast< Float32 >( degrees ) );
}

/*-------------------------------------------------------------------------*/

static Float32
RadiansToDegrees( Float32 radians )
{GUCEF_TRACE;

    return MATH::CTAngleUnitConversion< Float32 >::RadiansToDegrees( radians );
}

/*-------------------------------------------------------------------------*/

static bool
ParseEulerOrder( const CORE::CString& text, MATH::TEulerOrder& order )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( lower.IsNULLOrEmpty() || "xyz" == lower ) { order = MATH::EULERORDER_XYZ; return true; }
    if ( "xzy" == lower ) { order = MATH::EULERORDER_XZY; return true; }
    if ( "yxz" == lower ) { order = MATH::EULERORDER_YXZ; return true; }
    if ( "yzx" == lower ) { order = MATH::EULERORDER_YZX; return true; }
    if ( "zxy" == lower ) { order = MATH::EULERORDER_ZXY; return true; }
    if ( "zyx" == lower ) { order = MATH::EULERORDER_ZYX; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

static MATH::TFloat32Vector3D
SafeUnit( const TVector& v )
{GUCEF_TRACE;

    const Float32 length = v.GetLength();
    return length > 1e-12f ? v * ( 1.0f / length ) : TVector( 0.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsMath::CRigUnitsMath( void )
    : CIRigUnit()
    , m_pins()
    , m_op( -1 )
    , m_isInt( false )
    , m_eulerOrder( (UInt32) MATH::EULERORDER_XYZ )
{GUCEF_TRACE;

    m_eulerAxes[ 0 ] = 0; m_eulerAxes[ 1 ] = 1; m_eulerAxes[ 2 ] = 2;
}

/*-------------------------------------------------------------------------*/

CRigUnitsMath::~CRigUnitsMath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsMath::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MathUnitCount; ++i )
    {
        names.push_back( MathUnitNames[ i ] );
        const CORE::CString name = MathUnitNames[ i ];
        if ( name.StartsWith( "MathFloat" ) )
            names.push_back( "MathDouble" + name.SubstrFromRange( 9, name.Length() ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsMath::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    if ( name.StartsWith( "MathDouble" ) )
        name = "MathFloat" + name.SubstrFromRange( 10, name.Length() );
    UInt32 index = MathUnitCount;
    for ( UInt32 i=0; i<MathUnitCount; ++i )
    {
        if ( name.Equals( MathUnitNames[ i ], false ) )
        {
            index = i;
            break;
        }
    }
    if ( index >= MathUnitCount )
    {
        problem = "\"" + node.unit + "\" is not a math unit";
        return false;
    }
    m_op = MathUnitOps[ index ];
    m_isInt = name.StartsWith( "MathInt" );
    if ( OP_QUAT_FROMEULER == m_op || OP_QUAT_TOEULER == m_op )
    {
        MATH::TEulerOrder order = MATH::EULERORDER_XYZ;
        const CORE::CString orderText = CRigProgramInstance::GetLiteral( node, "RotationOrder", "XYZ" );
        if ( !ParseEulerOrder( orderText, order ) )
        {
            problem = "the rotation order \"" + orderText + "\" is not one of XYZ, XZY, YXZ, YZX, ZXY, ZYX";
            return false;
        }
        m_eulerOrder = (UInt32) order;
        TEuler::GetAxes( order, m_eulerAxes[ 0 ], m_eulerAxes[ 1 ], m_eulerAxes[ 2 ] );
    }
    return m_pins.BindInputs( program, node, MathUnitInputs[ index ], problem ) && m_pins.BindOutputs( program, node, MathUnitOutputs[ index ], problem );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsMath::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 inputs = m_pins.GetInputCount();
    CRigValue& result = m_pins.Out( 0 );
    const CRigValue& in0 = m_pins.In( 0 );
    const CRigValue& in1 = m_pins.In( inputs > 1 ? 1 : 0 );
    const CRigValue& in2 = m_pins.In( inputs > 2 ? 2 : 0 );

    switch ( m_op )
    {
        case OP_ADD: case OP_SUB: case OP_MUL: case OP_DIV: case OP_POW: case OP_MIN: case OP_MAX:
        case OP_NEGATE: case OP_ABS: case OP_SIGN: case OP_FLOOR: case OP_CEIL: case OP_SQRT: case OP_SQUARE: case OP_EXP:
        case OP_CLAMP: case OP_REMAP: case OP_LERP: case OP_TOFLOAT:
        {
            const Float64 a = in0.GetNumber();
            const Float64 b = in1.GetNumber();
            Float64 r = 0.0;
            switch ( m_op )
            {
                case OP_ADD: r = a + b; break;
                case OP_SUB: r = a - b; break;
                case OP_MUL: r = a * b; break;
                case OP_DIV: r = 0.0 == b ? 0.0 : a / b; if ( m_isInt ) r = r < 0.0 ? TNum::Ceil( r ) : TNum::Floor( r ); break;
                case OP_POW: r = TNum::Pow( a, b ); break;
                case OP_MIN: r = TNum::Min( a, b ); break;
                case OP_MAX: r = TNum::Max( a, b ); break;
                case OP_NEGATE: r = -a; break;
                case OP_ABS: r = TNum::Abs( a ); break;
                case OP_SIGN: r = MATH::Sign( a ); break;
                case OP_FLOOR: r = TNum::Floor( a ); break;
                case OP_CEIL: r = TNum::Ceil( a ); break;
                case OP_SQRT: r = a > 0.0 ? TNum::Sqrt( a ) : 0.0; break;
                case OP_SQUARE: r = a * a; break;
                case OP_EXP: r = TNum::Exp( a ); break;
                case OP_CLAMP: r = MATH::Clamp( a, TNum::Min( b, in2.GetNumber() ), TNum::Max( b, in2.GetNumber() ) ); break;
                case OP_LERP: r = MATH::Lerp( a, b, in2.GetNumber() ); break;
                case OP_REMAP:
                {
                    r = MATH::Remap( a, b, in2.GetNumber(), m_pins.In( 3 ).GetNumber(), m_pins.In( 4 ).GetNumber() );
                    if ( m_pins.In( 5 ).GetBool() )
                    {
                        const Float64 low = TNum::Min( m_pins.In( 3 ).GetNumber(), m_pins.In( 4 ).GetNumber() );
                        const Float64 high = TNum::Max( m_pins.In( 3 ).GetNumber(), m_pins.In( 4 ).GetNumber() );
                        r = MATH::Clamp( r, low, high );
                    }
                    break;
                }
                default: r = a; break;
            }
            result.SetNumber( r );
            return;
        }
        case OP_GREATER: result.SetBool( in0.GetNumber() > in1.GetNumber() ); return;
        case OP_LESS: result.SetBool( in0.GetNumber() < in1.GetNumber() ); return;
        case OP_GREATEREQUAL: result.SetBool( in0.GetNumber() >= in1.GetNumber() ); return;
        case OP_LESSEQUAL: result.SetBool( in0.GetNumber() <= in1.GetNumber() ); return;
        case OP_EQUALS: result.SetBool( in0.GetNumber() == in1.GetNumber() ); return;
        case OP_NOTEQUALS: result.SetBool( in0.GetNumber() != in1.GetNumber() ); return;
        case OP_BOOL_AND: result.SetBool( in0.GetBool() && in1.GetBool() ); return;
        case OP_BOOL_OR: result.SetBool( in0.GetBool() || in1.GetBool() ); return;
        case OP_BOOL_NOT: result.SetBool( !in0.GetBool() ); return;

        case OP_VEC_ADD: result.SetVector( in0.GetVector() + in1.GetVector() ); return;
        case OP_VEC_SUB: result.SetVector( in0.GetVector() - in1.GetVector() ); return;
        case OP_VEC_MUL: result.SetVector( TVector( in0.GetVector().x * in1.GetVector().x, in0.GetVector().y * in1.GetVector().y, in0.GetVector().z * in1.GetVector().z ) ); return;
        case OP_VEC_SCALE: result.SetVector( in0.GetVector() * static_cast< Float32 >( in1.GetNumber() ) ); return;
        case OP_VEC_NEGATE: result.SetVector( -in0.GetVector() ); return;
        case OP_VEC_LENGTH: result.SetNumber( in0.GetVector().GetLength() ); return;
        case OP_VEC_DISTANCE: result.SetNumber( ( in0.GetVector() - in1.GetVector() ).GetLength() ); return;
        case OP_VEC_DOT: result.SetNumber( in0.GetVector().Dot( in1.GetVector() ) ); return;
        case OP_VEC_CROSS: result.SetVector( in0.GetVector().Cross( in1.GetVector() ) ); return;
        case OP_VEC_LERP: result.SetVector( TVector::Lerp( in0.GetVector(), in1.GetVector(), static_cast< Float32 >( in2.GetNumber() ) ) ); return;
        case OP_VEC_UNIT: result.SetVector( SafeUnit( in0.GetVector() ) ); return;

        case OP_QUAT_MUL: result.SetQuaternion( in0.GetQuaternion() * in1.GetQuaternion() ); return;
        case OP_QUAT_INVERSE: result.SetQuaternion( in0.GetQuaternion().Inverse() ); return;
        case OP_QUAT_SLERP: result.SetQuaternion( TQuaternion::Slerp( in0.GetQuaternion(), in1.GetQuaternion(), static_cast< Float32 >( in2.GetNumber() ) ) ); return;
        case OP_QUAT_SWINGTWIST:
        {
            TQuaternion swing;
            TQuaternion twist;
            CSwingTwist::Decompose( in0.GetQuaternion(), in1.GetVector(), swing, twist );
            result.SetQuaternion( swing );
            m_pins.Out( 1 ).SetQuaternion( twist );
            return;
        }
        case OP_QUAT_FROMEULER:
        {
            const TVector& degrees = in0.GetVector();
            const Float32 angles[ 3 ] = { degrees.x, degrees.y, degrees.z };
            const TEuler euler( MATH::CTRadian< Float32 >( DegreesToRadians( angles[ m_eulerAxes[ 0 ] ] ) )   ,
                                MATH::CTRadian< Float32 >( DegreesToRadians( angles[ m_eulerAxes[ 1 ] ] ) )   ,
                                MATH::CTRadian< Float32 >( DegreesToRadians( angles[ m_eulerAxes[ 2 ] ] ) )   ,
                                (MATH::TEulerOrder) m_eulerOrder, MATH::EULERFRAME_EXTRINSIC                   );
            result.SetQuaternion( program.ConvertRotationFromSource( euler.ToQuaternion() ) );
            return;
        }
        case OP_QUAT_TOEULER:
        {
            const TEuler euler = TEuler::FromQuaternion( program.ConvertRotationToSource( in0.GetQuaternion() ), (MATH::TEulerOrder) m_eulerOrder, MATH::EULERFRAME_EXTRINSIC );
            Float32 angles[ 3 ] = { 0.0f, 0.0f, 0.0f };
            angles[ m_eulerAxes[ 0 ] ] = RadiansToDegrees( euler.first.GetValue() );
            angles[ m_eulerAxes[ 1 ] ] = RadiansToDegrees( euler.second.GetValue() );
            angles[ m_eulerAxes[ 2 ] ] = RadiansToDegrees( euler.third.GetValue() );
            result.SetVector( TVector( angles[ 0 ], angles[ 1 ], angles[ 2 ] ) );
            return;
        }
        case OP_QUAT_FROMROTATOR:
        {
            // Rz( yaw ) Ry( -pitch ) Rx( -roll ) about the fixed axes of the program: X first, then Y, then Z
            const TVector& rotator = in0.GetVector();
            const TEuler euler( MATH::CTRadian< Float32 >( DegreesToRadians( -rotator.z ) ) ,
                                MATH::CTRadian< Float32 >( DegreesToRadians( -rotator.x ) ) ,
                                MATH::CTRadian< Float32 >( DegreesToRadians( rotator.y ) )  ,
                                MATH::EULERORDER_XYZ, MATH::EULERFRAME_EXTRINSIC             );
            result.SetQuaternion( program.ConvertRotationFromSource( euler.ToQuaternion() ) );
            return;
        }
        case OP_QUAT_TOROTATOR:
        {
            const TEuler euler = TEuler::FromQuaternion( program.ConvertRotationToSource( in0.GetQuaternion() ), MATH::EULERORDER_XYZ, MATH::EULERFRAME_EXTRINSIC );
            result.SetVector( TVector( -RadiansToDegrees( euler.second.GetValue() ), RadiansToDegrees( euler.third.GetValue() ), -RadiansToDegrees( euler.first.GetValue() ) ) );
            return;
        }
        case OP_QUAT_ROTATEVECTOR: result.SetVector( in0.GetQuaternion().Rotate( in1.GetVector() ) ); return;

        case OP_XFORM_MUL: result.SetTransform( CRigValue::TTransform::Combine( in1.GetTransform(), in0.GetTransform() ) ); return;
        case OP_XFORM_INVERSE: result.SetTransform( in0.GetTransform().Inverse() ); return;
        case OP_XFORM_LERP: result.SetTransform( CRigValue::TTransform::Interpolate( in0.GetTransform(), in1.GetTransform(), static_cast< Float32 >( in2.GetNumber() ) ) ); return;
        case OP_XFORM_MAKERELATIVE: result.SetTransform( CRigValue::TTransform::Combine( in1.GetTransform().Inverse(), in0.GetTransform() ) ); return;
        case OP_XFORM_MAKEABSOLUTE: result.SetTransform( CRigValue::TTransform::Combine( in1.GetTransform(), in0.GetTransform() ) ); return;
        default:
            return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
