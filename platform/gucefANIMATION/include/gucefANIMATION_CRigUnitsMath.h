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

#ifndef GUCEF_ANIMATION_CRIGUNITSMATH_H
#define GUCEF_ANIMATION_CRIGUNITSMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  The math units of the Control Rig: MathFloat*, MathDouble* and MathInt* (Add, Sub, Mul, Div, Pow, Min, Max, Greater,
 *  Less, GreaterEqual, LessEqual, Equals, NotEquals, Negate, Abs, Sign, Floor, Ceil, Sqrt, Square, Exponential, Clamp,
 *  Remap, Lerp, MathIntToFloat), MathBool* (And, Or, Not, Equals), MathVector* (Add, Sub, Mul, Scale, Negate, Length,
 *  Distance, Dot, Cross, Lerp, Unit), MathQuaternion* (Mul, Inverse, Slerp, SwingTwist, FromEuler, ToEuler,
 *  FromRotator, FromRotatorV2, ToRotator, RotateVector) and MathTransform* (Mul, Inverse, Lerp, MakeRelative,
 *  MakeAbsolute). One class serves all of them; Bind() picks the operation from the name of the node. The inputs and
 *  outputs are named as in the editor (A, B, Result, Value, ...). Float, Double and Int units share the numeric type
 *  of the values; the int units truncate their results to whole numbers and divide by zero to 0. The literals of these
 *  units are used as they are: they are not converted from the units and axes of the program.
 *
 *  Rotations from angles: an Euler vector holds the degrees about the X, Y and Z axes of the program, applied about the
 *  fixed axes in the order of the "RotationOrder" literal (XYZ, XZY, YXZ, YZX, ZXY, ZYX; XYZ when absent); a rotator
 *  holds pitch, yaw and roll as x, y, z in degrees and is the rotation Rz(yaw) Ry(-pitch) Rx(-roll) of the program axes.
 *  Both are built in the axes of the program and turned into rotations of the skeleton axes. A transform product
 *  MathTransformMul( A, B ) applies A first and B second.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsMath : public CIRigUnit
{
    public:

    CRigUnitsMath( void );

    virtual ~CRigUnitsMath() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsMath( const CRigUnitsMath& src );              /**< not implemented */
    CRigUnitsMath& operator=( const CRigUnitsMath& src );   /**< not implemented */

    private:

    CRigUnitPins m_pins;
    Int32 m_op;
    bool m_isInt;
    UInt32 m_eulerAxes[ 3 ];
    UInt32 m_eulerOrder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSMATH_H ? */
