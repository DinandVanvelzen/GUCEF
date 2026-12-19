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


#ifndef GUCEF_ANIMATION_CRIGUNITSSPLINE_H
#define GUCEF_ANIMATION_CRIGUNITSSPLINE_H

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

#ifndef GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#include "gucefANIMATION_CRigProgramInstance.h"
#define GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H ? */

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
 *  The units on splines: ControlRigSplineFromPoints (Points as "Points.N" or a vector array, SplineMode "BSpline" or
 *  Hermite; Spline), GetLengthControlRigSpline (Spline; Length), ParameterAtPercentage (Spline, Percentage; U: the
 *  normalised parameter at that fraction of the length), PositionFromControlRigSpline (Spline, U; Position) and
 *  TransformFromControlRigSpline (Spline, U, Roll in degrees, UpVector; Transform with the local X axis along the curve
 *  and the local Z axis towards the up vector). Building a spline allocates (once per change of the point count).
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsSpline : public CIRigUnit
{
    public:

    CRigUnitsSpline( void );

    virtual ~CRigUnitsSpline() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsSpline( const CRigUnitsSpline& src );              /**< not implemented */
    CRigUnitsSpline& operator=( const CRigUnitsSpline& src );   /**< not implemented */

    private:

    Int32 m_op;
    CRigUnitPins m_pins;
    GUCEF::vector< const CRigValue* > m_points;
    CRigValue* m_pointArray;
    bool m_isBSpline;
    GUCEF::vector< MATH::TFloat32Vector3D > m_buffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSSPLINE_H ? */
