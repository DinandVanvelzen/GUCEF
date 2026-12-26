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

#include "gucefPHYSICS_CPlanetaryAtmosphere.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SAtmosphereSample
CPlanetaryAtmosphere::EvaluateUSStandard1976( Float64 geometricAltitudeM )
{
    static const Float64 r0 = 6356766.0;
    static const Float64 g0 = 9.80665;
    static const Float64 rAir = 287.05287;
    static const Float64 gamma = 1.4;
    static const Float64 suthBeta = 1.458e-6;
    static const Float64 suthS = 110.4;

    /* 7 geopotential layers up to 84.852 km (86 km geometric) */
    static const Float64 hBase[ 8 ] = {
        0.0, 11000.0, 20000.0, 32000.0, 47000.0, 51000.0, 71000.0, 84852.04584490575
    };
    static const Float64 tBase[ 7 ] = {
        288.15, 216.65, 216.65, 228.65, 270.65, 270.65, 214.65
    };
    static const Float64 lapse[ 7 ] = {
        -0.0065, 0.0, 0.0010, 0.0028, 0.0, -0.0028, -0.0020
    };
    static const Float64 pBase[ 7 ] = {
        101325.0, 22632.06397346291, 5474.8886696777745, 868.0186847552279,
        110.90630555496608, 66.93887311868738, 3.956420428040732
    };

    Float64 alt = geometricAltitudeM;
    if ( alt < 0.0 ) alt = 0.0;
    if ( alt > 1000000.0 ) alt = 1000000.0;

    const Float64 h = ( r0 * alt ) / ( r0 + alt );

    SAtmosphereSample sample;
    sample.altitudeM = geometricAltitudeM;
    sample.geopotentialAltitudeM = h;

    if ( h <= hBase[ 7 ] )
    {
        Int32 layer = 0;
        for ( Int32 i = 0; i < 7; ++i )
        {
            if ( h >= hBase[ i ] )
                layer = i;
        }

        const Float64 dh = h - hBase[ layer ];
        const Float64 t0 = tBase[ layer ];
        const Float64 p0 = pBase[ layer ];
        const Float64 L = lapse[ layer ];

        if ( fabs( L ) < 1e-12 )
        {
            sample.temperatureK = t0;
            sample.pressurePa = p0 * exp( -g0 * dh / ( rAir * t0 ) );
        }
        else
        {
            const Float64 t = t0 + L * dh;
            sample.temperatureK = t;
            sample.pressurePa = p0 * pow( t / t0, -g0 / ( rAir * L ) );
        }
        sample.scaleHeightM = ( rAir * sample.temperatureK ) / g0;
    }
    else
    {
        /* Smooth continuous exponential continuation above 86 km geometric */
        const Float64 tTop = tBase[ 6 ] + lapse[ 6 ] * ( hBase[ 7 ] - hBase[ 6 ] );
        const Float64 pTop = pBase[ 6 ] * pow( tTop / tBase[ 6 ], -g0 / ( rAir * lapse[ 6 ] ) );
        const Float64 dz = alt - 86000.0;
        const Float64 hScale0 = ( rAir * tTop ) / g0; /* ~5.48 km */
        /* Gradually increase effective scale height with altitude to mimic thermosphere */
        const Float64 hEff = hScale0 + 0.045 * dz;
        const Float64 tEff = tTop + ( 900.0 - tTop ) * ( 1.0 - exp( -dz / 120000.0 ) );
        sample.temperatureK = tEff;
        sample.scaleHeightM = hEff;
        sample.pressurePa = pTop * exp( -dz / hEff );
    }

    sample.densityKgM3 = sample.pressurePa / ( rAir * sample.temperatureK );
    sample.speedOfSoundMS = sqrt( gamma * rAir * sample.temperatureK );
    sample.dynamicViscosityPaS = ( suthBeta * pow( sample.temperatureK, 1.5 ) ) / ( sample.temperatureK + suthS );
    return sample;
}

/*-------------------------------------------------------------------------*/

SExponentialAtmosphereDesc
CPlanetaryAtmosphere::GetEarthExponentialDesc( void )
{
    SExponentialAtmosphereDesc d;
    d.surfacePressurePa = 101325.0;
    d.surfaceDensityKgM3 = 1.225;
    d.surfaceTempK = 288.15;
    d.scaleHeightM = 8500.0;
    d.gamma = 1.4;
    d.specificGasConstantR = 287.05287;
    d.planetRadiusM = CAstroConstants::EarthEquatorialRadius();
    return d;
}

/*-------------------------------------------------------------------------*/

SExponentialAtmosphereDesc
CPlanetaryAtmosphere::GetMarsExponentialDesc( void )
{
    SExponentialAtmosphereDesc d;
    d.surfacePressurePa = 610.0;
    d.surfaceDensityKgM3 = 0.020;
    d.surfaceTempK = 210.0;
    d.scaleHeightM = 11100.0;
    d.gamma = 1.29;
    d.specificGasConstantR = 188.92;
    d.planetRadiusM = CAstroConstants::MarsRadius();
    return d;
}

/*-------------------------------------------------------------------------*/

SExponentialAtmosphereDesc
CPlanetaryAtmosphere::GetVenusExponentialDesc( void )
{
    SExponentialAtmosphereDesc d;
    d.surfacePressurePa = 9.2e6;
    d.surfaceDensityKgM3 = 65.0;
    d.surfaceTempK = 737.0;
    d.scaleHeightM = 15900.0;
    d.gamma = 1.28;
    d.specificGasConstantR = 188.92;
    d.planetRadiusM = 6051800.0;
    return d;
}

/*-------------------------------------------------------------------------*/

SExponentialAtmosphereDesc
CPlanetaryAtmosphere::GetTitanExponentialDesc( void )
{
    SExponentialAtmosphereDesc d;
    d.surfacePressurePa = 146700.0;
    d.surfaceDensityKgM3 = 5.4;
    d.surfaceTempK = 93.7;
    d.scaleHeightM = 21000.0;
    d.gamma = 1.38;
    d.specificGasConstantR = 290.0;
    d.planetRadiusM = 2574700.0;
    return d;
}

/*-------------------------------------------------------------------------*/

SAtmosphereSample
CPlanetaryAtmosphere::EvaluateExponential( const SExponentialAtmosphereDesc& desc, Float64 altitudeM )
{
    SAtmosphereSample sample;
    sample.altitudeM = altitudeM;
    sample.geopotentialAltitudeM = altitudeM;
    sample.temperatureK = desc.surfaceTempK;
    sample.scaleHeightM = desc.scaleHeightM;

    if ( desc.scaleHeightM > 0.0 )
    {
        const Float64 factor = exp( -altitudeM / desc.scaleHeightM );
        sample.pressurePa = desc.surfacePressurePa * factor;
        sample.densityKgM3 = desc.surfaceDensityKgM3 * factor;
    }
    sample.speedOfSoundMS = ( desc.gamma > 0.0 && desc.specificGasConstantR > 0.0 && desc.surfaceTempK > 0.0 )
        ? sqrt( desc.gamma * desc.specificGasConstantR * desc.surfaceTempK )
        : 0.0;
    sample.dynamicViscosityPaS = ( 1.458e-6 * pow( desc.surfaceTempK, 1.5 ) ) / ( desc.surfaceTempK + 110.4 );
    return sample;
}

/*-------------------------------------------------------------------------*/

Float64
CPlanetaryAtmosphere::ComputeMachNumber( Float64 speedMS, Float64 speedOfSoundMS )
{
    if ( speedOfSoundMS <= 0.0 )
        return 0.0;
    return fabs( speedMS ) / speedOfSoundMS;
}

/*-------------------------------------------------------------------------*/

MATH::CTVector3D< Float64 >
CPlanetaryAtmosphere::ComputeDragForce( Float64 densityKgM3, const MATH::CTVector3D< Float64 >& relVelocityMS, Float64 dragCoeff, Float64 refAreaM2 )
{
    if ( densityKgM3 <= 0.0 || dragCoeff <= 0.0 || refAreaM2 <= 0.0 )
        return MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );

    const Float64 speedSq = relVelocityMS.x * relVelocityMS.x +
                            relVelocityMS.y * relVelocityMS.y +
                            relVelocityMS.z * relVelocityMS.z;
    if ( speedSq <= 0.0 )
        return MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );

    const Float64 speed = sqrt( speedSq );
    const Float64 k = -0.5 * densityKgM3 * dragCoeff * refAreaM2 * speed;
    return MATH::CTVector3D< Float64 >( k * relVelocityMS.x, k * relVelocityMS.y, k * relVelocityMS.z );
}

/*-------------------------------------------------------------------------*/

Float64
CPlanetaryAtmosphere::ComputeTerminalVelocity( Float64 massKg, Float64 localGravity, Float64 densityKgM3, Float64 dragCoeff, Float64 refAreaM2 )
{
    const Float64 denom = densityKgM3 * dragCoeff * refAreaM2;
    if ( massKg <= 0.0 || localGravity <= 0.0 || denom <= 0.0 )
        return 0.0;
    return sqrt( ( 2.0 * massKg * localGravity ) / denom );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
