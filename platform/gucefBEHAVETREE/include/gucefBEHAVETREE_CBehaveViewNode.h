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

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H
#define GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H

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
 *  The place of a node of a behavior tree in a diagram, see CBehaveViewData.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveViewNode
{
    public:

    CBehaveViewNode( void );

    /** The way to the node: the child indices from the root, which is "0", for example "0/2" */
    const CString& GetPath( void ) const;

    void SetPath( const CString& value );

    /** With the name and the class name this finds the node again after the tree was changed */
    const CString& GetNodeTypeName( void ) const;

    void SetNodeTypeName( const CString& value );

    const CString& GetName( void ) const;

    void SetName( const CString& value );

    const CString& GetClassName( void ) const;

    void SetClassName( const CString& value );

    /** To the right */
    Float32 GetX( void ) const;

    void SetX( const Float32 value );

    /** Downwards */
    Float32 GetY( void ) const;

    void SetY( const Float32 value );

    /** True when the nodes below it are not shown */
    bool IsFolded( void ) const;

    void SetFolded( const bool value );

    /** Writes the members that differ from their default */
    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaveViewNode& other ) const;

    bool operator!=( const CBehaveViewNode& other ) const;

    private:

    CString m_path;
    CString m_type;
    CString m_name;
    CString m_className;
    Float32 m_x;
    Float32 m_y;
    bool m_folded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWNODE_H ? */
