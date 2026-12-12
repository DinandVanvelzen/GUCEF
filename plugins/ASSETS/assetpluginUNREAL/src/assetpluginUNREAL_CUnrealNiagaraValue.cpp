/*
 *  assetpluginUNREAL: A value of a Niagara module input as far as it can be known without running the simulation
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

#include <cmath>
#include <cstdio>

#include "assetpluginUNREAL_CUnrealNiagaraValue.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCONVERTER::CAssetParticleCurve::TKeyVector TKeyVector;

Float32
Minimum( Float32 a, Float32 b )
{GUCEF_TRACE;

    return a < b ? a : b;
}

/*-------------------------------------------------------------------------*/

Float32
Maximum( Float32 a, Float32 b )
{GUCEF_TRACE;

    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

/** Marks the samples of the polyline between first and last that are needed to stay within the tolerance */
void
Simplify( const GUCEF::vector< Float32 >& values, UInt32 first, UInt32 last, Float32 tolerance, GUCEF::vector< bool >& keep )
{GUCEF_TRACE;

    if ( last <= first + 1 )
        return;
    Float32 worst = 0.0f;
    UInt32 worstIndex = first;
    for ( UInt32 i=first+1; i<last; ++i )
    {
        const Float32 t = (Float32) ( i - first ) / (Float32) ( last - first );
        const Float32 line = values[ first ] + ( values[ last ] - values[ first ] ) * t;
        const Float32 error = std::fabs( values[ i ] - line );
        if ( error > worst )
        {
            worst = error;
            worstIndex = i;
        }
    }
    if ( worst <= tolerance )
        return;
    keep[ worstIndex ] = true;
    Simplify( values, first, worstIndex, tolerance, keep );
    Simplify( values, worstIndex, last, tolerance, keep );
}

/*-------------------------------------------------------------------------*/

/** Piecewise linear keys through the samples (evenly spaced over 0..1), without the samples a line already gives */
TKeyVector
KeysOf( const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    TKeyVector keys;
    const UInt32 count = (UInt32) values.size();
    if ( 0 == count )
        return keys;
    Float32 low = values[ 0 ];
    Float32 high = values[ 0 ];
    for ( UInt32 i=1; i<count; ++i )
    {
        low = Minimum( low, values[ i ] );
        high = Maximum( high, values[ i ] );
    }
    const Float32 tolerance = 0.002f * Maximum( high - low, 1e-3f );
    GUCEF::vector< bool > keep( count, false );
    keep[ 0 ] = true;
    keep[ count - 1 ] = true;
    Simplify( values, 0, count - 1, tolerance, keep );

    GUCEF::vector< UInt32 > kept;
    for ( UInt32 i=0; i<count; ++i )
        if ( keep[ i ] )
            kept.push_back( i );
    const Float32 step = count > 1 ? 1.0f / (Float32) ( count - 1 ) : 1.0f;
    for ( size_t k=0; k<kept.size(); ++k )
    {
        const UInt32 i = kept[ k ];
        Float32 inSlope = 0.0f;
        Float32 outSlope = 0.0f;
        if ( k > 0 )
            inSlope = ( values[ i ] - values[ kept[ k - 1 ] ] ) / ( (Float32) ( i - kept[ k - 1 ] ) * step );
        if ( k + 1 < kept.size() )
            outSlope = ( values[ kept[ k + 1 ] ] - values[ i ] ) / ( (Float32) ( kept[ k + 1 ] - i ) * step );
        if ( 0 == k )
            inSlope = outSlope;
        if ( k + 1 == kept.size() )
            outSlope = inSlope;
        keys.push_back( ASSETCONVERTER::CAssetParticleCurve::SKey( (Float32) i * step, values[ i ], inSlope, outSlope ) );
    }
    return keys;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealNiagaraValue::CUnrealNiagaraValue( void )
    : known( false )
    , isCurve( false )
    , components( 1 )
    , domain( DOMAIN_CONSTANT )
    , low()
    , high()
    , curveMinTime( 0.0f )
    , curveMaxTime( 1.0f )
    , note()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Unknown( const CORE::CString& reason )
{GUCEF_TRACE;

    CUnrealNiagaraValue value;
    value.note = reason;
    return value;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Scalar( Float32 value )
{GUCEF_TRACE;

    return Constant( 1, &value );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Constant( UInt32 components, const Float32* values )
{GUCEF_TRACE;

    return Random( components, values, values );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Random( UInt32 components, const Float32* lowValues, const Float32* highValues )
{GUCEF_TRACE;

    CUnrealNiagaraValue value;
    value.known = true;
    value.components = components < 1 ? 1 : ( components > 4 ? 4 : components );
    for ( UInt32 c=0; c<value.components; ++c )
    {
        value.low.push_back( Minimum( lowValues[ c ], highValues[ c ] ) );
        value.high.push_back( Maximum( lowValues[ c ], highValues[ c ] ) );
    }
    return value;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Ramp( EDomain domain )
{GUCEF_TRACE;

    CUnrealNiagaraValue value;
    value.known = true;
    value.domain = domain;
    if ( DOMAIN_CONSTANT == domain )
    {
        value.low.push_back( 0.0f );
        value.high.push_back( 0.0f );
        return value;
    }
    for ( UInt32 s=0; s<SampleCount; ++s )
    {
        const Float32 t = (Float32) s / (Float32) ( SampleCount - 1 );
        value.low.push_back( t );
        value.high.push_back( t );
    }
    return value;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Curve( UInt32 components, const GUCEF::vector< Float32 >& table, Float32 minTime, Float32 maxTime )
{GUCEF_TRACE;

    CUnrealNiagaraValue value;
    if ( 0 == components || table.size() < components )
        return Unknown( "the curve has no values" );
    value.known = true;
    value.isCurve = true;
    value.components = components;
    value.low.assign( table.begin(), table.begin() + ( table.size() / components ) * components );
    value.high = value.low;
    value.curveMinTime = minTime;
    value.curveMaxTime = maxTime;
    return value;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealNiagaraValue::GetSampleCount( void ) const
{GUCEF_TRACE;

    return 0 == components ? 0 : (UInt32) ( low.size() / components );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraValue::IsRandom( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<low.size(); ++i )
        if ( std::fabs( high[ i ] - low[ i ] ) > 1e-6f * Maximum( 1.0f, std::fabs( low[ i ] ) ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraValue::IsConstantOverTime( void ) const
{GUCEF_TRACE;

    if ( DOMAIN_CONSTANT == domain )
        return true;
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=1; s<samples; ++s )
        for ( UInt32 c=0; c<components; ++c )
            if ( std::fabs( GetLow( s, c ) - GetLow( 0, c ) ) > 1e-5f || std::fabs( GetHigh( s, c ) - GetHigh( 0, c ) ) > 1e-5f )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealNiagaraValue::GetLow( UInt32 sample, UInt32 component ) const
{GUCEF_TRACE;

    const UInt32 samples = GetSampleCount();
    if ( 0 == samples )
        return 0.0f;
    const UInt32 s = sample < samples ? sample : samples - 1;
    const UInt32 c = component < components ? component : components - 1;
    return low[ s * components + c ];
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealNiagaraValue::GetHigh( UInt32 sample, UInt32 component ) const
{GUCEF_TRACE;

    const UInt32 samples = GetSampleCount();
    if ( 0 == samples )
        return 0.0f;
    const UInt32 s = sample < samples ? sample : samples - 1;
    const UInt32 c = component < components ? component : components - 1;
    return high[ s * components + c ];
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealNiagaraValue::GetAverage( UInt32 component ) const
{GUCEF_TRACE;

    const UInt32 samples = GetSampleCount();
    if ( 0 == samples )
        return 0.0f;
    Float32 sum = 0.0f;
    for ( UInt32 s=0; s<samples; ++s )
        sum += 0.5f * ( GetLow( s, component ) + GetHigh( s, component ) );
    return sum / (Float32) samples;
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealNiagaraValue::LowAt( EDomain sampleDomain, UInt32 sample, UInt32 component ) const
{GUCEF_TRACE;

    if ( DOMAIN_CONSTANT == domain )
        return GetLow( 0, component );
    if ( domain == sampleDomain )
        return GetLow( sample, component );
    Float32 sum = 0.0f;
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=0; s<samples; ++s )
        sum += GetLow( s, component );
    return samples > 0 ? sum / (Float32) samples : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealNiagaraValue::HighAt( EDomain sampleDomain, UInt32 sample, UInt32 component ) const
{GUCEF_TRACE;

    if ( DOMAIN_CONSTANT == domain )
        return GetHigh( 0, component );
    if ( domain == sampleDomain )
        return GetHigh( sample, component );
    Float32 sum = 0.0f;
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=0; s<samples; ++s )
        sum += GetHigh( s, component );
    return samples > 0 ? sum / (Float32) samples : 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::GetComponent( UInt32 component ) const
{GUCEF_TRACE;

    if ( !known || isCurve )
        return *this;
    CUnrealNiagaraValue result = *this;
    result.components = 1;
    result.low.clear();
    result.high.clear();
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=0; s<samples; ++s )
    {
        result.low.push_back( GetLow( s, component ) );
        result.high.push_back( GetHigh( s, component ) );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Resize( UInt32 count ) const
{GUCEF_TRACE;

    if ( !known || isCurve || count == components || 0 == count )
        return *this;
    CUnrealNiagaraValue result = *this;
    result.components = count;
    result.low.clear();
    result.high.clear();
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=0; s<samples; ++s )
        for ( UInt32 c=0; c<count; ++c )
        {
            // missing components of a vector are 0, a scalar fills them all
            const bool fill = 1 == components || c < components;
            result.low.push_back( fill ? GetLow( s, c ) : 0.0f );
            result.high.push_back( fill ? GetHigh( s, c ) : 0.0f );
        }
    return result;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Join( const GUCEF::vector< CUnrealNiagaraValue >& parts )
{GUCEF_TRACE;

    CUnrealNiagaraValue result;
    result.known = true;
    result.components = 0;
    result.domain = DOMAIN_CONSTANT;
    for ( size_t p=0; p<parts.size(); ++p )
    {
        if ( !parts[ p ].known || parts[ p ].isCurve )
            return Unknown( parts[ p ].note.IsNULLOrEmpty() ? CORE::CString( "a part is not known" ) : parts[ p ].note );
        result.components += parts[ p ].components;
        if ( DOMAIN_CONSTANT == result.domain )
            result.domain = parts[ p ].domain;
        else
        if ( DOMAIN_PARTICLE_AGE == parts[ p ].domain )
            result.domain = DOMAIN_PARTICLE_AGE;
    }
    if ( 0 == result.components || result.components > 4 )
        return Unknown( "a vector of more than 4 components" );
    const UInt32 samples = DOMAIN_CONSTANT == result.domain ? 1 : SampleCount;
    for ( UInt32 s=0; s<samples; ++s )
        for ( size_t p=0; p<parts.size(); ++p )
            for ( UInt32 c=0; c<parts[ p ].components; ++c )
            {
                result.low.push_back( parts[ p ].LowAt( result.domain, s, c ) );
                result.high.push_back( parts[ p ].HighAt( result.domain, s, c ) );
            }
    return result;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Combine( const CUnrealNiagaraValue& a, const CUnrealNiagaraValue& b, EOperation operation )
{GUCEF_TRACE;

    if ( !a.known )
        return a;
    if ( !b.known )
        return b;
    if ( a.isCurve || b.isCurve )
        return Unknown( "arithmetic on a curve that is not sampled" );

    CUnrealNiagaraValue result;
    result.known = true;
    result.components = a.components > b.components ? a.components : b.components;
    if ( a.domain == b.domain )
        result.domain = a.domain;
    else
    if ( DOMAIN_CONSTANT == a.domain || DOMAIN_CONSTANT == b.domain )
        result.domain = DOMAIN_CONSTANT == a.domain ? b.domain : a.domain;
    else
    {
        result.domain = DOMAIN_PARTICLE_AGE;
        result.note = "a value over the loop of the emitter is taken as its mean in a value over the age of a particle";
    }
    if ( result.note.IsNULLOrEmpty() )
        result.note = a.note.IsNULLOrEmpty() ? b.note : a.note;

    const UInt32 samples = DOMAIN_CONSTANT == result.domain ? 1 : SampleCount;
    for ( UInt32 s=0; s<samples; ++s )
        for ( UInt32 c=0; c<result.components; ++c )
        {
            const Float32 al = a.LowAt( result.domain, s, c );
            const Float32 ah = a.HighAt( result.domain, s, c );
            const Float32 bl = b.LowAt( result.domain, s, c );
            const Float32 bh = b.HighAt( result.domain, s, c );
            Float32 lo = 0.0f;
            Float32 hi = 0.0f;
            switch ( operation )
            {
                case OPERATION_ADD: lo = al + bl; hi = ah + bh; break;
                case OPERATION_SUBTRACT: lo = al - bh; hi = ah - bl; break;
                case OPERATION_MULTIPLY:
                {
                    const Float32 p1 = al * bl, p2 = al * bh, p3 = ah * bl, p4 = ah * bh;
                    lo = Minimum( Minimum( p1, p2 ), Minimum( p3, p4 ) );
                    hi = Maximum( Maximum( p1, p2 ), Maximum( p3, p4 ) );
                    break;
                }
                case OPERATION_DIVIDE:
                {
                    // a divisor range across 0 has no bounds: the ends are used, a divisor of 0 gives 0 as in the shaders' safe divide
                    const Float32 il = std::fabs( bl ) > 1e-8f ? 1.0f / bl : 0.0f;
                    const Float32 ih = std::fabs( bh ) > 1e-8f ? 1.0f / bh : 0.0f;
                    const Float32 p1 = al * il, p2 = al * ih, p3 = ah * il, p4 = ah * ih;
                    lo = Minimum( Minimum( p1, p2 ), Minimum( p3, p4 ) );
                    hi = Maximum( Maximum( p1, p2 ), Maximum( p3, p4 ) );
                    break;
                }
                case OPERATION_MINIMUM: lo = Minimum( al, bl ); hi = Minimum( ah, bh ); break;
                case OPERATION_MAXIMUM: lo = Maximum( al, bl ); hi = Maximum( ah, bh ); break;
            }
            result.low.push_back( lo );
            result.high.push_back( hi );
        }
    return result;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Lerp( const CUnrealNiagaraValue& a, const CUnrealNiagaraValue& b, const CUnrealNiagaraValue& alpha )
{GUCEF_TRACE;

    return Combine( a, Combine( Combine( b, a, OPERATION_SUBTRACT ), alpha, OPERATION_MULTIPLY ), OPERATION_ADD );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::Apply( Float32 (*function)( Float32 ) ) const
{GUCEF_TRACE;

    if ( !known || isCurve )
        return *this;
    CUnrealNiagaraValue result = *this;
    for ( size_t i=0; i<low.size(); ++i )
    {
        const Float32 a = function( low[ i ] );
        const Float32 b = function( high[ i ] );
        result.low[ i ] = Minimum( a, b );
        result.high[ i ] = Maximum( a, b );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraValue::SampleCurve( const CUnrealNiagaraValue& time ) const
{GUCEF_TRACE;

    if ( !known )
        return *this;
    if ( !isCurve )
        return Unknown( "a curve is sampled that is not a curve" );
    if ( !time.known )
        return time;

    const UInt32 entries = GetSampleCount();
    CUnrealNiagaraValue result;
    result.known = true;
    result.components = components;
    result.domain = time.domain;
    result.note = time.note;
    const UInt32 samples = time.GetSampleCount();
    const Float32 range = curveMaxTime - curveMinTime;
    for ( UInt32 s=0; s<samples; ++s )
    {
        Float32 at[ 2 ] = { time.GetLow( s, 0 ), time.GetHigh( s, 0 ) };
        Float32 values[ 2 ][ 4 ];
        for ( UInt32 e=0; e<2; ++e )
        {
            Float32 x = range > 1e-8f ? ( at[ e ] - curveMinTime ) / range : 0.0f;
            x = x < 0.0f ? 0.0f : ( x > 1.0f ? 1.0f : x );
            const Float32 position = x * (Float32) ( entries - 1 );
            UInt32 i0 = (UInt32) position;
            if ( i0 >= entries - 1 )
                i0 = entries > 1 ? entries - 2 : 0;
            const UInt32 i1 = entries > 1 ? i0 + 1 : 0;
            const Float32 f = entries > 1 ? position - (Float32) i0 : 0.0f;
            for ( UInt32 c=0; c<components; ++c )
                values[ e ][ c ] = low[ i0 * components + c ] + ( low[ i1 * components + c ] - low[ i0 * components + c ] ) * f;
        }
        for ( UInt32 c=0; c<components; ++c )
        {
            result.low.push_back( Minimum( values[ 0 ][ c ], values[ 1 ][ c ] ) );
            result.high.push_back( Maximum( values[ 0 ][ c ], values[ 1 ][ c ] ) );
        }
    }
    return result;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetParticleCurve
CUnrealNiagaraValue::ToCurve( UInt32 component ) const
{GUCEF_TRACE;

    if ( !known || isCurve )
        return ASSETCONVERTER::CAssetParticleCurve( 0.0f );
    const bool random = IsRandom();
    if ( IsConstantOverTime() )
    {
        const Float32 lo = GetLow( 0, component );
        const Float32 hi = GetHigh( 0, component );
        return random ? ASSETCONVERTER::CAssetParticleCurve::RandomBetween( lo, hi ) : ASSETCONVERTER::CAssetParticleCurve( lo );
    }
    GUCEF::vector< Float32 > lows;
    GUCEF::vector< Float32 > highs;
    const UInt32 samples = GetSampleCount();
    for ( UInt32 s=0; s<samples; ++s )
    {
        lows.push_back( GetLow( s, component ) );
        highs.push_back( GetHigh( s, component ) );
    }
    if ( random )
        return ASSETCONVERTER::CAssetParticleCurve::RandomBetweenCurves( KeysOf( lows ), KeysOf( highs ) );
    return ASSETCONVERTER::CAssetParticleCurve::Curve( KeysOf( lows ) );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetParticleGradient
CUnrealNiagaraValue::ToGradient( void ) const
{GUCEF_TRACE;

    if ( !known || isCurve )
        return ASSETCONVERTER::CAssetParticleGradient();
    const bool random = IsRandom();
    if ( IsConstantOverTime() )
    {
        Float32 lo[ 4 ], hi[ 4 ];
        for ( UInt32 c=0; c<4; ++c )
        {
            lo[ c ] = c < 3 || components > 3 ? GetLow( 0, c ) : 1.0f;
            hi[ c ] = c < 3 || components > 3 ? GetHigh( 0, c ) : 1.0f;
        }
        return random ? ASSETCONVERTER::CAssetParticleGradient::RandomBetweenColours( lo, hi ) : ASSETCONVERTER::CAssetParticleGradient::Colour( lo );
    }

    // a key where any channel needs one
    const UInt32 samples = GetSampleCount();
    GUCEF::vector< bool > keep( samples, false );
    keep[ 0 ] = true;
    keep[ samples - 1 ] = true;
    for ( UInt32 c=0; c<4 && c<components; ++c )
        for ( UInt32 side=0; side<2; ++side )
        {
            GUCEF::vector< Float32 > channel;
            for ( UInt32 s=0; s<samples; ++s )
                channel.push_back( 0 == side ? GetLow( s, c ) : GetHigh( s, c ) );
            const TKeyVector keys = KeysOf( channel );
            for ( size_t k=0; k<keys.size(); ++k )
                keep[ (UInt32) ( keys[ k ].time * (Float32) ( samples - 1 ) + 0.5f ) ] = true;
        }
    ASSETCONVERTER::CAssetParticleGradient::SGradient lower;
    ASSETCONVERTER::CAssetParticleGradient::SGradient upper;
    for ( UInt32 s=0; s<samples; ++s )
    {
        if ( !keep[ s ] )
            continue;
        const Float32 t = (Float32) s / (Float32) ( samples - 1 );
        Float32 lo[ 4 ], hi[ 4 ];
        for ( UInt32 c=0; c<4; ++c )
        {
            lo[ c ] = c < 3 || components > 3 ? GetLow( s, c ) : 1.0f;
            hi[ c ] = c < 3 || components > 3 ? GetHigh( s, c ) : 1.0f;
        }
        lower.AddKey( t, lo );
        upper.AddKey( t, hi );
    }
    ASSETCONVERTER::CAssetParticleGradient gradient = ASSETCONVERTER::CAssetParticleGradient::Gradient( upper );
    if ( random )
    {
        gradient.mode = ASSETCONVERTER::PARTICLECOLOUR_RANDOMBETWEENGRADIENTS;
        gradient.gradientMin = lower;
    }
    return gradient;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealNiagaraValue::ToString( void ) const
{GUCEF_TRACE;

    if ( !known )
        return "unknown (" + note + ")";
    if ( isCurve )
        return "curve of " + CORE::UInt32ToString( GetSampleCount() ) + " entries";
    char text[ 256 ];
    CORE::CString result;
    const bool overTime = !IsConstantOverTime();
    for ( UInt32 c=0; c<components; ++c )
    {
        Float32 lo = GetLow( 0, c ), hi = GetHigh( 0, c );
        if ( overTime )
        {
            Float32 lastLo = GetLow( GetSampleCount() - 1, c ), lastHi = GetHigh( GetSampleCount() - 1, c );
            std::snprintf( text, sizeof text, "%s%g..%g -> %g..%g", 0 == c ? "" : ", ", lo, hi, lastLo, lastHi );
        }
        else
        if ( hi != lo )
            std::snprintf( text, sizeof text, "%s%g..%g", 0 == c ? "" : ", ", lo, hi );
        else
            std::snprintf( text, sizeof text, "%s%g", 0 == c ? "" : ", ", lo );
        result += text;
    }
    if ( overTime )
        result += DOMAIN_PARTICLE_AGE == domain ? " over particle age" : " over emitter loop";
    return result;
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
