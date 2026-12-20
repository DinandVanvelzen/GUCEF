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

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#define GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H
#include "gucefBEHAVETREE_CBehavePropertyDescriptor.h"
#define GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEPROPERTYDESCRIPTOR_H ? */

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
 *  Describes one type of node, decorator or service of behavior trees, for programs that show or edit trees.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveTypeDescriptor
{
    public:

    typedef GUCEF::vector< CBehavePropertyDescriptor >  TPropertyVector;

    const TPropertyVector& GetProperties( void ) const;

    /** Adds the property, one of the same name is replaced */
    void SetProperty( const CBehavePropertyDescriptor& value );

    const CBehavePropertyDescriptor* FindProperty( const CString& name ) const;

    CBehaveTypeDescriptor( void );

    /** "composite", "task", "decorator" or "service" */
    const CString& GetRole( void ) const;

    void SetRole( const CString& value );

    /** The type in the document of a tree, "external" or "externalComposite" for a type that a handler implements */
    const CString& GetTypeName( void ) const;

    void SetTypeName( const CString& value );

    /** The class name of an external type */
    const CString& GetClassName( void ) const;

    void SetClassName( const CString& value );

    const CString& GetTitle( void ) const;

    void SetTitle( const CString& value );

    const CString& GetCategory( void ) const;

    void SetCategory( const CString& value );

    const CString& GetHelp( void ) const;

    void SetHelp( const CString& value );

    const CString& GetKeywords( void ) const;

    void SetKeywords( const CString& value );

    /** Where the descriptor comes from */
    const CString& GetOrigin( void ) const;

    void SetOrigin( const CString& value );

    /** Writes the members that differ from their default */
    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaveTypeDescriptor& other ) const;

    bool operator!=( const CBehaveTypeDescriptor& other ) const;

    private:

    CString m_role;
    CString m_typeName;
    CString m_className;
    CString m_title;
    CString m_category;
    CString m_help;
    CString m_keywords;
    CString m_origin;
    TPropertyVector m_properties;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H ? */
