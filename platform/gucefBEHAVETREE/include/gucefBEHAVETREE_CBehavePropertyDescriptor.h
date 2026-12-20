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

#ifndef GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H
#define GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H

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
 *  Describes one parameter of a type of node, decorator or service, see CBehaveTypeDescriptor.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehavePropertyDescriptor
{
    public:

    typedef GUCEF::vector< CString >    TStringVector;

    CBehavePropertyDescriptor( void );

    /** The name of the parameter */
    const CString& GetName( void ) const;

    void SetName( const CString& value );

    /** "text", "int", "float", "bool", "choice", "vector", "key", "tree", "query" or "object" */
    const CString& GetValueType( void ) const;

    void SetValueType( const CString& value );

    /** The text form of the value that a missing parameter has */
    const CString& GetDefaultValue( void ) const;

    void SetDefaultValue( const CString& value );

    /** Empty for no limit */
    const CString& GetMinimum( void ) const;

    void SetMinimum( const CString& value );

    /** Empty for no limit */
    const CString& GetMaximum( void ) const;

    void SetMaximum( const CString& value );

    const CString& GetUnit( void ) const;

    void SetUnit( const CString& value );

    bool IsRequired( void ) const;

    void SetRequired( const bool value );

    /** The type in the engine or program that the descriptor comes from */
    const CString& GetSourceType( void ) const;

    void SetSourceType( const CString& value );

    const CString& GetHelp( void ) const;

    void SetHelp( const CString& value );

    /** The values of a "choice" */
    const TStringVector& GetChoices( void ) const;

    void SetChoices( const TStringVector& value );

    /** What a parameter holds for each choice, for example the numbers of an enumeration; empty when it holds the choice itself */
    const TStringVector& GetChoiceValues( void ) const;

    void SetChoiceValues( const TStringVector& value );

    /**
     *  The numbers of the entries of an enumeration, one more than the entry before unless an entry has a number of its own.
     *  @param assignedValues what each entry is set to in the source, an empty text for nothing
     *  @return the numbers as texts; empty when an entry is set to something that is not a plain whole number
     */
    static TStringVector NumberChoices( const TStringVector& assignedValues );

    /**
     *  Makes the property a choice between the entries of an enumeration.
     *  A default value that names an entry becomes the number of that entry, which is what a parameter holds.
     */
    void SetEnumeration( const TStringVector& choices, const TStringVector& assignedValues );

    /** Writes the members that differ from their default */
    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehavePropertyDescriptor& other ) const;

    bool operator!=( const CBehavePropertyDescriptor& other ) const;

    private:

    CString m_name;
    CString m_valueType;
    CString m_defaultValue;
    CString m_minimum;
    CString m_maximum;
    CString m_unit;
    bool m_required;
    CString m_sourceType;
    CString m_help;
    TStringVector m_choices;
    TStringVector m_choiceValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H ? */
