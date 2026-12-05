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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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
 *  One node of an animation graph definition: its id, its kind and its settings, the
 *  object of the node in the graph file as a DataNode, kept whole so that kinds can read what they need and a file
 *  round trip keeps what this version does not know. The inputs are the indices of the nodes it takes poses from, in
 *  the order its kind lists them; the graph definition resolves them when it is finalised. The nodes of a sub-graph
 *  join the graph that uses it, their ids prefixed with the id of the sub-graph node ("swim/stroke"), see
 *  CAnimationGraphDefinition.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphNodeDefinition
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CORE::CString id;               /**< nodes of a sub-graph: the id of the sub-graph node, '/', their own id */
    CORE::CString kind;
    CORE::CString scope;            /**< empty for the nodes of the file; nodes of a sub-graph: the prefix of their id */
    CORE::CDataNode settings;       /**< every member of the node object, id and kind included */
    TUInt32Vector inputs;           /**< node indices, resolved by CAnimationGraphDefinition::Finalize() */

    CAnimationGraphNodeDefinition( void );

    /** A node of the given id and kind with these settings; the id and kind are written into the settings */
    CAnimationGraphNodeDefinition( const CORE::CString& nodeId, const CORE::CString& nodeKind, const CORE::CDataNode& nodeSettings );

    /** Whether the settings have the member (an attribute or a child) */
    bool HasMember( const char* name ) const;

    /** The member as text, empty when there is none */
    CORE::CString GetString( const char* name ) const;

    /** The member as a number; 'fallback' when there is none. False for a member that is not a finite number */
    bool GetFloat( const char* name, Float32 fallback, Float32& value ) const;

    /** The member as a bool; 'fallback' when there is none */
    bool GetBool( const char* name, bool fallback ) const;

    /** The child member (an array or object), NULL when there is none */
    const CORE::CDataNode* GetChild( const char* name ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H ? */
