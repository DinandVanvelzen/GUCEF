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

#ifndef GUCEF_PHYSICS_CSTRUCTURALANDMATERIALS_H
#define GUCEF_PHYSICS_CSTRUCTURALANDMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

// GUCEF_STRUCT_JUSTIFIED: POD symmetric 3D Cauchy stress tensor (Pa)
struct SSymmetricStressTensor3D
{
    Float64 sxx;
    Float64 syy;
    Float64 szz;
    Float64 sxy;
    Float64 syz;
    Float64 sxz;

    SSymmetricStressTensor3D( void )
        : sxx( 0.0 ), syy( 0.0 ), szz( 0.0 ), sxy( 0.0 ), syz( 0.0 ), sxz( 0.0 ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD pair-potential energy and radial force result
struct SPotentialEval
{
    Float64 energyJ;
    Float64 forceMagN;   /* positive = repulsive, negative = attractive */

    SPotentialEval( void ) : energyJ( 0.0 ), forceMagN( 0.0 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Structural mechanics (elasticity, von Mises/Tresca/principal stresses, beams, buckling,
 *  torsion, pressure vessels, fracture/Paris law, thermal stress) and interatomic pair potentials.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CStructuralAndMaterials
{
    public:

    /* Elasticity & yield */
    static Float64 ComputeShearModulusFromEY( Float64 youngModulusPa, Float64 poissonRatio );
    static Float64 ComputeBulkModulusFromEY( Float64 youngModulusPa, Float64 poissonRatio );
    static Float64 ComputeVonMisesStress( const SSymmetricStressTensor3D& s );
    static void    ComputePrincipalStresses( const SSymmetricStressTensor3D& s, Float64& outS1, Float64& outS2, Float64& outS3 );
    static Float64 ComputeTrescaStress( const SSymmetricStressTensor3D& s );

    /* Beams, buckling, torsion & pressure vessels */
    static Float64 ComputeRectSecondMomentOfArea( Float64 widthM, Float64 heightM );
    static Float64 ComputeCircularSecondMomentOfArea( Float64 radiusM );
    static Float64 ComputeCantileverTipDeflection( Float64 loadN, Float64 lengthM, Float64 youngModulusPa, Float64 momentOfAreaM4 );
    static Float64 ComputeSimplySupportedMidDeflection( Float64 loadN, Float64 lengthM, Float64 youngModulusPa, Float64 momentOfAreaM4 );
    static Float64 ComputeEulerBucklingLoadN( Float64 youngModulusPa, Float64 momentOfAreaM4, Float64 effectiveLengthM );
    static Float64 ComputeCircularShaftTwistRad( Float64 torqueNm, Float64 lengthM, Float64 shearModulusPa, Float64 polarMomentM4 );
    static Float64 ComputeThinCylinderHoopStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM );
    static Float64 ComputeThinCylinderAxialStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM );
    static Float64 ComputeThinSphereStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM );

    /* Fracture & thermal */
    static Float64 ComputeModeIStressIntensity( Float64 appliedStressPa, Float64 crackHalfLengthM, Float64 geometryFactorY = 1.0 );
    static Float64 ComputeGriffithCriticalStress( Float64 youngModulusPa, Float64 surfaceEnergyJM2, Float64 crackHalfLengthM );
    static Float64 ComputeParisCrackGrowthRate( Float64 coeffC, Float64 deltaK, Float64 exponentM );
    static Float64 ComputeThermalStrain( Float64 alphaPerK, Float64 deltaTempK );
    static Float64 ComputeConstrainedThermalStress( Float64 youngModulusPa, Float64 alphaPerK, Float64 deltaTempK );

    /* Molecular & interatomic potentials */
    static SPotentialEval EvaluateLennardJones126( Float64 r, Float64 epsilon, Float64 sigma );
    static SPotentialEval EvaluateMorsePotential( Float64 r, Float64 dE, Float64 a, Float64 rE );
    static SPotentialEval EvaluateYukawaPotential( Float64 r, Float64 couplingG, Float64 screeningKappa );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CSTRUCTURALANDMATERIALS_H ? */
