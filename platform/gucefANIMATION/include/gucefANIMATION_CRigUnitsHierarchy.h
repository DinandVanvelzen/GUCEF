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


#ifndef GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H
#define GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H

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
 *  The units on the hierarchy of the program, items, collections and constraints:
 *  - HierarchyGetParent (Child; Parent), AddParent (Child, Parent): as URigHierarchyController::AddParent with the weight 0
 *    and the global transform kept. A bone (one parent) and an item without a parent get the new parent, in the initial
 *    and the current hierarchy, and stay where they are in model space. A null or control that has a parent gets the new
 *    one as a further parent of weight 0, which does not move it (a space to switch to): the hierarchy keeps the parent
 *    that drives it;
 *  - ProjectTransformToNewParent (Child, OldParent, NewParent and their bInitial flags; Transform: the transform that
 *    Child has relative to OldParent, put under NewParent), OffsetTransformForItem (Item, OffsetTransform, Weight:
 *    OffsetTransform applied in the local space of the item), GetTransformItemArray (Items, Space, bInitial;
 *    Transforms), SetTransformItemArray (Items, Transforms, Space, bInitial, Weight, bPropagateToChildren);
 *  - AimBoneMath (InputTransform, Primary and Secondary aim with Kind, Axis, Target, Space and Weight, Weight; Result),
 *    TwoBoneIKSimplePerItem (ItemA, ItemB, EffectorItem, Effector, PrimaryAxis, SecondaryAxis, PoleVector with kind and
 *    space, bEnableStretch, Weight, bPropagateToChildren): the bones are turned to put the end of the chain at the
 *    effector with the bend towards the pole vector; the twist of a bone about its axis stays as it is;
 *  - CollectionItems (Items.N.Name, Items.N.Type; Collection), CollectionUnion (A, B; Collection) and
 *    CollectionNameSearchArray (PartialName, TypeToSearch; Items): collections are item arrays of the bones and of the
 *    items of the hierarchy of the program (nulls, controls, ...); a search finds the items of the type (All: every type)
 *    whose name holds the part, in item order.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsHierarchy : public CIRigUnit
{
    public:

    CRigUnitsHierarchy( void );

    virtual ~CRigUnitsHierarchy() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsHierarchy( const CRigUnitsHierarchy& src );              /**< not implemented */
    CRigUnitsHierarchy& operator=( const CRigUnitsHierarchy& src );   /**< not implemented */

    private:

    Int32 m_op;
    CRigUnitPins m_pins;
    bool m_isGlobal;
    bool m_isLocation;
    bool m_isPrimaryLocation;
    bool m_isSecondaryLocation;
    Int32 m_collectionType;
    GUCEF::vector< Int32 > m_names;
    GUCEF::vector< CORE::CString > m_boneNames;
    const CRigValue* m_a;
    const CRigValue* m_b;
    CRigValue m_scratch;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSHIERARCHY_H ? */
