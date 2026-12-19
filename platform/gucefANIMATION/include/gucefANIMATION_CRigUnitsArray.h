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


#ifndef GUCEF_ANIMATION_CRIGUNITSARRAY_H
#define GUCEF_ANIMATION_CRIGUNITSARRAY_H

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
 *  The units on arrays of any element type (bool, int, float, name, vector, quaternion, transform, item):
 *  ArrayGetNum, ArrayGetAtIndex (Element, the default of the type for an index out of range), ArrayAdd (Element; Index),
 *  ArrayInsert, ArrayRemove (Index), ArrayClone (Clone), ArrayReset, ArrayReverse, ArraySetNum (Num), ArraySetAtIndex
 *  (Index, Element), ArrayFind (Element; Index, Success), ArrayMake (Values.N or a list). The units that change an array
 *  change the array they are linked to in place and give it as the output "Array", as the units of the editor do. The
 *  element type comes from the array the pin is linked to, else from the signature in the name of a dispatch unit.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsArray : public CIRigUnit
{
    public:

    CRigUnitsArray( void );

    virtual ~CRigUnitsArray() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    /** The element type of the array an input pin of a unit holds: of the linked array, else of the signature of the unit name, else items */
    static TRigValueType FindElementType( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, const char* arrayPin );

    private:

    CRigUnitsArray( const CRigUnitsArray& src );              /**< not implemented */
    CRigUnitsArray& operator=( const CRigUnitsArray& src );   /**< not implemented */

    private:

    Int32 m_op;
    CRigValue* m_array;
    CRigValue* m_result;
    CRigValue m_scratch;
    const CRigValue* m_index;
    const CRigValue* m_element;
    CRigValue* m_outIndex;
    CRigValue* m_outSuccess;
    GUCEF::vector< const CRigValue* > m_values;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSARRAY_H ? */
