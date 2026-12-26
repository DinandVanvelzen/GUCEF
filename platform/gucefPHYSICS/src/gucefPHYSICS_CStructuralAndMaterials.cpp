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

#include "gucefPHYSICS_CStructuralAndMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ELASTICITY & YIELD                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeShearModulusFromEY( Float64 youngModulusPa, Float64 poissonRatio )
{
    const Float64 denom = 2.0 * ( 1.0 + poissonRatio );
    if ( denom <= 0.0 ) return 0.0;
    return youngModulusPa / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeBulkModulusFromEY( Float64 youngModulusPa, Float64 poissonRatio )
{
    const Float64 denom = 3.0 * ( 1.0 - 2.0 * poissonRatio );
    if ( fabs( denom ) <= 1e-12 ) return 0.0;
    return youngModulusPa / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeVonMisesStress( const SSymmetricStressTensor3D& s )
{
    const Float64 d1 = s.sxx - s.syy;
    const Float64 d2 = s.syy - s.szz;
    const Float64 d3 = s.szz - s.sxx;
    const Float64 shearSq = s.sxy * s.sxy + s.syz * s.syz + s.sxz * s.sxz;
    return sqrt( 0.5 * ( d1 * d1 + d2 * d2 + d3 * d3 ) + 3.0 * shearSq );
}

/*-------------------------------------------------------------------------*/

void
CStructuralAndMaterials::ComputePrincipalStresses( const SSymmetricStressTensor3D& s, Float64& outS1, Float64& outS2, Float64& outS3 )
{
    /* Analytical trigonometric eigenvalues of a real symmetric 3x3 tensor */
    const Float64 i1 = s.sxx + s.syy + s.szz;
    const Float64 mean = i1 / 3.0;
    const Float64 dxx = s.sxx - mean;
    const Float64 dyy = s.syy - mean;
    const Float64 dzz = s.szz - mean;

    const Float64 p2 = ( dxx * dxx + dyy * dyy + dzz * dzz + 2.0 * ( s.sxy * s.sxy + s.syz * s.syz + s.sxz * s.sxz ) ) / 6.0;
    if ( p2 <= 1e-30 )
    {
        outS1 = outS2 = outS3 = mean;
        return;
    }

    const Float64 p = sqrt( p2 );
    const Float64 bxx = dxx / p, byy = dyy / p, bzz = dzz / p;
    const Float64 bxy = s.sxy / p, byz = s.syz / p, bxz = s.sxz / p;

    const Float64 detB = bxx * ( byy * bzz - byz * byz )
                       - bxy * ( bxy * bzz - byz * bxz )
                       + bxz * ( bxy * byz - byy * bxz );
    Float64 r = 0.5 * detB;
    if ( r < -1.0 ) r = -1.0;
    if ( r > 1.0 ) r = 1.0;

    const Float64 phi = acos( r ) / 3.0;
    const Float64 e1 = mean + 2.0 * p * cos( phi );
    const Float64 e3 = mean + 2.0 * p * cos( phi + ( 2.0 * CAstroConstants::Pi() / 3.0 ) );
    const Float64 e2 = i1 - e1 - e3;

    /* Sort descending: outS1 >= outS2 >= outS3 */
    outS1 = e1; outS2 = e2; outS3 = e3;
    if ( outS2 > outS1 ) { const Float64 t = outS1; outS1 = outS2; outS2 = t; }
    if ( outS3 > outS2 ) { const Float64 t = outS2; outS2 = outS3; outS3 = t; }
    if ( outS2 > outS1 ) { const Float64 t = outS1; outS1 = outS2; outS2 = t; }
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeTrescaStress( const SSymmetricStressTensor3D& s )
{
    Float64 s1 = 0.0, s2 = 0.0, s3 = 0.0;
    ComputePrincipalStresses( s, s1, s2, s3 );
    return s1 - s3;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      BEAMS, BUCKLING, TORSION & PRESSURE VESSELS                        //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeRectSecondMomentOfArea( Float64 widthM, Float64 heightM )
{
    if ( widthM <= 0.0 || heightM <= 0.0 ) return 0.0;
    return ( widthM * heightM * heightM * heightM ) / 12.0;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeCircularSecondMomentOfArea( Float64 radiusM )
{
    if ( radiusM <= 0.0 ) return 0.0;
    return ( CAstroConstants::Pi() * radiusM * radiusM * radiusM * radiusM ) * 0.25;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeCantileverTipDeflection( Float64 loadN, Float64 lengthM, Float64 youngModulusPa, Float64 momentOfAreaM4 )
{
    const Float64 denom = 3.0 * youngModulusPa * momentOfAreaM4;
    if ( denom <= 0.0 || lengthM <= 0.0 ) return 0.0;
    return ( loadN * lengthM * lengthM * lengthM ) / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeSimplySupportedMidDeflection( Float64 loadN, Float64 lengthM, Float64 youngModulusPa, Float64 momentOfAreaM4 )
{
    const Float64 denom = 48.0 * youngModulusPa * momentOfAreaM4;
    if ( denom <= 0.0 || lengthM <= 0.0 ) return 0.0;
    return ( loadN * lengthM * lengthM * lengthM ) / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeEulerBucklingLoadN( Float64 youngModulusPa, Float64 momentOfAreaM4, Float64 effectiveLengthM )
{
    if ( youngModulusPa <= 0.0 || momentOfAreaM4 <= 0.0 || effectiveLengthM <= 0.0 ) return 0.0;
    const Float64 pi = CAstroConstants::Pi();
    return ( pi * pi * youngModulusPa * momentOfAreaM4 ) / ( effectiveLengthM * effectiveLengthM );
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeCircularShaftTwistRad( Float64 torqueNm, Float64 lengthM, Float64 shearModulusPa, Float64 polarMomentM4 )
{
    const Float64 denom = shearModulusPa * polarMomentM4;
    if ( denom <= 0.0 || lengthM <= 0.0 ) return 0.0;
    return ( torqueNm * lengthM ) / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeThinCylinderHoopStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM )
{
    if ( wallThicknessM <= 0.0 ) return 0.0;
    return ( internalPressurePa * radiusM ) / wallThicknessM;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeThinCylinderAxialStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM )
{
    if ( wallThicknessM <= 0.0 ) return 0.0;
    return ( internalPressurePa * radiusM ) / ( 2.0 * wallThicknessM );
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeThinSphereStress( Float64 internalPressurePa, Float64 radiusM, Float64 wallThicknessM )
{
    return ComputeThinCylinderAxialStress( internalPressurePa, radiusM, wallThicknessM );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      FRACTURE & THERMAL                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeModeIStressIntensity( Float64 appliedStressPa, Float64 crackHalfLengthM, Float64 geometryFactorY )
{
    if ( crackHalfLengthM <= 0.0 ) return 0.0;
    return geometryFactorY * appliedStressPa * sqrt( CAstroConstants::Pi() * crackHalfLengthM );
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeGriffithCriticalStress( Float64 youngModulusPa, Float64 surfaceEnergyJM2, Float64 crackHalfLengthM )
{
    if ( youngModulusPa <= 0.0 || surfaceEnergyJM2 <= 0.0 || crackHalfLengthM <= 0.0 ) return 0.0;
    return sqrt( ( 2.0 * youngModulusPa * surfaceEnergyJM2 ) / ( CAstroConstants::Pi() * crackHalfLengthM ) );
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeParisCrackGrowthRate( Float64 coeffC, Float64 deltaK, Float64 exponentM )
{
    if ( coeffC <= 0.0 || deltaK <= 0.0 ) return 0.0;
    return coeffC * pow( deltaK, exponentM );
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeThermalStrain( Float64 alphaPerK, Float64 deltaTempK )
{
    return alphaPerK * deltaTempK;
}

/*-------------------------------------------------------------------------*/

Float64
CStructuralAndMaterials::ComputeConstrainedThermalStress( Float64 youngModulusPa, Float64 alphaPerK, Float64 deltaTempK )
{
    return -youngModulusPa * alphaPerK * deltaTempK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      MOLECULAR & INTERATOMIC POTENTIALS                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

SPotentialEval
CStructuralAndMaterials::EvaluateLennardJones126( Float64 r, Float64 epsilon, Float64 sigma )
{
    SPotentialEval out;
    if ( r <= 0.0 || sigma <= 0.0 ) return out;
    const Float64 sr = sigma / r;
    const Float64 sr2 = sr * sr;
    const Float64 sr6 = sr2 * sr2 * sr2;
    const Float64 sr12 = sr6 * sr6;
    out.energyJ = 4.0 * epsilon * ( sr12 - sr6 );
    out.forceMagN = ( 24.0 * epsilon / r ) * ( 2.0 * sr12 - sr6 );
    return out;
}

/*-------------------------------------------------------------------------*/

SPotentialEval
CStructuralAndMaterials::EvaluateMorsePotential( Float64 r, Float64 dE, Float64 a, Float64 rE )
{
    SPotentialEval out;
    if ( r < 0.0 || a <= 0.0 ) return out;
    const Float64 ex = exp( -a * ( r - rE ) );
    const Float64 oneMinusEx = 1.0 - ex;
    out.energyJ = dE * ( oneMinusEx * oneMinusEx - 1.0 );
    out.forceMagN = -2.0 * a * dE * oneMinusEx * ex;
    return out;
}

/*-------------------------------------------------------------------------*/

SPotentialEval
CStructuralAndMaterials::EvaluateYukawaPotential( Float64 r, Float64 couplingG, Float64 screeningKappa )
{
    SPotentialEval out;
    if ( r <= 0.0 ) return out;
    const Float64 ex = exp( -screeningKappa * r );
    out.energyJ = ( couplingG * ex ) / r;
    out.forceMagN = ( couplingG * ex * ( 1.0 + screeningKappa * r ) ) / ( r * r );
    return out;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
