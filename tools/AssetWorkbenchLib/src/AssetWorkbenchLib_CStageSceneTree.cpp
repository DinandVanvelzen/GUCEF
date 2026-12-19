/*
 *  AssetWorkbenchLib: the tree of nodes of a scene that a stage shows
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

#include "AssetWorkbenchLib_CStageSceneTree.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageSceneTree::CStageSceneTree( void )
    : m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStageSceneTree::Clear( void )
{GUCEF_TRACE;

    m_nodes.clear();
}

/*-------------------------------------------------------------------------*/

void
CStageSceneTree::AddNode( const CStageSceneNodeInfo& node )
{GUCEF_TRACE;

    m_nodes.push_back( node );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSceneTree::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSceneTree::GetObjectCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_nodes.size(); ++i )
        count += (UInt32) m_nodes[ i ].GetObjects().size();
    return count;
}

/*-------------------------------------------------------------------------*/

const CStageSceneNodeInfo*
CStageSceneTree::GetNodeByIndex( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_nodes.size() ? &m_nodes[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CStageSceneNodeInfo*
CStageSceneTree::FindNode( UInt32 id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nodes.size(); ++i )
        if ( m_nodes[ i ].GetId() == id )
            return &m_nodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneTree::GetChildIds( UInt32 parentId, TIdVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    for ( size_t i=0; i<m_nodes.size(); ++i )
        if ( m_nodes[ i ].GetParentId() == parentId )
            ids.push_back( m_nodes[ i ].GetId() );
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneTree::operator==( const CStageSceneTree& other ) const
{GUCEF_TRACE;

    return m_nodes == other.m_nodes;
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneTree::operator!=( const CStageSceneTree& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
