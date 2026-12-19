/*
 *  AssetWorkbenchLib: the engine half of a scene shown in a stage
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

#ifndef ASSETWORKBENCHLIB_CISTAGESCENE_H
#define ASSETWORKBENCHLIB_CISTAGESCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#include "AssetWorkbenchLib_CIStageObject.h"
#define ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#endif /* ASSETWORKBENCHLIB_CISTAGEOBJECT_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGESCENETREE_H
#include "AssetWorkbenchLib_CStageSceneTree.h"
#define ASSETWORKBENCHLIB_CSTAGESCENETREE_H
#endif /* ASSETWORKBENCHLIB_CSTAGESCENETREE_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CIStageModel;

/**
 *  The engine half of a scene file in a stage (the engine half of CSceneView). A node is named by the id the tree
 *  (CStageSceneTree) gives it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageScene : public CIStageObject
{
    public:

    virtual ~CIStageScene();

    virtual bool Load( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem ) = 0;

    virtual void Unload( void ) = 0;

    virtual bool IsLoaded( void ) const = 0;

    /** The nodes of the scene, with their objects */
    virtual bool GetTree( CStageSceneTree& tree ) const = 0;

    /** The box of a node with everything below it, in the world; false for a node that is not there */
    virtual bool GetNodeBounds( UInt32 nodeId, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const = 0;

    /** The box the camera frames: the whole scene without the sky and other giant background */
    virtual bool GetFramingBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const = 0;

    /** Draws the box of a node and what it holds; CStageSceneNodeInfo::NoNodeId takes the highlight away */
    virtual void SetHighlightedNode( UInt32 nodeId ) = 0;

    virtual void GetStatistics( SMeshStatistics& statistics ) const = 0;

    /** Draws the box of one object of a node, by its place in the list of the node's objects; false for an object that is not there */
    virtual bool SetHighlightedObject( UInt32 nodeId, UInt32 objectIndex ) = 0;

    /**
     *  What the inspector lists of a node (objectIndex -1: the transform, the number of children, what is attached and the terrains of
     *  the node) or of one object of it (the kind and size, and what is particular to its kind), as children of 'root'
     */
    virtual void WriteInspectorData( UInt32 nodeId, Int32 objectIndex, CORE::CDataNode& root ) const = 0;

    /** A model view of an entity of the scene, for the model tools; NULL when the node has none. It belongs to the scene */
    virtual CIStageModel* GetModel( UInt32 nodeId ) = 0;

    /** The mesh of the scene when it is one entity with a skeleton and no other entity; false otherwise */
    virtual bool GetSingleSkinnedMesh( CORE::CString& meshName ) const = 0;

    /*
     *  Terrains and referenced scenes
     */

    /** How many terrains the scene has: nodes with the user data "terrain" (the resource name of a ".gupterrain") whose terrain was built */
    virtual UInt32 GetTerrainCount( void ) const = 0;

    /** Whether terrain 'index' was built with the mesh path instead of the terrain component of the engine; false for an index out of range */
    virtual bool IsTerrainOnMeshPath( UInt32 index ) const = 0;

    /** What the scene reported while it was built: terrains that could not be built, with the reason */
    virtual const CORE::CString::StringVector& GetTerrainProblems( void ) const = 0;

    /** How many nodes got a referenced scene loaded below them: nodes with the user data "prefabScene" (the resource name of a ".scene") and no entity */
    virtual UInt32 GetReferencedSceneCount( void ) const = 0;

    /** What the scene reported while its referenced scenes were loaded: scenes that are missing or fail, with the reason */
    virtual const CORE::CString::StringVector& GetReferenceProblems( void ) const = 0;

    /*
     *  Time and camera
     */

    /** Advances what moves with time and what follows the camera of the stage (grass, terrain levels of detail, virtual texture clipmaps) */
    virtual void Update( Float32 deltaSeconds ) = 0;

    protected:

    CIStageScene( void );

    private:

    CIStageScene( const CIStageScene& src );
    CIStageScene& operator=( const CIStageScene& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGESCENE_H ? */
