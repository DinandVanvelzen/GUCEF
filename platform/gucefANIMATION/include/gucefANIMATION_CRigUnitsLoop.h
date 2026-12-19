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

#ifndef GUCEF_ANIMATION_CRIGUNITSLOOP_H
#define GUCEF_ANIMATION_CRIGUNITSLOOP_H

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
 *  The iterators of loops. The nodes of the body of a loop name the iterator in their "$loop" pin (a link to any output
 *  of the iterator); the instance runs the iterator once, asks GetLoopCount() and then runs the body nodes once per
 *  iteration, after SetLoopIteration():
 *  - ArrayIterator (Array of any element type; outputs Element, Index, Count, Ratio): one iteration per element of the array;
 *  - ForLoopCount (Count; outputs Index, Count, Ratio): Count iterations, none for a count below one.
 *  Ratio is Index / (Count - 1), zero for a single iteration. Outside a loop the outputs hold the values of the first
 *  iteration (Count always holds the number of iterations).
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsLoop : public CIRigUnit
{
    public:

    CRigUnitsLoop( void );

    virtual ~CRigUnitsLoop() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsLoopIterator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetLoopCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetLoopIteration( UInt32 index, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    /** Whether a (normalised) unit name is that of an iterator of this class */
    static bool IsIteratorName( const CORE::CString& unitName );

    private:

    CRigUnitsLoop( const CRigUnitsLoop& src );              /**< not implemented */
    CRigUnitsLoop& operator=( const CRigUnitsLoop& src );   /**< not implemented */

    private:

    CRigUnitPins m_pins;
    Int32 m_op;
    UInt32 m_count;
    CRigValue* m_array;
    CRigValue* m_element;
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

#endif /* GUCEF_ANIMATION_CRIGUNITSLOOP_H ? */
