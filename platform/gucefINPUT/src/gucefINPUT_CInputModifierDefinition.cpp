/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputModifierDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_typeNames[ INPUTMODIFIER_COUNT ] =
{
    "deadZone", "negate", "scalar", "swizzleAxis", "smooth", "scaleByDeltaTime",
    "responseCurveExponential", "responseCurveUser", "fovScaling", "toWorldSpace", "stickResponse"
};

const char* const g_deadZoneNames[] = { "axial", "radial", "unscaledRadial" };

const char* const g_swizzleNames[] = { "yxz", "zyx", "xzy", "yzx", "zxy" };

const char* const g_fovScalingNames[] = { "standard", "unscaled" };

/*-------------------------------------------------------------------------*/

Float32
Clamp01( const Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

Float32
SignOf( const Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? -1.0f : 1.0f;
}

/*-------------------------------------------------------------------------*/

Float32
DeadZoneAxis( const Float32 value, const Float32 lower, const Float32 range )
{GUCEF_TRACE;

    const Float32 size = fabsf( value );
    if ( size <= lower )
        return 0.0f;
    return SignOf( value ) * Clamp01( ( size - lower ) / range );
}

/*-------------------------------------------------------------------------*/

CInputValue
Swizzle( const CInputValue& value, const TInputSwizzleOrder order )
{GUCEF_TRACE;

    const Float32 x = value.GetX();
    const Float32 y = value.GetY();
    const Float32 z = value.GetZ();
    switch ( order )
    {
        case INPUTSWIZZLE_ZYX: return CInputValue( z, y, x );
        case INPUTSWIZZLE_XZY: return CInputValue( x, z, y );
        case INPUTSWIZZLE_YZX: return CInputValue( y, z, x );
        case INPUTSWIZZLE_ZXY: return CInputValue( z, x, y );
        case INPUTSWIZZLE_YXZ:
        default: return CInputValue( y, x, z );
    }
}

/*-------------------------------------------------------------------------*/

bool
StringToIndex( const CString& text, const char* const* names, const UInt32 count, UInt32& index )
{GUCEF_TRACE;

    const CString lowered = text.Lowercase();
    for ( UInt32 i=0; i<count; ++i )
        if ( lowered == CString( names[ i ] ).Lowercase() )
        {
            index = i;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
WriteCurve( CORE::CDataNode& node, const char* name, const CInputModifierDefinition::TCurvePoints& curve )
{GUCEF_TRACE;

    if ( curve.empty() )
        return true;
    CORE::CDataNode* curveNode = node.AddChild( CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == curveNode )
        return false;
    for ( size_t i=0; i<curve.size(); ++i )
    {
        CORE::CDataNode* point = curveNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == point || !point->SetAttribute( "input", curve[ i ].input ) || !point->SetAttribute( "output", curve[ i ].output ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadCurve( const CORE::CDataNode& node, const char* name, CInputModifierDefinition::TCurvePoints& curve )
{GUCEF_TRACE;

    curve.clear();
    const CORE::CDataNode* curveNode = node.FindChild( CString( name ) );
    if ( GUCEF_NULL == curveNode )
        return;
    for ( CORE::CDataNode::const_iterator i = curveNode->ConstBegin(); i != curveNode->ConstEnd(); ++i )
    {
        const CInputModifierDefinition::SCurvePoint point( CInputConfigSupport::ReadFloat( *(*i), "input", 0.0f ), CInputConfigSupport::ReadFloat( *(*i), "output", 0.0f ) );
        // keep the points sorted by input, equal inputs keep their order
        CInputModifierDefinition::TCurvePoints::iterator at = curve.end();
        while ( at != curve.begin() && ( at - 1 )->input > point.input )
            --at;
        curve.insert( at, point );
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputModifierDefinition::SCurvePoint::SCurvePoint( void )
    : input( 0.0f )
    , output( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputModifierDefinition::SCurvePoint::SCurvePoint( const Float32 inputValue, const Float32 outputValue )
    : input( inputValue )
    , output( outputValue )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputModifierDefinition::SState::SState( void )
    : smoothed()
    , isSmoothInitialized( false )
    , stickResponse()
    , stickTimeInMicroseconds( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputModifierDefinition::CInputModifierDefinition( const TInputModifierType modifierType )
    : type( modifierType )
    , lowerThreshold( INPUTMODIFIER_STICK_RESPONSE == modifierType ? CStickResponse::DefaultInnerDeadZone : 0.2f )
    , upperThreshold( INPUTMODIFIER_STICK_RESPONSE == modifierType ? CStickResponse::DefaultOuterDeadZone : 1.0f )
    , deadZoneType( INPUTDEADZONE_RADIAL )
    , negateX( true )
    , negateY( true )
    , negateZ( true )
    , scalarX( 1.0f )
    , scalarY( 1.0f )
    , scalarZ( 1.0f )
    , swizzleOrder( INPUTSWIZZLE_YXZ )
    , smoothTime( 0.1f )
    , exponentX( 1.0f )
    , exponentY( 1.0f )
    , exponentZ( 1.0f )
    , curveX()
    , curveY()
    , curveZ()
    , fovScale( 1.0f )
    , fovScalingType( INPUTFOVSCALING_STANDARD )
    , releaseSpeed( CStickResponse::DefaultReleaseSpeedInThrowsPerSecond )
    , releaseFreeze( CStickResponse::DefaultReleaseFreezeInMicroseconds / 1000000.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CInputModifierDefinition::TypeToString( const TInputModifierType type )
{GUCEF_TRACE;

    if ( type < 0 || type >= INPUTMODIFIER_COUNT )
        return CString::Empty;
    return g_typeNames[ type ];
}

/*-------------------------------------------------------------------------*/

bool
CInputModifierDefinition::StringToType( const CString& text, TInputModifierType& type )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !StringToIndex( text, g_typeNames, INPUTMODIFIER_COUNT, index ) )
        return false;
    type = (TInputModifierType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputModifierDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    TInputModifierType parsedType = INPUTMODIFIER_DEADZONE;
    const CString typeName = CInputConfigSupport::ReadString( node, "type" );
    if ( !StringToType( typeName, parsedType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputModifierDefinition: the modifier type \"" << typeName << "\" is not known" );
        return false;
    }

    CInputModifierDefinition parsed( parsedType );
    UInt32 index = 0;
    switch ( parsedType )
    {
        case INPUTMODIFIER_DEADZONE:
        {
            parsed.lowerThreshold = CInputConfigSupport::ReadFloat( node, "lowerThreshold", parsed.lowerThreshold );
            parsed.upperThreshold = CInputConfigSupport::ReadFloat( node, "upperThreshold", parsed.upperThreshold );
            const CString zoneType = CInputConfigSupport::ReadString( node, "deadZoneType" );
            if ( !zoneType.IsNULLOrEmpty() )
            {
                if ( !StringToIndex( zoneType, g_deadZoneNames, 3, index ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputModifierDefinition: the dead zone type \"" << zoneType << "\" is not known" );
                    return false;
                }
                parsed.deadZoneType = (TInputDeadZoneType) index;
            }
            break;
        }
        case INPUTMODIFIER_NEGATE:
        {
            parsed.negateX = CInputConfigSupport::ReadBool( node, "negateX", parsed.negateX );
            parsed.negateY = CInputConfigSupport::ReadBool( node, "negateY", parsed.negateY );
            parsed.negateZ = CInputConfigSupport::ReadBool( node, "negateZ", parsed.negateZ );
            break;
        }
        case INPUTMODIFIER_SCALAR:
        {
            parsed.scalarX = CInputConfigSupport::ReadFloat( node, "scalarX", parsed.scalarX );
            parsed.scalarY = CInputConfigSupport::ReadFloat( node, "scalarY", parsed.scalarY );
            parsed.scalarZ = CInputConfigSupport::ReadFloat( node, "scalarZ", parsed.scalarZ );
            break;
        }
        case INPUTMODIFIER_SWIZZLE_AXIS:
        {
            const CString order = CInputConfigSupport::ReadString( node, "order" );
            if ( !order.IsNULLOrEmpty() )
            {
                if ( !StringToIndex( order, g_swizzleNames, 5, index ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputModifierDefinition: the swizzle order \"" << order << "\" is not known" );
                    return false;
                }
                parsed.swizzleOrder = (TInputSwizzleOrder) index;
            }
            break;
        }
        case INPUTMODIFIER_SMOOTH:
        {
            parsed.smoothTime = CInputConfigSupport::ReadFloat( node, "smoothTime", parsed.smoothTime );
            break;
        }
        case INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL:
        {
            parsed.exponentX = CInputConfigSupport::ReadFloat( node, "exponentX", parsed.exponentX );
            parsed.exponentY = CInputConfigSupport::ReadFloat( node, "exponentY", parsed.exponentY );
            parsed.exponentZ = CInputConfigSupport::ReadFloat( node, "exponentZ", parsed.exponentZ );
            break;
        }
        case INPUTMODIFIER_RESPONSE_CURVE_USER:
        {
            ReadCurve( node, "curveX", parsed.curveX );
            ReadCurve( node, "curveY", parsed.curveY );
            ReadCurve( node, "curveZ", parsed.curveZ );
            break;
        }
        case INPUTMODIFIER_STICK_RESPONSE:
        {
            parsed.lowerThreshold = CInputConfigSupport::ReadFloat( node, "lowerThreshold", parsed.lowerThreshold );
            parsed.upperThreshold = CInputConfigSupport::ReadFloat( node, "upperThreshold", parsed.upperThreshold );
            parsed.exponentX = CInputConfigSupport::ReadFloat( node, "exponent", parsed.exponentX );
            parsed.releaseSpeed = CInputConfigSupport::ReadFloat( node, "releaseSpeed", parsed.releaseSpeed );
            parsed.releaseFreeze = CInputConfigSupport::ReadFloat( node, "releaseFreeze", parsed.releaseFreeze );
            break;
        }
        case INPUTMODIFIER_FOV_SCALING:
        {
            parsed.fovScale = CInputConfigSupport::ReadFloat( node, "fovScale", parsed.fovScale );
            const CString scaling = CInputConfigSupport::ReadString( node, "fovScalingType" );
            if ( !scaling.IsNULLOrEmpty() )
            {
                if ( !StringToIndex( scaling, g_fovScalingNames, 2, index ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputModifierDefinition: the field of view scaling type \"" << scaling << "\" is not known" );
                    return false;
                }
                parsed.fovScalingType = (TInputFovScalingType) index;
            }
            break;
        }
        default:
        {
            break;
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputModifierDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( type < 0 || type >= INPUTMODIFIER_COUNT )
        return false;
    if ( !node.SetAttribute( "type", TypeToString( type ) ) )
        return false;

    const CInputModifierDefinition d( type );
    switch ( type )
    {
        case INPUTMODIFIER_DEADZONE:
        {
            return CInputConfigSupport::WriteFloat( node, "lowerThreshold", lowerThreshold, d.lowerThreshold ) &&
                   CInputConfigSupport::WriteFloat( node, "upperThreshold", upperThreshold, d.upperThreshold ) &&
                   ( deadZoneType == d.deadZoneType || node.SetAttribute( "deadZoneType", CString( g_deadZoneNames[ deadZoneType ] ) ) );
        }
        case INPUTMODIFIER_NEGATE:
        {
            return CInputConfigSupport::WriteBool( node, "negateX", negateX, d.negateX ) &&
                   CInputConfigSupport::WriteBool( node, "negateY", negateY, d.negateY ) &&
                   CInputConfigSupport::WriteBool( node, "negateZ", negateZ, d.negateZ );
        }
        case INPUTMODIFIER_SCALAR:
        {
            return CInputConfigSupport::WriteFloat( node, "scalarX", scalarX, d.scalarX ) &&
                   CInputConfigSupport::WriteFloat( node, "scalarY", scalarY, d.scalarY ) &&
                   CInputConfigSupport::WriteFloat( node, "scalarZ", scalarZ, d.scalarZ );
        }
        case INPUTMODIFIER_SWIZZLE_AXIS:
        {
            return swizzleOrder == d.swizzleOrder || node.SetAttribute( "order", CString( g_swizzleNames[ swizzleOrder ] ) );
        }
        case INPUTMODIFIER_SMOOTH:
        {
            return CInputConfigSupport::WriteFloat( node, "smoothTime", smoothTime, d.smoothTime );
        }
        case INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL:
        {
            return CInputConfigSupport::WriteFloat( node, "exponentX", exponentX, d.exponentX ) &&
                   CInputConfigSupport::WriteFloat( node, "exponentY", exponentY, d.exponentY ) &&
                   CInputConfigSupport::WriteFloat( node, "exponentZ", exponentZ, d.exponentZ );
        }
        case INPUTMODIFIER_RESPONSE_CURVE_USER:
        {
            return WriteCurve( node, "curveX", curveX ) && WriteCurve( node, "curveY", curveY ) && WriteCurve( node, "curveZ", curveZ );
        }
        case INPUTMODIFIER_STICK_RESPONSE:
        {
            return CInputConfigSupport::WriteFloat( node, "lowerThreshold", lowerThreshold, d.lowerThreshold ) &&
                   CInputConfigSupport::WriteFloat( node, "upperThreshold", upperThreshold, d.upperThreshold ) &&
                   CInputConfigSupport::WriteFloat( node, "exponent", exponentX, d.exponentX ) &&
                   CInputConfigSupport::WriteFloat( node, "releaseSpeed", releaseSpeed, d.releaseSpeed ) &&
                   CInputConfigSupport::WriteFloat( node, "releaseFreeze", releaseFreeze, d.releaseFreeze );
        }
        case INPUTMODIFIER_FOV_SCALING:
        {
            return CInputConfigSupport::WriteFloat( node, "fovScale", fovScale, d.fovScale ) &&
                   ( fovScalingType == d.fovScalingType || node.SetAttribute( "fovScalingType", CString( g_fovScalingNames[ fovScalingType ] ) ) );
        }
        default:
        {
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float32
CInputModifierDefinition::EvaluateCurve( const TCurvePoints& curve, const Float32 input )
{GUCEF_TRACE;

    if ( curve.empty() )
        return input;
    if ( input <= curve.front().input )
        return curve.front().output;
    if ( input >= curve.back().input )
        return curve.back().output;

    for ( size_t i=1; i<curve.size(); ++i )
    {
        if ( input <= curve[ i ].input )
        {
            const Float32 span = curve[ i ].input - curve[ i - 1 ].input;
            if ( span <= 0.0f )
                return curve[ i ].output;
            const Float32 t = ( input - curve[ i - 1 ].input ) / span;
            return curve[ i - 1 ].output + ( curve[ i ].output - curve[ i - 1 ].output ) * t;
        }
    }
    return curve.back().output;
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputModifierDefinition::Apply( const CInputValue& value, const Float32 deltaSeconds, const Float32 fieldOfView, SState& state ) const
{GUCEF_TRACE;

    switch ( type )
    {
        case INPUTMODIFIER_DEADZONE:
        {
            Float32 range = upperThreshold - lowerThreshold;
            if ( range < 0.000001f )
                range = 0.000001f;

            if ( INPUTDEADZONE_AXIAL == deadZoneType )
            {
                return CInputValue( DeadZoneAxis( value.GetX(), lowerThreshold, range ),
                                    DeadZoneAxis( value.GetY(), lowerThreshold, range ),
                                    DeadZoneAxis( value.GetZ(), lowerThreshold, range ) );
            }

            const Float32 size = value.GetMagnitude();
            if ( size <= 0.0f || size < lowerThreshold )
                return CInputValue();
            Float32 factor = 0.0f;
            if ( INPUTDEADZONE_RADIAL == deadZoneType )
                factor = Clamp01( ( size - lowerThreshold ) / range ) / size;
            else
                factor = ( size > upperThreshold ? upperThreshold : size ) / size;
            return CInputValue( value.GetX() * factor, value.GetY() * factor, value.GetZ() * factor );
        }
        case INPUTMODIFIER_NEGATE:
        {
            return CInputValue( negateX ? -value.GetX() : value.GetX(), negateY ? -value.GetY() : value.GetY(), negateZ ? -value.GetZ() : value.GetZ() );
        }
        case INPUTMODIFIER_SCALAR:
        {
            return CInputValue( value.GetX() * scalarX, value.GetY() * scalarY, value.GetZ() * scalarZ );
        }
        case INPUTMODIFIER_SWIZZLE_AXIS:
        {
            return Swizzle( value, swizzleOrder );
        }
        case INPUTMODIFIER_SMOOTH:
        {
            if ( !state.isSmoothInitialized || smoothTime <= 0.0f )
            {
                state.smoothed = value;
                state.isSmoothInitialized = true;
                return value;
            }
            const Float32 blend = 1.0f - expf( -deltaSeconds / smoothTime );
            state.smoothed = CInputValue( state.smoothed.GetX() + ( value.GetX() - state.smoothed.GetX() ) * blend,
                                          state.smoothed.GetY() + ( value.GetY() - state.smoothed.GetY() ) * blend,
                                          state.smoothed.GetZ() + ( value.GetZ() - state.smoothed.GetZ() ) * blend );
            return state.smoothed;
        }
        case INPUTMODIFIER_SCALE_BY_DELTA_TIME:
        {
            return CInputValue( value.GetX() * deltaSeconds, value.GetY() * deltaSeconds, value.GetZ() * deltaSeconds );
        }
        case INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL:
        {
            return CInputValue( SignOf( value.GetX() ) * powf( fabsf( value.GetX() ), exponentX ),
                                SignOf( value.GetY() ) * powf( fabsf( value.GetY() ), exponentY ),
                                SignOf( value.GetZ() ) * powf( fabsf( value.GetZ() ), exponentZ ) );
        }
        case INPUTMODIFIER_RESPONSE_CURVE_USER:
        {
            return CInputValue( EvaluateCurve( curveX, value.GetX() ), EvaluateCurve( curveY, value.GetY() ), EvaluateCurve( curveZ, value.GetZ() ) );
        }
        case INPUTMODIFIER_FOV_SCALING:
        {
            const Float32 factor = INPUTFOVSCALING_STANDARD == fovScalingType ? fovScale * ( fieldOfView / 90.0f ) : fovScale;
            return CInputValue( value.GetX() * factor, value.GetY() * factor, value.GetZ() * factor );
        }
        case INPUTMODIFIER_TO_WORLD_SPACE:
        {
            return Swizzle( value, INPUTSWIZZLE_YXZ );
        }
        case INPUTMODIFIER_STICK_RESPONSE:
        {
            CStickResponse& response = state.stickResponse;
            response.SetInnerDeadZone( lowerThreshold );
            response.SetOuterDeadZone( upperThreshold );
            response.SetReleaseSpeed( releaseSpeed );
            response.SetReleaseFreezeInMicroseconds( releaseFreeze > 0.0f ? (UInt32) ( releaseFreeze * 1000000.0f ) : 0 );
            if ( deltaSeconds > 0.0f )
                state.stickTimeInMicroseconds += (UInt64) ( deltaSeconds * 1000000.0f );
            CInputAxisSample sample;
            response.Process( value.GetX(), value.GetY(), state.stickTimeInMicroseconds, exponentX, sample );
            return CInputValue( sample.GetProcessedX(), sample.GetProcessedY(), 0.0f );
        }
        default:
        {
            return value;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CInputModifierDefinition::operator==( const CInputModifierDefinition& other ) const
{GUCEF_TRACE;

    if ( type != other.type )
        return false;

    switch ( type )
    {
        case INPUTMODIFIER_DEADZONE: return lowerThreshold == other.lowerThreshold && upperThreshold == other.upperThreshold && deadZoneType == other.deadZoneType;
        case INPUTMODIFIER_NEGATE: return negateX == other.negateX && negateY == other.negateY && negateZ == other.negateZ;
        case INPUTMODIFIER_SCALAR: return scalarX == other.scalarX && scalarY == other.scalarY && scalarZ == other.scalarZ;
        case INPUTMODIFIER_SWIZZLE_AXIS: return swizzleOrder == other.swizzleOrder;
        case INPUTMODIFIER_SMOOTH: return smoothTime == other.smoothTime;
        case INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL: return exponentX == other.exponentX && exponentY == other.exponentY && exponentZ == other.exponentZ;
        case INPUTMODIFIER_FOV_SCALING: return fovScale == other.fovScale && fovScalingType == other.fovScalingType;
        case INPUTMODIFIER_STICK_RESPONSE: return lowerThreshold == other.lowerThreshold && upperThreshold == other.upperThreshold && exponentX == other.exponentX &&
                                                  releaseSpeed == other.releaseSpeed && releaseFreeze == other.releaseFreeze;
        case INPUTMODIFIER_RESPONSE_CURVE_USER:
        {
            if ( curveX.size() != other.curveX.size() || curveY.size() != other.curveY.size() || curveZ.size() != other.curveZ.size() )
                return false;
            for ( size_t i=0; i<curveX.size(); ++i )
                if ( curveX[ i ].input != other.curveX[ i ].input || curveX[ i ].output != other.curveX[ i ].output )
                    return false;
            for ( size_t i=0; i<curveY.size(); ++i )
                if ( curveY[ i ].input != other.curveY[ i ].input || curveY[ i ].output != other.curveY[ i ].output )
                    return false;
            for ( size_t i=0; i<curveZ.size(); ++i )
                if ( curveZ[ i ].input != other.curveZ[ i ].input || curveZ[ i ].output != other.curveZ[ i ].output )
                    return false;
            return true;
        }
        default: return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CInputModifierDefinition::operator!=( const CInputModifierDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
