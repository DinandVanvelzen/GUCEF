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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#include "gucefBEHAVETREE_CBehaveViewParkedNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveViewParkedNode::CBehaveViewParkedNode( void )
    : m_node()
    , m_x( 0.0f )
    , m_y( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveViewParkedNode::CBehaveViewParkedNode( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const Float32 x, const Float32 y )
    : m_node( node )
    , m_x( x )
    , m_y( y )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const TBehaviorTreeNodeDefinitionNoLockPtr&
CBehaveViewParkedNode::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewParkedNode::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewParkedNode::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewParkedNode::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNode* parkedNode = m_node.IsNULL() ? GUCEF_NULL : node.AddChild( "node", GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != parkedNode && m_node->Serialize( *parkedNode ) &&
           CBehaveConfigSupport::WriteFloat( node, "x", m_x, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "y", m_y, 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewParkedNode::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* parkedNode = node.FindChild( "node" );
    TBehaviorTreeNodeDefinitionNoLockPtr parsed( GUCEF_NEW CBehaviorTreeNodeDefinition() );
    if ( GUCEF_NULL == parkedNode || !parsed->Deserialize( *parkedNode ) )
        return false;
    m_node = parsed;
    m_x = CBehaveConfigSupport::ReadFloat( node, "x", 0.0f );
    m_y = CBehaveConfigSupport::ReadFloat( node, "y", 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewParkedNode::operator==( const CBehaveViewParkedNode& other ) const
{GUCEF_TRACE;

    if ( m_x != other.m_x || m_y != other.m_y || m_node.IsNULL() != other.m_node.IsNULL() )
        return false;
    return m_node.IsNULL() || *m_node.GetPointer() == *other.m_node.GetPointer();
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewParkedNode::operator!=( const CBehaveViewParkedNode& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
