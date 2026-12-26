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

#ifndef GUCEF_PHYSICS_CCOSMOLOGY_H
#define GUCEF_PHYSICS_CCOSMOLOGY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_QUANTUMCONSTANTS_H
#include "gucefPHYSICS_QuantumConstants.h"
#define GUCEF_PHYSICS_QUANTUMCONSTANTS_H
#endif /* GUCEF_PHYSICS_QUANTUMCONSTANTS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: POD Lambda-CDM FLRW cosmological parameters
struct SCosmologyParams
{
    Float64 h0KmSMpc;
    Float64 omegaM;
    Float64 omegaLambda;
    Float64 omegaR;
    Float64 omegaK;
    Float64 cmbTemp0K;

    SCosmologyParams( void )
        : h0KmSMpc( 67.4 )
        , omegaM( 0.315 )
        , omegaLambda( 0.685 )
        , omegaR( 9.24e-5 )
        , omegaK( 0.0 )
        , cmbTemp0K( 2.7255 )
    {
    }

    static SCosmologyParams GetPlanck2018( void )
    {
        return SCosmologyParams();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Lambda-CDM FLRW cosmology distances/ages/redshifts plus Jeans collapse and Chandrasekhar limits.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CCosmology
{
    public:

    static Float64 ComputeH0SI( const SCosmologyParams& p );
    static Float64 ComputeHubbleParameterSI( Float64 z, const SCosmologyParams& p );
    static Float64 ComputeCriticalDensityKgM3( Float64 z, const SCosmologyParams& p );
    static Float64 ComputeComovingDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps = 400U );
    static Float64 ComputeTransverseComovingDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps = 400U );
    static Float64 ComputeLuminosityDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps = 400U );
    static Float64 ComputeAngularDiameterDistanceM( Float64 z, const SCosmologyParams& p, UInt32 steps = 400U );
    static Float64 ComputeLookbackTimeS( Float64 z, const SCosmologyParams& p, UInt32 steps = 400U );
    static Float64 ComputeUniverseAgeAtRedshiftS( Float64 z, const SCosmologyParams& p, UInt32 steps = 600U );
    static Float64 ComputeCMBTemperatureAtRedshiftK( Float64 z, const SCosmologyParams& p );
    static Float64 ComputeDecelerationParameter( Float64 z, const SCosmologyParams& p );
    static Float64 ComputeJeansLengthM( Float64 tempK, Float64 densityKgM3, Float64 meanMolecularWeight );
    static Float64 ComputeJeansMassKg( Float64 tempK, Float64 densityKgM3, Float64 meanMolecularWeight );
    static Float64 ComputeChandrasekharMassKg( Float64 electronsPerNucleonInvMuE = 2.0 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CCOSMOLOGY_H ? */
