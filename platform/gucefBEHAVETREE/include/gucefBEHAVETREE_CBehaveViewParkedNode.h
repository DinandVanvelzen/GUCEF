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

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H
#define GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeNodeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H ? */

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
 *  A node with everything below it that is not connected to a behavior tree, see CBehaveViewData.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveViewParkedNode
{
    public:

    CBehaveViewParkedNode( void );

    CBehaveViewParkedNode( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const Float32 x, const Float32 y );

    const TBehaviorTreeNodeDefinitionNoLockPtr& GetNode( void ) const;

    Float32 GetX( void ) const;

    Float32 GetY( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** False when there is no node or it cannot be read */
    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaveViewParkedNode& other ) const;

    bool operator!=( const CBehaveViewParkedNode& other ) const;

    private:

    TBehaviorTreeNodeDefinitionNoLockPtr m_node;
    Float32 m_x;
    Float32 m_y;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWPARKEDNODE_H ? */
