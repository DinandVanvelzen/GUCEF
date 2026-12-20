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

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#define GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H
#include "gucefBEHAVETREE_CBehaveSourceField.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCEFIELD_H ? */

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

class CBehaveSourceNode;
typedef CORE::CTSharedPtr< CBehaveSourceNode, MT::CNoLock >     TBehaveSourceNodeNoLockPtr;

/**
 *  A node of a behavior tree of another engine as a program read it from the file, before it is converted: its class, its
 *  properties, its children in the order the engine runs them, its conditions and its place in the source diagram.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveSourceNode
{
    public:

    typedef GUCEF::vector< TBehaveSourceNodeNoLockPtr >     TNodeVector;
    typedef GUCEF::vector< CBehaveSourceField >             TFieldVector;

    CBehaveSourceNode( void );

    static TBehaveSourceNodeNoLockPtr Make( const CString& className, const CString& name );

    const CString& GetClassName( void ) const;

    void SetClassName( const CString& className );

    /** The class name without its namespace and type arguments */
    CString GetShortClassName( void ) const;

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    const CString& GetComment( void ) const;

    void SetComment( const CString& comment );

    bool HasPlace( void ) const;

    Float32 GetX( void ) const;

    Float32 GetY( void ) const;

    void SetPlace( const Float32 x, const Float32 y );

    const TNodeVector& GetChildren( void ) const;

    void AddChild( const TBehaveSourceNodeNoLockPtr& child );

    void SetChildren( const TNodeVector& children );

    /** The conditions that the node holds itself, which are no children */
    const TNodeVector& GetConditions( void ) const;

    void AddCondition( const TBehaveSourceNodeNoLockPtr& condition );

    /** False when one of the conditions is enough */
    bool IsEveryConditionRequired( void ) const;

    void SetEveryConditionRequired( const bool isEveryConditionRequired );

    /** Whether the result of a condition is turned around */
    bool IsInverted( void ) const;

    void SetInverted( const bool isInverted );

    const TFieldVector& GetFields( void ) const;

    /** Adds the property, one of the same name is replaced */
    void SetField( const CBehaveSourceField& field );

    /** Upper and lower case do not matter; GUCEF_NULL when the node has no such property */
    const CBehaveSourceField* FindField( const CString& name ) const;

    /** Whether the node has the property with a value or a key */
    bool HasField( const CString& name ) const;

    CString GetText( const CString& name, const CString& defaultValue = CString::Empty ) const;

    Float32 GetNumber( const CString& name, const Float32 defaultValue ) const;

    Int32 GetInteger( const CString& name, const Int32 defaultValue ) const;

    bool GetFlag( const CString& name, const bool defaultValue ) const;

    /** The name of the blackboard key that gives the value of the property, empty for none */
    CString GetKeyName( const CString& name ) const;

    /**
     *  Writes the properties as parameters of an external node: a value as it is, a blackboard key as the parameter
     *  "<name>Key", composed data as a child node.
     */
    void WriteParameters( CORE::CDataNode& parameters ) const;

    private:

    CString m_className;
    CString m_name;
    CString m_comment;
    bool m_hasPlace;
    Float32 m_x;
    Float32 m_y;
    TNodeVector m_children;
    TNodeVector m_conditions;
    bool m_isEveryConditionRequired;
    bool m_isInverted;
    TFieldVector m_fields;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H ? */
