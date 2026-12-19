/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGUNITSSIMULATION_H
#define GUCEF_ANIMATION_CRIGUNITSSIMULATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_SMOOTHINGFUNCTIONS_H
#include "gucefMATH_SmoothingFunctions.h"
#define GUCEF_MATH_SMOOTHINGFUNCTIONS_H
#endif /* GUCEF_MATH_SMOOTHINGFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#include "gucefANIMATION_CIRigUnit.h"
#define GUCEF_ANIMATION_CIRIGUNIT_H
#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITPINS_H
#include "gucefANIMATION_CRigUnitPins.h"
#define GUCEF_ANIMATION_CRIGUNITPINS_H
#endif /* GUCEF_ANIMATION_CRIGUNITPINS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The units that depend on time:
 *  - GetDeltaTime (output Result): the seconds of the run;
 *  - AlphaInterp (Value, bMapRange, InRange.Min/Max, OutRange.Min/Max, Scale, Bias, bClampResult, ClampMin, ClampMax,
 *    bInterpResult, InterpSpeedIncreasing, InterpSpeedDecreasing; output Result): maps the value from the input to the
 *    output range (clamped), scales and biases it, clamps it, and moves the result towards it by the fraction
 *    clamp( dt * speed ) of the distance per run, with the speed of the increasing or decreasing direction (15 each);
 *  - SpringInterpV2, SpringInterpVectorV2 and SpringInterpQuaternionV2 (Target, Strength, CriticalDamping,
 *    bInitializeFromTarget; output Result): a damped spring that follows the target. The stiffness is Strength squared
 *    and the damping CriticalDamping times the critical damping of that stiffness, so Strength is the natural frequency
 *    in radians per second and CriticalDamping 1 does not overshoot. The values start at zero (the identity for the
 *    quaternion) or, with bInitializeFromTarget (default true), at the first target. A run is divided in steps of at most
 *    1/120 s. The rotation spring works on the rotation vector of the offset from the target. The pins Mass and
 *    TargetVelocityAmount of the editor unit are not supported.
 *  These units have a history: Reset() clears it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsSimulation : public CIRigUnit
{
    public:

    CRigUnitsSimulation( void );

    virtual ~CRigUnitsSimulation() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsSimulation( const CRigUnitsSimulation& src );              /**< not implemented */
    CRigUnitsSimulation& operator=( const CRigUnitsSimulation& src );   /**< not implemented */

    private:

    CRigUnitPins m_pins;
    Int32 m_op;
    bool m_hasState;
    Float32 m_last;
    MATH::SSpringState< Float32 > m_scalarSpring;
    MATH::SSpringState< MATH::TFloat32Vector3D > m_vectorSpring;
    MATH::TFloat32Quaternion m_current;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSSIMULATION_H ? */
