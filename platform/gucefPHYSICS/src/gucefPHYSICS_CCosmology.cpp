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

#include "gucefPHYSICS_CCosmology.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

class CCosmologyHelpers
{
    public:

    static Float64 EofZ( Float64 z, const SCosmologyParams& p )
    {
        const Float64 zp1 = 1.0 + z;
        const Float64 zp2 = zp1 * zp1;
        const Float64 val = p.omegaR * zp2 * zp2 + p.omegaM * zp2 * zp1 + p.omegaK * zp2 + p.omegaLambda;
        return ( val > 0.0 ) ? sqrt( val ) : 0.0;
    }

    static Float64 EofA( Float64 a, const SCosmologyParams& p )
    {
        const Float64 a2 = a * a;
        const Float64 a3 = a2 * a;
        const Float64 a4 = a2 * a2;
        const Float64 val = p.omegaR + p.omegaM * a + p.omegaK * a2 + p.omegaLambda * a4;
        return ( val > 0.0 ) ? sqrt( val ) / a2 : 0.0;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeH0SI( const SCosmologyParams& p )
{
    /* 1 km/s/Mpc = 1000 / (1e6 * pc_m) s^-1 */
    return ( p.h0KmSMpc * 1000.0 ) / ( 1.0e6 * CAstroConstants::Parsec() );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeHubbleParameterSI( Float64 z, const SCosmologyParams& p )
{
    if ( z < -0.999999 ) return 0.0;
    return ComputeH0SI( p ) * CCosmologyHelpers::EofZ( z, p );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeCriticalDensityKgM3( Float64 z, const SCosmologyParams& p )
{
    const Float64 h = ComputeHubbleParameterSI( z, p );
    return ( 3.0 * h * h ) / ( 8.0 * CAstroConstants::Pi() * CAstroConstants::G() );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeComovingDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    if ( z <= 0.0 || steps == 0U ) return 0.0;
    const Float64 h0 = ComputeH0SI( p );
    if ( h0 <= 0.0 ) return 0.0;

    const UInt32 n = ( steps & 1U ) ? ( steps + 1U ) : steps;
    const Float64 dz = z / static_cast< Float64 >( n );
    Float64 sum = 0.0;
    for ( UInt32 i = 0U; i <= n; ++i )
    {
        const Float64 zi = static_cast< Float64 >( i ) * dz;
        const Float64 e = CCosmologyHelpers::EofZ( zi, p );
        const Float64 f = ( e > 0.0 ) ? ( 1.0 / e ) : 0.0;
        const Float64 w = ( i == 0U || i == n ) ? 1.0 : ( ( i & 1U ) ? 4.0 : 2.0 );
        sum += w * f;
    }
    return ( CAstroConstants::SpeedOfLight() / h0 ) * ( dz / 3.0 ) * sum;
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeTransverseComovingDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    const Float64 dc = ComputeComovingDistanceM( z, p, steps );
    if ( fabs( p.omegaK ) < 1e-10 ) return dc;
    const Float64 h0 = ComputeH0SI( p );
    if ( h0 <= 0.0 ) return dc;
    const Float64 dH = CAstroConstants::SpeedOfLight() / h0;
    const Float64 sk = sqrt( fabs( p.omegaK ) );
    if ( p.omegaK > 0.0 )
        return ( dH / sk ) * sinh( sk * dc / dH );
    return ( dH / sk ) * sin( sk * dc / dH );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeLuminosityDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    return ( 1.0 + z ) * ComputeTransverseComovingDistanceM( z, p, steps );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeAngularDiameterDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    if ( z <= -1.0 ) return 0.0;
    return ComputeTransverseComovingDistanceM( z, p, steps ) / ( 1.0 + z );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeLookbackTimeS( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    if ( z <= 0.0 || steps == 0U ) return 0.0;
    const Float64 h0 = ComputeH0SI( p );
    if ( h0 <= 0.0 ) return 0.0;

    const UInt32 n = ( steps & 1U ) ? ( steps + 1U ) : steps;
    const Float64 dz = z / static_cast< Float64 >( n );
    Float64 sum = 0.0;
    for ( UInt32 i = 0U; i <= n; ++i )
    {
        const Float64 zi = static_cast< Float64 >( i ) * dz;
        const Float64 e = CCosmologyHelpers::EofZ( zi, p );
        const Float64 f = ( e > 0.0 ) ? ( 1.0 / ( ( 1.0 + zi ) * e ) ) : 0.0;
        const Float64 w = ( i == 0U || i == n ) ? 1.0 : ( ( i & 1U ) ? 4.0 : 2.0 );
        sum += w * f;
    }
    return ( 1.0 / h0 ) * ( dz / 3.0 ) * sum;
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeUniverseAgeAtRedshiftS( Float64 z, const SCosmologyParams& p, UInt32 steps )
{
    if ( z < 0.0 || steps == 0U ) return 0.0;
    const Float64 h0 = ComputeH0SI( p );
    if ( h0 <= 0.0 ) return 0.0;

    /* Change of variable u = sqrt(a), da = 2*u*du eliminates singularity at a=0 */
    const Float64 aMax = 1.0 / ( 1.0 + z );
    const Float64 uMax = sqrt( aMax );
    const UInt32 n = ( steps & 1U ) ? ( steps + 1U ) : steps;
    const Float64 du = uMax / static_cast< Float64 >( n );

    Float64 sum = 0.0;
    for ( UInt32 i = 0U; i <= n; ++i )
    {
        const Float64 u = static_cast< Float64 >( i ) * du;
        const Float64 u2 = u * u;
        const Float64 u4 = u2 * u2;
        const Float64 denomSq = p.omegaR + p.omegaM * u2 + p.omegaK * u4 + p.omegaLambda * u4 * u4;
        const Float64 f = ( denomSq > 0.0 ) ? ( 2.0 * u2 * u / sqrt( denomSq ) ) : 0.0;
        const Float64 w = ( i == 0U || i == n ) ? 1.0 : ( ( i & 1U ) ? 4.0 : 2.0 );
        sum += w * f;
    }
    return ( 1.0 / h0 ) * ( du / 3.0 ) * sum;
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeCMBTemperatureAtRedshiftK( Float64 z, const SCosmologyParams& p )
{
    return p.cmbTemp0K * ( 1.0 + z );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeDecelerationParameter( Float64 z, const SCosmologyParams& p )
{
    const Float64 e = CCosmologyHelpers::EofZ( z, p );
    const Float64 e2 = e * e;
    if ( e2 <= 0.0 ) return 0.0;
    const Float64 zp1 = 1.0 + z;
    const Float64 zp2 = zp1 * zp1;
    const Float64 num = 0.5 * p.omegaM * zp2 * zp1 + p.omegaR * zp2 * zp2 - p.omegaLambda;
    return num / e2;
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeJeansLengthM( Float64 tempK, Float64 densityKgM3, Float64 meanMolecularWeight )
{
    if ( tempK <= 0.0 || densityKgM3 <= 0.0 || meanMolecularWeight <= 0.0 ) return 0.0;
    const Float64 num = 15.0 * CAstroConstants::BoltzmannK() * tempK;
    const Float64 den = 4.0 * CAstroConstants::Pi() * CAstroConstants::G() * meanMolecularWeight * CQuantumConstants::ProtonMassKg() * densityKgM3;
    return sqrt( num / den );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeJeansMassKg( Float64 tempK, Float64 densityKgM3, Float64 meanMolecularWeight )
{
    const Float64 lamJ = ComputeJeansLengthM( tempK, densityKgM3, meanMolecularWeight );
    return ( 4.0 / 3.0 ) * CAstroConstants::Pi() * densityKgM3 * pow( 0.5 * lamJ, 3.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CCosmology::ComputeChandrasekharMassKg( Float64 electronsPerNucleonInvMuE )
{
    if ( electronsPerNucleonInvMuE <= 0.0 ) return 0.0;
    /* M_ch ~ 1.44 * (2 / mu_e)^2 M_sun */
    const Float64 ratio = 2.0 / electronsPerNucleonInvMuE;
    return 1.44 * ratio * ratio * CAstroConstants::SolarMass();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
