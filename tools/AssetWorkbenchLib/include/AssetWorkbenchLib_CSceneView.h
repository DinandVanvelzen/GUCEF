/*
 *  AssetWorkbenchLib: the scene view: a DotScene file in a stage, its node tree for the browser, the selection highlighted, its properties for the inspector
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

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#define ASSETWORKBENCHLIB_CSCENEVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#include "AssetWorkbenchLib_CSceneTreeFileSystemAccess.h"
#define ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#endif /* ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESCENE_H
#include "AssetWorkbenchLib_CIStageScene.h"
#define ASSETWORKBENCHLIB_CISTAGESCENE_H
#endif /* ASSETWORKBENCHLIB_CISTAGESCENE_H ? */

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

/**
 *  A scene file (on Ogre 1.x a .scene in the DotScene format, read by the codec of OgrePlugin_DotScene) in a stage, shown by a
 *  CIStageScene of the stage. The nodes that the file makes hang below one node of the stage; their tree is given to a content
 *  browser as a file system (CSceneTreeFileSystemAccess), a node being a folder and its objects files. Selecting a node or an
 *  object draws the bounding box of it and what it holds in the world, and the inspector lists its properties: the transform of a
 *  node and what is attached to it, the type and mesh of an entity, the light type and colours of a light.
 *
 *  The meshes that the file names are looked up in the resource group of the scene, in the folder of the scene and the mount.
 *  What only one line has (the terrain groups, the hooks of the cooked data, the node of the scene of Ogre 1.x) is reached through the
 *  CIStageScene of the line (COgreStageScene).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSceneView
{
    public:

    explicit CSceneView( CIWorkbenchStage& stage );

    ~CSceneView();

    /** Loads a .scene of a resource group (by its name in the group); false when the file or the codec is not there */
    bool Load( const CORE::CString& groupName, const CORE::CString& sceneName );

    void Unload( void );

    bool IsLoaded( void ) const;

    /** The scene of the stage that shows the file */
    CIStageScene& GetScene( void );

    const CIStageScene& GetScene( void ) const;

    /** The mesh of the scene when it is one entity with a skeleton and no other entity; false otherwise */
    bool GetSingleSkinnedMesh( CORE::CString& meshName ) const;

    /** How many nodes the scene has, not counting the one the stage gives it */
    UInt32 GetNodeCount( void ) const;

    UInt32 GetObjectCount( void ) const;

    /** The tree for the content browser; made with the view, its contents change with every Load() (Refresh() the form after it) */
    CORE::TFileSystemAccessPtr GetFileSystem( void ) const;

    /**
     *  The box of the whole scene in the world: the center and the radius for the camera. Sky domes, cloud rings and other giant
     *  background objects are in the scene but not in this box (see GetFramingBox()): a scene of props of 12 metres in a dome of 3
     *  kilometres is framed on the props
     */
    void GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const;

    /** How far the farthest part of the scene, the background included, is from the middle of the framing box (for the far clip plane of the camera) */
    Float32 GetReach( void ) const;

    /** The same as a box. False for a scene with nothing in it */
    bool GetBoundingBox( COrbitController::SVector3& minimum, COrbitController::SVector3& maximum ) const;

    /**
     *  The box that the camera frames, of the boxes of the objects 'boxes' (with their names): those that are a sky (by name) or whose
     *  biggest side is more than 'maxRatio' times the median of the biggest sides are left out, unless that leaves nothing. 'left' is
     *  the number left out. An empty box stands for a part without geometry
     */
    static bool GetFramingBox( const GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, const CORE::CString::StringVector& names, Float32 maxRatio, GEOMETRY::CTAxisAlignedBox3D< Float32 >& box, UInt32& left );

    /** How many terrains the scene has: nodes with the user data "terrain" (the resource name of a ".gupterrain") whose terrain was built */
    UInt32 GetTerrainCount( void ) const;

    /** Whether terrain 'index' was built with the mesh path (CTerrainMeshBuilder) instead of the terrain component of the engine; false for an index out of range */
    bool IsTerrainOnMeshPath( UInt32 index ) const;

    /** What the scene reported while it was built: terrains that could not be built, with the reason */
    const CORE::CString::StringVector& GetTerrainProblems( void ) const;

    /** How many nodes got a referenced scene loaded below them: nodes with the user data "prefabScene" (the resource name of a ".scene") and no entity */
    UInt32 GetReferencedSceneCount( void ) const;

    /** What the scene reported while its referenced scenes were loaded: scenes that are missing or fail, with the reason */
    const CORE::CString::StringVector& GetReferenceProblems( void ) const;

    /** Advances what moves with time (the sequences that play) and what follows the camera of the stage (grass, mesh terrain levels of detail, virtual texture clipmaps) */
    void Update( Float32 deltaSeconds );

    /** The same by the clock: the time since the last call (at most a quarter of a second), for the loop of the application */
    void Update( void );

    /** Selects a node by its path in the tree ("/" for the whole scene), or an object by its file path ("/Parent/Child/TheCube.entity") */
    bool Select( const CORE::CString& path );

    const CORE::CString& GetSelectedPath( void ) const;

    /** The properties of what is selected, for the property inspector */
    void WriteInspectorData( CORE::CDataNode& root ) const;

    private:

    CSceneView( const CSceneView& src );
    CSceneView& operator=( const CSceneView& src );

    /** The node (and the object of it, -1 for none) that a path of the tree names; false for a path that names nothing */
    bool FindPath( const CORE::CString& path, UInt32& nodeId, Int32& objectIndex ) const;

    void BuildTree( void );

    private:

    CIWorkbenchStage& m_stage;
    CIStageScene* m_scene;
    CSceneTreeFileSystemAccess* m_tree;
    CORE::TFileSystemAccessPtr m_treePtr;
    CStageSceneTree m_stageTree;
    CORE::CString m_groupName;
    CORE::CString m_sceneName;
    CORE::CString m_selectedPath;
    UInt64 m_updateTick;                                /**< the tick of the last Update() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */
