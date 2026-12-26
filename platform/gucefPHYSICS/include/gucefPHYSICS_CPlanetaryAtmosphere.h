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

#ifndef GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H
#define GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_ASTROCONSTANTS_H
#include "gucefPHYSICS_AstroConstants.h"
#define GUCEF_PHYSICS_ASTROCONSTANTS_H
#endif /* GUCEF_PHYSICS_ASTROCONSTANTS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD atmospheric sample at a given altitude
struct SAtmosphereSample
{
    Float64 altitudeM;
    Float64 geopotentialAltitudeM;
    Float64 temperatureK;
    Float64 pressurePa;
    Float64 densityKgM3;
    Float64 speedOfSoundMS;
    Float64 dynamicViscosityPaS;
    Float64 scaleHeightM;

    SAtmosphereSample( void )
        : altitudeM( 0.0 )
        , geopotentialAltitudeM( 0.0 )
        , temperatureK( 0.0 )
        , pressurePa( 0.0 )
        , densityKgM3( 0.0 )
        , speedOfSoundMS( 0.0 )
        , dynamicViscosityPaS( 0.0 )
        , scaleHeightM( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD descriptor for an exponential planetary atmosphere
struct SExponentialAtmosphereDesc
{
    Float64 surfacePressurePa;
    Float64 surfaceDensityKgM3;
    Float64 surfaceTempK;
    Float64 scaleHeightM;
    Float64 gamma;
    Float64 specificGasConstantR;
    Float64 planetRadiusM;

    SExponentialAtmosphereDesc( void )
        : surfacePressurePa( 0.0 )
        , surfaceDensityKgM3( 0.0 )
        , surfaceTempK( 0.0 )
        , scaleHeightM( 1.0 )
        , gamma( 1.4 )
        , specificGasConstantR( 287.05287 )
        , planetRadiusM( 6378137.0 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Planetary atmosphere models (US Standard Atmosphere 1976 7-layer geopotential model +
 *  exponential continuation above 86 km, exponential presets for Earth/Mars/Venus/Titan)
 *  and aerodynamic drag/terminal velocity utilities.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPlanetaryAtmosphere
{
    public:

    static SAtmosphereSample EvaluateUSStandard1976( Float64 geometricAltitudeM );

    static SExponentialAtmosphereDesc GetEarthExponentialDesc( void );
    static SExponentialAtmosphereDesc GetMarsExponentialDesc( void );
    static SExponentialAtmosphereDesc GetVenusExponentialDesc( void );
    static SExponentialAtmosphereDesc GetTitanExponentialDesc( void );

    static SAtmosphereSample EvaluateExponential( const SExponentialAtmosphereDesc& desc, Float64 altitudeM );

    static Float64 ComputeMachNumber( Float64 speedMS, Float64 speedOfSoundMS );
    static MATH::CTVector3D< Float64 > ComputeDragForce( Float64 densityKgM3, const MATH::CTVector3D< Float64 >& relVelocityMS, Float64 dragCoeff, Float64 refAreaM2 );
    static Float64 ComputeTerminalVelocity( Float64 massKg, Float64 localGravity, Float64 densityKgM3, Float64 dragCoeff, Float64 refAreaM2 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H ? */
