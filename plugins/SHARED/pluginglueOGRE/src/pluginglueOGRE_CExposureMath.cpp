/*
 *  pluginglueOGRE: the exposure formulas: EV100, the exposure scale, the physical camera, adaptation and metering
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H
#include "pluginglueOGRE_CExposureMath.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H ? */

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

namespace {

const Float64 Pi = 3.14159265358979323846;
const Float64 LuminanceCalibration = 12.5;      // the reflected light meter constant K of the exposure formulas
const Float64 ExposureHeadroom = 1.2;           // the saturation based sensitivity factor of the pre-exposure scale
const Float64 MinMeteredLuminance = 1.0e-9;     // an average luminance of zero meters as the darkest scene

inline Float64
Log2( Float64 value )
{
    return ::log( value ) / ::log( 2.0 );
}

}

/*-------------------------------------------------------------------------*/

const Float32 CExposureMath::RectLightPowerScalePerLuminance = 0.25f;

/*-------------------------------------------------------------------------*/

bool
CExposureMath::IsImplemented( void )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::Ev100FromLuminance( Float32 luminance )
{GUCEF_TRACE;

    const Float64 clamped = luminance > MinMeteredLuminance ? (Float64) luminance : MinMeteredLuminance;
    return (Float32) Log2( clamped * 100.0 / LuminanceCalibration );
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::LuminanceFromEv100( Float32 ev100 )
{GUCEF_TRACE;

    return (Float32) ( LuminanceCalibration / 100.0 * ::pow( 2.0, (Float64) ev100 ) );
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::ExposureScale( Float32 ev100, Float32 compensationEv )
{GUCEF_TRACE;

    return (Float32) ( ::pow( 2.0, (Float64) compensationEv - (Float64) ev100 ) / ExposureHeadroom );
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::Ev100FromCamera( Float32 fNumber, Float32 shutterSeconds, Float32 iso )
{GUCEF_TRACE;

    if ( !( fNumber > 0.0f ) || !( shutterSeconds > 0.0f ) || !( iso > 0.0f ) )
        return 0.0f;
    const Float64 n = fNumber;
    return (Float32) ( Log2( n * n / (Float64) shutterSeconds ) - Log2( (Float64) iso / 100.0 ) );
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::AdaptEv100( Float32 currentEv100, Float32 targetEv100, Float32 speedUp, Float32 speedDown, Float32 deltaSeconds )
{GUCEF_TRACE;

    // a higher EV100 is a darker image: the image gets brighter when the target is below the current exposure
    const Float32 speed = targetEv100 < currentEv100 ? speedUp : speedDown;
    if ( !( speed > 0.0f ) )
        return targetEv100;
    if ( !( deltaSeconds > 0.0f ) )
        return currentEv100;
    const Float64 blend = 1.0 - ::exp( - (Float64) deltaSeconds * (Float64) speed );
    return (Float32) ( (Float64) currentEv100 + ( (Float64) targetEv100 - (Float64) currentEv100 ) * blend );
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::TargetEv100( Float32 averageLuminance, Float32 minEv100, Float32 maxEv100 )
{GUCEF_TRACE;

    const Float32 lowest = minEv100 < maxEv100 ? minEv100 : maxEv100;
    const Float32 highest = minEv100 < maxEv100 ? maxEv100 : minEv100;
    Float32 ev100 = Ev100FromLuminance( averageLuminance );
    if ( ev100 < lowest )
        ev100 = lowest;
    if ( ev100 > highest )
        ev100 = highest;
    return ev100;
}

/*-------------------------------------------------------------------------*/

Float32
CExposureMath::ExposedLambert( Float32 albedo, Float32 illuminanceLux, Float32 ev100, Float32 compensationEv )
{GUCEF_TRACE;

    return (Float32) ( (Float64) albedo / Pi * (Float64) illuminanceLux * (Float64) ExposureScale( ev100, compensationEv ) );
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
