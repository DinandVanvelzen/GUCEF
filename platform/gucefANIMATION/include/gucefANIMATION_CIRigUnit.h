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

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#define GUCEF_ANIMATION_CIRIGUNIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#include "gucefANIMATION_CRigProgramDefinition.h"
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */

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

class CRigProgramInstance;

/**
 *  A unit of a rig program: one node of the program, a function with input pins, output pins and possibly state. Made by
 *  the abstract factory of CRigUnitRegistry by the name of the unit, then, in this order:
 *  - Bind() with the node of the program and the instance that runs it. The unit resolves its pins to values through the
 *    instance (CRigProgramInstance::ResolveInput(), ResolveOutput()) and keeps the pointers; it allocates what it needs
 *    and reports why it cannot work in 'problem';
 *  - Execute() once per run of the event the node is listed in, realtime-safe. The input values are read through the
 *    kept pointers, the output values are written through them, the hierarchy of the instance is read and changed.
 *  A stateful unit (springs, interpolation) gives results that depend on the history of runs; Reset() puts it back to the
 *  start, on a reset of the instance.
 *  One owner thread at a time, as the instance that holds it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIRigUnit
{
    public:

    CIRigUnit( void );

    virtual ~CIRigUnit();

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) = 0;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** Back to the start: no history. Nothing by default */
    virtual void Reset( void );

    /** Whether the results depend on the history of runs: false by default */
    virtual bool IsStateful( void ) const;

    /** Whether the unit is the iterator of a loop: the nodes that name it in their "$loop" pin run once per iteration. False by default */
    virtual bool IsLoopIterator( void ) const;

    /** For an iterator, after Execute(): the number of iterations that the nodes of the loop run. Zero by default */
    virtual UInt32 GetLoopCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** For an iterator: sets the outputs that change per iteration (element, index, ratio) before the nodes of the loop run for 'index' of 'count'. Nothing by default */
    virtual void SetLoopIteration( UInt32 index, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CIRigUnit( const CIRigUnit& src );              /**< not implemented */
    CIRigUnit& operator=( const CIRigUnit& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */
