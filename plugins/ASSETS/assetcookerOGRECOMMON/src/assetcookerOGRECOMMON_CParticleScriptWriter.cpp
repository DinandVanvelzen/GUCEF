/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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
#include <algorithm>

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#include "assetcookerOGRECOMMON_CParticleScriptWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/


/** A burst of Ogre's emitters: emission_rate particles at once with a negative duration */
static const Float32 InstantBurstDuration = -1.0f;

/** The difference of a colour channel that the reduction to six stages may leave without a report */
static const Float32 ColourTolerance = 2.0f / 255.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCONVERTER::CAssetParticleSystem TSystem;
typedef ASSETCONVERTER::CAssetParticleCurve TCurve;

/**
 *  Whether the size over the lifetime is written as the curve of the GUCEF affector: when the line of Ogre's scaler
 *  falls short, per axis, or for a quad that is not square (the scaler adds the same amount to both sides)
 */
bool
UsesSizeCurve( const TSystem& system )
{
    if ( !system.sizeOverLifetimeEnabled )
        return false;
    Float32 intercept = 1.0f, slope = 0.0f, error = 0.0f;
    system.sizeOverLifetime.GetLinearFit( intercept, slope, error );
    const Float32 peak = (Float32) fabs( system.sizeOverLifetime.GetMaximum() );
    return error > 0.05f * ( peak > 0.0f ? peak : 1.0f ) || system.sizeOverLifetimeSeparate ||
           ( 0.0f != slope && system.renderer.quadSize[ 0 ] != system.renderer.quadSize[ 1 ] );
}

/** A colour channel of the intermediate (sRGB encoded) in linear light */
Float32
Linear( Float32 value )
{
    return value <= 0.0f ? 0.0f : MATH::SrgbToLinear( value );
}

/**
 *  Whether the size is the curve of the GUCEF affector in the dialect: OgreNext takes it for every size over the lifetime
 *  and random start size, its scaler has no scale range
 */
bool
UsesSizeCurve( const TSystem& system, TParticleScriptDialect dialect )
{
    if ( UsesSizeCurve( system ) )
        return true;
    if ( PARTICLESCRIPTDIALECT_OGRENEXT != dialect )
        return false;
    return system.sizeOverLifetimeEnabled || ( system.startSize.GetAverage() > 0.0f && system.startSize.GetMinimum() != system.startSize.GetMaximum() );
}

/** An even grid over the normalised age with 'count' steps */
GUCEF::vector< Float32 >
AgeGrid( UInt32 count )
{
    GUCEF::vector< Float32 > times;
    for ( UInt32 i=0; i<=count; ++i )
        times.push_back( (Float32) i / (Float32) count );
    return times;
}

/**
 *  Reduces rows of 'width' values sampled at 'times' to the keys of a piecewise linear curve: the ends, then the
 *  sample with the largest error, until every sample is within 'tolerance' or 'maxKeys' are used. The keys are
 *  written as "t v0 v1 ..." groups. Returns the largest remaining error.
 */
Float32
ReduceKeys( const GUCEF::vector< Float32 >& times, const GUCEF::vector< Float32 >& values, UInt32 width, Float32 tolerance, UInt32 maxKeys, CORE::CString& keys )
{
    GUCEF::vector< size_t > chosen;
    chosen.push_back( 0 );
    if ( times.size() > 1 )
        chosen.push_back( times.size() - 1 );
    Float32 worst = 0.0f;
    while ( true )
    {
        worst = 0.0f;
        size_t worstIndex = 0;
        for ( size_t s=0; s<times.size(); ++s )
        {
            size_t a = 0;
            while ( a+1 < chosen.size() && times[ chosen[ a+1 ] ] <= times[ s ] )
                ++a;
            const size_t b = a+1 < chosen.size() ? a+1 : a;
            const Float32 t0 = times[ chosen[ a ] ];
            const Float32 t1 = times[ chosen[ b ] ];
            const Float32 f = t1 > t0 ? ( times[ s ] - t0 ) / ( t1 - t0 ) : 0.0f;
            for ( UInt32 c=0; c<width; ++c )
            {
                const Float32 v0 = values[ chosen[ a ] * width + c ];
                const Float32 v1 = values[ chosen[ b ] * width + c ];
                const Float32 error = (Float32) fabs( v0 + ( v1 - v0 ) * f - values[ s * width + c ] );
                if ( error > worst )
                {
                    worst = error;
                    worstIndex = s;
                }
            }
        }
        if ( worst <= tolerance || chosen.size() >= maxKeys )
            break;
        chosen.push_back( worstIndex );
        std::sort( chosen.begin(), chosen.end() );
    }
    keys = CORE::CString::Empty;
    for ( size_t k=0; k<chosen.size(); ++k )
    {
        keys += ( 0 == k ? "" : " " ) + CParticleScriptWriter::FormatNumber( times[ chosen[ k ] ] );
        for ( UInt32 c=0; c<width; ++c )
            keys += " " + CParticleScriptWriter::FormatNumber( values[ chosen[ k ] * width + c ] );
    }
    return worst;
}

/** The colour terms over the normalised age without the start colour: the tint, colour, alpha and emission over the lifetime */
void
SampleLifeColour( const TSystem& system, Float32 time, Float32 rgba[ 4 ] )
{
    for ( UInt32 i=0; i<4; ++i )
        rgba[ i ] = system.renderer.tint[ i ];
    if ( system.colourOverLifetimeEnabled )
    {
        Float32 colour[ 4 ];
        system.colourOverLifetime.GetAverageAt( time, colour );
        for ( UInt32 i=0; i<4; ++i )
            rgba[ i ] *= colour[ i ];
    }
    if ( system.alphaOverLifetimeEnabled )
        rgba[ 3 ] *= system.alphaOverLifetime.GetAverageAt( time );
    if ( system.emissionOverLifetimeEnabled )
    {
        const Float32 brightening = 1.0f + system.emissionOverLifetime.GetAverageAt( time );
        for ( UInt32 i=0; i<3; ++i )
            rgba[ i ] *= brightening;
    }
}

/** The ends of the random range of the start colour; true when it is a range between the ends of a gradient */
bool
GetStartColourRange( const TSystem& system, Float32 low[ 4 ], Float32 high[ 4 ] )
{
    system.startColour.Evaluate( 0.0f, 0.0f, low );
    system.startColour.Evaluate( 0.0f, 1.0f, high );
    if ( ASSETCONVERTER::PARTICLECOLOUR_RANDOMFROMGRADIENT == system.startColour.mode )
    {
        system.startColour.gradientMax.Evaluate( 0.0f, low );
        system.startColour.gradientMax.Evaluate( 1.0f, high );
        return true;
    }
    return false;
}

/** The largest of the three colour channels */
Float32
BrightestChannel( const Float32 rgb[ 3 ] )
{
    Float32 k = rgb[ 0 ];
    for ( UInt32 i=1; i<3; ++i )
        k = rgb[ i ] > k ? rgb[ i ] : k;
    return k;
}

/** Whether the colour of a particle gets a channel above 1: the colour over the lifetime times the start colour */
bool
HasHdrColour( const TSystem& system )
{
    Float32 low[ 4 ], high[ 4 ];
    GetStartColourRange( system, low, high );
    const Float32 lowest = BrightestChannel( low );
    const Float32 highest = BrightestChannel( high );
    const Float32 start = lowest > highest ? lowest : highest;
    const GUCEF::vector< Float32 > times = AgeGrid( 64 );
    for ( size_t s=0; s<times.size(); ++s )
    {
        Float32 rgba[ 4 ];
        SampleLifeColour( system, times[ s ], rgba );
        const Float32 peak = BrightestChannel( rgba );
        if ( peak * start > 1.0f )
            return true;
    }
    return false;
}

/** The brightest channel of the colour of the particles over the lifetime times the brightest start colour */
Float32
HdrPeak( const TSystem& system )
{
    Float32 low[ 4 ], high[ 4 ];
    GetStartColourRange( system, low, high );
    const Float32 lowest = BrightestChannel( low );
    const Float32 highest = BrightestChannel( high );
    const Float32 start = lowest > highest ? lowest : highest;
    const GUCEF::vector< Float32 > times = AgeGrid( 64 );
    Float32 peak = 0.0f;
    for ( size_t s=0; s<times.size(); ++s )
    {
        Float32 rgba[ 4 ];
        SampleLifeColour( system, times[ s ], rgba );
        const Float32 channel = BrightestChannel( rgba );
        peak = channel > peak ? channel : peak;
    }
    return peak * start;
}

/** Colours brighter than 1 keep their energy in the alpha: the brightest channel becomes 1 and the alpha is multiplied by it
 *  (the same fold as the 'hdr_fold' of the GUCEF colour curve affector) */
void
FoldHdr( Float32 rgba[ 4 ] )
{
    const Float32 k = BrightestChannel( rgba );
    if ( k > 1.0f )
    {
        for ( UInt32 i=0; i<3; ++i )
            rgba[ i ] /= k;
        rgba[ 3 ] *= k;
    }
}

Float32
Length( const Float32 v[ 3 ] )
{
    return (Float32) sqrt( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] );
}

Float32
Dot( const Float32 a[ 3 ], const Float32 b[ 3 ] )
{
    return a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ];
}

void
Cross( const Float32 a[ 3 ], const Float32 b[ 3 ], Float32 out[ 3 ] )
{
    out[ 0 ] = a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    out[ 1 ] = a[ 2 ] * b[ 0 ] - a[ 0 ] * b[ 2 ];
    out[ 2 ] = a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ];
}

void
Normalise( Float32 v[ 3 ] )
{
    const Float32 length = Length( v );
    if ( length > 0.0f )
        for ( UInt32 i=0; i<3; ++i )
            v[ i ] /= length;
}

/** v' = q v q* */
void
Rotate( const Float32 q[ 4 ], const Float32 v[ 3 ], Float32 out[ 3 ] )
{
    const Float32 u[ 3 ] = { q[ 0 ], q[ 1 ], q[ 2 ] };
    const Float32 w = q[ 3 ];
    Float32 uv[ 3 ], uuv[ 3 ];
    Cross( u, v, uv );
    Cross( u, uv, uuv );
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = v[ i ] + 2.0f * ( w * uv[ i ] + uuv[ i ] );
}

/** The particles of a burst that are left: one at least of a burst that had one */
Float32
ScaleBurst( Float32 count, Float32 scale )
{
    const Float32 least = count < 1.0f ? count : 1.0f;
    return count * scale > least ? count * scale : least;
}

CORE::CString
Vector( const Float32 v[ 3 ] )
{
    return CParticleScriptWriter::FormatNumber( v[ 0 ] ) + " " + CParticleScriptWriter::FormatNumber( v[ 1 ] ) + " " + CParticleScriptWriter::FormatNumber( v[ 2 ] );
}

/** A colour for Ogre: the colour channels as the target shows them (sRGB encoded, particles blend in gamma space); a channel
 *  above 1 is folded into the alpha, then everything is clamped */
CORE::CString
Colour( const Float32 rgba[ 4 ] )
{
    Float32 c[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
        c[ i ] = rgba[ i ] < 0.0f ? 0.0f : rgba[ i ];
    FoldHdr( c );
    for ( UInt32 i=0; i<4; ++i )
        c[ i ] = c[ i ] > 1.0f ? 1.0f : c[ i ];
    return CParticleScriptWriter::FormatNumber( c[ 0 ] ) + " " + CParticleScriptWriter::FormatNumber( c[ 1 ] ) + " " +
           CParticleScriptWriter::FormatNumber( c[ 2 ] ) + " " + CParticleScriptWriter::FormatNumber( c[ 3 ] );
}

CORE::CString
Quote( const CORE::CString& text )
{
    return "\"" + text + "\"";
}

/** The extent of a box of 'sizes' along the axes 'axes' (unit vectors, the frame of the shape), measured along 'u' */
Float32
Extent( const Float32 axes[ 3 ][ 3 ], const Float32 sizes[ 3 ], const Float32 u[ 3 ] )
{
    return (Float32) ( fabs( Dot( u, axes[ 0 ] ) ) * sizes[ 0 ] + fabs( Dot( u, axes[ 1 ] ) ) * sizes[ 1 ] + fabs( Dot( u, axes[ 2 ] ) ) * sizes[ 2 ] );
}

bool
IsAxisAligned( const Float32 axes[ 3 ][ 3 ], const Float32 frame[ 3 ][ 3 ] )
{
    for ( UInt32 a=0; a<3; ++a )
    {
        bool aligned = false;
        for ( UInt32 f=0; f<3; ++f )
            aligned = aligned || fabs( fabs( Dot( axes[ a ], frame[ f ] ) ) - 1.0f ) < 1.0e-3f;
        if ( !aligned )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CParticleScriptWriter::CParticleScriptWriter( const ASSETCONVERTER::CAssetScene& scene      ,
                                              ASSETCONVERTER::CConversionReport& report     ,
                                              const CORE::CString& reportSource             ,
                                              TParticleScriptDialect dialect                )
    : m_scene( scene )
    , m_report( report )
    , m_reportSource( reportSource )
    , m_text()
    , m_subject()
    , m_count( 0 )
    , m_meshOutput( GUCEF_NULL )
    , m_colourAffector( false )
    , m_colourCurve( false )
    , m_dialect( dialect )
    , m_particleScale( 1.0f )
    , m_scale( 1.0f )
    , m_hdrScale( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::SetParticleScale( Float32 scale )
{GUCEF_TRACE;

    m_particleScale = scale < 0.0f ? 0.0f : ( scale > 1.0f ? 1.0f : scale );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CParticleScriptWriter::FormatNumber( Float32 value )
{GUCEF_TRACE;

    // whole numbers plainly (the round-trip form writes "2e+01"), others in the round-trip form
    const Float64 whole = floor( (Float64) value + 0.5 );
    if ( fabs( (Float64) value - whole ) < 1.0e-6 && fabs( whole ) < 1.0e9 )
        return CORE::Int64ToString( (Int64) whole );
    return ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
}

/*-------------------------------------------------------------------------*/

UInt32
CParticleScriptWriter::GetSystemCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CParticleScriptWriter::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CParticleScriptWriter::ColourText( const Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    if ( PARTICLESCRIPTDIALECT_OGRENEXT != m_dialect )
        return Colour( rgba );

    Float32 c[ 4 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        c[ i ] = Linear( rgba[ i ] );
        if ( m_hdrScale > 0.0f )
            c[ i ] /= m_hdrScale;
        c[ i ] = c[ i ] > 1.0f ? 1.0f : c[ i ];
    }
    c[ 3 ] = rgba[ 3 ] < 0.0f ? 0.0f : ( rgba[ 3 ] > 1.0f ? 1.0f : rgba[ 3 ] );
    return FormatNumber( c[ 0 ] ) + " " + FormatNumber( c[ 1 ] ) + " " + FormatNumber( c[ 2 ] ) + " " + FormatNumber( c[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
CParticleScriptWriter::GetSheetAnimation( const TSystem& system, Float32 speed, GUCEF::vector< CORE::CString >& lines, bool& extended )
{GUCEF_TRACE;

    const TSystem::STextureSheet& sheet = system.textureSheet;
    const UInt32 frames = sheet.singleRow ? sheet.tilesX : sheet.tilesX * sheet.tilesY;
    const bool randomRow = sheet.singleRow && sheet.rowIndex < 0 && sheet.tilesY > 1;
    const UInt32 first = sheet.singleRow && sheet.rowIndex > 0 ? ( (UInt32) sheet.rowIndex % sheet.tilesY ) * sheet.tilesX : 0;
    const bool byTime = sheet.fps > 0.0f;
    const bool still = !byTime && ( sheet.cycles <= 0.0f || sheet.frameOverTime.IsConstantOverTime() );
    const Float32 lastPart = 0.99999f;
    lines.clear();
    extended = false;

    // the range of the start, in passes over the frames
    Float32 low = sheet.startFrame.GetMinimum();
    Float32 high = sheet.startFrame.GetMaximum();
    if ( !sheet.startFrame.IsConstantOverTime() )
        Approximated( "the start frame over the time of the system is a random one in its range" );
    if ( still && sheet.cycles > 0.0f )
    {
        // a constant position in the cells is a start that stays; the end belongs to the last cell
        const Float32 frameLow = sheet.frameOverTime.GetMinimum();
        const Float32 frameHigh = sheet.frameOverTime.GetMaximum();
        low += ( frameLow > lastPart ? lastPart : frameLow ) * sheet.cycles;
        high += ( frameHigh > lastPart ? lastPart : frameHigh ) * sheet.cycles;
    }
    const bool randomStart = high - low > 1e-4f;
    const bool wholeRange = randomStart && fabs( low - (Float32) floor( low + 0.0001f ) ) < 0.001f && high - low >= 0.999f;

    if ( still && !randomStart && !randomRow )
    {
        // one cell for all of the particles
        const Float32 part = low - (Float32) floor( low );
        const UInt32 cell = first + ( (UInt32) ( part * (Float32) frames + 0.001f ) % frames );
        lines.push_back( "texcoord_start " + CORE::UInt32ToString( cell ) );
        lines.push_back( "texcoord_count 1" );
        lines.push_back( "duration 0" );
        return 0 != cell;
    }

    lines.push_back( "texcoord_start " + CORE::UInt32ToString( first ) );
    lines.push_back( "texcoord_count " + CORE::UInt32ToString( frames ) );
    Float32 duration = 0.0f;
    if ( still )
        duration = -1.0f;
    else
    if ( byTime )
        duration = (Float32) frames / sheet.fps / speed;
    else
    if ( 1.0f != sheet.cycles )
    {
        // the seconds of a pass hold for every particle when all of them live as long
        bool evenly = system.startLifetime.IsConstant() && system.startLifetime.GetAverage() > 0.0f;
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        for ( size_t s=0; s<times.size() && evenly; ++s )
            evenly = fabs( sheet.frameOverTime.Evaluate( times[ s ], 0.0f ) - times[ s ] ) < 0.01f && fabs( sheet.frameOverTime.Evaluate( times[ s ], 1.0f ) - times[ s ] ) < 0.01f;
        if ( evenly )
            duration = system.startLifetime.GetAverage() / speed / sheet.cycles;
    }
    lines.push_back( "duration " + FormatNumber( duration ) );
    if ( wholeRange )
        lines.push_back( "random_offset true" );
    else
    if ( 0.0f != low || randomStart )
    {
        lines.push_back( "start_phase " + FormatNumber( low ) + " " + FormatNumber( randomStart ? high : low ) );
        extended = true;
    }
    if ( randomRow )
    {
        lines.push_back( "random_row true" );
        extended = true;
    }
    // the affector of Ogre 1.x that keeps a random cell leaves out the first cell
    if ( still && 0 != first )
        extended = true;
    if ( 0.0f != duration )
        return true;

    if ( 1.0f != sheet.cycles )
    {
        lines.push_back( "cycles " + FormatNumber( sheet.cycles ) );
        extended = true;
    }
    const GUCEF::vector< Float32 > times = AgeGrid( 256 );
    GUCEF::vector< Float32 > values;
    Float32 distance = 0.0f;
    for ( size_t s=0; s<times.size(); ++s )
    {
        for ( UInt32 c=0; c<2; ++c )
        {
            Float32 value = sheet.frameOverTime.Evaluate( times[ s ], (Float32) c );
            value = value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
            values.push_back( value );
            distance = fabs( value - times[ s ] ) > distance ? (Float32) fabs( value - times[ s ] ) : distance;
        }
    }
    const Float32 tolerance = 0.25f / (Float32) frames;
    if ( distance > ( tolerance < 0.02f ? tolerance : 0.02f ) )
    {
        CORE::CString keys;
        const Float32 error = ReduceKeys( times, values, 2, tolerance, 64, keys );
        if ( error > 1.0f / (Float32) frames )
            Approximated( "the frames over the lifetime are played with a largest difference of " + FormatNumber( error * (Float32) frames ) + " frames" );
        lines.push_back( "frame_curve " + keys );
        extended = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::Line( UInt32 depth, const CORE::CString& text )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<depth; ++i )
        m_text += "    ";
    m_text += text;
    m_text += "\n";
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::Approximated( const CORE::CString& message )
{GUCEF_TRACE;

    m_report.AddApproximation( m_reportSource, m_subject, message );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::Skipped( const CORE::CString& message )
{GUCEF_TRACE;

    m_report.AddSkipped( m_reportSource, m_subject, message );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::SampleColour( const TSystem& system, Float32 time, Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    Float32 start[ 4 ];
    system.startColour.GetAverageAt( 0.0f, start );
    SampleLifeColour( system, time, rgba );
    for ( UInt32 i=0; i<4; ++i )
        rgba[ i ] *= start[ i ];
}

/*-------------------------------------------------------------------------*/

bool
CParticleScriptWriter::BuildColourStages( const TSystem& system, UInt32 maxStages, TColourStageVector& stages, Float32& maxError )
{GUCEF_TRACE;

    stages.clear();
    maxError = 0.0f;
    const bool overLifetime = ( system.colourOverLifetimeEnabled && !system.colourOverLifetime.IsConstantOverTime() ) ||
                              ( system.alphaOverLifetimeEnabled && !system.alphaOverLifetime.IsConstantOverTime() ) ||
                              ( system.emissionOverLifetimeEnabled && !system.emissionOverLifetime.IsConstantOverTime() );
    if ( !overLifetime )
        return false;

    // the candidates: the key times and an even grid; the colours clamped as Ogre stores them
    GUCEF::vector< Float32 > times;
    system.colourOverLifetime.GetKeyTimes( times );
    const UInt32 grid = 64;
    for ( UInt32 i=0; i<=grid; ++i )
        times.push_back( (Float32) i / (Float32) grid );
    std::sort( times.begin(), times.end() );
    times.erase( std::unique( times.begin(), times.end() ), times.end() );
    TColourStageVector samples( times.size() );
    for ( size_t s=0; s<times.size(); ++s )
    {
        Float32 colour[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        SampleColour( system, times[ s ], colour );
        samples[ s ].SetTime( times[ s ] );
        samples[ s ].SetClampedColour( colour );
    }

    // greedy: start with the ends, add the sample with the largest error until the stages are used
    GUCEF::vector< size_t > chosen;
    chosen.push_back( 0 );
    chosen.push_back( samples.size() - 1 );
    while ( true )
    {
        Float32 worst = 0.0f;
        size_t worstIndex = 0;
        for ( size_t s=0; s<samples.size(); ++s )
        {
            size_t a = 0;
            while ( a+1 < chosen.size() && samples[ chosen[ a+1 ] ].GetTime() <= samples[ s ].GetTime() )
                ++a;
            const size_t b = a+1 < chosen.size() ? a+1 : a;
            const Float32 t0 = samples[ chosen[ a ] ].GetTime();
            const Float32 t1 = samples[ chosen[ b ] ].GetTime();
            const Float32 f = t1 > t0 ? ( samples[ s ].GetTime() - t0 ) / ( t1 - t0 ) : 0.0f;
            for ( UInt32 i=0; i<4; ++i )
            {
                const Float32 interpolated = samples[ chosen[ a ] ].GetColour()[ i ] + ( samples[ chosen[ b ] ].GetColour()[ i ] - samples[ chosen[ a ] ].GetColour()[ i ] ) * f;
                const Float32 error = (Float32) fabs( interpolated - samples[ s ].GetColour()[ i ] );
                if ( error > worst )
                {
                    worst = error;
                    worstIndex = s;
                }
            }
        }
        maxError = worst;
        if ( worst <= 1.0f / 255.0f || chosen.size() >= maxStages )
            break;
        chosen.push_back( worstIndex );
        std::sort( chosen.begin(), chosen.end() );
    }
    for ( size_t c=0; c<chosen.size(); ++c )
        stages.push_back( samples[ chosen[ c ] ] );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CParticleScriptWriter::GetMeshReferenceSize( const ASSETCONVERTER::CAssetScene& scene, const TSystem& system )
{GUCEF_TRACE;

    const TSystem::SMeshParticles& settings = system.meshParticles;
    Float32 farthest = 0.0f;
    for ( size_t e=0; e<settings.meshes.size(); ++e )
    {
        const TSystem::SMeshEntry& entry = settings.meshes[ e ];
        if ( entry.mesh < 0 || (size_t) entry.mesh >= scene.m_meshes.size() )
            continue;
        // the vertices: Qe * ( scale * v ) + pivot
        const Float32 x = entry.rotation[ 0 ], y = entry.rotation[ 1 ], z = entry.rotation[ 2 ], w = entry.rotation[ 3 ];
        Float32 length = (Float32) sqrt( x*x + y*y + z*z + w*w );
        length = length > 0.0f ? length : 1.0f;
        const Float32 qx = x / length, qy = y / length, qz = z / length, qw = w / length;
        const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ (size_t) entry.mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh::TFloatVector& positions = mesh.subMeshes[ s ].m_positions;
            for ( size_t p=0; p+2<positions.size(); p+=3 )
            {
                const Float32 vx = positions[ p ] * entry.scale[ 0 ], vy = positions[ p+1 ] * entry.scale[ 1 ], vz = positions[ p+2 ] * entry.scale[ 2 ];
                // v + 2 q.w ( q.xyz x v ) + 2 q.xyz x ( q.xyz x v )
                const Float32 tx = 2.0f * ( qy * vz - qz * vy );
                const Float32 ty = 2.0f * ( qz * vx - qx * vz );
                const Float32 tz = 2.0f * ( qx * vy - qy * vx );
                const Float32 rx = vx + qw * tx + ( qy * tz - qz * ty ) + entry.pivot[ 0 ];
                const Float32 ry = vy + qw * ty + ( qz * tx - qx * tz ) + entry.pivot[ 1 ];
                const Float32 rz = vz + qw * tz + ( qx * ty - qy * tx ) + entry.pivot[ 2 ];
                const Float32 distance = (Float32) sqrt( rx*rx + ry*ry + rz*rz );
                farthest = distance > farthest ? distance : farthest;
            }
        }
    }
    Float32 largestScale = 0.0f;
    for ( UInt32 a=0; a<3; ++a )
    {
        largestScale = (Float32) fabs( settings.scaleMin[ a ] ) > largestScale ? (Float32) fabs( settings.scaleMin[ a ] ) : largestScale;
        largestScale = (Float32) fabs( settings.scaleMax[ a ] ) > largestScale ? (Float32) fabs( settings.scaleMax[ a ] ) : largestScale;
    }
    const Float32 size = 2.0f * farthest * largestScale;
    return size > 0.0f ? size : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteMeshRenderer( const TSystem& system, Float32 speed )
{GUCEF_TRACE;

    const TSystem::SMeshParticles& settings = system.meshParticles;
    Line( 1, "renderer gucef_mesh" );
    Line( 1, "reference_size " + FormatNumber( GetMeshReferenceSize( m_scene, system ) ) );
    for ( size_t e=0; e<settings.meshes.size(); ++e )
    {
        const TSystem::SMeshEntry& entry = settings.meshes[ e ];
        if ( GUCEF_NULL == m_meshOutput || e >= m_meshOutput->size() || !(*m_meshOutput)[ e ].HasMeshFile() )
        {
            Skipped( "mesh " + CORE::Int32ToString( entry.mesh ) + " of the mesh particles is not cooked: its entry is left out" );
            continue;
        }
        CORE::CString text = "mesh " + (*m_meshOutput)[ e ].GetMeshFile() + " " + FormatNumber( entry.weight ) +
            " scale " + FormatNumber( entry.scale[ 0 ] ) + " " + FormatNumber( entry.scale[ 1 ] ) + " " + FormatNumber( entry.scale[ 2 ] ) +
            " rotation " + FormatNumber( entry.rotation[ 3 ] ) + " " + FormatNumber( entry.rotation[ 0 ] ) + " " + FormatNumber( entry.rotation[ 1 ] ) + " " + FormatNumber( entry.rotation[ 2 ] ) +
            " pivot " + FormatNumber( entry.pivot[ 0 ] ) + " " + FormatNumber( entry.pivot[ 1 ] ) + " " + FormatNumber( entry.pivot[ 2 ] );
        const CORE::CString::StringVector& materials = (*m_meshOutput)[ e ].GetMaterials();
        if ( !materials.empty() )
        {
            text += " materials";
            for ( size_t m=0; m<materials.size(); ++m )
                text += " " + ( materials[ m ].IsNULLOrEmpty() ? CORE::CString( "-" ) : materials[ m ] );
        }
        Line( 1, text );
    }

    static const char* const facings[] = { "default", "velocity", "camera_position", "camera_plane" };
    Line( 1, CORE::CString( "facing " ) + facings[ settings.facing < ASSETCONVERTER::PARTICLEMESHFACING_COUNT ? settings.facing : ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT ] );
    Line( 1, "facing_axis " + FormatNumber( settings.facingAxis[ 0 ] ) + " " + FormatNumber( settings.facingAxis[ 1 ] ) + " " + FormatNumber( settings.facingAxis[ 2 ] ) );
    Line( 1, "up_axis " + FormatNumber( settings.upAxis[ 0 ] ) + " " + FormatNumber( settings.upAxis[ 1 ] ) + " " + FormatNumber( settings.upAxis[ 2 ] ) );
    if ( settings.lockedAxisEnabled )
        Line( 1, "locked_axis " + FormatNumber( settings.lockedAxis[ 0 ] ) + " " + FormatNumber( settings.lockedAxis[ 1 ] ) + " " + FormatNumber( settings.lockedAxis[ 2 ] ) +
                 ( ASSETCONVERTER::PARTICLESPACE_WORLD == settings.lockedAxisSpace ? " world" : " local" ) );
    Line( 1, "scale_min " + FormatNumber( settings.scaleMin[ 0 ] ) + " " + FormatNumber( settings.scaleMin[ 1 ] ) + " " + FormatNumber( settings.scaleMin[ 2 ] ) );
    Line( 1, "scale_max " + FormatNumber( settings.scaleMax[ 0 ] ) + " " + FormatNumber( settings.scaleMax[ 1 ] ) + " " + FormatNumber( settings.scaleMax[ 2 ] ) );
    Line( 1, CORE::CString( "scale_uniform " ) + ( settings.scaleUniform ? "true" : "false" ) );

    // the rotation about the three axes: a start rotation range and a rotation rate range, in degrees and degrees per second of the play speed
    // without the 3D flags the single curve turns about Z only
    const ASSETCONVERTER::CAssetParticleCurve* startCurves[ 3 ] = { &system.startRotationX, &system.startRotationY, &system.startRotation };
    const ASSETCONVERTER::CAssetParticleCurve* rateCurves[ 3 ] = { &system.angularVelocityX, &system.angularVelocityY, &system.angularVelocity };
    Float32 startMin[ 3 ] = { 0, 0, 0 }, startMax[ 3 ] = { 0, 0, 0 }, rateMin[ 3 ] = { 0, 0, 0 }, rateMax[ 3 ] = { 0, 0, 0 };
    for ( UInt32 a=0; a<3; ++a )
    {
        if ( a == 2 || system.startRotation3D )
        {
            startMin[ a ] = startCurves[ a ]->GetMinimum();
            startMax[ a ] = startCurves[ a ]->GetMaximum();
        }
        if ( a < 2 && !system.angularVelocity3D )
            continue;
        if ( rateCurves[ a ]->IsConstantOverTime() )
        {
            rateMin[ a ] = rateCurves[ a ]->GetMinimum() * speed;
            rateMax[ a ] = rateCurves[ a ]->GetMaximum() * speed;
        }
        else
        {
            rateMin[ a ] = rateMax[ a ] = rateCurves[ a ]->GetAverage() * speed;
            Approximated( "the rotation rate of the mesh particles varies over the lifetime: the particles turn at its mean" );
        }
    }
    Line( 1, "start_rotation_min " + FormatNumber( startMin[ 0 ] ) + " " + FormatNumber( startMin[ 1 ] ) + " " + FormatNumber( startMin[ 2 ] ) );
    Line( 1, "start_rotation_max " + FormatNumber( startMax[ 0 ] ) + " " + FormatNumber( startMax[ 1 ] ) + " " + FormatNumber( startMax[ 2 ] ) );
    Line( 1, "rotation_rate_min " + FormatNumber( rateMin[ 0 ] ) + " " + FormatNumber( rateMin[ 1 ] ) + " " + FormatNumber( rateMin[ 2 ] ) );
    Line( 1, "rotation_rate_max " + FormatNumber( rateMax[ 0 ] ) + " " + FormatNumber( rateMax[ 1 ] ) + " " + FormatNumber( rateMax[ 2 ] ) );
    static const char* const orders[] = { "xyz", "xzy", "yxz", "yzx", "zxy", "zyx" };
    Line( 1, CORE::CString( "rotation_order " ) + orders[ system.rotationOrder < ASSETCONVERTER::PARTICLEEULER_COUNT ? system.rotationOrder : ASSETCONVERTER::PARTICLEEULER_ZXY ] );

    // the sprite sheet of the texture of the meshes; the frames of a sheet without blending come from the texture animator affector, or from the renderer itself with OgreNext
    const TSystem::STextureSheet& sheet = system.textureSheet;
    if ( sheet.enabled && sheet.tilesX * sheet.tilesY > 1 )
    {
        Line( 1, "sub_uv " + CORE::UInt32ToString( sheet.tilesX ) + " " + CORE::UInt32ToString( sheet.tilesY ) + ( settings.subUvBlend ? " blend" : "" ) );
        if ( settings.subUvBlend )
        {
            const UInt32 frames = sheet.singleRow ? sheet.tilesX : sheet.tilesX * sheet.tilesY;
            const UInt32 first = sheet.singleRow && sheet.rowIndex >= 0 ? (UInt32) sheet.rowIndex * sheet.tilesX : 0;
            const Float32 life = system.startLifetime.GetAverage();
            Float32 perLife = (Float32) frames * sheet.cycles;
            if ( sheet.fps > 0.0f )
                perLife = sheet.fps * life;
            if ( !system.startLifetime.IsConstant() )
                Approximated( "the lifetime of the mesh particles varies: the blended sprite sheet frames run over the mean lifetime" );
            Line( 1, "sub_uv_frames_per_life " + FormatNumber( perLife ) );
            Line( 1, "sub_uv_start " + CORE::UInt32ToString( first ) );
            Line( 1, "sub_uv_frame_count " + CORE::UInt32ToString( frames ) );
            if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect )
                Approximated( "the mesh particles show the nearest frame of the sprite sheet: the frames are not blended" );
        }
        else
        if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect )
        {
            GUCEF::vector< CORE::CString > lines;
            bool extended = false;
            GetSheetAnimation( system, speed, lines, extended );
            for ( size_t i=0; i<lines.size(); ++i )
                Line( 1, lines[ i ] );
        }
    }
    else
    if ( settings.subUvBlend )
        Approximated( "the mesh particles blend sprite sheet frames but the texture has no sheet: nothing to blend" );

    switch ( system.renderer.sortMode )
    {
        case ASSETCONVERTER::PARTICLESORT_DISTANCE: Line( 1, "sort view_depth" ); break;
        case ASSETCONVERTER::PARTICLESORT_OLDESTFIRST: Line( 1, "sort age_descending" ); break;
        case ASSETCONVERTER::PARTICLESORT_YOUNGESTFIRST: Line( 1, "sort age_ascending" ); break;
        default: break;
    }
    if ( settings.maxCameraDistance > 0.0f )
        Line( 1, "max_camera_distance " + FormatNumber( settings.maxCameraDistance ) );
    if ( settings.minCameraDistance > 0.0f )
        Line( 1, "min_camera_distance " + FormatNumber( settings.minCameraDistance ) );
    if ( settings.lodLevel > 0 )
        Line( 1, "lod_level " + CORE::UInt32ToString( settings.lodLevel ) );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteRenderer( const TSystem& system, Float32 speed, Float32& width, Float32& height )
{GUCEF_TRACE;

    const TSystem::SRenderer& renderer = system.renderer;

    // the size: the quad times the mean start size times the intercept of the size curve's line; the curve of the
    // GUCEF affector holds the whole size over the lifetime as factors of the quad times the mean start size
    const Float32 meanSize = system.startSize.GetAverage();
    Float32 factor = 1.0f;
    if ( system.sizeOverLifetimeEnabled && !UsesSizeCurve( system, m_dialect ) )
    {
        Float32 intercept = 1.0f, slope = 0.0f, error = 0.0f;
        system.sizeOverLifetime.GetLinearFit( intercept, slope, error );
        const Float32 peak = system.sizeOverLifetime.GetMaximum();
        factor = intercept > 0.05f * peak ? intercept : 0.05f * peak;
    }
    width = renderer.quadSize[ 0 ] * meanSize * factor;
    height = renderer.quadSize[ 1 ] * meanSize * factor;

    CORE::CString type = "point";
    bool rotation = !system.startRotation.IsZero() || !system.angularVelocity.IsZero();
    switch ( renderer.mode )
    {
        case ASSETCONVERTER::PARTICLERENDER_STRETCHED:
        {
            type = "oriented_self";
            const Float32 speedPart = renderer.velocityScale * system.startSpeed.GetAverage() * speed;
            height = renderer.quadSize[ 1 ] * meanSize * factor * renderer.lengthScale + speedPart;
            if ( 0.0f != renderer.velocityScale )
                Approximated( "the stretch by the speed uses the mean start speed (Ogre's billboards do not stretch with the speed)" );
            rotation = false;
            break;
        }
        case ASSETCONVERTER::PARTICLERENDER_VERTICAL: type = "oriented_common"; break;
        case ASSETCONVERTER::PARTICLERENDER_HORIZONTAL: type = "perpendicular_common"; break;
        case ASSETCONVERTER::PARTICLERENDER_ALIGNED: type = "perpendicular_common"; break;
        case ASSETCONVERTER::PARTICLERENDER_MESH:
        {
            // the size of the particle in the renderer: the reference size of the meshes times the mean size and the size factor
            width = height = GetMeshReferenceSize( m_scene, system ) * meanSize * factor;
            rotation = false;
            break;
        }
        default:
            if ( ASSETCONVERTER::PARTICLEALIGNMENT_VELOCITY == renderer.alignment )
            {
                type = "oriented_self";
                rotation = false;
            }
            break;
    }

    if ( ASSETCONVERTER::PARTICLERENDER_NONE == renderer.mode && system.trails.enabled )
    {
        // only the trails of the particles are drawn, with the renderer of the GUCEF plugin; the curves along the trail
        // are sampled at even steps
        const UInt32 samples = 8;
        CORE::CString widthKeys;
        CORE::CString colourKeys;
        for ( UInt32 i=0; i<samples; ++i )
        {
            const Float32 t = (Float32) i / (Float32) ( samples - 1 );
            Float32 rgba[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            system.trails.colourOverTrail.Evaluate( t, 0.5f, rgba );
            if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect )
            {
                // linear light; a trail that takes the colour of its particle has the division by the HDR scale in that colour
                for ( UInt32 c=0; c<3; ++c )
                {
                    rgba[ c ] = Linear( rgba[ c ] );
                    if ( !system.trails.inheritColour && m_hdrScale > 0.0f )
                        rgba[ c ] /= m_hdrScale;
                }
            }
            widthKeys += CORE::CString( i > 0 ? " " : "" ) + FormatNumber( t ) + " " + FormatNumber( system.trails.widthOverTrail.Evaluate( t, 0.5f ) );
            colourKeys += CORE::CString( i > 0 ? " " : "" ) + FormatNumber( t ) + " " + FormatNumber( rgba[ 0 ] ) + " " + FormatNumber( rgba[ 1 ] ) + " " +
                          FormatNumber( rgba[ 2 ] ) + " " + FormatNumber( rgba[ 3 ] );
        }
        Line( 1, "renderer gucef_trail" );
        Line( 1, "trail_lifetime " + FormatNumber( system.trails.lifetime.GetAverage() ) );
        Line( 1, "min_vertex_distance " + FormatNumber( system.trails.minVertexDistance ) );
        Line( 1, "width_keys " + widthKeys );
        Line( 1, "colour_keys " + colourKeys );
        Line( 1, CORE::CString( "inherit_colour " ) + ( system.trails.inheritColour ? "true" : "false" ) );
        if ( !system.trails.lifetime.IsConstant() )
            Approximated( "the lifetime of the trails varies: the trails keep their positions for its average" );
        return;
    }
    if ( ASSETCONVERTER::PARTICLERENDER_RIBBON == renderer.mode )
    {
        // one strip through the particles, youngest first, with the renderer of the GUCEF plugin
        Line( 1, "renderer gucef_ribbon" );
        Line( 1, "uv_mode age" );
        if ( system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1 )
            Approximated( "the sprite sheet of a ribbon is drawn whole along the ribbon" );
        if ( rotation )
            Approximated( "the rotation of the particles does not turn a ribbon" );
        return;
    }
    if ( ASSETCONVERTER::PARTICLERENDER_MESH == renderer.mode )
    {
        WriteMeshRenderer( system, speed );
        return;
    }
    const bool hasSheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
    const bool sheetRenderer = hasSheet && PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect;
    Line( 1, sheetRenderer ? "renderer gucef_sprite_sheet" : "renderer billboard" );
    Line( 1, "billboard_type " + type );
    if ( ASSETCONVERTER::PARTICLERENDER_VERTICAL == renderer.mode )
        Line( 1, "common_direction 0 1 0" );
    if ( ASSETCONVERTER::PARTICLERENDER_HORIZONTAL == renderer.mode )
    {
        Line( 1, "common_direction 0 1 0" );
        Line( 1, "common_up_vector 0 0 1" );
    }
    if ( ASSETCONVERTER::PARTICLERENDER_ALIGNED == renderer.mode )
    {
        Line( 1, "common_direction 0 0 1" );
        Line( 1, "common_up_vector 0 1 0" );
    }
    if ( ASSETCONVERTER::PARTICLEALIGNMENT_FACING == renderer.alignment && "point" == type )
        Line( 1, "accurate_facing on" );
    if ( rotation )
    {
        if ( "point" == type )
            Line( 1, "billboard_rotation_type vertex" );
        else
            Approximated( "the rotation of the particles is not applied to " + type + " billboards" );
    }

    // the origin: the particle's position on the quad; the pivot is the offset of the quad's centre in its sizes
    const Float32 px = renderer.pivot[ 0 ];
    const Float32 py = renderer.pivot[ 1 ];
    if ( 0.0f != px || 0.0f != py )
    {
        const CORE::CString vertical = py >= 0.25f ? "bottom" : ( py <= -0.25f ? "top" : "center" );
        const CORE::CString horizontal = px >= 0.25f ? "left" : ( px <= -0.25f ? "right" : "center" );
        CORE::CString origin = "center";
        if ( "center" != vertical && "center" != horizontal )
            origin = vertical + "_" + horizontal;
        else if ( "center" != vertical )
            origin = vertical + "_center";
        else if ( "center" != horizontal )
            origin = "center_" + horizontal;
        if ( "center" != origin )
            Line( 1, "billboard_origin " + origin );
        const bool exact = ( 0.0f == px || 0.5f == (Float32) fabs( px ) ) && ( 0.0f == py || 0.5f == (Float32) fabs( py ) );
        if ( !exact )
            Approximated( "the pivot (" + FormatNumber( px ) + ", " + FormatNumber( py ) + ") of the quad is written as the billboard origin " + origin );
    }
    if ( 0.0f != renderer.pivot[ 2 ] )
        Approximated( "the pivot offset towards the camera is not carried" );

    if ( !hasSheet )
        return;
    if ( !sheetRenderer )
    {
        Line( 1, "texture_sheet_size " + CORE::UInt32ToString( system.textureSheet.tilesY ) + " " + CORE::UInt32ToString( system.textureSheet.tilesX ) );
        return;
    }
    GUCEF::vector< CORE::CString > lines;
    bool extended = false;
    GetSheetAnimation( system, speed, lines, extended );
    Line( 1, "stacks " + CORE::UInt32ToString( system.textureSheet.tilesY ) );
    Line( 1, "slices " + CORE::UInt32ToString( system.textureSheet.tilesX ) );
    for ( size_t i=0; i<lines.size(); ++i )
        Line( 1, lines[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteEmitterBody( const TSystem& system, Float32 speed, bool withColour )
{GUCEF_TRACE;

    const TSystem::SShape& shape = system.shape;

    // the frame of the shape
    Float32 axes[ 3 ][ 3 ];
    const Float32 unit[ 3 ][ 3 ] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    for ( UInt32 a=0; a<3; ++a )
        Rotate( shape.rotation, unit[ a ], axes[ a ] );
    Float32 axis[ 3 ] = { axes[ 1 ][ 0 ], axes[ 1 ][ 1 ], axes[ 1 ][ 2 ] };

    // the emission direction, with a constant velocity over the lifetime added to the start velocity
    Float32 direction[ 3 ] = { shape.direction[ 0 ], shape.direction[ 1 ], shape.direction[ 2 ] };
    bool outward = ASSETCONVERTER::PARTICLEDIRECTION_OUTWARD == shape.directionMode;
    Float32 angle = shape.spreadAngle;
    if ( outward )
    {
        for ( UInt32 i=0; i<3; ++i )
            direction[ i ] = axis[ i ];
        angle = ( ASSETCONVERTER::PARTICLESHAPE_CONE == shape.type ) ? shape.angle : 0.0f;
        if ( ASSETCONVERTER::PARTICLESHAPE_CONE == shape.type )
            Approximated( "the cone emits within its angle at random, not away from its apex" );
    }
    Float32 speedMin = system.startSpeed.GetMinimum() * speed;
    Float32 speedMax = system.startSpeed.GetMaximum() * speed;
    if ( system.velocity.enabled )
    {
        Float32 added[ 3 ];
        system.velocity.GetAverage( added );
        if ( !system.velocity.IsConstant() )
            Approximated( "a varying velocity over the lifetime is its mean, added to the start velocity" );
        if ( system.velocity.space != system.simulationSpace )
            Approximated( "the velocity over the lifetime in another space than the simulation is added in the simulation space" );
        const Float32 addedSpeed = Length( added ) * speed;
        if ( addedSpeed > 0.0f )
        {
            if ( speedMax <= 0.0f && !outward )
            {
                // without a start speed the added velocity is the motion: exact
                for ( UInt32 i=0; i<3; ++i )
                    direction[ i ] = added[ i ];
                speedMin = speedMax = addedSpeed;
            }
            else
            {
                const Float32 meanSpeed = 0.5f * ( speedMin + speedMax );
                Float32 sum[ 3 ];
                for ( UInt32 i=0; i<3; ++i )
                    sum[ i ] = direction[ i ] * meanSpeed + added[ i ] * speed;
                const Float32 total = Length( sum );
                if ( total > 0.0f )
                {
                    for ( UInt32 i=0; i<3; ++i )
                        direction[ i ] = sum[ i ];
                    const Float32 scale = meanSpeed > 0.0f ? total / meanSpeed : 1.0f;
                    speedMin = meanSpeed > 0.0f ? speedMin * scale : total;
                    speedMax = meanSpeed > 0.0f ? speedMax * scale : total;
                }
                outward = false;
                Approximated( "the velocity over the lifetime is added to the start velocity of the mean particle" );
            }
        }
    }
    if ( system.speedModifier.GetMinimum() != 1.0f || system.speedModifier.GetMaximum() != 1.0f )
        Approximated( "the speed modifier over the lifetime is not applied" );
    Normalise( direction );
    if ( Length( direction ) <= 0.0f )
    {
        direction[ 0 ] = 0.0f; direction[ 1 ] = 1.0f; direction[ 2 ] = 0.0f;
    }
    if ( shape.randomDirectionAmount > 0.0f )
    {
        angle = angle + ( 180.0f - angle ) * shape.randomDirectionAmount;
        Approximated( "the random direction amount widens the spread of the emission" );
    }
    angle = angle > 180.0f ? 180.0f : ( angle < 0.0f ? 0.0f : angle );

    // Ogre's area emitters span 'up x direction', 'up' and 'direction': up is the world axis least along the direction
    Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
    {
        Float32 best = 2.0f;
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float32 along = (Float32) fabs( direction[ a ] );
            if ( along < best )
            {
                best = along;
                up[ 0 ] = up[ 1 ] = up[ 2 ] = 0.0f;
                up[ a ] = 1.0f;
            }
        }
        const Float32 d = Dot( up, direction );
        for ( UInt32 i=0; i<3; ++i )
            up[ i ] -= d * direction[ i ];
        Normalise( up );
    }
    Float32 left[ 3 ];
    Cross( up, direction, left );
    const Float32 frame[ 3 ][ 3 ] = { { left[ 0 ], left[ 1 ], left[ 2 ] }, { up[ 0 ], up[ 1 ], up[ 2 ] }, { direction[ 0 ], direction[ 1 ], direction[ 2 ] } };

    // the sizes of the shape in its own frame
    Float32 sizes[ 3 ] = { 0.0f, 0.0f, 0.0f };
    CORE::CString type = "Point";
    Float32 inner = 0.0f;
    switch ( shape.type )
    {
        case ASSETCONVERTER::PARTICLESHAPE_BOX:
        case ASSETCONVERTER::PARTICLESHAPE_EDGE:
        case ASSETCONVERTER::PARTICLESHAPE_MESH:
        case ASSETCONVERTER::PARTICLESHAPE_POINTS:
            type = "Box";
            for ( UInt32 i=0; i<3; ++i )
                sizes[ i ] = shape.boxSize[ i ] * shape.scale[ i ];
            if ( ASSETCONVERTER::PARTICLESHAPE_MESH == shape.type || ASSETCONVERTER::PARTICLESHAPE_POINTS == shape.type )
                Approximated( "the emission from a mesh or a set of points is the emission from its box" );
            break;
        case ASSETCONVERTER::PARTICLESHAPE_SPHERE:
        case ASSETCONVERTER::PARTICLESHAPE_HEMISPHERE:
            for ( UInt32 i=0; i<3; ++i )
                sizes[ i ] = 2.0f * shape.radius * shape.scale[ i ];
            if ( ASSETCONVERTER::PARTICLESHAPE_HEMISPHERE == shape.type )
                Approximated( "the hemisphere emits from the whole sphere" );
            inner = 1.0f - shape.radiusThickness;
            type = inner > 0.0f ? "HollowEllipsoid" : "Ellipsoid";
            break;
        case ASSETCONVERTER::PARTICLESHAPE_CONE:
        case ASSETCONVERTER::PARTICLESHAPE_CIRCLE:
            sizes[ 0 ] = 2.0f * shape.radius * shape.scale[ 0 ];
            sizes[ 2 ] = 2.0f * shape.radius * shape.scale[ 2 ];
            inner = 1.0f - shape.radiusThickness;
            type = inner > 0.0f ? "HollowEllipsoid" : "Ellipsoid";
            break;
        case ASSETCONVERTER::PARTICLESHAPE_RING:
        {
            // the outer and inner radius of a ring (Godot: radius and inner radius; Unity: the torus around the radius)
            Float32 outer = shape.radius;
            Float32 innerRadius = shape.ringInnerRadius;
            Float32 height = shape.ringHeight;
            if ( shape.ringRadius > 0.0f )
            {
                outer = shape.radius + shape.ringRadius;
                innerRadius = shape.radius - shape.ringRadius;
                height = 2.0f * shape.ringRadius;
            }
            sizes[ 0 ] = 2.0f * outer * shape.scale[ 0 ];
            sizes[ 1 ] = height * shape.scale[ 1 ];
            sizes[ 2 ] = 2.0f * outer * shape.scale[ 2 ];
            inner = outer > 0.0f && innerRadius > 0.0f ? innerRadius / outer : 0.0f;
            type = inner > 0.0f ? "HollowEllipsoid" : "Ellipsoid";
            Approximated( "the ring emits from a flat hollow ellipsoid (Ogre's ring emitter turns with the emission direction)" );
            break;
        }
        default:
            break;
    }
    if ( sizes[ 0 ] < 1.0e-4f && sizes[ 1 ] < 1.0e-4f && sizes[ 2 ] < 1.0e-4f )
        type = "Point";
    if ( shape.arc < 359.9f && ( ASSETCONVERTER::PARTICLESHAPE_CONE == shape.type || ASSETCONVERTER::PARTICLESHAPE_CIRCLE == shape.type || ASSETCONVERTER::PARTICLESHAPE_RING == shape.type ) )
        Approximated( "the arc of " + FormatNumber( shape.arc ) + " degrees of the shape is a full circle" );

    Line( 1, "emitter " + type );
    Line( 1, "{" );
    Line( 2, "direction " + Vector( direction ) );
    Line( 2, "up " + Vector( up ) );
    if ( "Point" != type )
    {
        if ( !IsAxisAligned( axes, frame ) && ( sizes[ 0 ] != sizes[ 1 ] || sizes[ 1 ] != sizes[ 2 ] ) )
            Approximated( "the shape is turned against the frame of the emitter: its sizes are its extents along that frame" );
        Line( 2, "width " + FormatNumber( Extent( axes, sizes, left ) ) );
        Line( 2, "height " + FormatNumber( Extent( axes, sizes, up ) ) );
        Line( 2, "depth " + FormatNumber( Extent( axes, sizes, direction ) ) );
        if ( "HollowEllipsoid" == type )
        {
            // Ogre asserts an inner size strictly between 0 and 1: a surface is 0.999 of the size
            inner = inner < 0.001f ? 0.001f : ( inner > 0.999f ? 0.999f : inner );
            Line( 2, "inner_width " + FormatNumber( inner ) );
            Line( 2, "inner_height " + FormatNumber( inner ) );
            Line( 2, "inner_depth " + FormatNumber( inner ) );
        }
    }
    Line( 2, "position " + Vector( shape.position ) );
    if ( outward && ASSETCONVERTER::PARTICLESHAPE_CONE != shape.type && "Point" != type )
        Line( 2, "direction_position_reference " + Vector( shape.position ) + " 1" );
    else if ( outward && "Point" == type && ASSETCONVERTER::PARTICLESHAPE_CONE != shape.type )
        angle = 180.0f;     // outward from a point: every direction
    Line( 2, "angle " + FormatNumber( angle ) );
    Line( 2, "velocity_min " + FormatNumber( speedMin < speedMax ? speedMin : speedMax ) );
    Line( 2, "velocity_max " + FormatNumber( speedMin < speedMax ? speedMax : speedMin ) );
    Line( 2, "time_to_live_min " + FormatNumber( system.startLifetime.GetMinimum() / speed ) );
    Line( 2, "time_to_live_max " + FormatNumber( system.startLifetime.GetMaximum() / speed ) );
    if ( withColour )
    {
        Float32 low[ 4 ], high[ 4 ];
        if ( GetStartColourRange( system, low, high ) )
            Approximated( "a start colour picked from a gradient is random between the gradient's ends" );
        for ( UInt32 i=0; i<4; ++i )
        {
            low[ i ] *= system.renderer.tint[ i ];
            high[ i ] *= system.renderer.tint[ i ];
        }
        Line( 2, "colour_range_start " + ColourText( low ) );
        Line( 2, "colour_range_end " + ColourText( high ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteEmitters( const TSystem& system, Float32 speed )
{GUCEF_TRACE;

    const bool withColour = !m_colourAffector && system.renderer.useParticleColour;
    const Float32 cycle = system.duration > 0.0f ? system.duration : 5.0f;
    if ( !system.startColour.IsConstantOverTime() )
        Approximated( "a start colour that varies over the cycle of the system is taken at its start" );
    if ( !system.startLifetime.IsConstantOverTime() || !system.startSpeed.IsConstantOverTime() || !system.startSize.IsConstantOverTime() )
        Approximated( "start values that vary over the cycle of the system are taken over the whole cycle" );

    // the rate
    Float32 rate = system.rateOverTime.GetAverage() * speed * m_scale;
    if ( !system.rateOverTime.IsConstant() )
        Approximated( "the emission rate that varies over the cycle is its mean" );
    const Float32 explosiveness = system.explosiveness;
    if ( rate > 0.0f && explosiveness < 0.999f )
    {
        WriteEmitterBody( system, speed, withColour );
        if ( explosiveness > 0.0f )
        {
            // the window (1 - e) of every cycle emits what the cycle emits
            Line( 2, "emission_rate " + FormatNumber( rate / ( 1.0f - explosiveness ) ) );
            Line( 2, "duration " + FormatNumber( ( 1.0f - explosiveness ) * cycle / speed ) );
            if ( system.looping )
                Line( 2, "repeat_delay " + FormatNumber( explosiveness * cycle / speed ) );
        }
        else
        {
            Line( 2, "emission_rate " + FormatNumber( rate ) );
            if ( !system.looping )
                Line( 2, "duration " + FormatNumber( cycle / speed ) );
        }
        Line( 1, "}" );
    }
    else
    if ( rate > 0.0f )
    {
        // everything at once
        WriteEmitterBody( system, speed, withColour );
        Line( 2, "emission_rate " + FormatNumber( ScaleBurst( system.rateOverTime.GetAverage() * cycle, m_scale ) ) );
        Line( 2, "duration " + FormatNumber( InstantBurstDuration ) );
        if ( system.looping )
            Line( 2, "repeat_delay " + FormatNumber( cycle / speed ) );
        Line( 1, "}" );
    }
    if ( system.emissionRandomness > 0.0f )
        Approximated( "the randomness of the emission times is not carried" );

    // the bursts: Ogre emits emission_rate particles at once for a negative duration, again after the repeat delay
    for ( size_t b=0; b<system.bursts.size(); ++b )
    {
        const TSystem::SBurst& burst = system.bursts[ b ];
        const Float32 count = burst.count.GetAverage() * burst.probability;
        if ( count <= 0.0f )
            continue;
        if ( !burst.count.IsConstant() || burst.probability < 1.0f )
            Approximated( "the count of burst " + CORE::UInt32ToString( (UInt32) b ) + " is its mean" );
        if ( burst.time > 0.0f )
            Approximated( "burst " + CORE::UInt32ToString( (UInt32) b ) + " at " + FormatNumber( burst.time ) + " s fires at the start of the cycle" );
        WriteEmitterBody( system, speed, withColour );
        Line( 2, "emission_rate " + FormatNumber( ScaleBurst( count, m_scale ) ) );
        Line( 2, "duration " + FormatNumber( InstantBurstDuration ) );
        Float32 repeat = 0.0f;
        if ( 0 == burst.cycles || burst.cycles > 1 )
        {
            repeat = burst.interval;
            if ( burst.cycles > 1 )
                Approximated( "burst " + CORE::UInt32ToString( (UInt32) b ) + " repeats for ever, not " + CORE::UInt32ToString( burst.cycles ) + " times" );
        }
        else
        if ( system.looping )
        {
            repeat = cycle;
        }
        if ( repeat > 0.0f )
            Line( 2, "repeat_delay " + FormatNumber( repeat / speed ) );
        Line( 1, "}" );
    }
    if ( !system.rateOverDistance.IsZero() )
        Skipped( "the emission over the distance the system moves has no counterpart in Ogre" );
    if ( !system.startDelay.IsZero() )
        Approximated( "the start delay is not in the script: it is recorded on the node (particleStartDelay)" );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteAffectors( const TSystem& system, Float32 speed, Float32 width )
{GUCEF_TRACE;

    // gravity and a constant force: one linear force in the simulation space
    Float32 force[ 3 ] = { system.gravity[ 0 ], system.gravity[ 1 ], system.gravity[ 2 ] };
    if ( system.force.enabled )
    {
        Float32 added[ 3 ];
        system.force.GetAverage( added );
        for ( UInt32 i=0; i<3; ++i )
            force[ i ] += added[ i ];
        if ( !system.force.IsConstant() )
            Approximated( "a varying force over the lifetime is its mean" );
        if ( system.force.space != system.simulationSpace )
            Approximated( "the force in another space than the simulation is applied in the simulation space" );
    }
    if ( Length( force ) > 0.0f )
    {
        if ( ASSETCONVERTER::PARTICLESPACE_LOCAL == system.simulationSpace && Length( system.gravity ) > 0.0f )
            Approximated( "the gravity of a system that simulates in its own space turns with the node" );
        Line( 1, "affector LinearForce" );
        Line( 1, "{" );
        const Float32 scaled[ 3 ] = { force[ 0 ] * speed * speed, force[ 1 ] * speed * speed, force[ 2 ] * speed * speed };
        Line( 2, "force_vector " + Vector( scaled ) );
        Line( 2, "force_application add" );
        Line( 1, "}" );
    }

    // the colour over the lifetime: the curve of the GUCEF affector when Ogre's six clamped stages fall short or
    // the start colour is random, otherwise Ogre's interpolator
    if ( m_colourCurve )
    {
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        GUCEF::vector< Float32 > values;
        for ( size_t s=0; s<times.size(); ++s )
        {
            Float32 rgba[ 4 ];
            SampleLifeColour( system, times[ s ], rgba );
            if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect )
                for ( UInt32 i=0; i<3; ++i )
                    rgba[ i ] = m_hdrScale > 0.0f ? Linear( rgba[ i ] ) / m_hdrScale : Linear( rgba[ i ] );
            values.insert( values.end(), rgba, rgba + 4 );
        }
        CORE::CString keys;
        ReduceKeys( times, values, 4, 1.0f / 255.0f, 32, keys );
        Float32 low[ 4 ], high[ 4 ];
        if ( GetStartColourRange( system, low, high ) )
            Approximated( "a start colour picked from a gradient is random between the gradient's ends" );
        Line( 1, "affector GucefColourCurve" );
        Line( 1, "{" );
        Line( 2, "keys " + keys );
        if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect )
            for ( UInt32 i=0; i<3; ++i )
            {
                low[ i ] = Linear( low[ i ] );
                high[ i ] = Linear( high[ i ] );
            }
        Line( 2, "random_min " + FormatNumber( low[ 0 ] ) + " " + FormatNumber( low[ 1 ] ) + " " + FormatNumber( low[ 2 ] ) + " " + FormatNumber( low[ 3 ] ) );
        Line( 2, "random_max " + FormatNumber( high[ 0 ] ) + " " + FormatNumber( high[ 1 ] ) + " " + FormatNumber( high[ 2 ] ) + " " + FormatNumber( high[ 3 ] ) );
        const Float32 hdrScale = PARTICLESCRIPTDIALECT_OGRE1 == m_dialect ? GetHdrScale( system ) : 0.0f;
        if ( hdrScale > 0.0f )
            Line( 2, "hdr_scale " + FormatNumber( hdrScale ) );
        Line( 1, "}" );
    }
    else
    if ( m_colourAffector )
    {
        TColourStageVector stages;
        Float32 error = 0.0f;
        BuildColourStages( system, 6, stages, error );
        if ( error > ColourTolerance )
            Approximated( "the colour over the lifetime is reduced to six stages (largest difference " + FormatNumber( error ) + ")" );
        Line( 1, "affector ColourInterpolator" );
        Line( 1, "{" );
        for ( UInt32 s=0; s<6; ++s )
        {
            const CParticleColourStage& stage = stages[ s < stages.size() ? s : stages.size() - 1 ];
            Line( 2, "time" + CORE::UInt32ToString( s ) + " " + FormatNumber( s < stages.size() ? stage.GetTime() : 1.0f ) );
            Line( 2, "colour" + CORE::UInt32ToString( s ) + " " + ColourText( stage.GetColour() ) );
        }
        Line( 1, "}" );
    }

    // the size: a random start size as the scale range, the size curve as the slope of its line
    const Float32 minSize = system.startSize.GetMinimum();
    const Float32 maxSize = system.startSize.GetMaximum();
    const Float32 meanSize = system.startSize.GetAverage();
    Float32 rate = 0.0f;
    const bool sizeCurve = UsesSizeCurve( system, m_dialect );
    if ( sizeCurve )
    {
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        GUCEF::vector< Float32 > values;
        for ( size_t s=0; s<times.size(); ++s )
        {
            values.push_back( system.sizeOverLifetimeEnabled ? system.sizeOverLifetime.GetAverageAt( times[ s ] ) : 1.0f );
            values.push_back( system.sizeOverLifetimeEnabled && system.sizeOverLifetimeSeparate ? system.sizeOverLifetimeY.GetAverageAt( times[ s ] ) : values.back() );
        }
        CORE::CString keys;
        const Float32 peak = system.sizeOverLifetimeEnabled ? (Float32) fabs( system.sizeOverLifetime.GetMaximum() ) : 1.0f;
        ReduceKeys( times, values, 2, 0.01f * ( peak > 0.0f ? peak : 1.0f ), 32, keys );
        Line( 1, "affector GucefSizeCurve" );
        Line( 1, "{" );
        Line( 2, "keys " + keys );
        if ( meanSize > 0.0f && minSize != maxSize )
            Line( 2, "scale_range " + FormatNumber( minSize / meanSize ) + " " + FormatNumber( maxSize / meanSize ) );
        Line( 1, "}" );
    }
    else
    if ( system.sizeOverLifetimeEnabled )
    {
        Float32 intercept = 1.0f, slope = 0.0f, error = 0.0f;
        system.sizeOverLifetime.GetLinearFit( intercept, slope, error );
        const Float32 meanLifetime = system.startLifetime.GetAverage() / speed;
        const Float32 base = system.renderer.quadSize[ 0 ] * meanSize;
        rate = meanLifetime > 0.0f ? slope * base / meanLifetime : 0.0f;
        const Float32 peak = (Float32) fabs( system.sizeOverLifetime.GetMaximum() );
        if ( error > 0.05f * ( peak > 0.0f ? peak : 1.0f ) )
            Approximated( "the size over the lifetime is the line through its curve (Ogre's scaler is linear; largest difference " + FormatNumber( error ) + ")" );
        if ( 0.0f != rate && system.renderer.quadSize[ 0 ] != system.renderer.quadSize[ 1 ] )
            Approximated( "the scaler adds the same amount to the width and the height of the quad" );
        if ( system.sizeOverLifetimeSeparate )
            Approximated( "the size over the lifetime per axis is the size of X" );
    }
    if ( system.startSize3D )
        Approximated( "the 3D start size is the size of X" );
    const bool range = meanSize > 0.0f && ( minSize != maxSize );
    if ( !sizeCurve && ( range || 0.0f != rate ) )
    {
        Line( 1, "affector Scaler" );
        Line( 1, "{" );
        Line( 2, "rate " + FormatNumber( rate ) );
        if ( range )
            Line( 2, "scale_range " + FormatNumber( minSize / meanSize ) + " " + FormatNumber( maxSize / meanSize ) );
        Line( 1, "}" );
    }
    (void) width;

    // the rotation
    if ( ASSETCONVERTER::PARTICLERENDER_MESH != system.renderer.mode && ( !system.startRotation.IsZero() || !system.angularVelocity.IsZero() ) )
    {
        if ( !system.angularVelocity.IsConstantOverTime() )
            Approximated( "the angular velocity over the lifetime is its mean" );
        if ( system.startRotation3D )
            Approximated( "the 3D start rotation is the rotation about the view axis" );
        Line( 1, "affector Rotator" );
        Line( 1, "{" );
        Line( 2, "rotation_range_start " + FormatNumber( system.startRotation.GetMinimum() ) );
        Line( 2, "rotation_range_end " + FormatNumber( system.startRotation.GetMaximum() ) );
        Line( 2, "rotation_speed_range_start " + FormatNumber( system.angularVelocity.GetMinimum() * speed ) );
        Line( 2, "rotation_speed_range_end " + FormatNumber( system.angularVelocity.GetMaximum() * speed ) );
        Line( 1, "}" );
    }

    // noise: white noise on the direction
    if ( system.noise.enabled && !system.noise.strength.IsZero() )
    {
        Approximated( "the noise is Ogre's direction randomiser (white noise, not a coherent field)" );
        Line( 1, "affector DirectionRandomiser" );
        Line( 1, "{" );
        Line( 2, "randomness " + FormatNumber( system.noise.strength.GetAverage() * speed ) );
        Line( 2, "scope 1" );
        Line( 2, "keep_velocity true" );
        Line( 1, "}" );
    }

    // drag, damping and the speed limit: the drag of the GUCEF affector, a curve over the age when the drag varies
    const Float32 meanStartSpeed = 0.5f * ( system.startSpeed.GetMinimum() + system.startSpeed.GetMaximum() ) * speed;
    Float32 dampingDrag = 0.0f;
    if ( !system.damping.IsZero() )
    {
        // a constant deceleration as the exponential drag that loses as much at the mean start speed
        if ( meanStartSpeed > 0.0f )
            dampingDrag = system.damping.GetAverage() * speed * speed / meanStartSpeed;
        Approximated( "the damping of the velocity is a drag that loses as much at the mean start speed" );
    }
    Float32 drag = system.drag.GetAverage() * speed + dampingDrag;
    CORE::CString dragKeys;
    if ( !system.drag.IsZero() && !system.drag.IsConstant() )
    {
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        GUCEF::vector< Float32 > values;
        Float32 peak = 0.0f;
        for ( size_t s=0; s<times.size(); ++s )
        {
            values.push_back( system.drag.GetAverageAt( times[ s ] ) * speed + dampingDrag );
            peak = (Float32) fabs( values.back() ) > peak ? (Float32) fabs( values.back() ) : peak;
        }
        const Float32 error = ReduceKeys( times, values, 1, 0.01f * ( peak > 0.0f ? peak : 1.0f ), 32, dragKeys );
        if ( error > 0.05f * ( peak > 0.0f ? peak : 1.0f ) )
            Approximated( "the drag over the lifetime is reduced to 32 keys (largest difference " + FormatNumber( error ) + ")" );
    }
    const Float32 speedLimit = system.limitSpeed ? system.speedLimit.GetAverage() * speed : 0.0f;
    if ( system.limitSpeed )
    {
        if ( !system.speedLimit.IsConstant() )
            Approximated( "the velocity limit that varies is its mean" );
        if ( system.speedLimitDampen > 0.0f && system.speedLimitDampen < 1.0f )
            Approximated( "the velocity limit holds at once, not by its dampening" );
    }
    // the quadratic drag keeps its coefficient under the simulation speed: speeds and 1/time scale alike
    const Float32 quadratic = system.quadraticDrag > 0.0f ? system.quadraticDrag : 0.0f;
    if ( drag > 0.0f || speedLimit > 0.0f || !dragKeys.IsNULLOrEmpty() || quadratic > 0.0f )
    {
        Line( 1, "affector GucefDrag" );
        Line( 1, "{" );
        Line( 2, "drag " + FormatNumber( drag ) );
        if ( !dragKeys.IsNULLOrEmpty() )
            Line( 2, "keys " + dragKeys );
        if ( quadratic > 0.0f )
            Line( 2, "quadratic " + FormatNumber( quadratic ) );
        if ( speedLimit > 0.0f )
            Line( 2, "speed_limit " + FormatNumber( speedLimit ) );
        Line( 1, "}" );
    }

    // the wind: the velocity moves to the wind's, in the simulation space
    if ( system.windResponse > 0.0f )
    {
        if ( ASSETCONVERTER::PARTICLESPACE_LOCAL == system.simulationSpace && Length( system.windVelocity ) > 0.0f )
            Approximated( "the wind of a system that simulates in its own space turns with the node" );
        const Float32 wind[ 3 ] = { system.windVelocity[ 0 ] * speed, system.windVelocity[ 1 ] * speed, system.windVelocity[ 2 ] * speed };
        Line( 1, "affector GucefWind" );
        Line( 1, "{" );
        Line( 2, "velocity " + Vector( wind ) );
        Line( 2, "response " + FormatNumber( system.windResponse * speed ) );
        Line( 1, "}" );
    }

    // the radial and tangential acceleration: the vortex of the GUCEF affector around the up axis of the system
    if ( !system.radialAcceleration.IsZero() || !system.tangentialAcceleration.IsZero() )
    {
        if ( !system.radialAcceleration.IsConstant() || !system.tangentialAcceleration.IsConstant() )
            Approximated( "the radial and tangential acceleration that vary are their means" );
        if ( !system.radialAcceleration.IsZero() )
            Approximated( "the radial acceleration is away from the up axis through the system, not from its origin" );
        Line( 1, "affector GucefVortex" );
        Line( 1, "{" );
        Line( 2, "axis 0 1 0" );
        Line( 2, "tangential " + FormatNumber( system.tangentialAcceleration.GetAverage() * speed * speed ) );
        Line( 2, "radial " + FormatNumber( system.radialAcceleration.GetAverage() * speed * speed ) );
        Line( 1, "}" );
    }

    // the orbit and the radial motion of the positions: the orbit of the GUCEF affector, keys over the age, a random range
    if ( system.orbitalVelocity.enabled )
    {
        const TCurve* curves[ 4 ] = { &system.orbitalVelocity.x, &system.orbitalVelocity.y, &system.orbitalVelocity.z, &system.radialVelocity };
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        GUCEF::vector< Float32 > low, high;
        Float32 peak = 0.0f;
        bool random = false;
        for ( size_t t=0; t<times.size(); ++t )
        {
            for ( UInt32 c=0; c<4; ++c )
            {
                low.push_back( curves[ c ]->Evaluate( times[ t ], 0.0f ) * speed );
                high.push_back( curves[ c ]->Evaluate( times[ t ], 1.0f ) * speed );
                random = random || low.back() != high.back();
                peak = (Float32) fabs( low.back() ) > peak ? (Float32) fabs( low.back() ) : peak;
                peak = (Float32) fabs( high.back() ) > peak ? (Float32) fabs( high.back() ) : peak;
            }
        }
        const Float32 tolerance = 0.01f * ( peak > 0.0f ? peak : 1.0f );
        CORE::CString lowKeys, highKeys;
        Float32 error = ReduceKeys( times, low, 4, tolerance, 32, lowKeys );
        if ( random )
        {
            const Float32 highError = ReduceKeys( times, high, 4, tolerance, 32, highKeys );
            error = highError > error ? highError : error;
        }
        if ( error > 5.0f * tolerance )
            Approximated( "the orbit over the lifetime is reduced to 32 keys (largest difference " + FormatNumber( error ) + ")" );
        Line( 1, "affector GucefOrbit" );
        Line( 1, "{" );
        Line( 2, "keys " + lowKeys );
        if ( random )
            Line( 2, "keys_max " + highKeys );
        if ( Length( system.orbitalOffset ) > 0.0f )
            Line( 2, "offset " + Vector( system.orbitalOffset ) );
        if ( ASSETCONVERTER::PARTICLESPACE_WORLD == system.orbitalVelocity.space )
            Line( 2, "world_axes true" );
        Line( 1, "}" );
    }

    // collision with planes
    if ( system.collision.enabled )
    {
        if ( system.collision.world )
            Skipped( "collision with the scene has no counterpart in ParticleFX" );
        for ( size_t p=0; p<system.collision.planes.size(); ++p )
        {
            Line( 1, "affector DeflectorPlane" );
            Line( 1, "{" );
            Line( 2, "plane_point " + Vector( system.collision.planes[ p ].point ) );
            Line( 2, "plane_normal " + Vector( system.collision.planes[ p ].normal ) );
            Line( 2, "bounce " + FormatNumber( system.collision.bounce ) );
            Line( 1, "}" );
        }
        if ( !system.collision.world && ( system.collision.dampen > 0.0f || system.collision.lifetimeLoss > 0.0f ) )
            Approximated( "the dampening and the lifetime loss of collisions are not carried" );
    }

    // the sprite sheet: with OgreNext the renderer animates it
    const TSystem::STextureSheet& sheet = system.textureSheet;
    if ( PARTICLESCRIPTDIALECT_OGRE1 == m_dialect && sheet.enabled && sheet.tilesX * sheet.tilesY > 1 && ASSETCONVERTER::PARTICLERENDER_RIBBON != system.renderer.mode )
    {
        GUCEF::vector< CORE::CString > lines;
        bool extended = false;
        if ( GetSheetAnimation( system, speed, lines, extended ) )
        {
            // the affector of ParticleFX has the first four parameters, the one of the GUCEF plugin the others as well
            Line( 1, extended ? "affector GucefSpriteSheet" : "affector TextureAnimator" );
            Line( 1, "{" );
            if ( extended )
                Line( 2, "sheet " + CORE::UInt32ToString( sheet.tilesY ) + " " + CORE::UInt32ToString( sheet.tilesX ) );
            for ( size_t i=0; i<lines.size(); ++i )
                Line( 2, lines[ i ] );
            Line( 1, "}" );
        }
        if ( sheet.tilesX * sheet.tilesY > 256 )
            Approximated( "the sprite sheet has more than the 256 cells that a particle of Ogre can number: the cells from 256 on are not drawn" );
    }
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::WriteTimeout( const TSystem& system, Float32 speed )
{GUCEF_TRACE;

    // there is always a particle, and so bounds to be seen by, when one comes before the one before it is gone
    if ( !system.looping || !system.subEmitters.empty() || system.explosiveness > 0.0f ||
         system.rateOverTime.GetAverage() * m_scale * system.startLifetime.GetMinimum() <= 1.0f )
        return;
    // by then the bounds are those of a system with all of its particles
    Line( 1, "nonvisible_update_timeout " + FormatNumber( system.startLifetime.GetMaximum() / speed + 1.0f ) );
}

/*-------------------------------------------------------------------------*/

void
CParticleScriptWriter::ReportUnsupported( const TSystem& system )
{GUCEF_TRACE;

    if ( !system.linearAcceleration.IsZero() )
        Skipped( "the linear acceleration along the velocity has no counterpart in ParticleFX" );
    if ( !system.subEmitters.empty() )
        Skipped( "sub-emitters have no counterpart in ParticleFX (its emitted emitters share the system and its material)" );
    if ( system.trails.enabled && ASSETCONVERTER::PARTICLERENDER_NONE != system.renderer.mode )
        Skipped( "the trails of particles that are drawn themselves as well are not drawn: a system has one renderer" );
    if ( system.renderer.softParticles )
        Skipped( "soft particles (the fade near surfaces) are not carried" );
    if ( system.renderer.lit )
        Approximated( PARTICLESCRIPTDIALECT_OGRE1 == m_dialect ? "lit particles are drawn unlit (billboards have no normals for the lighting of the RTSS)" :
                                                                 "lit particles are drawn unlit (billboards have no normals for the lighting of the PBS)" );
    if ( ASSETCONVERTER::PARTICLESORT_OLDESTFIRST == system.renderer.sortMode || ASSETCONVERTER::PARTICLESORT_YOUNGESTFIRST == system.renderer.sortMode )
        Approximated( "the draw order by age is not carried (Ogre sorts by distance only)" );
    if ( system.prewarm > 0.0f )
        Approximated( "the prewarm time is not in the script: it is recorded on the node (particlePrewarm)" );
    const bool foldsHdr = PARTICLESCRIPTDIALECT_OGRE1 == m_dialect;
    if ( foldsHdr && system.emissionOverLifetimeEnabled && system.emissionOverLifetime.GetMaximum() > 0.0f )
        Approximated( "the brightening by the emission over the lifetime above the colour range of Ogre is folded into the alpha" );
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( foldsHdr && system.renderer.tint[ i ] > 1.0f )
        {
            Approximated( "a tint above 1 (HDR) is folded into the alpha" );
            break;
        }
    }
    if ( !system.renderer.useParticleColour )
    {
        Float32 rgba[ 4 ];
        SampleColour( system, 0.5f, rgba );
        if ( rgba[ 0 ] != 1.0f || rgba[ 1 ] != 1.0f || rgba[ 2 ] != 1.0f || rgba[ 3 ] != 1.0f )
            Approximated( "the material does not use the particle colour, as in the source: the colours of the particles are not drawn" );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CParticleScriptWriter::GetHdrScale( const TSystem& system, TParticleScriptDialect dialect )
{GUCEF_TRACE;

    if ( !system.renderer.useParticleColour || !HasHdrColour( system ) )
        return 0.0f;
    Float32 peak = 0.0f;
    if ( PARTICLESCRIPTDIALECT_OGRENEXT == dialect )
    {
        // the brightest linear channel over the lifetime times the brightest linear start colour
        Float32 low[ 4 ], high[ 4 ];
        GetStartColourRange( system, low, high );
        const Float32 lowest = BrightestChannel( low );
        const Float32 highest = BrightestChannel( high );
        const Float32 start = Linear( lowest > highest ? lowest : highest );
        const GUCEF::vector< Float32 > times = AgeGrid( 64 );
        for ( size_t s=0; s<times.size(); ++s )
        {
            Float32 rgba[ 4 ];
            SampleLifeColour( system, times[ s ], rgba );
            const Float32 channel = Linear( BrightestChannel( rgba ) ) * start;
            peak = channel > peak ? channel : peak;
        }
    }
    else
    {
        TColourStageVector stages;
        Float32 error = 0.0f;
        if ( !BuildColourStages( system, 6, stages, error ) )
            return 0.0f;
        peak = HdrPeak( system );
    }
    if ( !( peak > 1.0f ) )
        return 0.0f;
    // rounded up to 3 significant digits: every sampled channel stays within the scale
    const Float32 magnitude = (Float32) pow( 10.0, floor( log10( (double) peak ) ) - 2.0 );
    return (Float32) ceil( (double) ( peak / magnitude ) ) * magnitude;
}

/*-------------------------------------------------------------------------*/

bool
CParticleScriptWriter::AddSystem( const CORE::CString& templateName, const CORE::CString& materialName, const TSystem& system, const TMeshOutputVector* meshOutput )
{GUCEF_TRACE;

    m_subject = system.name.IsNULLOrEmpty() ? templateName : system.name;
    m_meshOutput = GUCEF_NULL;
    if ( ASSETCONVERTER::PARTICLERENDER_MESH == system.renderer.mode )
    {
        // the meshes of the entries are cooked by the caller; a system whose meshes are all missing draws nothing
        bool any = false;
        if ( GUCEF_NULL != meshOutput )
            for ( size_t e=0; e<meshOutput->size(); ++e )
                any = any || (*meshOutput)[ e ].HasMeshFile();
        if ( !any )
        {
            Skipped( "the mesh particles have no mesh that could be cooked for them (see the lines of the meshes): the system draws nothing and no template is written" );
            return false;
        }
        m_meshOutput = meshOutput;
    }
    if ( ASSETCONVERTER::PARTICLERENDER_NONE == system.renderer.mode && !system.trails.enabled )
    {
        Skipped( "the particle system draws nothing: no template is written" );
        return false;
    }
    const Float32 speed = system.simulationSpeed > 0.0f ? system.simulationSpeed : 1.0f;
    m_scale = system.trails.enabled || ASSETCONVERTER::PARTICLERENDER_NONE == system.renderer.mode || ASSETCONVERTER::PARTICLERENDER_RIBBON == system.renderer.mode ? 1.0f : m_particleScale;
    TColourStageVector stages;
    Float32 error = 0.0f;
    m_colourAffector = system.renderer.useParticleColour && BuildColourStages( system, 6, stages, error );
    m_colourCurve = m_colourAffector && ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect || error > ColourTolerance || !system.startColour.IsConstant() || HasHdrColour( system ) );
    // the meshes have the materials of their submeshes, without the scale that the material of the sprites of a system has: their colours are floats
    m_hdrScale = PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect && ASSETCONVERTER::PARTICLERENDER_MESH != system.renderer.mode ? GetHdrScale( system, m_dialect ) : 0.0f;
    CORE::CString systemMaterial = materialName;
    if ( PARTICLESCRIPTDIALECT_OGRENEXT == m_dialect && GUCEF_NULL != m_meshOutput )
        for ( size_t e=0; e<m_meshOutput->size(); ++e )
            if ( (*m_meshOutput)[ e ].HasMeshFile() && !(*m_meshOutput)[ e ].GetMaterials().empty() )
            {
                systemMaterial = (*m_meshOutput)[ e ].GetMaterials()[ 0 ];
                break;
            }

    if ( 0 != m_count )
        Line( 0, "" );
    Line( 0, "// " + m_subject );
    Line( 0, "particle_system " + Quote( templateName ) );
    Line( 0, "{" );
    const UInt32 quota = (UInt32) ceil( (double) system.maxParticles * m_scale );
    Line( 1, "quota " + CORE::UInt32ToString( quota > 0 ? quota : 1 ) );
    Line( 1, "material " + Quote( systemMaterial ) );
    const UInt32 sizeLine = (UInt32) m_text.Length();
    Line( 1, "cull_each false" );
    if ( ASSETCONVERTER::PARTICLESORT_DISTANCE == system.renderer.sortMode )
        Line( 1, "sorted true" );
    if ( ASSETCONVERTER::PARTICLESPACE_LOCAL == system.simulationSpace )
        Line( 1, "local_space true" );
    WriteTimeout( system, speed );
    Float32 width = 1.0f, height = 1.0f;
    WriteRenderer( system, speed, width, height );

    // the size lines go before the renderer lines, at the place kept for them; Ogre takes no negative size (a source
    // that mirrors a quad by a negative size draws it as large)
    if ( width < 0.0f || height < 0.0f )
    {
        Approximated( "a negative particle size is drawn as its size (the quad is not mirrored)" );
        width = (Float32) fabs( width );
        height = (Float32) fabs( height );
    }
    CORE::CString sizes = "    particle_width " + FormatNumber( width ) + "\n    particle_height " + FormatNumber( height ) + "\n";
    m_text = m_text.SubstrFromRange( 0, sizeLine ) + sizes + m_text.SubstrFromRange( sizeLine, m_text.Length() );

    Line( 0, "" );
    WriteEmitters( system, speed );
    WriteAffectors( system, speed, width );
    ReportUnsupported( system );
    Line( 0, "}" );
    ++m_count;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
