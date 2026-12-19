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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#include "AssetWorkbenchLib_CSceneTreeFileSystemAccess.h"
#define ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#endif /* ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#include "pluginglueOGRE_CSceneLoaderHooks.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */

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
 *  An Ogre scene in the DotScene format (.scene, read by the codec of OgrePlugin_DotScene) in a stage. The nodes that the file
 *  makes hang below one node of the stage; their tree is given to a content browser as a file system
 *  (CSceneTreeFileSystemAccess), a node being a folder and its objects files. Selecting a node or an object draws the bounding
 *  box of it and what it holds in the world, and the inspector lists its properties: the transform of a node and what is attached
 *  to it, the type and mesh of an entity, the light type and colours of a light.
 *
 *  The meshes that the file names are looked up in the resource group of the scene, in the folder of the scene and the mount.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSceneView
{
    public:

    explicit CSceneView( CWorkbenchStage& stage );

    ~CSceneView();

    /** Loads a .scene of a resource group (by its name in the group); false when the file or the codec is not there */
    bool Load( const CORE::CString& groupName, const CORE::CString& sceneName );

    void Unload( void );

    bool IsLoaded( void ) const;

    /** The node the scene hangs on; NULL when nothing is loaded */
    Ogre::SceneNode* GetRoot( void ) const;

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
     *  the number left out
     */
    static bool GetFramingBox( const GUCEF::vector< Ogre::AxisAlignedBox >& boxes, const CORE::CString::StringVector& names, Float32 maxRatio, Ogre::AxisAlignedBox& box, UInt32& left );

    /** As above on boxes that hold no engine type; an empty box stands for a part without geometry */
    static bool GetFramingBox( const GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, const CORE::CString::StringVector& names, Float32 maxRatio, GEOMETRY::CTAxisAlignedBox3D< Float32 >& box, UInt32& left );

    /** How many terrains the scene has: nodes with the user data "terrain" (the resource name of a ".gupterrain") whose terrain was built */
    UInt32 GetTerrainCount( void ) const;

    /** The Ogre terrain group of terrain 'index' (in the order of the nodes of the scene); NULL when there is none, and for a terrain of the mesh path */
    Ogre::TerrainGroup* GetTerrainGroup( UInt32 index ) const;

    /** Whether terrain 'index' was built with the mesh path (CTerrainMeshBuilder) instead of the Ogre terrain component; false for an index out of range */
    bool IsTerrainOnMeshPath( UInt32 index ) const;

    /** What the scene reported while it was built: terrains that could not be built, with the reason */
    const CORE::CString::StringVector& GetTerrainProblems( void ) const;

    /**
     *  Whether a node places its terrain the way an Ogre terrain group can take it: no rotation and a scale of one. A terrain
     *  of a node with another placement is built unrotated and unscaled at the position of the node
     */
    static bool IsPlacementOfTerrain( const Ogre::Quaternion& orientation, const Ogre::Vector3& scale );

    /** How many nodes got a referenced scene loaded below them: nodes with the user data "prefabScene" (the resource name of a ".scene") and no entity */
    UInt32 GetReferencedSceneCount( void ) const;

    /** What the scene reported while its referenced scenes were loaded: scenes that are missing or fail, with the reason */
    const CORE::CString::StringVector& GetReferenceProblems( void ) const;

    /**
     *  The hooks of the cooked data of the scene (parameter collections, wind, light profiles, instance expansion, level sequences,
     *  mesh terrain, grass, runtime virtual textures): they run in Load(), see CSceneLoaderHooks for the data they read. The
     *  settings take effect at the next Load().
     */
    PLUGINGLUE::OGRE::CSceneLoaderHooks& GetHooks( void );
    const PLUGINGLUE::OGRE::CSceneLoaderHooks& GetHooks( void ) const;

    /** Advances what moves with time (the sequences that play) and what follows the camera of the stage (grass, mesh terrain levels of detail, virtual texture clipmaps) */
    void Update( Float32 deltaSeconds );

    /** The same by the clock: the time since the last call (at most a quarter of a second), for the loop of the application */
    void Update( void );

    /** The same for a camera of your own */
    void Update( const Ogre::Camera& camera, Float32 deltaSeconds );

    /** Selects a node by its path in the tree ("/" for the whole scene), or an object by its file path ("/Parent/Child/TheCube.entity") */
    bool Select( const CORE::CString& path );
    const CORE::CString& GetSelectedPath( void ) const;

    /** The properties of what is selected, for the property inspector */
    void WriteInspectorData( CORE::CDataNode& root ) const;

    private:

    CSceneView( const CSceneView& src );
    CSceneView& operator=( const CSceneView& src );

    Ogre::SceneNode* FindNode( const CORE::CString& path ) const;
    Ogre::MovableObject* FindObject( const CORE::CString& filePath ) const;
    void AddNodeToTree( Ogre::SceneNode* node, const CORE::CString& path, CSceneTreeFileSystemAccess::TNodeVector& nodes );
    void DestroyTree( Ogre::SceneNode* node );
    void ShowBox( const Ogre::AxisAlignedBox& box );
    static Ogre::AxisAlignedBox GetSubtreeBox( Ogre::SceneNode* node );
    static CORE::CString GetObjectKind( const Ogre::MovableObject& object );
    void BuildTerrains( Ogre::SceneNode* node, const CORE::CString& groupName );
    void DestroyTerrains( void );

    /** The content of a scene file that nodes refer to, kept once per resource name */
    struct SReferencedScene
    {
        CORE::CString resource;
        Ogre::String content;
        CORE::CString problem;
        bool usable;

        SReferencedScene( void ) : resource(), content(), problem(), usable( false ) {}
    };
    typedef GUCEF::vector< SReferencedScene > TReferencedSceneVector;

    void LoadReferencedScenes( Ogre::SceneNode* node, const CORE::CString& groupName, UInt32 depth );
    const SReferencedScene& GetReferencedScene( const CORE::CString& resourceName, const CORE::CString& groupName );
    bool GetTerrainBox( Ogre::AxisAlignedBox& box, Ogre::SceneNode* node ) const;

    private:

    CWorkbenchStage& m_stage;
    Ogre::SceneNode* m_root;
    CSceneTreeFileSystemAccess* m_tree;
    CORE::TFileSystemAccessPtr m_treePtr;
    CORE::CString m_groupName;
    CORE::CString m_sceneName;
    CORE::CString m_selectedPath;
    UInt32 m_nodeCount;
    UInt32 m_objectCount;
    CORE::CString::StringVector m_meshNames;
    /** A terrain that the scene made: its node, group and the box it covers */
    struct STerrain
    {
        Ogre::SceneNode* node;
        Ogre::TerrainGroup* group;
        Ogre::AxisAlignedBox box;
        CORE::CString name;
        UInt32 pages;
        UInt32 layers;
        UInt32 columns;
        UInt32 rows;
        bool isMeshPath;        /**< built by the mesh path: there is no terrain group */

        STerrain( void ) : node( GUCEF_NULL ), group( GUCEF_NULL ), box(), name(), pages( 0 ), layers( 0 ), columns( 0 ), rows( 0 ), isMeshPath( false ) {}
    };
    typedef GUCEF::vector< STerrain > TTerrainVector;

    TReferencedSceneVector m_referencedScenes;
    UInt32 m_referenceCount;
    CORE::CString::StringVector m_referenceProblems;
    TTerrainVector m_terrains;
    CORE::CString::StringVector m_terrainProblems;
    PLUGINGLUE::OGRE::CInstanceBatchBuilder m_instances;    /**< the instance batches that nodes of the scene name, drawn as instanced cells */
    PLUGINGLUE::OGRE::CSceneLoaderHooks m_hooks;            /**< what the cooked data of the scene starts: wind, sequences, grass, ... */
    UInt64 m_updateTick;                                    /**< the tick of the last Update() */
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
