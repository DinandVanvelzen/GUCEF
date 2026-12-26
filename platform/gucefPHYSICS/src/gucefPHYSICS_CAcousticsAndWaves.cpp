/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CAcousticsAndWaves.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ACOUSTICS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeSoundPressureLevelDB( Float64 rmsPressurePa, Float64 refPressurePa )
{
    if ( rmsPressurePa <= 0.0 || refPressurePa <= 0.0 ) return 0.0;
    return 20.0 * log10( rmsPressurePa / refPressurePa );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeSoundIntensityLevelDB( Float64 intensityWM2, Float64 refIntensityWM2 )
{
    if ( intensityWM2 <= 0.0 || refIntensityWM2 <= 0.0 ) return 0.0;
    return 10.0 * log10( intensityWM2 / refIntensityWM2 );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeAcousticImpedance( Float64 densityKgM3, Float64 speedOfSoundMS )
{
    if ( densityKgM3 <= 0.0 || speedOfSoundMS <= 0.0 ) return 0.0;
    return densityKgM3 * speedOfSoundMS;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeAcousticReflectionCoeff( Float64 z1, Float64 z2 )
{
    const Float64 sum = z1 + z2;
    if ( sum <= 0.0 ) return 0.0;
    const Float64 r = ( z2 - z1 ) / sum;
    return r * r;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeAcousticTransmissionCoeff( Float64 z1, Float64 z2 )
{
    const Float64 sum = z1 + z2;
    if ( sum <= 0.0 ) return 0.0;
    return ( 4.0 * z1 * z2 ) / ( sum * sum );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeSabineRT60( Float64 roomVolumeM3, Float64 equivalentAbsorptionAreaM2 )
{
    if ( roomVolumeM3 <= 0.0 || equivalentAbsorptionAreaM2 <= 0.0 ) return 0.0;
    return ( 0.161 * roomVolumeM3 ) / equivalentAbsorptionAreaM2;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeEyringRT60( Float64 roomVolumeM3, Float64 surfaceAreaM2, Float64 avgAbsorptionCoeff )
{
    if ( roomVolumeM3 <= 0.0 || surfaceAreaM2 <= 0.0 || avgAbsorptionCoeff <= 0.0 || avgAbsorptionCoeff >= 1.0 )
        return 0.0;
    return ( 0.161 * roomVolumeM3 ) / ( -surfaceAreaM2 * log( 1.0 - avgAbsorptionCoeff ) );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeAcousticDopplerFreqHz( Float64 sourceFreqHz, Float64 waveSpeedMS, Float64 observerSpeedTowardMS, Float64 sourceSpeedTowardMS )
{
    const Float64 den = waveSpeedMS - sourceSpeedTowardMS;
    if ( sourceFreqHz <= 0.0 || waveSpeedMS <= 0.0 || den <= 0.0 ) return 0.0;
    return sourceFreqHz * ( ( waveSpeedMS + observerSpeedTowardMS ) / den );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeHelmholtzResonanceHz( Float64 speedOfSoundMS, Float64 neckAreaM2, Float64 cavityVolumeM3, Float64 effectiveNeckLengthM )
{
    const Float64 denom = cavityVolumeM3 * effectiveNeckLengthM;
    if ( speedOfSoundMS <= 0.0 || neckAreaM2 <= 0.0 || denom <= 0.0 ) return 0.0;
    return ( speedOfSoundMS / CAstroConstants::TwoPi() ) * sqrt( neckAreaM2 / denom );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeStringHarmonicFreqHz( UInt32 modeN, Float64 lengthM, Float64 tensionN, Float64 linearDensityKgM )
{
    if ( modeN == 0U || lengthM <= 0.0 || tensionN <= 0.0 || linearDensityKgM <= 0.0 ) return 0.0;
    return ( static_cast< Float64 >( modeN ) / ( 2.0 * lengthM ) ) * sqrt( tensionN / linearDensityKgM );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WAVE OPTICS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeThinLensImageDistanceM( Float64 focalLengthM, Float64 objectDistanceM )
{
    if ( fabs( focalLengthM ) <= 1e-18 || fabs( objectDistanceM ) <= 1e-18 ) return 0.0;
    const Float64 inv = ( 1.0 / focalLengthM ) - ( 1.0 / objectDistanceM );
    if ( fabs( inv ) <= 1e-18 ) return 0.0;
    return 1.0 / inv;
}

/*-------------------------------------------------------------------------*/

SFresnelReflectance
CAcousticsAndWaves::ComputeFresnelReflectance( Float64 n1, Float64 n2, Float64 incidentRad )
{
    SFresnelReflectance out;
    if ( n1 <= 0.0 || n2 <= 0.0 ) return out;

    const Float64 cosI = cos( incidentRad );
    const Float64 sinI = sin( incidentRad );
    const Float64 sinT = ( n1 / n2 ) * sinI;
    if ( fabs( sinT ) >= 1.0 )
    {
        out.rs = 1.0;
        out.rp = 1.0;
        out.rUnpolarized = 1.0;
        out.ts = 0.0;
        out.tp = 0.0;
        out.totalInternalReflection = true;
        return out;
    }

    const Float64 cosT = sqrt( 1.0 - sinT * sinT );
    const Float64 rsAmp = ( n1 * cosI - n2 * cosT ) / ( n1 * cosI + n2 * cosT );
    const Float64 rpAmp = ( n2 * cosI - n1 * cosT ) / ( n2 * cosI + n1 * cosT );
    out.rs = rsAmp * rsAmp;
    out.rp = rpAmp * rpAmp;
    out.rUnpolarized = 0.5 * ( out.rs + out.rp );
    out.ts = 1.0 - out.rs;
    out.tp = 1.0 - out.rp;
    return out;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeSingleSlitDiffractionIntensity( Float64 i0, Float64 slitWidthM, Float64 wavelengthM, Float64 angleRad )
{
    if ( wavelengthM <= 0.0 ) return 0.0;
    const Float64 beta = ( CAstroConstants::Pi() * slitWidthM * sin( angleRad ) ) / wavelengthM;
    const Float64 sinc = ( fabs( beta ) < 1e-12 ) ? 1.0 : ( sin( beta ) / beta );
    return i0 * sinc * sinc;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeDoubleSlitIntensity( Float64 i0, Float64 slitSepM, Float64 slitWidthM, Float64 wavelengthM, Float64 angleRad )
{
    if ( wavelengthM <= 0.0 ) return 0.0;
    const Float64 env = ComputeSingleSlitDiffractionIntensity( i0, slitWidthM, wavelengthM, angleRad );
    const Float64 delta = ( CAstroConstants::Pi() * slitSepM * sin( angleRad ) ) / wavelengthM;
    const Float64 c = cos( delta );
    return env * c * c;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeRayleighResolutionRad( Float64 wavelengthM, Float64 apertureDiameterM )
{
    if ( wavelengthM <= 0.0 || apertureDiameterM <= 0.0 ) return 0.0;
    return ( 1.22 * wavelengthM ) / apertureDiameterM;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeFabryPerotTransmission( Float64 mirrorReflectivityR, Float64 roundTripPhaseRad )
{
    if ( mirrorReflectivityR < 0.0 || mirrorReflectivityR >= 1.0 ) return 0.0;
    const Float64 finesseCoeff = ( 4.0 * mirrorReflectivityR ) / ( ( 1.0 - mirrorReflectivityR ) * ( 1.0 - mirrorReflectivityR ) );
    const Float64 s = sin( 0.5 * roundTripPhaseRad );
    return 1.0 / ( 1.0 + finesseCoeff * s * s );
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeGaussianBeamRayleighRangeM( Float64 waistRadiusM, Float64 wavelengthM )
{
    if ( waistRadiusM <= 0.0 || wavelengthM <= 0.0 ) return 0.0;
    return ( CAstroConstants::Pi() * waistRadiusM * waistRadiusM ) / wavelengthM;
}

/*-------------------------------------------------------------------------*/

Float64
CAcousticsAndWaves::ComputeGaussianBeamRadiusM( Float64 waistRadiusM, Float64 zM, Float64 rayleighRangeM )
{
    if ( waistRadiusM <= 0.0 || rayleighRangeM <= 0.0 ) return 0.0;
    const Float64 ratio = zM / rayleighRangeM;
    return waistRadiusM * sqrt( 1.0 + ratio * ratio );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      1D PDE SOLVERS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAcousticsAndWaves::StepWaveEquation1D(
    const GUCEF::vector< Float64 >& uPrev,
    const GUCEF::vector< Float64 >& uCurr,
    GUCEF::vector< Float64 >& uNext,
    Float64 waveSpeedMS,
    Float64 dxM,
    Float64 dtS )
{
    const size_t n = uCurr.size();
    if ( n < 3U || uPrev.size() != n || dxM <= 0.0 || dtS <= 0.0 || waveSpeedMS < 0.0 )
        return false;

    const Float64 cfl = ( waveSpeedMS * dtS ) / dxM;
    if ( cfl > 1.0 + 1e-12 )
        return false;

    const Float64 cfl2 = cfl * cfl;
    uNext.resize( n );
    uNext[ 0 ] = uCurr[ 0 ];
    uNext[ n - 1U ] = uCurr[ n - 1U ];
    for ( size_t i = 1U; i + 1U < n; ++i )
    {
        uNext[ i ] = 2.0 * uCurr[ i ] - uPrev[ i ] + cfl2 * ( uCurr[ i + 1U ] - 2.0 * uCurr[ i ] + uCurr[ i - 1U ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAcousticsAndWaves::StepHeatEquation1DCrankNicolson( GUCEF::vector< Float64 >& temp, Float64 diffusivityM2S, Float64 dxM, Float64 dtS )
{
    const size_t n = temp.size();
    if ( n < 3U || diffusivityM2S < 0.0 || dxM <= 0.0 || dtS <= 0.0 )
        return false;

    const Float64 r = ( diffusivityM2S * dtS ) / ( 2.0 * dxM * dxM );
    const size_t m = n - 2U;
    GUCEF::vector< Float64 > rhs( m );
    GUCEF::vector< Float64 > cPrime( m );
    GUCEF::vector< Float64 > dPrime( m );

    const Float64 diag = 1.0 + 2.0 * r;
    const Float64 off = -r;

    for ( size_t k = 0U; k < m; ++k )
    {
        const size_t i = k + 1U;
        rhs[ k ] = r * temp[ i - 1U ] + ( 1.0 - 2.0 * r ) * temp[ i ] + r * temp[ i + 1U ];
    }
    /* Include Dirichlet boundary contributions on left-hand side */
    rhs[ 0 ] += r * temp[ 0 ];
    rhs[ m - 1U ] += r * temp[ n - 1U ];

    for ( size_t k = 0U; k < m; ++k )
    {
        if ( k == 0U )
        {
            cPrime[ k ] = off / diag;
            dPrime[ k ] = rhs[ k ] / diag;
        }
        else
        {
            const Float64 denom = diag - off * cPrime[ k - 1U ];
            cPrime[ k ] = off / denom;
            dPrime[ k ] = ( rhs[ k ] - off * dPrime[ k - 1U ] ) / denom;
        }
    }

    temp[ n - 2U ] = dPrime[ m - 1U ];
    for ( Int32 k = static_cast< Int32 >( m ) - 2; k >= 0; --k )
    {
        const size_t ku = static_cast< size_t >( k );
        temp[ ku + 1U ] = dPrime[ ku ] - cPrime[ ku ] * temp[ ku + 2U ];
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
