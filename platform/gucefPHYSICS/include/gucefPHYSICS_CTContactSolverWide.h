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

#ifndef GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H
#define GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Wide (4-lane SSE2) contact velocity constraint solver helper (Wave P5c; design §9.3).
 *  Processes 4 independent contact constraints from the same graph colour bucket
 *  simultaneously using SoA lanes and non-FMA IEEE-754 SSE2 operations matching
 *  CTContactSolver::SolveConstraint op-for-op for bit-identical determinism.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTContactSolverWide
{
    public:

    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTMatrix3D< T > TMatrix3;

    // GUCEF_STRUCT_JUSTIFIED: lightweight view over one prepared contact point for 4-wide solving
    struct SPointRef
    {
        const TVector3* rA;
        const TVector3* rB;
        T baseSeparation;
        T normalMass;
        T tangentMass1;
        T tangentMass2;
        T* normalImpulse;
        T* tangentImpulse1;
        T* tangentImpulse2;
        T* rollingImpulse;
        T* maxNormalImpulse;
        T* totalNormalImpulse;
        T* totalTangentImpulse1;
        T* totalTangentImpulse2;
    };

    // GUCEF_STRUCT_JUSTIFIED: lightweight view over one prepared contact constraint for 4-wide solving
    struct SConstraintRef
    {
        TVector3 vA;
        TVector3 wA;
        TVector3 vB;
        TVector3 wB;
        TVector3 dPosA;
        TVector3 dAngA;
        TVector3 dPosB;
        TVector3 dAngB;
        TVector3 invMassA;
        TVector3 invMassB;
        TMatrix3 invInertiaA;
        TMatrix3 invInertiaB;
        TVector3 normal;
        TVector3 tangent1;
        TVector3 tangent2;
        TVector3 surfaceVelocity;
        T friction;
        T rollingResistance;
        bool dynA;
        bool dynB;
        UInt32 pointCount;
        SPointRef points[ 4 ];
    };

    static UInt32 GetSimdWidth( void );
    static const char* GetSimdBackendName( void );

    /** Solves 4 independent constraints in lockstep; writes updated vA, wA, vB, wB back into lanes[] */
    static void SolveBlock4( SConstraintRef lanes[ 4 ],
                             const T& subStepDt,
                             const T& linearSlop,
                             const T& maxPushVel,
                             const T& biasRate,
                             const T& massScale,
                             const T& impulseScale,
                             bool useBias );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolverWide< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolverWide< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H ? */
