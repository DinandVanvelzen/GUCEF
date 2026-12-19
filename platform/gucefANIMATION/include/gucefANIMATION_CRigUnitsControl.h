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

#ifndef GUCEF_ANIMATION_CRIGUNITSCONTROL_H
#define GUCEF_ANIMATION_CRIGUNITSCONTROL_H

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
 *  The control flow and data units:
 *  - BeginExecution, PrepareForExecution, InverseExecution and Sequence (also named SequenceExecution): markers; the
 *    order of execution of a program is the order of its event lists, so these do nothing;
 *  - ControlFlowBranch (also Branch, RigVMBranchNode; Condition; outputs True and False): a node whose pin "$run" links
 *    to the output True runs when the condition holds, one linked to False when it does not;
 *  - If (Condition, True, False; output Result) and Select (Index, Values.N; output Result): choose one of the values;
 *    the type of the values is the literal "Type" of the node ("float", "vector", ...), else the type after "True:" or
 *    "Values:" in the name of the unit ("DISPATCH_RigVMDispatch_If::Condition:bool,True:float"), else the type of the
 *    inputs, else float;
 *  - GetVariable and SetVariable (the literal Variable names the variable; output Value or input Value): read and write
 *    the variables of the program;
 *  - ArrayGetNum (Array; output Num) and ArrayGetAtIndex (Array, Index; output Element) on arrays of items;
 *  - the debug drawing units (VisualDebugVector, VisualDebugQuat, VisualDebugTransform and their InPlace forms,
 *    DrawHierarchy, DrawContainer): accepted and ignored.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsControl : public CIRigUnit
{
    public:

    CRigUnitsControl( void );

    virtual ~CRigUnitsControl() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsControl( const CRigUnitsControl& src );              /**< not implemented */
    CRigUnitsControl& operator=( const CRigUnitsControl& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< const CRigValue* > TValueVector;

    CRigUnitPins m_pins;
    Int32 m_op;
    CRigValue* m_target;
    const CRigValue* m_source;
    TValueVector m_values;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSCONTROL_H ? */
