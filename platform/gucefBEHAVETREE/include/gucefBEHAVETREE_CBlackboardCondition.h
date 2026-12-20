/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H
#define GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#include "gucefBEHAVETREE_CBlackboard.h"
#define GUCEF_BEHAVETREE_CBLACKBOARD_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A condition on the value of a key of a blackboard, as the decorators of a behavior tree use it.
 *
 *  - set, notSet: the key holds a value. The value of a bool key counts as set when it is true.
 *  - equal, notEqual, less, lessOrEqual, greater, greaterOrEqual: for int, enum, float and bool keys, compared with the
 *    int value (int, enum, bool: false is 0, true is 1) or the float value. For string, name and class keys only equal and
 *    notEqual, compared with the string value.
 *  - contains, notContains: for string, name and class keys, whether the string value is part of the value.
 *  A key that does not exist does not meet any operation. A key that is not set or has a type that the operation does
 *  not apply to does not meet any operation but notSet.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBlackboardCondition
{
    public:

    CBlackboardCondition( void );

    CBlackboardCondition( const CString& keyName, const TBlackboardOperation operation );

    const CString& GetKeyName( void ) const;

    void SetKeyName( const CString& keyName );

    TBlackboardOperation GetOperation( void ) const;

    void SetOperation( const TBlackboardOperation operation );

    Int32 GetIntValue( void ) const;

    void SetIntValue( const Int32 value );

    Float32 GetFloatValue( void ) const;

    void SetFloatValue( const Float32 value );

    const CString& GetStringValue( void ) const;

    void SetStringValue( const CString& value );

    bool Evaluate( const CBlackboard& blackboard ) const;

    /** Writes the members that differ from their default as attributes of the node */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the members from the node, false when the operation is not known */
    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBlackboardCondition& other ) const;

    bool operator!=( const CBlackboardCondition& other ) const;

    private:

    CString m_keyName;
    TBlackboardOperation m_operation;
    Int32 m_intValue;
    Float32 m_floatValue;
    CString m_stringValue;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H ? */
