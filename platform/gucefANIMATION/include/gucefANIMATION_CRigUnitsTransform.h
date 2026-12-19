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

#ifndef GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H
#define GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H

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
 *  The units that read and write the transforms of the bones of the hierarchy:
 *  - GetTransform (Item, bInitial; the literal Space, "GlobalSpace" or "LocalSpace"; output Transform);
 *  - SetTransform, SetRotation, SetTranslation, SetScale (Item, bInitial, Value, Weight, bPropagateToChildren; the
 *    literal Space): the value replaces the part of the transform, blended in by Weight;
 *  - ModifyTransforms (ItemToModify.N.Item and ItemToModify.N.Transform for N = 0, 1, ...; Weight, WeightMinimum,
 *    WeightMaximum; the literal Mode: AdditiveLocal, AdditiveGlobal, OverrideLocal, OverrideGlobal): the effective
 *    weight is Weight within WeightMinimum and WeightMaximum. An additive transform adds its translation, multiplies
 *    the rotation in the local or the global frame and multiplies the scale, all by the weight;
 *  - GetRelativeTransformForItem (Child, Parent; output RelativeTransform): the global transform of the child in the
 *    space of the parent;
 *  - ParentConstraint (Child, Parents.N.Item, Parents.N.Weight, bMaintainOffset, Weight): the child follows the
 *    weighted blend of the transforms of its parents; with bMaintainOffset the offset between the child and each parent
 *    in the bind pose is kept;
 *  - AimItem (Item, Weight, Primary.* and Secondary.* with Weight, Axis, Target, and the literals Kind (Direction or
 *    Location) and Space (GlobalSpace or LocalSpace, the space of the parent of the item)): turns the item so that the
 *    primary axis points at the target and then the secondary axis as near to its target as the primary allows;
 *  - AimConstraintLocalSpaceOffset (Child, AimAxis, UpAxis, WorldUp.Target as a direction, Parents.N.Item,
 *    Parents.N.Weight, Weight): aims the child at the weighted position of its parents with the up axis towards the world
 *    up, keeping the rotation offset the child has in the bind pose.
 *  Semantics of the constraints and of the additive modes are this module's reading of the Control Rig units.
 *  Items without a bone (-1) do nothing.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsTransform : public CIRigUnit
{
    public:

    CRigUnitsTransform( void );

    virtual ~CRigUnitsTransform() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsTransform( const CRigUnitsTransform& src );              /**< not implemented */
    CRigUnitsTransform& operator=( const CRigUnitsTransform& src );   /**< not implemented */

    bool BindEntries( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* arrayName, bool withTransform, CORE::CString& problem );

    void ExecuteAim( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ExecuteAimConstraint( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ExecuteParentConstraint( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ExecuteModify( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< const CRigValue* > TValueVector;

    CRigUnitPins m_pins;
    Int32 m_op;
    bool m_isGlobal;
    Int32 m_mode;
    bool m_isPrimaryLocation;
    bool m_isPrimaryLocal;
    bool m_isSecondaryLocation;
    bool m_isSecondaryLocal;
    TValueVector m_entryItems;
    TValueVector m_entryValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSTRANSFORM_H ? */
