/*
 *  AssetConverterLib: a curve of keys over time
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#include "AssetConverterLib_CAssetCurve.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const InterpolationNames[] = { "linear", "constant", "cubic" };
const char* const TangentModeNames[] = { "auto", "user", "break", "none" };
const char* const WeightModeNames[] = { "none", "arrive", "leave", "both" };
const char* const ExtrapolationNames[] = { "constant", "cycle", "cycleWithOffset", "oscillate", "linear", "none" };

template< typename T >
bool
FindName( const CORE::CString& text, const char* const* names, UInt32 count, T& value )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( text == names[ i ] )
        {
            value = (T) i;
            return true;
        }
    return false;
}

/** The value of the segment between two keys at the time t */
Float32
EvaluateSegment( const CAssetCurve::SKey& a, const CAssetCurve::SKey& b, Float32 t )
{
    if ( CAssetCurve::INTERPOLATION_CONSTANT == a.interpolation )
        return a.value;
    const Float32 dt = b.time - a.time;
    if ( !( dt > 0.0f ) )
        return b.value;
    if ( CAssetCurve::INTERPOLATION_LINEAR == a.interpolation )
        return a.value + ( b.value - a.value ) * ( ( t - a.time ) / dt );

    const bool leaveWeighted = CAssetCurve::WEIGHTMODE_LEAVE == a.weightMode || CAssetCurve::WEIGHTMODE_BOTH == a.weightMode;
    const bool arriveWeighted = CAssetCurve::WEIGHTMODE_ARRIVE == b.weightMode || CAssetCurve::WEIGHTMODE_BOTH == b.weightMode;
    const Float32 third = 1.0f / 3.0f;
    const Float32 wl = leaveWeighted ? a.leaveWeight : third;
    const Float32 wa = arriveWeighted ? b.arriveWeight : third;
    const Float32 m0 = a.leaveTangent, m1 = b.arriveTangent;
    const Float32 target = ( t - a.time ) / dt;

    if ( !leaveWeighted && !arriveWeighted )
    {
        // the cubic Hermite segment
        const Float32 s = target, s2 = s * s, s3 = s2 * s;
        return ( 2.0f * s3 - 3.0f * s2 + 1.0f ) * a.value + ( s3 - 2.0f * s2 + s ) * dt * m0 +
               ( -2.0f * s3 + 3.0f * s2 ) * b.value + ( s3 - s2 ) * dt * m1;
    }

    // the Bezier segment: find the parameter at which x reaches the time, x being monotone for weights within 0 .. 1
    const Float32 x1 = wl, x2 = 1.0f - wa;
    Float32 lo = 0.0f, hi = 1.0f;
    for ( UInt32 i=0; i<48; ++i )
    {
        const Float32 mid = 0.5f * ( lo + hi );
        const Float32 u = 1.0f - mid;
        const Float32 x = 3.0f * u * u * mid * x1 + 3.0f * u * mid * mid * x2 + mid * mid * mid;
        if ( x < target )
            lo = mid;
        else
            hi = mid;
    }
    const Float32 s = 0.5f * ( lo + hi );
    const Float32 u = 1.0f - s;
    const Float32 y1 = a.value + wl * dt * m0;
    const Float32 y2 = b.value - wa * dt * m1;
    return u * u * u * a.value + 3.0f * u * u * s * y1 + 3.0f * u * s * s * y2 + s * s * s * b.value;
}

/** The value inside the range of the keys */
Float32
EvaluateInside( const GUCEF::vector< CAssetCurve::SKey >& keys, Float32 t )
{
    size_t i = 0;
    while ( i + 2 < keys.size() && keys[ i + 1 ].time <= t )
        ++i;
    if ( t >= keys.back().time )
        return keys.back().value;
    return EvaluateSegment( keys[ i ], keys[ i + 1 ], t );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCurve::SKey::SKey( void )
    : time( 0.0f )
    , value( 0.0f )
    , interpolation( INTERPOLATION_LINEAR )
    , tangentMode( TANGENTMODE_AUTO )
    , weightMode( WEIGHTMODE_NONE )
    , arriveTangent( 0.0f )
    , leaveTangent( 0.0f )
    , arriveWeight( 1.0f / 3.0f )
    , leaveWeight( 1.0f / 3.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetCurve::SKey::SKey( Float32 keyTime, Float32 keyValue )
    : time( keyTime )
    , value( keyValue )
    , interpolation( INTERPOLATION_LINEAR )
    , tangentMode( TANGENTMODE_AUTO )
    , weightMode( WEIGHTMODE_NONE )
    , arriveTangent( 0.0f )
    , leaveTangent( 0.0f )
    , arriveWeight( 1.0f / 3.0f )
    , leaveWeight( 1.0f / 3.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetCurve::SChannel::SChannel( void )
    : keys()
    , preInfinity( EXTRAPOLATION_CONSTANT )
    , postInfinity( EXTRAPOLATION_CONSTANT )
    , defaultValue( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CAssetCurve::SChannel::Evaluate( Float32 t ) const
{GUCEF_TRACE;

    if ( keys.empty() )
        return defaultValue;
    const SKey& first = keys.front();
    const SKey& last = keys.back();
    if ( t >= first.time && t <= last.time )
        return keys.size() > 1 ? EvaluateInside( keys, t ) : first.value;

    const bool before = t < first.time;
    const EExtrapolation mode = before ? preInfinity : postInfinity;
    const Float32 range = last.time - first.time;
    switch ( mode )
    {
        case EXTRAPOLATION_NONE :
            return defaultValue;
        case EXTRAPOLATION_LINEAR :
            if ( before )
                return INTERPOLATION_CONSTANT == first.interpolation ? first.value : first.value - first.leaveTangent * ( first.time - t );
            return last.value + last.arriveTangent * ( t - last.time );
        case EXTRAPOLATION_CYCLE :
        case EXTRAPOLATION_CYCLEWITHOFFSET :
        case EXTRAPOLATION_OSCILLATE :
        {
            if ( keys.size() < 2 || !( range > 0.0f ) )
                return before ? first.value : last.value;
            const Float32 cycles = floorf( ( t - first.time ) / range );
            Float32 local = t - cycles * range;
            Float32 offset = 0.0f;
            if ( EXTRAPOLATION_OSCILLATE == mode )
            {
                const Int32 index = (Int32) cycles;
                if ( 0 != ( index & 1 ) )
                    local = last.time - ( local - first.time );
            }
            else
            if ( EXTRAPOLATION_CYCLEWITHOFFSET == mode )
                offset = cycles * ( last.value - first.value );
            if ( local < first.time ) local = first.time;
            if ( local > last.time ) local = last.time;
            return EvaluateInside( keys, local ) + offset;
        }
        case EXTRAPOLATION_CONSTANT :
        default :
            return before ? first.value : last.value;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetCurve::SChannel::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=1; i<keys.size(); ++i )
        if ( !( keys[ i ].time > keys[ i - 1 ].time ) )
        {
            problem = "the key times do not ascend";
            return false;
        }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

CAssetCurve::SColourAdjust::SColourAdjust( void )
    : hue( 0.0f )
    , saturation( 1.0f )
    , brightness( 1.0f )
    , vibrance( 0.0f )
    , minAlpha( 0.0f )
    , maxAlpha( 1.0f )
    , brightnessCurve()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetCurve::SColourAdjust::IsDefault( void ) const
{GUCEF_TRACE;

    return 0.0f == hue && 1.0f == saturation && 1.0f == brightness && 0.0f == vibrance && 0.0f == minAlpha && 1.0f == maxAlpha && brightnessCurve.keys.empty();
}

/*-------------------------------------------------------------------------*/

CAssetCurve::CAssetCurve( void )
    : name()
    , source()
    , channels()
    , adjust()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CAssetCurve::Evaluate( UInt32 channel, Float32 t ) const
{GUCEF_TRACE;

    return channel < channels.size() ? channels[ channel ].Evaluate( t ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CAssetCurve::EvaluateColour( Float32 t, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    rgba[ 0 ] = Evaluate( 0, t ); rgba[ 1 ] = Evaluate( 1, t ); rgba[ 2 ] = Evaluate( 2, t );
    rgba[ 3 ] = channels.size() > 3 ? channels[ 3 ].Evaluate( t ) : 1.0f;
    if ( !adjust.IsDefault() )
    {
        Float32 hsv[ 3 ];
        MATERIAL::CMaterialGraphIntrinsics::ConvertColourSpace( rgba, MATERIAL::CMaterialGraphIntrinsics::SPACE_RGB, MATERIAL::CMaterialGraphIntrinsics::SPACE_HSV, hsv );
        Float32 h = hsv[ 0 ] + adjust.hue / 360.0f;
        h -= floorf( h );
        Float32 s = hsv[ 1 ] * adjust.saturation;
        s += adjust.vibrance * s * ( 1.0f - s ) * adjust.saturation;
        s = s < 0.0f ? 0.0f : ( s > 1.0f ? 1.0f : s );
        Float32 v = hsv[ 2 ] * adjust.brightness;
        if ( !adjust.brightnessCurve.keys.empty() )
            v *= adjust.brightnessCurve.Evaluate( t );
        const Float32 adjusted[ 3 ] = { h, s, v };
        MATERIAL::CMaterialGraphIntrinsics::ConvertColourSpace( adjusted, MATERIAL::CMaterialGraphIntrinsics::SPACE_HSV, MATERIAL::CMaterialGraphIntrinsics::SPACE_RGB, rgba );
        rgba[ 3 ] = rgba[ 3 ] < adjust.minAlpha ? adjust.minAlpha : ( rgba[ 3 ] > adjust.maxAlpha ? adjust.maxAlpha : rgba[ 3 ] );
    }
}

/*-------------------------------------------------------------------------*/

const char*
CAssetCurve::GetInterpolationName( EInterpolation value )
{GUCEF_TRACE;

    return value < INTERPOLATION_COUNT ? InterpolationNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

const char*
CAssetCurve::GetTangentModeName( ETangentMode value )
{GUCEF_TRACE;

    return value < TANGENTMODE_COUNT ? TangentModeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

const char*
CAssetCurve::GetWeightModeName( EWeightMode value )
{GUCEF_TRACE;

    return value < WEIGHTMODE_COUNT ? WeightModeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

const char*
CAssetCurve::GetExtrapolationName( EExtrapolation value )
{GUCEF_TRACE;

    return value < EXTRAPOLATION_COUNT ? ExtrapolationNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CAssetCurve::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( 1 != channels.size() && 3 != channels.size() && 4 != channels.size() )
    {
        problem = "a curve has 1, 3 or 4 channels";
        return false;
    }
    for ( size_t c=0; c<channels.size(); ++c )
        if ( !channels[ c ].IsValid( problem ) )
        {
            problem = "channel " + CORE::ToString( (UInt32) c ) + ": " + problem;
            return false;
        }
    if ( !adjust.brightnessCurve.IsValid( problem ) )
    {
        problem = "brightness curve: " + problem;
        return false;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

static void
SerializeChannel( const CAssetCurve::SChannel& channel, CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "preInfinity", CAssetCurve::GetExtrapolationName( channel.preInfinity ) );
    node.SetAttribute( "postInfinity", CAssetCurve::GetExtrapolationName( channel.postInfinity ) );
    C::WriteFloat( node, "defaultValue", channel.defaultValue, 0.0f );
    CORE::CDataNode* keys = node.AddChild( "keys", GUCEF_DATATYPE_ARRAY );
    for ( size_t k=0; k<channel.keys.size(); ++k )
    {
        const CAssetCurve::SKey& key = channel.keys[ k ];
        CORE::CDataNode* entry = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "time", key.time );
        entry->SetAttribute( "value", key.value );
        entry->SetAttribute( "interpolation", CAssetCurve::GetInterpolationName( key.interpolation ) );
        if ( CAssetCurve::INTERPOLATION_CUBIC == key.interpolation )
        {
            entry->SetAttribute( "tangentMode", CAssetCurve::GetTangentModeName( key.tangentMode ) );
            entry->SetAttribute( "arriveTangent", key.arriveTangent );
            entry->SetAttribute( "leaveTangent", key.leaveTangent );
            if ( CAssetCurve::WEIGHTMODE_NONE != key.weightMode )
            {
                entry->SetAttribute( "weightMode", CAssetCurve::GetWeightModeName( key.weightMode ) );
                entry->SetAttribute( "arriveWeight", key.arriveWeight );
                entry->SetAttribute( "leaveWeight", key.leaveWeight );
            }
        }
        else
        if ( CAssetCurve::TANGENTMODE_AUTO != key.tangentMode || 0.0f != key.arriveTangent || 0.0f != key.leaveTangent )
        {
            // the tangents of a linear or constant key matter for the linear extrapolation
            entry->SetAttribute( "tangentMode", CAssetCurve::GetTangentModeName( key.tangentMode ) );
            entry->SetAttribute( "arriveTangent", key.arriveTangent );
            entry->SetAttribute( "leaveTangent", key.leaveTangent );
        }
    }
}

/*-------------------------------------------------------------------------*/

static bool
DeserializeChannel( const CORE::CDataNode& node, CAssetCurve::SChannel& channel )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    channel = CAssetCurve::SChannel();
    const CAssetCurve::SKey d;
    if ( !FindName( C::ReadString( node, "preInfinity", "constant" ), ExtrapolationNames, CAssetCurve::EXTRAPOLATION_COUNT, channel.preInfinity ) ||
         !FindName( C::ReadString( node, "postInfinity", "constant" ), ExtrapolationNames, CAssetCurve::EXTRAPOLATION_COUNT, channel.postInfinity ) )
        return false;
    channel.defaultValue = C::ReadFloat( node, "defaultValue", 0.0f );
    const CORE::CDataNode* keys = node.FindChild( "keys" );
    if ( GUCEF_NULL == keys )
        return true;
    for ( const CORE::CDataNode* entry = keys->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetCurve::SKey key;
        key.time = C::ReadFloat( *entry, "time", 0.0f );
        key.value = C::ReadFloat( *entry, "value", 0.0f );
        if ( !FindName( C::ReadString( *entry, "interpolation", "linear" ), InterpolationNames, CAssetCurve::INTERPOLATION_COUNT, key.interpolation ) ||
             !FindName( C::ReadString( *entry, "tangentMode", "auto" ), TangentModeNames, CAssetCurve::TANGENTMODE_COUNT, key.tangentMode ) ||
             !FindName( C::ReadString( *entry, "weightMode", "none" ), WeightModeNames, CAssetCurve::WEIGHTMODE_COUNT, key.weightMode ) )
            return false;
        key.arriveTangent = C::ReadFloat( *entry, "arriveTangent", 0.0f );
        key.leaveTangent = C::ReadFloat( *entry, "leaveTangent", 0.0f );
        key.arriveWeight = C::ReadFloat( *entry, "arriveWeight", d.arriveWeight );
        key.leaveWeight = C::ReadFloat( *entry, "leaveWeight", d.leaveWeight );
        channel.keys.push_back( key );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCurve::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "format", "gupcurve" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    CORE::CDataNode* list = node.AddChild( "channels", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<channels.size(); ++c )
        SerializeChannel( channels[ c ], *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    if ( !adjust.IsDefault() )
    {
        CORE::CDataNode* a = node.AddChild( "adjust", GUCEF_DATATYPE_OBJECT );
        a->SetAttribute( "hue", adjust.hue );
        a->SetAttribute( "saturation", adjust.saturation );
        a->SetAttribute( "brightness", adjust.brightness );
        a->SetAttribute( "vibrance", adjust.vibrance );
        a->SetAttribute( "minAlpha", adjust.minAlpha );
        a->SetAttribute( "maxAlpha", adjust.maxAlpha );
        if ( !adjust.brightnessCurve.keys.empty() )
            SerializeChannel( adjust.brightnessCurve, *a->AddChild( "brightnessCurve", GUCEF_DATATYPE_OBJECT ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCurve::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    *this = CAssetCurve();
    name = C::ReadString( node, "name", CORE::CString::Empty );
    source = C::ReadString( node, "source", CORE::CString::Empty );
    const CORE::CDataNode* list = node.FindChild( "channels" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SChannel channel;
            if ( !DeserializeChannel( *entry, channel ) )
                return false;
            channels.push_back( channel );
        }
    const CORE::CDataNode* a = node.FindChild( "adjust" );
    if ( GUCEF_NULL != a )
    {
        const SColourAdjust d;
        adjust.hue = C::ReadFloat( *a, "hue", d.hue );
        adjust.saturation = C::ReadFloat( *a, "saturation", d.saturation );
        adjust.brightness = C::ReadFloat( *a, "brightness", d.brightness );
        adjust.vibrance = C::ReadFloat( *a, "vibrance", d.vibrance );
        adjust.minAlpha = C::ReadFloat( *a, "minAlpha", d.minAlpha );
        adjust.maxAlpha = C::ReadFloat( *a, "maxAlpha", d.maxAlpha );
        const CORE::CDataNode* curve = a->FindChild( "brightnessCurve" );
        if ( GUCEF_NULL != curve && !DeserializeChannel( *curve, adjust.brightnessCurve ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
