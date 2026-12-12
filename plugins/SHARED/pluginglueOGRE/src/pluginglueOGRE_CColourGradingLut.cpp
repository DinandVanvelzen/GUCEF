/*
 *  pluginglueOGRE: bakes the colour grading and tonemapping of a look into a 32x32x32 lookup table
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#include "pluginglueOGRE_CColourGradingLut.h"
#define GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CColourGradingLut::LutSize;
const Float32 CColourGradingLut::ShaperMinEv = -12.0f;
const Float32 CColourGradingLut::ShaperMaxEv = 12.0f;

/*-------------------------------------------------------------------------*/

namespace {

const Float64 MidGrey = 0.18;
const Float64 Pi = MATH::CTMathConstants< Float64 >::Pi();

typedef Float64 TMat3[ 9 ];                     // row major, applied to a column vector

// ---- colour spaces: Rec.709 (D65) linear, ACEScg = AP1 (D60), ACES2065-1 = AP0, CIE XYZ ----

const TMat3 Rec709ToAp1 = {
    0.6130974024, 0.3395231462, 0.0473794514,
    0.0701937225, 0.9163538791, 0.0134523985,
    0.0206155929, 0.1095697729, 0.8698146342 };
const TMat3 Ap1ToRec709 = {
     1.7050509927, -0.6217921207, -0.0832588720,
    -0.1302564175,  1.1408047366, -0.0105483191,
    -0.0240033568, -0.1289689761,  1.1529723329 };
const TMat3 Ap1ToAp0 = {
     0.6954522414, 0.1406786965, 0.1638690622,
     0.0447945634, 0.8596711185, 0.0955343182,
    -0.0055258826, 0.0040252103, 1.0015006723 };
const TMat3 Ap0ToAp1 = {
     1.4514393161, -0.2365107469, -0.2149285693,
    -0.0765537734,  1.1762296998, -0.0996759264,
     0.0083161484, -0.0060324498,  0.9977163014 };
const TMat3 Ap1ToXyz = {
     0.6624541811, 0.1340042065, 0.1561876870,
     0.2722287168, 0.6740817658, 0.0536895174,
    -0.0055746495, 0.0040607335, 1.0103391003 };
const TMat3 XyzToAp1 = {
     1.6410233797, -0.3248032942, -0.2364246952,
    -0.6636628587,  1.6153315917,  0.0167563477,
     0.0117218943, -0.0082844420,  0.9883948585 };
const TMat3 XyzD60ToRec709 = {                  // XYZ relative to D60 to Rec.709 relative to D65 (Bradford)
     3.2097129271, -1.5575168818, -0.4958277673,
    -0.9709872055,  1.8851730313,  0.0394856503,
     0.0597168695, -0.2100830244,  1.1431058632 };
const TMat3 Rec709ToXyz = {
    0.4123907993, 0.3575843394, 0.1804807884,
    0.2126390059, 0.7151686788, 0.0721923154,
    0.0193308187, 0.1191947798, 0.9505321522 };
const TMat3 XyzToRec709 = {
     3.2409699419, -1.5373831776, -0.4986107603,
    -0.9692436363,  1.8759675015,  0.0415550574,
     0.0556300797, -0.2039769589,  1.0569715142 };
const TMat3 BradfordCone = {                    // the Bradford cone response: XYZ to cone space
     0.8951,  0.2664, -0.1614,
    -0.7502,  1.7135,  0.0367,
     0.0389, -0.0685,  1.0296 };
const TMat3 BlueCorrect = {                     // the blue correction of Unreal, on ACEScg: the 'blue light artifact fix' matrix of ACES
     0.9404372683, -0.0183068787, 0.0778696104,
     0.0083786969,  0.8286599939, 0.1629613092,
     0.0005471261, -0.0008833746, 1.0003362486 };
const TMat3 AcesRrtSat = {                      // saturation 0.96 about the AP1 luminance
    0.9708891487, 0.0269632706, 0.0021475807,
    0.0108891487, 0.9869632706, 0.0021475807,
    0.0108891487, 0.0269632706, 0.9621475807 };
const TMat3 AcesOdtSat = {                      // saturation 0.93 about the AP1 luminance
    0.9490560102, 0.0471857236, 0.0037582662,
    0.0190560102, 0.9771857236, 0.0037582662,
    0.0190560102, 0.0471857236, 0.9337582662 };
const Float64 Ap1Luma[ 3 ] = { 0.2722287168, 0.6740817658, 0.0536895174 };

inline void
MulMat( const Float64* m, const Float64 in[ 3 ], Float64 out[ 3 ] )
{
    const MATH::TFloat64Vector3D result = MATH::TFloat64Matrix3D::FromRowMajor( m ) * MATH::TFloat64Vector3D( in[ 0 ], in[ 1 ], in[ 2 ] );
    out[ 0 ] = result.x; out[ 1 ] = result.y; out[ 2 ] = result.z;
}

void
MulMatMat( const Float64* a, const Float64* b, Float64* out )
{
    ( MATH::TFloat64Matrix3D::FromRowMajor( a ) * MATH::TFloat64Matrix3D::FromRowMajor( b ) ).ToRowMajor( out );
}

bool
InvertMat( const Float64* m, Float64* out )
{
    MATH::TFloat64Matrix3D inverse;
    if ( !MATH::TFloat64Matrix3D::FromRowMajor( m ).TryInverse( inverse, 0.0 ) )
        return false;
    inverse.ToRowMajor( out );
    return true;
}

/** The matrix from linear RGB with the CIE 1931 xy chromaticities of the primaries and the white to XYZ */
void
PrimariesToXyz( const Float64 red[ 2 ], const Float64 green[ 2 ], const Float64 blue[ 2 ], const Float64 white[ 2 ], TMat3 out )
{GUCEF_TRACE;

    const TMat3 primaries = {
        red[ 0 ] / red[ 1 ], green[ 0 ] / green[ 1 ], blue[ 0 ] / blue[ 1 ],
        1.0, 1.0, 1.0,
        ( 1.0 - red[ 0 ] - red[ 1 ] ) / red[ 1 ], ( 1.0 - green[ 0 ] - green[ 1 ] ) / green[ 1 ], ( 1.0 - blue[ 0 ] - blue[ 1 ] ) / blue[ 1 ] };
    const Float64 whiteXyz[ 3 ] = { white[ 0 ] / white[ 1 ], 1.0, ( 1.0 - white[ 0 ] - white[ 1 ] ) / white[ 1 ] };
    TMat3 inverse;
    Float64 scale[ 3 ] = { 1.0, 1.0, 1.0 };
    if ( InvertMat( primaries, inverse ) )
        MulMat( inverse, whiteXyz, scale );
    for ( UInt32 row=0; row<3; ++row )
        for ( UInt32 col=0; col<3; ++col )
            out[ row * 3 + col ] = primaries[ row * 3 + col ] * scale[ col ];
}

inline Float64 Max0( Float64 v ) { return v > 0.0 ? v : 0.0; }
inline bool IsFiniteValue( Float64 v ) { return v == v && v - v == 0.0; }

inline Float64
SmoothStep( Float64 lo, Float64 hi, Float64 v )
{
    if ( hi <= lo )
        return v >= hi ? 1.0 : 0.0;
    const Float64 t = MATH::Clamp01< Float64 >( ( v - lo ) / ( hi - lo ) );
    return t * t * ( 3.0 - 2.0 * t );
}

inline Float64 Log2( Float64 v ) { return ::log( v ) / ::log( 2.0 ); }

// ---- white balance ----

/**
 *  The white balance of Unreal: the white of the light of the scene, given as a temperature and a tint, is mapped to the
 *  white (0.3127, 0.3290) of the sRGB primaries. WhiteTemp and WhiteTint of the post process settings are evaluated as
 *  follows (the white balance of the colour grading pass of the engine):
 *   - below 4000 K the chromaticity is on the Planckian locus, from the rational approximation of Krystek ("An algorithm
 *     to calculate correlated colour temperature", J. Phys. E 18, 1985) in CIE 1960 ( u, v );
 *   - from 4000 K it is on the daylight locus: the polynomials of the CIE D illuminant series in 1 / T (one set up to
 *     7000 K, one above) with y = -3 x^2 + 2.87 x - 0.275, for T scaled by 1.4388 / 1.438 (the revised constant of
 *     Planck's law, which makes 6500 K the white D65);
 *   - the tint shifts ( u, v ) of the Planckian locus at T by 0.05 * tint along the normalised ( u, v ) vector, and the
 *     difference with the point on the locus is added to the white;
 *   - the colours are adapted from that white to the white of sRGB with a von Kries transform in the Bradford cone space.
 */
void
PlanckianUv( Float64 t, Float64& u, Float64& v )
{
    u = ( 0.860117757 + 1.54118254e-4 * t + 1.28641212e-7 * t * t ) / ( 1.0 + 8.42420235e-4 * t + 7.08145163e-7 * t * t );
    v = ( 0.317398726 + 4.22806245e-5 * t + 4.20481691e-8 * t * t ) / ( 1.0 - 2.89741816e-5 * t + 1.61456053e-7 * t * t );
}

void
UvToXy( Float64 u, Float64 v, Float64& x, Float64& y )
{
    const Float64 d = 2.0 * u - 8.0 * v + 4.0;
    x = 3.0 * u / d;
    y = 2.0 * v / d;
}

void
XyToXyz( Float64 x, Float64 y, Float64 xyz[ 3 ] )
{
    const Float64 yy = y > 1.0e-10 ? y : 1.0e-10;
    xyz[ 0 ] = x / yy;
    xyz[ 1 ] = 1.0;
    xyz[ 2 ] = ( 1.0 - x - y ) / yy;
}

void
DaylightXy( Float64 kelvin, Float64& x, Float64& y )
{
    const Float64 t = kelvin * ( 1.4388 / 1.438 );
    x = t <= 7000.0 ? 0.244063 + ( 0.09911e3 + ( 2.9678e6 - 4.6070e9 / t ) / t ) / t
                    : 0.237040 + ( 0.24748e3 + ( 1.9018e6 - 2.0064e9 / t ) / t ) / t;
    y = -3.0 * x * x + 2.87 * x - 0.275;
}

void
IsothermalXy( Float64 kelvin, Float64 tint, Float64& x, Float64& y )
{
    Float64 u, v;
    PlanckianUv( kelvin, u, v );
    const Float64 length = ::sqrt( u * u + v * v );
    const Float64 nu = u / length, nv = v / length;
    UvToXy( u - nv * tint * 0.05, v + nu * tint * 0.05, x, y );
}

/** The matrix on linear Rec.709 of the white balance of Unreal; always applied, also at 6500 K and no tint */
void
BuildUnrealWhiteBalance( Float64 kelvin, Float64 tint, TMat3 out )
{GUCEF_TRACE;

    Float64 px, py, dx, dy, ix, iy, u, v;
    PlanckianUv( kelvin, u, v );
    UvToXy( u, v, px, py );
    DaylightXy( kelvin, dx, dy );
    IsothermalXy( kelvin, tint, ix, iy );
    const Float64 srcX = ( kelvin < 4000.0 ? px : dx ) + ( ix - px );
    const Float64 srcY = ( kelvin < 4000.0 ? py : dy ) + ( iy - py );

    Float64 srcXyz[ 3 ], dstXyz[ 3 ], srcCone[ 3 ], dstCone[ 3 ];
    XyToXyz( srcX, srcY, srcXyz );
    XyToXyz( 0.3127, 0.3290, dstXyz );
    MulMat( BradfordCone, srcXyz, srcCone );
    MulMat( BradfordCone, dstXyz, dstCone );
    const TMat3 scale = { dstCone[ 0 ] / srcCone[ 0 ], 0.0, 0.0, 0.0, dstCone[ 1 ] / srcCone[ 1 ], 0.0, 0.0, 0.0, dstCone[ 2 ] / srcCone[ 2 ] };
    TMat3 coneInv, adapt;
    InvertMat( BradfordCone, coneInv );
    MulMatMat( scale, BradfordCone, adapt );
    MulMatMat( coneInv, adapt, adapt );
    MulMatMat( adapt, Rec709ToXyz, adapt );
    MulMatMat( XyzToRec709, adapt, out );
}

/**
 *  The white balance of Unity (White Balance override of the Post Processing package, the render pipelines URP and
 *  HDRP use the same definition): temperature and tint, -100 to +100, shift the white point x from 0.31271 by
 *  temperature / 60 * 0.05 (0.1 for a negative value) and y of the standard illuminant curve
 *  ( 2.87 x - 3 x^2 - 0.27509507 ) by tint / 60 * 0.05; the colours are scaled in the CAT02 LMS cone space by the ratio
 *  of the LMS of the D65 white ( 0.949237, 1.03542, 1.08728 ) to the LMS of that point. The matrices between linear
 *  Rec.709 and LMS are those of the package. The matrix is on linear Rec.709.
 */
void
BuildUnityWhiteBalance( Float64 temperature, Float64 tint, TMat3 out )
{GUCEF_TRACE;

    static const TMat3 linToLms = {
        3.90405e-1, 5.49941e-1, 8.92632e-3,
        7.08416e-2, 9.63172e-1, 1.35775e-3,
        2.31082e-2, 1.28021e-1, 9.36245e-1 };
    static const TMat3 lmsToLin = {
         2.85847e+0, -1.62879e+0, -2.48910e-2,
        -2.10182e-1,  1.15820e+0,  3.24281e-4,
        -4.18120e-2, -1.18169e-1,  1.06867e+0 };

    const Float64 t1 = temperature / 60.0, t2 = tint / 60.0;
    const Float64 x = 0.31271 - t1 * ( t1 < 0.0 ? 0.1 : 0.05 );
    const Float64 y = 2.87 * x - 3.0 * x * x - 0.27509507 + t2 * 0.05;
    const Float64 bigX = x / y, bigZ = ( 1.0 - x - y ) / y;
    const Float64 l = 0.7328 * bigX + 0.4296 - 0.1624 * bigZ;
    const Float64 m = -0.7036 * bigX + 1.6975 + 0.0061 * bigZ;
    const Float64 s = 0.0030 * bigX + 0.0136 + 0.9834 * bigZ;
    const TMat3 balance = { 0.949237 / l, 0.0, 0.0, 0.0, 1.03542 / m, 0.0, 0.0, 0.0, 1.08728 / s };
    TMat3 scaled;
    MulMatMat( balance, linToLms, scaled );
    MulMatMat( lmsToLin, scaled, out );
}

// ---- grading of Unreal in ACEScg ----

struct SGradeValues
{
    Float64 saturation[ 3 ];                    // the vector4 of the setting as rgb times w
    Float64 contrast[ 3 ];
    Float64 gamma[ 3 ];
    Float64 gain[ 3 ];
    Float64 offset[ 3 ];                        // rgb plus w: the master value of an offset adds
    bool isNeutral;

    void UpdateIsNeutral( void )
    {
        isNeutral = true;
        for ( UInt32 i=0; i<3; ++i )
            if ( saturation[ i ] != 1.0 || contrast[ i ] != 1.0 || gamma[ i ] != 1.0 || gain[ i ] != 1.0 || offset[ i ] != 0.0 )
                isNeutral = false;
    }

    void Set( const Float32 sat[ 4 ], const Float32 con[ 4 ], const Float32 gam[ 4 ], const Float32 gai[ 4 ], const Float32 off[ 4 ] )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            saturation[ i ] = (Float64) sat[ i ] * sat[ 3 ];
            contrast[ i ] = (Float64) con[ i ] * con[ 3 ];
            gamma[ i ] = (Float64) gam[ i ] * gam[ 3 ];
            gain[ i ] = (Float64) gai[ i ] * gai[ 3 ];
            offset[ i ] = (Float64) off[ i ] + off[ 3 ];
        }
        UpdateIsNeutral();
    }

    /** The grade of a luminance range on top of the global grade: Unreal multiplies the vectors and adds the offsets before it applies them */
    void Combine( const SGradeValues& globalGrade, const SGradeValues& range )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            saturation[ i ] = globalGrade.saturation[ i ] * range.saturation[ i ];
            contrast[ i ] = globalGrade.contrast[ i ] * range.contrast[ i ];
            gamma[ i ] = globalGrade.gamma[ i ] * range.gamma[ i ];
            gain[ i ] = globalGrade.gain[ i ] * range.gain[ i ];
            offset[ i ] = globalGrade.offset[ i ] + range.offset[ i ];
        }
        UpdateIsNeutral();
    }
};

/**
 *  The colour correction of Unreal on a colour in ACEScg ('ColorCorrect' of the colour grading pass): saturation about
 *  the AP1 luminance (negative results cut off), contrast as a power about 0.18, gamma as a power of 1 / gamma, then
 *  gain and offset.
 */
void
ApplyGrade( const SGradeValues& grade, Float64 rgb[ 3 ] )
{GUCEF_TRACE;

    const Float64 luma = Ap1Luma[ 0 ] * rgb[ 0 ] + Ap1Luma[ 1 ] * rgb[ 1 ] + Ap1Luma[ 2 ] * rgb[ 2 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        Float64 c = Max0( luma + ( rgb[ i ] - luma ) * grade.saturation[ i ] );
        c = ::pow( c * ( 1.0 / MidGrey ), grade.contrast[ i ] ) * MidGrey;
        const Float64 g = grade.gamma[ i ];
        if ( g > 0.0 )
            c = ::pow( c, 1.0 / g );
        rgb[ i ] = c * grade.gain[ i ] + grade.offset[ i ];
    }
}

// ---- tonemappers ----

/** The ACES helper functions of the glow module and the red modifier of the RRT, on ACES2065-1 */
Float64
RgbToSaturation( const Float64 c[ 3 ] )
{
    const Float64 mn = c[ 0 ] < c[ 1 ] ? ( c[ 0 ] < c[ 2 ] ? c[ 0 ] : c[ 2 ] ) : ( c[ 1 ] < c[ 2 ] ? c[ 1 ] : c[ 2 ] );
    const Float64 mx = c[ 0 ] > c[ 1 ] ? ( c[ 0 ] > c[ 2 ] ? c[ 0 ] : c[ 2 ] ) : ( c[ 1 ] > c[ 2 ] ? c[ 1 ] : c[ 2 ] );
    const Float64 tiny = 1.0e-10;
    return ( ( mx > tiny ? mx : tiny ) - ( mn > tiny ? mn : tiny ) ) / ( mx > 1.0e-2 ? mx : 1.0e-2 );
}

Float64
RgbToYc( const Float64 c[ 3 ] )
{
    const Float64 chroma = ::sqrt( Max0( c[ 2 ] * ( c[ 2 ] - c[ 1 ] ) + c[ 1 ] * ( c[ 1 ] - c[ 0 ] ) + c[ 0 ] * ( c[ 0 ] - c[ 2 ] ) ) );
    return ( c[ 2 ] + c[ 1 ] + c[ 0 ] + 1.75 * chroma ) / 3.0;
}

Float64
SigmoidShaper( Float64 x )
{
    const Float64 t = Max0( 1.0 - ::fabs( x / 2.0 ) );
    return ( 1.0 + ( x > 0.0 ? 1.0 : ( x < 0.0 ? -1.0 : 0.0 ) ) * ( 1.0 - t * t ) ) / 2.0;
}

Float64
GlowForward( Float64 yc, Float64 gain, Float64 mid )
{
    if ( yc <= 2.0 / 3.0 * mid )
        return gain;
    if ( yc >= 2.0 * mid )
        return 0.0;
    return gain * ( mid / yc - 0.5 );
}

Float64
RgbToHue( const Float64 c[ 3 ] )
{
    Float64 hue = 0.0;
    if ( !( c[ 0 ] == c[ 1 ] && c[ 1 ] == c[ 2 ] ) )
        hue = ( 180.0 / Pi ) * ::atan2( ::sqrt( 3.0 ) * ( c[ 1 ] - c[ 2 ] ), 2.0 * c[ 0 ] - c[ 1 ] - c[ 2 ] );
    return hue < 0.0 ? hue + 360.0 : hue;
}

Float64
CenterHue( Float64 hue, Float64 centre )
{
    const Float64 centred = hue - centre;
    return centred < -180.0 ? centred + 360.0 : ( centred > 180.0 ? centred - 360.0 : centred );
}

/**
 *  The filmic tonemapper of Unreal Engine (UE 4.15 and later, UE5): the parameters Slope, Toe, Shoulder, Black Clip and
 *  White Clip of the post process settings (defaults 0.88, 0.55, 0.26, 0, 0.04), evaluated on ACEScg as
 *   - the ACES glow module (gain 0.05, midpoint 0.08) and red modifier (scale 0.82, pivot 0.03, hue 0, width 135 degrees,
 *     the weight the square of a smoothstep) on ACES2065-1;
 *   - a desaturation to 0.96 about the AP1 luminance;
 *   - per channel a curve in log10: a logistic toe of height 2 * ToeScale with ToeScale = 1 + BlackClip - Toe below
 *     ToeMatch; a straight part of the given slope; a logistic shoulder of height 2 * ShoulderScale with ShoulderScale =
 *     1 + WhiteClip - Shoulder above ShoulderMatch. ToeMatch makes 0.18 map to 0.18 (when Toe is above 0.8 the straight
 *     part passes through that point); StraightMatch = ( 1 - Toe ) / Slope - ToeMatch; ShoulderMatch = Shoulder / Slope -
 *     StraightMatch; the toe and the shoulder are blended with a smoothstep over [ ToeMatch, ShoulderMatch ];
 *   - a desaturation to 0.93 about the AP1 luminance.
 *  Sources: Epic Games, "Color Grading and the Filmic Tonemapper in Unreal Engine" (parameters, ranges, defaults), the
 *  FilmToneMap function of the engine shader TonemapCommon.ush as the Python transcription 'tonemap_UE4' of mebiusbox
 *  (https://gist.github.com/mebiusbox/9f1078efae53a6d5fd4a37ee309654e8) and the port to Unity at
 *  https://www.noleafnolife.com/2019/03/16/postprocess/UE4tonemaptounity/ give it. The settings where ToeScale,
 *  ShoulderScale or Slope reach zero are limited to a small positive value.
 */
struct SUnrealFilm
{
    Float64 slope, toe, shoulder, blackClip, whiteClip;
    Float64 toeScale, shoulderScale, toeMatch, straightMatch, shoulderMatch;

    void Set( const CLookSettings& settings )
    {
        slope = settings.filmSlope > 1.0e-4f ? settings.filmSlope : 1.0e-4;
        toe = settings.filmToe;
        shoulder = settings.filmShoulder;
        blackClip = settings.filmBlackClip;
        whiteClip = settings.filmWhiteClip;
        toeScale = 1.0 + blackClip - toe;
        shoulderScale = 1.0 + whiteClip - shoulder;
        if ( toeScale < 1.0e-6 ) toeScale = 1.0e-6;
        if ( shoulderScale < 1.0e-6 ) shoulderScale = 1.0e-6;

        const Float64 inMatch = 0.18, outMatch = 0.18;
        if ( toe > 0.8 )
        {
            // 0.18 is on the straight part
            toeMatch = ( 1.0 - toe - outMatch ) / slope + ::log10( inMatch );
        }
        else
        {
            // 0.18 is on the toe: the match for which the input 0.18 gives the output 0.18
            const Float64 bt = ( outMatch + blackClip ) / toeScale - 1.0;
            toeMatch = ::log10( inMatch ) - 0.5 * ::log( ( 1.0 + bt ) / ( 1.0 - bt ) ) * ( toeScale / slope );
        }
        straightMatch = ( 1.0 - toe ) / slope - toeMatch;
        shoulderMatch = shoulder / slope - straightMatch;
    }

    Float64 Curve( Float64 value ) const
    {
        const Float64 logColor = value > 0.0 ? ::log10( value ) : -300.0;
        const Float64 straight = slope * ( logColor + straightMatch );
        Float64 toeColor = -blackClip + ( 2.0 * toeScale ) / ( 1.0 + ::exp( ( -2.0 * slope / toeScale ) * ( logColor - toeMatch ) ) );
        Float64 shoulderColor = 1.0 + whiteClip - ( 2.0 * shoulderScale ) / ( 1.0 + ::exp( ( 2.0 * slope / shoulderScale ) * ( logColor - shoulderMatch ) ) );
        toeColor = logColor < toeMatch ? toeColor : straight;
        shoulderColor = logColor > shoulderMatch ? shoulderColor : straight;
        Float64 t = MATH::Clamp01< Float64 >( ( logColor - toeMatch ) / ( shoulderMatch - toeMatch ) );
        t = shoulderMatch < toeMatch ? 1.0 - t : t;
        t = ( 3.0 - 2.0 * t ) * t * t;
        return toeColor + ( shoulderColor - toeColor ) * t;
    }

    /** ACEScg in, ACEScg out */
    void Apply( Float64 rgb[ 3 ] ) const
    {GUCEF_TRACE;

        Float64 ap0[ 3 ];
        MulMat( Ap1ToAp0, rgb, ap0 );

        const Float64 saturation = RgbToSaturation( ap0 );
        const Float64 shaper = SigmoidShaper( ( saturation - 0.4 ) / 0.2 );
        const Float64 addedGlow = 1.0 + GlowForward( RgbToYc( ap0 ), 0.05 * shaper, 0.08 );
        for ( UInt32 i=0; i<3; ++i )
            ap0[ i ] *= addedGlow;

        const Float64 hueWeightBase = SmoothStep( 0.0, 1.0, 1.0 - ::fabs( 2.0 * CenterHue( RgbToHue( ap0 ), 0.0 ) / 135.0 ) );
        ap0[ 0 ] += hueWeightBase * hueWeightBase * saturation * ( 0.03 - ap0[ 0 ] ) * ( 1.0 - 0.82 );

        Float64 w[ 3 ];
        MulMat( Ap0ToAp1, ap0, w );
        for ( UInt32 i=0; i<3; ++i )
            w[ i ] = Max0( w[ i ] );

        Float64 luma = Ap1Luma[ 0 ] * w[ 0 ] + Ap1Luma[ 1 ] * w[ 1 ] + Ap1Luma[ 2 ] * w[ 2 ];
        for ( UInt32 i=0; i<3; ++i )
            w[ i ] = luma + ( w[ i ] - luma ) * 0.96;

        for ( UInt32 i=0; i<3; ++i )
            w[ i ] = Curve( w[ i ] );

        luma = Ap1Luma[ 0 ] * w[ 0 ] + Ap1Luma[ 1 ] * w[ 1 ] + Ap1Luma[ 2 ] * w[ 2 ];
        for ( UInt32 i=0; i<3; ++i )
            rgb[ i ] = Max0( luma + ( w[ i ] - luma ) * 0.93 );
    }
};

/**
 *  The piecewise power curve of John Hable ("Filmic Tonemapping with Piecewise Power Curves",
 *  http://filmicworlds.com/blog/filmic-tonemapping-with-piecewise-power-curves/) as the Custom tonemapper of Unity
 *  evaluates it: Unity Post Processing v2 (Runtime/Utils/HableCurve.cs, Shaders/Colors.hlsl CustomTonemap) and the render
 *  pipelines core (Runtime/Utilities/HableCurve.cs, ShaderLibrary/Color.hlsl) have the same definition. The parameters are
 *  the toe strength and length (0..1; the length goes through a power of 2.2), the shoulder strength (0..1, limited to
 *  [ 1e-5, 1 - 1e-5 ]), the shoulder length (in EV, 0 and up: the white point is 2^length - 1 further out), the shoulder
 *  angle (0..1, the overshoot) and the gamma of the curve. The curve is evaluated per channel on linear Rec.709 divided by
 *  the white point and scaled so that its end reaches 1.
 */
struct SHableCurve
{
    struct SSegment
    {
        Float64 offsetX, offsetY, scaleX, scaleY, lnA, b;
        Float64 Eval( Float64 x ) const
        {
            const Float64 x0 = ( x - offsetX ) * scaleX;
            const Float64 y0 = x0 > 0.0 ? ::exp( lnA + b * ::log( x0 ) ) : 0.0;
            return y0 * scaleY + offsetY;
        }
    };

    SSegment segments[ 3 ];                     // toe, middle, shoulder
    Float64 x0, x1, inverseWhitePoint;

    /** f( x ) = e^( lnA + B ln( x ) ) with f( px ) = py and f'( px ) = m */
    static void SolveAb( Float64 px, Float64 py, Float64 m, Float64& lnA, Float64& b )
    {
        b = ( m * px ) / py;
        lnA = ::log( py ) - b * ::log( px );
    }

    void Set( Float64 toeStrength, Float64 toeLength, Float64 shoulderStrength, Float64 shoulderLength, Float64 shoulderAngle, Float64 gamma )
    {
        toeLength = ::pow( MATH::Clamp01< Float64 >( toeLength ), 2.2 );
        toeStrength = MATH::Clamp01< Float64 >( toeStrength );
        shoulderAngle = MATH::Clamp01< Float64 >( shoulderAngle );
        shoulderStrength = MATH::Clamp< Float64 >( shoulderStrength, 1.0e-5, 1.0 - 1.0e-5 );
        shoulderLength = Max0( shoulderLength );
        gamma = gamma > 1.0e-5 ? gamma : 1.0e-5;

        // the base parameters: the toe goes from 0 to 0.5
        Float64 px0 = toeLength * 0.5;
        Float64 py0 = ( 1.0 - toeStrength ) * px0;
        const Float64 remainingY = 1.0 - py0;
        const Float64 initialW = px0 + remainingY;
        const Float64 y1Offset = ( 1.0 - shoulderStrength ) * remainingY;
        Float64 px1 = px0 + y1Offset;
        Float64 py1 = py0 + y1Offset;
        const Float64 whitePoint = initialW + ( ::pow( 2.0, shoulderLength ) - 1.0 );
        Float64 overshootX = ( whitePoint * 2.0 ) * shoulderAngle * shoulderLength;
        Float64 overshootY = 0.5 * shoulderAngle * shoulderLength;

        // normalised to a white point of 1
        inverseWhitePoint = 1.0 / whitePoint;
        px0 /= whitePoint;
        px1 /= whitePoint;
        overshootX /= whitePoint;

        // the linear section ( slope m, intercept b ) with its gamma: y = ( m x + b )^g
        const Float64 dx = px1 - px0;
        const Float64 m = 0.0 == dx ? 1.0 : ( py1 - py0 ) / dx;
        const Float64 b = py0 - px0 * m;

        SSegment& mid = segments[ 1 ];
        mid.offsetX = -( b / m ); mid.offsetY = 0.0; mid.scaleX = 1.0; mid.scaleY = 1.0;
        mid.lnA = gamma * ::log( m ); mid.b = gamma;

        const Float64 toeM = gamma * m * ::pow( m * px0 + b, gamma - 1.0 );
        const Float64 shoulderM = gamma * m * ::pow( m * px1 + b, gamma - 1.0 );
        py0 = ::pow( py0, gamma ); if ( py0 < 1.0e-5 ) py0 = 1.0e-5;
        py1 = ::pow( py1, gamma ); if ( py1 < 1.0e-5 ) py1 = 1.0e-5;
        overshootY = ::pow( 1.0 + overshootY, gamma ) - 1.0;

        x0 = px0;
        x1 = px1;

        SSegment& toe = segments[ 0 ];
        toe.offsetX = 0.0; toe.offsetY = 0.0; toe.scaleX = 1.0; toe.scaleY = 1.0;
        SolveAb( px0, py0, toeM, toe.lnA, toe.b );

        SSegment& shoulder = segments[ 2 ];
        const Float64 sx0 = ( 1.0 + overshootX ) - px1;
        const Float64 sy0 = ( 1.0 + overshootY ) - py1;
        SolveAb( sx0, sy0, shoulderM, shoulder.lnA, shoulder.b );
        shoulder.offsetX = 1.0 + overshootX; shoulder.offsetY = 1.0 + overshootY;
        shoulder.scaleX = -1.0; shoulder.scaleY = -1.0;

        // scaled so that the end of the shoulder is 1
        const Float64 invScale = 1.0 / segments[ 2 ].Eval( 1.0 );
        for ( UInt32 i=0; i<3; ++i )
        {
            segments[ i ].offsetY *= invScale;
            segments[ i ].scaleY *= invScale;
        }
    }

    Float64 Apply( Float64 x ) const
    {
        const Float64 normalised = x * inverseWhitePoint;
        return segments[ normalised < x0 ? 0 : ( normalised < x1 ? 1 : 2 ) ].Eval( normalised );
    }
};

/**
 *  The Neutral tonemapper of Unity: the rational curve of Hable with the constants a 0.2, b 0.29, c 0.24, d 0.272,
 *  e 0.02, f 0.3, scaled by the reciprocal of the curve at the white level 5.3 before and after it, with a white clip of 1.
 *  Post Processing v2 (Shaders/Colors.hlsl, NeutralTonemap) and the render pipelines core (ShaderLibrary/Color.hlsl,
 *  NeutralTonemap, which first cuts negative values off) have these constants.
 */
Float64
NeutralCurve( Float64 x )
{
    const Float64 a = 0.2, b = 0.29, c = 0.24, d = 0.272, e = 0.02, f = 0.3;
    return ( ( x * ( a * x + c * b ) + d * e ) / ( x * ( a * x + b ) + d * f ) ) - e / f;
}

Float64
NeutralTonemap( Float64 x )
{
    const Float64 whiteLevel = 5.3, whiteClip = 1.0;
    const Float64 whiteScale = 1.0 / NeutralCurve( whiteLevel );
    return NeutralCurve( Max0( x ) * whiteScale ) * whiteScale / whiteClip;
}

// ---- ACES 1.0: RRT and the sRGB 100 nits ODT of the Academy transforms, input and output as linear colour ----

/** log10 of a spline knot value: the segmented spline of the Academy transforms, 'knots' + 2 coefficients per half */
struct SSplineParams
{
    const Float64* coefsLow;
    const Float64* coefsHigh;
    UInt32 knotsLow;
    UInt32 knotsHigh;
    Float64 minX, minY, midX, midY, maxX, maxY;
    Float64 slopeLow, slopeHigh;
};

Float64
SegmentedSpline( const SSplineParams& c, Float64 x )
{GUCEF_TRACE;

    static const Float64 basis[ 9 ] = { 0.5, -1.0, 0.5, -1.0, 1.0, 0.5, 0.5, 0.0, 0.0 };
    const Float64 logx = ::log10( x > 5.96046448e-08 ? x : 5.96046448e-08 );
    Float64 logy;
    if ( logx <= ::log10( c.minX ) )
    {
        logy = logx * c.slopeLow + ( ::log10( c.minY ) - c.slopeLow * ::log10( c.minX ) );
    }
    else if ( logx < ::log10( c.maxX ) )
    {
        const bool low = logx < ::log10( c.midX );
        const Float64 start = low ? ::log10( c.minX ) : ::log10( c.midX );
        const Float64 end = low ? ::log10( c.midX ) : ::log10( c.maxX );
        const UInt32 knots = low ? c.knotsLow : c.knotsHigh;
        const Float64* coefs = low ? c.coefsLow : c.coefsHigh;
        const Float64 knotCoord = ( (Float64) knots - 1.0 ) * ( logx - start ) / ( end - start );
        UInt32 j = (UInt32) knotCoord;
        if ( j > knots - 2 )
            j = knots - 2;
        const Float64 t = knotCoord - (Float64) j;
        const Float64 cf[ 3 ] = { coefs[ j ], coefs[ j + 1 ], coefs[ j + 2 ] };
        const Float64 mono[ 3 ] = { t * t, t, 1.0 };
        logy = 0.0;
        for ( UInt32 col=0; col<3; ++col )
            logy += mono[ col ] * ( cf[ 0 ] * basis[ 0 * 3 + col ] + cf[ 1 ] * basis[ 1 * 3 + col ] + cf[ 2 ] * basis[ 2 * 3 + col ] );
    }
    else
    {
        logy = logx * c.slopeHigh + ( ::log10( c.maxY ) - c.slopeHigh * ::log10( c.maxX ) );
    }
    return ::pow( 10.0, logy );
}

Float64
RrtSpline( Float64 x )
{
    static const Float64 low[ 6 ] = { -4.0000000000, -4.0000000000, -3.1573765773, -0.4852499958, 1.8477324706, 1.8477324706 };
    static const Float64 high[ 6 ] = { -0.7185482425, 2.0810307172, 3.6681241237, 4.0000000000, 4.0000000000, 4.0000000000 };
    SSplineParams c;
    c.coefsLow = low; c.coefsHigh = high; c.knotsLow = 4; c.knotsHigh = 4;
    c.minX = 0.18 * ::pow( 2.0, -15.0 ); c.minY = 0.0001;
    c.midX = 0.18; c.midY = 4.8;
    c.maxX = 0.18 * ::pow( 2.0, 18.0 ); c.maxY = 10000.0;
    c.slopeLow = 0.0; c.slopeHigh = 0.0;
    return SegmentedSpline( c, x );
}

Float64
OdtSpline( Float64 x )
{
    static const Float64 low[ 10 ] = { -1.6989700043, -1.6989700043, -1.4779000000, -1.2291000000, -0.8648000000, -0.4480000000, 0.0051800000, 0.4511080334, 0.9113744414, 0.9113744414 };
    static const Float64 high[ 10 ] = { 0.5154386965, 0.8470437783, 1.1358000000, 1.3802000000, 1.5197000000, 1.5985000000, 1.6467000000, 1.6746091357, 1.6878733390, 1.6878733390 };
    SSplineParams c;
    c.coefsLow = low; c.coefsHigh = high; c.knotsLow = 8; c.knotsHigh = 8;
    c.minX = RrtSpline( 0.18 * ::pow( 2.0, -6.5 ) ); c.minY = 0.02;
    c.midX = RrtSpline( 0.18 ); c.midY = 4.8;
    c.maxX = RrtSpline( 0.18 * ::pow( 2.0, 6.5 ) ); c.maxY = 48.0;
    c.slopeLow = 0.0; c.slopeHigh = 0.04;
    return SegmentedSpline( c, x );
}

Float64
CubicBasisShaper( Float64 x, Float64 w )
{
    static const Float64 m[ 4 ][ 4 ] = { { -1.0 / 6, 3.0 / 6, -3.0 / 6, 1.0 / 6 }, { 3.0 / 6, -6.0 / 6, 3.0 / 6, 0.0 }, { -3.0 / 6, 0.0, 3.0 / 6, 0.0 }, { 1.0 / 6, 4.0 / 6, 1.0 / 6, 0.0 } };
    Float64 y = 0.0;
    if ( x > -w / 2.0 && x < w / 2.0 )
    {
        const Float64 knotCoord = ( x + w / 2.0 ) * 4.0 / w;
        const Int32 j = (Int32) knotCoord;
        const Float64 t = knotCoord - j;
        const Float64 mono[ 4 ] = { t * t * t, t * t, t, 1.0 };
        if ( j >= 0 && j <= 3 )
            y = mono[ 0 ] * m[ 0 ][ 3 - j ] + mono[ 1 ] * m[ 1 ][ 3 - j ] + mono[ 2 ] * m[ 2 ][ 3 - j ] + mono[ 3 ] * m[ 3 ][ 3 - j ];
    }
    return y * 1.5;
}

/** ACES2065-1 (AP0) to the display linear Rec.709 of the sRGB 100 nits dim surround output transform; input and output relative to white 1 */
void
AcesRrtOdt( const Float64 ap0In[ 3 ], Float64 rec709Out[ 3 ] )
{GUCEF_TRACE;

    Float64 aces[ 3 ] = { ap0In[ 0 ], ap0In[ 1 ], ap0In[ 2 ] };

    // RRT: glow and red modifier
    const Float64 maxC = aces[ 0 ] > aces[ 1 ] ? ( aces[ 0 ] > aces[ 2 ] ? aces[ 0 ] : aces[ 2 ] ) : ( aces[ 1 ] > aces[ 2 ] ? aces[ 1 ] : aces[ 2 ] );
    const Float64 minC = aces[ 0 ] < aces[ 1 ] ? ( aces[ 0 ] < aces[ 2 ] ? aces[ 0 ] : aces[ 2 ] ) : ( aces[ 1 ] < aces[ 2 ] ? aces[ 1 ] : aces[ 2 ] );
    const Float64 tiny = 1.0e-10;
    const Float64 sat = ( ( maxC > tiny ? maxC : tiny ) - ( minC > tiny ? minC : tiny ) ) / ( maxC > 1.0e-2 ? maxC : 1.0e-2 );
    const Float64 chroma = ::sqrt( Max0( aces[ 2 ] * ( aces[ 2 ] - aces[ 1 ] ) + aces[ 1 ] * ( aces[ 1 ] - aces[ 0 ] ) + aces[ 0 ] * ( aces[ 0 ] - aces[ 2 ] ) ) );
    const Float64 yc = ( aces[ 2 ] + aces[ 1 ] + aces[ 0 ] + 1.75 * chroma ) / 3.0;
    const Float64 x = ( sat - 0.4 ) / 0.2;
    const Float64 tt = Max0( 1.0 - ::fabs( x / 2.0 ) );
    const Float64 sigmoid = ( 1.0 + ( x > 0.0 ? 1.0 : ( x < 0.0 ? -1.0 : 0.0 ) ) * ( 1.0 - tt * tt ) ) / 2.0;
    const Float64 glowGain = 0.05 * sigmoid, glowMid = 0.08;
    Float64 glow;
    if ( yc <= 2.0 / 3.0 * glowMid )
        glow = glowGain;
    else if ( yc >= 2.0 * glowMid )
        glow = 0.0;
    else
        glow = glowGain * ( glowMid / yc - 0.5 );
    for ( UInt32 i=0; i<3; ++i )
        aces[ i ] *= 1.0 + glow;

    if ( !( aces[ 0 ] == aces[ 1 ] && aces[ 1 ] == aces[ 2 ] ) )
    {
        Float64 hue = ( 180.0 / Pi ) * ::atan2( ::sqrt( 3.0 ) * ( aces[ 1 ] - aces[ 2 ] ), 2.0 * aces[ 0 ] - aces[ 1 ] - aces[ 2 ] );
        if ( hue < 0.0 )
            hue += 360.0;
        if ( hue > 180.0 )
            hue -= 360.0;
        const Float64 hueWeight = CubicBasisShaper( hue, 135.0 );
        aces[ 0 ] = aces[ 0 ] + hueWeight * sat * ( 0.03 - aces[ 0 ] ) * ( 1.0 - 0.82 );
    }

    // to the rendering space, global desaturation, tonescale per channel, back to the output colour encoding
    for ( UInt32 i=0; i<3; ++i )
        aces[ i ] = MATH::Clamp< Float64 >( aces[ i ], 0.0, 65504.0 * 2.0 );
    Float64 rgb[ 3 ];
    MulMat( Ap0ToAp1, aces, rgb );
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = MATH::Clamp< Float64 >( rgb[ i ], 0.0, 65504.0 );
    MulMat( AcesRrtSat, rgb, rgb );
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = RrtSpline( rgb[ i ] );

    // ODT: the output tonescale in the rendering space, cinema white and black to display, dim surround, saturation, to the display primaries
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = OdtSpline( rgb[ i ] );
    const Float64 cinemaWhite = 48.0, cinemaBlack = 0.02;
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = ( rgb[ i ] - cinemaBlack ) / ( cinemaWhite - cinemaBlack );

    Float64 xyz[ 3 ];
    MulMat( Ap1ToXyz, rgb, xyz );
    const Float64 sum = xyz[ 0 ] + xyz[ 1 ] + xyz[ 2 ];
    const Float64 divisor = 0.0 == sum ? 1.0e-10 : sum;
    const Float64 cx = xyz[ 0 ] / divisor, cy = xyz[ 1 ] / divisor;
    const Float64 lum = ::pow( Max0( xyz[ 1 ] ), 0.9811 );
    const Float64 cyc = cy > 1.0e-10 ? cy : 1.0e-10;
    xyz[ 0 ] = cx * lum / cyc;
    xyz[ 1 ] = lum;
    xyz[ 2 ] = ( 1.0 - cx - cy ) * lum / cyc;
    MulMat( XyzToAp1, xyz, rgb );
    MulMat( AcesOdtSat, rgb, rgb );
    MulMat( Ap1ToXyz, rgb, xyz );
    MulMat( XyzD60ToRec709, xyz, rec709Out );
    for ( UInt32 i=0; i<3; ++i )
        rec709Out[ i ] = MATH::Clamp01< Float64 >( rec709Out[ i ] );
}

// ---- the lookup table of the source ----

Float64
SampleCube( const CColourGradingLut::TFloatVector& texels, UInt32 size, Float64 r, Float64 g, Float64 b, UInt32 channel )
{GUCEF_TRACE;

    const Float64 scale = (Float64) ( size - 1 );
    const Float64 fr = MATH::Clamp01< Float64 >( r ) * scale, fg = MATH::Clamp01< Float64 >( g ) * scale, fb = MATH::Clamp01< Float64 >( b ) * scale;
    UInt32 r0 = (UInt32) fr, g0 = (UInt32) fg, b0 = (UInt32) fb;
    if ( r0 > size - 2 ) r0 = size - 2;
    if ( g0 > size - 2 ) g0 = size - 2;
    if ( b0 > size - 2 ) b0 = size - 2;
    const Float64 tr = fr - r0, tg = fg - g0, tb = fb - b0;
    Float64 result = 0.0;
    for ( UInt32 corner=0; corner<8; ++corner )
    {
        const UInt32 dr = corner & 1, dg = ( corner >> 1 ) & 1, db = ( corner >> 2 ) & 1;
        const Float64 w = ( dr ? tr : 1.0 - tr ) * ( dg ? tg : 1.0 - tg ) * ( db ? tb : 1.0 - tb );
        const size_t index = ( ( (size_t) ( b0 + db ) * size + ( g0 + dg ) ) * size + ( r0 + dr ) ) * 3 + channel;
        result += w * (Float64) texels[ index ];
    }
    return result;
}

// ---- the whole chain ----

struct SChain
{
    TMat3 whiteBalance;
    bool hasColourFilter;
    Float64 colourFilter[ 3 ];
    bool hasHueShift;
    TMat3 hueShift;
    SGradeValues shadows;                       // the global grade and the grade of the range combined
    SGradeValues midtones;
    SGradeValues highlights;
    bool hasGrade;
    Float64 shadowsMax;
    Float64 highlightsMin;
    Float64 highlightsMax;
    CLookSettings::ETonemapper tonemapper;
    SUnrealFilm filmic;
    Float64 expandGamut;
    TMat3 expandMatrix;
    Float64 blueCorrection;
    TMat3 blueInverse;
    SHableCurve hable;
    const CColourGradingLut::TFloatVector* sourceLut;
    UInt32 sourceLutSize;
    Float64 sourceLutIntensity;

    void Prepare( const CLookSettings& s, const CColourGradingLut::TFloatVector& lut, UInt32 lutSize )
    {
        if ( CLookSettings::WHITEBALANCE_UNITY == s.whiteBalanceModel )
            BuildUnityWhiteBalance( s.whiteTemperature, s.whiteTint, whiteBalance );
        else
            BuildUnrealWhiteBalance( s.whiteTemperature, s.whiteTint, whiteBalance );

        hasColourFilter = s.colourFilter[ 0 ] != 1.0f || s.colourFilter[ 1 ] != 1.0f || s.colourFilter[ 2 ] != 1.0f;
        for ( UInt32 i=0; i<3; ++i )
            colourFilter[ i ] = s.colourFilter[ i ];

        hasHueShift = 0.0f != s.hueShift;
        if ( hasHueShift )
        {
            const Float64 angle = (Float64) s.hueShift * Pi / 180.0;
            const Float64 c = ::cos( angle ), sn = ::sin( angle ), k = 1.0 / 3.0, r3 = 1.0 / ::sqrt( 3.0 );
            // rotation about the grey axis ( 1, 1, 1 ): Rodrigues' formula
            const Float64 d = ( 1.0 - c ) * k;
            hueShift[ 0 ] = c + d;            hueShift[ 1 ] = d - sn * r3;      hueShift[ 2 ] = d + sn * r3;
            hueShift[ 3 ] = d + sn * r3;      hueShift[ 4 ] = c + d;            hueShift[ 5 ] = d - sn * r3;
            hueShift[ 6 ] = d - sn * r3;      hueShift[ 7 ] = d + sn * r3;      hueShift[ 8 ] = c + d;
        }

        SGradeValues globalGrade, shadowsOnly, midtonesOnly, highlightsOnly;
        globalGrade.Set( s.saturation, s.contrast, s.gamma, s.gain, s.offset );
        shadowsOnly.Set( s.shadows[ CLookSettings::RANGEVALUE_SATURATION ], s.shadows[ CLookSettings::RANGEVALUE_CONTRAST ], s.shadows[ CLookSettings::RANGEVALUE_GAMMA ], s.shadows[ CLookSettings::RANGEVALUE_GAIN ], s.shadows[ CLookSettings::RANGEVALUE_OFFSET ] );
        midtonesOnly.Set( s.midtones[ CLookSettings::RANGEVALUE_SATURATION ], s.midtones[ CLookSettings::RANGEVALUE_CONTRAST ], s.midtones[ CLookSettings::RANGEVALUE_GAMMA ], s.midtones[ CLookSettings::RANGEVALUE_GAIN ], s.midtones[ CLookSettings::RANGEVALUE_OFFSET ] );
        highlightsOnly.Set( s.highlights[ CLookSettings::RANGEVALUE_SATURATION ], s.highlights[ CLookSettings::RANGEVALUE_CONTRAST ], s.highlights[ CLookSettings::RANGEVALUE_GAMMA ], s.highlights[ CLookSettings::RANGEVALUE_GAIN ], s.highlights[ CLookSettings::RANGEVALUE_OFFSET ] );
        shadows.Combine( globalGrade, shadowsOnly );
        midtones.Combine( globalGrade, midtonesOnly );
        highlights.Combine( globalGrade, highlightsOnly );
        hasGrade = !shadows.isNeutral || !midtones.isNeutral || !highlights.isNeutral;
        shadowsMax = s.shadowsMax;
        highlightsMin = s.highlightsMin;
        highlightsMax = s.highlightsMax;

        tonemapper = s.tonemapper;
        filmic.Set( s );
        hable.Set( s.filmToe, s.filmSlope, s.filmShoulder, s.filmBlackClip, s.filmWhiteClip, s.customCurveGamma );

        // Unreal: bright saturated colours are pushed out to a gamut between P3 and AP1 by reading the sRGB values as the
        // primaries of a wide gamut ( x y: red 0.6965 0.3065, green 0.245 0.718, blue 0.1302 0.0456, white 0.3127 0.3290 )
        expandGamut = Max0( s.expandGamut );
        {
            const Float64 red[ 2 ] = { 0.6965, 0.3065 }, green[ 2 ] = { 0.245, 0.718 }, blue[ 2 ] = { 0.1302, 0.0456 }, white[ 2 ] = { 0.3127, 0.3290 };
            TMat3 wideToXyz, wideToAp1;
            PrimariesToXyz( red, green, blue, white, wideToXyz );
            MulMatMat( XyzToAp1, wideToXyz, wideToAp1 );
            MulMatMat( wideToAp1, Ap1ToRec709, expandMatrix );
        }
        blueCorrection = MATH::Clamp01< Float64 >( s.blueCorrection );
        InvertMat( BlueCorrect, blueInverse );

        sourceLut = GUCEF_NULL;
        sourceLutSize = 0;
        sourceLutIntensity = 0.0;
        if ( !s.gradingLutTexture.IsNULLOrEmpty() && lutSize >= 2 && lut.size() == (size_t) lutSize * lutSize * lutSize * 3 && s.gradingLutIntensity > 0.0f )
        {
            sourceLut = &lut;
            sourceLutSize = lutSize;
            sourceLutIntensity = MATH::Clamp01< Float64 >( s.gradingLutIntensity );
        }
    }

    /** The colour in ACEScg: Unreal's expansion of the gamut, blended by the amount that grows with the chroma and the luminance */
    void ExpandGamut( Float64 c[ 3 ] ) const
    {
        const Float64 luma = Ap1Luma[ 0 ] * c[ 0 ] + Ap1Luma[ 1 ] * c[ 1 ] + Ap1Luma[ 2 ] * c[ 2 ];
        if ( !( luma > 0.0 ) || !( expandGamut > 0.0 ) )
            return;
        Float64 distanceSqr = 0.0;
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float64 d = c[ i ] / luma - 1.0;
            distanceSqr += d * d;
        }
        const Float64 amount = ( 1.0 - ::pow( 2.0, -4.0 * distanceSqr ) ) * ( 1.0 - ::pow( 2.0, -4.0 * expandGamut * luma * luma ) );
        Float64 expanded[ 3 ];
        MulMat( expandMatrix, c, expanded );
        for ( UInt32 i=0; i<3; ++i )
            c[ i ] += ( expanded[ i ] - c[ i ] ) * amount;
    }

    void Apply( const Float32 rgbIn[ 3 ], Float32 rgbOut[ 3 ] ) const
    {
        Float64 c[ 3 ] = { Max0( (Float64) rgbIn[ 0 ] ), Max0( (Float64) rgbIn[ 1 ] ), Max0( (Float64) rgbIn[ 2 ] ) };

        MulMat( whiteBalance, c, c );
        if ( hasColourFilter )
            for ( UInt32 i=0; i<3; ++i )
                c[ i ] *= colourFilter[ i ];
        MulMat( Rec709ToAp1, c, c );
        for ( UInt32 i=0; i<3; ++i )
            c[ i ] = Max0( c[ i ] );
        if ( hasHueShift )
        {
            MulMat( hueShift, c, c );
            for ( UInt32 i=0; i<3; ++i )
                c[ i ] = Max0( c[ i ] );
        }

        if ( CLookSettings::TONEMAPPER_UNREAL_FILMIC == tonemapper )
            ExpandGamut( c );

        if ( hasGrade )
        {
            // the three grades weighed by the luminance of the colour that goes in
            const Float64 luma = Ap1Luma[ 0 ] * c[ 0 ] + Ap1Luma[ 1 ] * c[ 1 ] + Ap1Luma[ 2 ] * c[ 2 ];
            const Float64 ws = 1.0 - SmoothStep( 0.0, shadowsMax, luma );
            const Float64 wh = SmoothStep( highlightsMin, highlightsMax, luma );
            const Float64 wm = 1.0 - ws - wh;
            Float64 s[ 3 ] = { c[ 0 ], c[ 1 ], c[ 2 ] }, m[ 3 ] = { c[ 0 ], c[ 1 ], c[ 2 ] }, h[ 3 ] = { c[ 0 ], c[ 1 ], c[ 2 ] };
            ApplyGrade( shadows, s );
            ApplyGrade( midtones, m );
            ApplyGrade( highlights, h );
            for ( UInt32 i=0; i<3; ++i )
                c[ i ] = s[ i ] * ws + m[ i ] * wm + h[ i ] * wh;
        }
        for ( UInt32 i=0; i<3; ++i )
            c[ i ] = Max0( c[ i ] );

        switch ( tonemapper )
        {
            case CLookSettings::TONEMAPPER_ACES:
            {
                Float64 ap0[ 3 ];
                MulMat( Ap1ToAp0, c, ap0 );
                AcesRrtOdt( ap0, c );
                break;
            }
            case CLookSettings::TONEMAPPER_UNREAL_FILMIC:
            {
                // the blue correction wraps the tonemapper: the matrix before it, its inverse after it, by the amount of the setting
                if ( blueCorrection > 0.0 )
                {
                    Float64 corrected[ 3 ];
                    MulMat( BlueCorrect, c, corrected );
                    for ( UInt32 i=0; i<3; ++i )
                        c[ i ] += ( corrected[ i ] - c[ i ] ) * blueCorrection;
                }
                filmic.Apply( c );
                if ( blueCorrection > 0.0 )
                {
                    Float64 corrected[ 3 ];
                    MulMat( blueInverse, c, corrected );
                    for ( UInt32 i=0; i<3; ++i )
                        c[ i ] += ( corrected[ i ] - c[ i ] ) * blueCorrection;
                }
                MulMat( Ap1ToRec709, c, c );
                for ( UInt32 i=0; i<3; ++i )
                    c[ i ] = Max0( c[ i ] );
                break;
            }
            case CLookSettings::TONEMAPPER_NEUTRAL:
            {
                MulMat( Ap1ToRec709, c, c );
                for ( UInt32 i=0; i<3; ++i )
                    c[ i ] = NeutralTonemap( c[ i ] );
                break;
            }
            case CLookSettings::TONEMAPPER_CUSTOM:
            {
                MulMat( Ap1ToRec709, c, c );
                for ( UInt32 i=0; i<3; ++i )
                    c[ i ] = hable.Apply( Max0( c[ i ] ) );
                break;
            }
            case CLookSettings::TONEMAPPER_NONE:
            default:
            {
                MulMat( Ap1ToRec709, c, c );
                break;
            }
        }
        for ( UInt32 i=0; i<3; ++i )
            c[ i ] = MATH::Clamp01< Float64 >( c[ i ] );

        if ( GUCEF_NULL != sourceLut )
        {
            // the lookup table of the source is authored on the display encoded colour
            const Float64 e0 = MATH::LinearToSrgb< Float64 >( c[ 0 ] ), e1 = MATH::LinearToSrgb< Float64 >( c[ 1 ] ), e2 = MATH::LinearToSrgb< Float64 >( c[ 2 ] );
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float64 graded = MATH::SrgbToLinear< Float64 >( SampleCube( *sourceLut, sourceLutSize, e0, e1, e2, i ) );
                c[ i ] = c[ i ] + ( graded - c[ i ] ) * sourceLutIntensity;
            }
        }

        for ( UInt32 i=0; i<3; ++i )
            rgbOut[ i ] = (Float32) MATH::Clamp01< Float64 >( c[ i ] );
    }
};

}

/*-------------------------------------------------------------------------*/

CColourGradingLut::CColourGradingLut( void )
    : m_texels()
    , m_sourceLut()
    , m_sourceLutSize( 0 )
    , m_baked( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CColourGradingLut::~CColourGradingLut()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CColourGradingLut::ShaperEncode( Float32 linearValue )
{GUCEF_TRACE;

    const Float64 value = linearValue > 1.0e-12f ? (Float64) linearValue : 1.0e-12;
    const Float64 ev = Log2( value / MidGrey );
    return (Float32) MATH::Clamp01< Float64 >( ( ev - ShaperMinEv ) / ( (Float64) ShaperMaxEv - ShaperMinEv ) );
}

/*-------------------------------------------------------------------------*/

Float32
CColourGradingLut::ShaperDecode( Float32 encodedValue )
{GUCEF_TRACE;

    const Float64 ev = ShaperMinEv + MATH::Clamp01< Float64 >( encodedValue ) * ( (Float64) ShaperMaxEv - ShaperMinEv );
    return (Float32) ( MidGrey * ::pow( 2.0, ev ) );
}

/*-------------------------------------------------------------------------*/

bool
CColourGradingLut::SetSourceLut( const TFloatVector& texels, UInt32 size, CORE::CString& problem )
{GUCEF_TRACE;

    if ( size < 2 )
    {
        problem = "CColourGradingLut::SetSourceLut: the lookup table needs at least 2 texels per side";
        return false;
    }
    if ( texels.size() != (size_t) size * size * size * 3 )
    {
        problem = "CColourGradingLut::SetSourceLut: the lookup table does not hold size x size x size RGB triples";
        return false;
    }
    m_sourceLut = texels;
    m_sourceLutSize = size;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CColourGradingLut::ClearSourceLut( void )
{GUCEF_TRACE;

    m_sourceLut.clear();
    m_sourceLutSize = 0;
}

/*-------------------------------------------------------------------------*/

bool
CColourGradingLut::Bake( const CLookSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !settings.Validate( problem ) )
        return false;

    SChain chain;
    chain.Prepare( settings, m_sourceLut, m_sourceLutSize );

    TFloatVector texels;
    texels.resize( (size_t) LutSize * LutSize * LutSize * 3 );
    Float32 axis[ LutSize ];
    for ( UInt32 i=0; i<LutSize; ++i )
        axis[ i ] = ShaperDecode( (Float32) i / (Float32) ( LutSize - 1 ) );

    size_t index = 0;
    for ( UInt32 b=0; b<LutSize; ++b )
    {
        for ( UInt32 g=0; g<LutSize; ++g )
        {
            for ( UInt32 r=0; r<LutSize; ++r )
            {
                const Float32 in[ 3 ] = { axis[ r ], axis[ g ], axis[ b ] };
                chain.Apply( in, &texels[ index ] );
                index += 3;
            }
        }
    }
    m_texels.swap( texels );
    m_baked = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CColourGradingLut::Evaluate( const CLookSettings& settings, const Float32 rgbIn[ 3 ], Float32 rgbOut[ 3 ], CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !settings.Validate( problem ) )
        return false;
    if ( !IsFiniteValue( rgbIn[ 0 ] ) || !IsFiniteValue( rgbIn[ 1 ] ) || !IsFiniteValue( rgbIn[ 2 ] ) )
    {
        problem = "CColourGradingLut::Evaluate: the input colour is not a finite number";
        return false;
    }
    SChain chain;
    chain.Prepare( settings, m_sourceLut, m_sourceLutSize );
    chain.Apply( rgbIn, rgbOut );
    return true;
}

/*-------------------------------------------------------------------------*/

const CColourGradingLut::TFloatVector&
CColourGradingLut::GetTexels( void ) const
{GUCEF_TRACE;

    return m_texels;
}

/*-------------------------------------------------------------------------*/

bool
CColourGradingLut::IsBaked( void ) const
{GUCEF_TRACE;

    return m_baked;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
