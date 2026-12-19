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

#ifndef ASSETWORKBENCHLIB_CSTAGESCENETREE_H
#define ASSETWORKBENCHLIB_CSTAGESCENETREE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H
#include "AssetWorkbenchLib_CStageSceneNodeInfo.h"
#define ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H
#endif /* ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The nodes of a scene in the order the backend lists them; a parent is listed before its children */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageSceneTree
{
    public:

    typedef GUCEF::vector< UInt32 > TIdVector;

    CStageSceneTree( void );

    void Clear( void );

    void AddNode( const CStageSceneNodeInfo& node );

    UInt32 GetNodeCount( void ) const;

    /** The objects of all nodes */
    UInt32 GetObjectCount( void ) const;

    /** The node at a position of the list; NULL for a position that is not there */
    const CStageSceneNodeInfo* GetNodeByIndex( UInt32 index ) const;

    /** The node with this id; NULL when there is none */
    const CStageSceneNodeInfo* FindNode( UInt32 id ) const;

    /** The ids of the nodes whose parent is 'parentId' (CStageSceneNodeInfo::NoNodeId for the nodes at the top), in the order of the list */
    void GetChildIds( UInt32 parentId, TIdVector& ids ) const;

    bool operator==( const CStageSceneTree& other ) const;
    bool operator!=( const CStageSceneTree& other ) const;

    private:

    typedef GUCEF::vector< CStageSceneNodeInfo > TNodeVector;

    TNodeVector m_nodes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGESCENETREE_H ? */
