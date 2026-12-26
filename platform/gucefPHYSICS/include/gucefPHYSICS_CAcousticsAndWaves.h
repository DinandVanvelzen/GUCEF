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

#ifndef GUCEF_PHYSICS_CACOUSTICSANDWAVES_H
#define GUCEF_PHYSICS_CACOUSTICSANDWAVES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: POD Fresnel reflectance and transmittance bundle
struct SFresnelReflectance
{
    Float64 rs;
    Float64 rp;
    Float64 rUnpolarized;
    Float64 ts;
    Float64 tp;
    bool totalInternalReflection;

    SFresnelReflectance( void )
        : rs( 0.0 ), rp( 0.0 ), rUnpolarized( 0.0 ), ts( 1.0 ), tp( 1.0 ), totalInternalReflection( false ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Acoustics, room reverberation, wave optics (Fresnel, diffraction, Fabry-Perot, Gaussian beams),
 *  and 1D explicit wave & unconditionally stable Crank-Nicolson heat PDE solvers.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CAcousticsAndWaves
{
    public:

    /* Acoustics */
    static Float64 ComputeSoundPressureLevelDB( Float64 rmsPressurePa, Float64 refPressurePa = 2.0e-5 );
    static Float64 ComputeSoundIntensityLevelDB( Float64 intensityWM2, Float64 refIntensityWM2 = 1.0e-12 );
    static Float64 ComputeAcousticImpedance( Float64 densityKgM3, Float64 speedOfSoundMS );
    static Float64 ComputeAcousticReflectionCoeff( Float64 z1, Float64 z2 );
    static Float64 ComputeAcousticTransmissionCoeff( Float64 z1, Float64 z2 );
    static Float64 ComputeSabineRT60( Float64 roomVolumeM3, Float64 equivalentAbsorptionAreaM2 );
    static Float64 ComputeEyringRT60( Float64 roomVolumeM3, Float64 surfaceAreaM2, Float64 avgAbsorptionCoeff );
    static Float64 ComputeAcousticDopplerFreqHz( Float64 sourceFreqHz, Float64 waveSpeedMS, Float64 observerSpeedTowardMS, Float64 sourceSpeedTowardMS );
    static Float64 ComputeHelmholtzResonanceHz( Float64 speedOfSoundMS, Float64 neckAreaM2, Float64 cavityVolumeM3, Float64 effectiveNeckLengthM );
    static Float64 ComputeStringHarmonicFreqHz( UInt32 modeN, Float64 lengthM, Float64 tensionN, Float64 linearDensityKgM );

    /* Wave optics */
    static Float64 ComputeThinLensImageDistanceM( Float64 focalLengthM, Float64 objectDistanceM );
    static SFresnelReflectance ComputeFresnelReflectance( Float64 n1, Float64 n2, Float64 incidentRad );
    static Float64 ComputeSingleSlitDiffractionIntensity( Float64 i0, Float64 slitWidthM, Float64 wavelengthM, Float64 angleRad );
    static Float64 ComputeDoubleSlitIntensity( Float64 i0, Float64 slitSepM, Float64 slitWidthM, Float64 wavelengthM, Float64 angleRad );
    static Float64 ComputeRayleighResolutionRad( Float64 wavelengthM, Float64 apertureDiameterM );
    static Float64 ComputeFabryPerotTransmission( Float64 mirrorReflectivityR, Float64 roundTripPhaseRad );
    static Float64 ComputeGaussianBeamRayleighRangeM( Float64 waistRadiusM, Float64 wavelengthM );
    static Float64 ComputeGaussianBeamRadiusM( Float64 waistRadiusM, Float64 zM, Float64 rayleighRangeM );

    /* 1D PDE solvers */
    static bool    StepWaveEquation1D( const GUCEF::vector< Float64 >& uPrev, const GUCEF::vector< Float64 >& uCurr, GUCEF::vector< Float64 >& uNext, Float64 waveSpeedMS, Float64 dxM, Float64 dtS );
    static bool    StepHeatEquation1DCrankNicolson( GUCEF::vector< Float64 >& temp, Float64 diffusivityM2S, Float64 dxM, Float64 dtS );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CACOUSTICSANDWAVES_H ? */
