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

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H
#define GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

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
 *  The definition of one key of a blackboard: its name, the type of its value and the data that goes with the type.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBlackboardKeyDefinition
{
    public:

    CBlackboardKeyDefinition( void );

    CBlackboardKeyDefinition( const CString& name, const TBlackboardKeyType keyType );

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    TBlackboardKeyType GetKeyType( void ) const;

    void SetKeyType( const TBlackboardKeyType keyType );

    /** The class that the objects or classes of the key descend from, empty for any */
    const CString& GetBaseClass( void ) const;

    void SetBaseClass( const CString& baseClass );

    /** The name of the enumeration of an enum key */
    const CString& GetEnumName( void ) const;

    void SetEnumName( const CString& enumName );

    /** True when the value is shared between all the instances of the blackboard that a game makes of the definition */
    bool IsInstanceSynced( void ) const;

    void SetInstanceSynced( const bool isInstanceSynced );

    /** The text form of the value that a new blackboard starts with, see CBlackboardValue::SetFromText(), empty for a value that is not set */
    const CString& GetInitialValue( void ) const;

    void SetInitialValue( const CString& initialValue );

    /** Writes the members that differ from their default as attributes of the node */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the members from the node, false when the name is missing or the type is not known */
    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBlackboardKeyDefinition& other ) const;

    bool operator!=( const CBlackboardKeyDefinition& other ) const;

    private:

    CString m_name;
    TBlackboardKeyType m_keyType;
    CString m_baseClass;
    CString m_enumName;
    bool m_isInstanceSynced;
    CString m_initialValue;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBLACKBOARDKEYDEFINITION_H ? */
