/*
 *  AssetWorkbenchStageOGRE: the scene of the Ogre 1.x stage backend: a DotScene file as nodes below the content node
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

#ifndef ASSETWORKBENCHLIB_CISTAGESCENE_H
#include "AssetWorkbenchLib_CIStageScene.h"
#define ASSETWORKBENCHLIB_CISTAGESCENE_H
#endif /* ASSETWORKBENCHLIB_CISTAGESCENE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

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

#ifndef GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H
#include "scenebridgeOGRE_COgreSceneBridge.h"
#define GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H
#endif /* GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine half of a scene on Ogre 1.x: a scene in the DotScene format (.scene, read by the codec of OgrePlugin_DotScene) whose
 *  nodes hang below one node of the content node of a COgreWorkbenchStage. The scenes that nodes refer to (the user data "prefabScene")
 *  are loaded below those nodes, the instance batches, terrains and cooked data of the scene are made by the hooks of
 *  CSceneLoaderHooks (see there for the data they read). The nodes of the scene get the ids of their place in a walk of the tree
 *  that starts at the node the scene hangs on (id 0); the ids stay valid until the scene is unloaded.
 *
 *  Made by COgreWorkbenchStage::CreateScene() and owned by that stage; used on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageScene : public ASSETWORKBENCH::CIStageScene
{
    public:

    explicit COgreStageScene( COgreWorkbenchStage& stage );

    virtual ~COgreStageScene() GUCEF_VIRTUAL_OVERRIDE;

    /** The Ogre object of a scene of the line; NULL for another kind */
    static COgreStageScene* From( ASSETWORKBENCH::CIStageScene* scene );

    /**
     *  Whether a node places its terrain the way an Ogre terrain group can take it: no rotation and a scale of one. A terrain
     *  of a node with another placement is built unrotated and unscaled at the position of the node
     */
    static bool IsPlacementOfTerrain( const Ogre::Quaternion& orientation, const Ogre::Vector3& scale );

    /*
     *  CIStageObject
     */

    /** Places the node the scene hangs on: orientation and position; the scale is not used */
    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the scene with its terrains, in the world; false while nothing is loaded */
    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageScene
     */

    /** Loads a .scene of a resource group (by its name in the group); false when the file or the codec is not there */
    virtual bool Load( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Unload( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsLoaded( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetTree( ASSETWORKBENCH::CStageSceneTree& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the node with everything below it; for the node the scene hangs on also the terrains of the whole scene, for any other node those of that node */
    virtual bool GetNodeBounds( UInt32 nodeId, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetFramingBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetHighlightedNode( UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetHighlightedObject( UInt32 nodeId, UInt32 objectIndex ) GUCEF_VIRTUAL_OVERRIDE;

    /** The totals of the meshes the scene shows: sub meshes, vertices and triangles */
    virtual void GetStatistics( ASSETWORKBENCH::SMeshStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WriteInspectorData( UInt32 nodeId, Int32 objectIndex, CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Of the Ogre 1.x line
     */

    /** The node the scene hangs on; NULL when nothing is loaded */
    Ogre::SceneNode* GetRoot( void ) const;

    /** The mesh of the scene when it is one entity with a skeleton and no other entity; false otherwise */
    virtual bool GetSingleSkinnedMesh( CORE::CString& meshName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** How many terrains the scene has: nodes with the user data "terrain" (the resource name of a ".gupterrain") whose terrain was built */
    virtual UInt32 GetTerrainCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The Ogre terrain group of terrain 'index' (in the order of the nodes of the scene); NULL when there is none, and for a terrain of the mesh path */
    Ogre::TerrainGroup* GetTerrainGroup( UInt32 index ) const;

    /** Whether terrain 'index' was built with the mesh path (CTerrainMeshBuilder) instead of the Ogre terrain component; false for an index out of range */
    virtual bool IsTerrainOnMeshPath( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    /** What the scene reported while it was built: terrains that could not be built, with the reason */
    virtual const CORE::CString::StringVector& GetTerrainProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** How many nodes got a referenced scene loaded below them: nodes with the user data "prefabScene" (the resource name of a ".scene") and no entity */
    virtual UInt32 GetReferencedSceneCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** What the scene reported while its referenced scenes were loaded: scenes that are missing or fail, with the reason */
    virtual const CORE::CString::StringVector& GetReferenceProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The hooks of the cooked data of the scene: they run in Load(); the settings take effect at the next Load() */
    PLUGINGLUE::OGRE::CSceneLoaderHooks& GetHooks( void );
    const PLUGINGLUE::OGRE::CSceneLoaderHooks& GetHooks( void ) const;

    /** The gucefSCENE world backing the loaded .gupscene / .gupscene.json, or NULL when a legacy .scene is loaded */
    const SCENE::CSceneWorld* GetSceneWorld( void ) const { return m_hasGupScene ? &m_sceneWorld : GUCEF_NULL; }

    /** Advances what moves with time and what follows the camera of the stage (grass, mesh terrain levels of detail, virtual texture clipmaps) */
    virtual void Update( Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** The same for a camera of your own */
    void Update( const Ogre::Camera& camera, Float32 deltaSeconds );

    private:

    COgreStageScene( const COgreStageScene& src );
    COgreStageScene& operator=( const COgreStageScene& src );

    /** A terrain that the scene made: its node, group and the box it covers */
    class CTerrainEntry
    {
        public:

        CTerrainEntry( void );

        private:

        friend class COgreStageScene;

        Ogre::SceneNode* m_node;
        Ogre::TerrainGroup* m_group;
        Ogre::AxisAlignedBox m_box;
        CORE::CString m_name;
        UInt32 m_pages;
        UInt32 m_layers;
        UInt32 m_columns;
        UInt32 m_rows;
        bool m_isMeshPath;      /**< built by the mesh path: there is no terrain group */
    };

    /** The content of a scene file that nodes refer to, kept once per resource name */
    class CReferencedSceneEntry
    {
        public:

        CReferencedSceneEntry( void );

        private:

        friend class COgreStageScene;

        CORE::CString m_resource;
        Ogre::String m_content;
        CORE::CString m_problem;
        bool m_usable;
    };

    typedef GUCEF::vector< CTerrainEntry > TTerrainVector;
    typedef GUCEF::vector< CReferencedSceneEntry > TReferencedSceneVector;

    static CORE::CString GetObjectKind( const Ogre::MovableObject& object );
    static ASSETWORKBENCH::CStageSceneObjectInfo::EKind GetObjectInfoKind( const Ogre::MovableObject& object );
    static Ogre::AxisAlignedBox GetSubtreeBox( Ogre::SceneNode* node );
    static void CollectObjectBoxes( Ogre::SceneNode* node, GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >& boxes, CORE::CString::StringVector& names );

    Ogre::SceneNode* GetNode( UInt32 nodeId ) const;
    void AddNodeToList( Ogre::SceneNode* node, UInt32 parentId );
    void DestroyTree( Ogre::SceneNode* node );
    void ShowBox( const Ogre::AxisAlignedBox& box );
    void BuildTerrains( Ogre::SceneNode* node, const CORE::CString& groupName );
    void DestroyTerrains( void );
    bool GetTerrainBox( Ogre::AxisAlignedBox& box, Ogre::SceneNode* node ) const;
    void LoadReferencedScenes( Ogre::SceneNode* node, const CORE::CString& groupName, UInt32 depth );
    const CReferencedSceneEntry& GetReferencedScene( const CORE::CString& resourceName, const CORE::CString& groupName );

    private:

    COgreWorkbenchStage& m_stage;
    Ogre::SceneNode* m_root;
    CORE::CString m_groupName;
    CORE::CString m_sceneName;
    GUCEF::vector< Ogre::SceneNode* > m_nodes;      /**< the nodes of the tree as they were when it was made, by id */
    GUCEF::vector< UInt32 > m_parents;              /**< the id of the parent of every node */
    ASSETWORKBENCH::CStageSceneTree m_tree;                         /**< what GetTree() answers: the tree as it was when the scene was loaded */
    CORE::CString::StringVector m_meshNames;
    TReferencedSceneVector m_referencedScenes;
    UInt32 m_referenceCount;
    CORE::CString::StringVector m_referenceProblems;
    TTerrainVector m_terrains;
    CORE::CString::StringVector m_terrainProblems;
    PLUGINGLUE::OGRE::CInstanceBatchBuilder m_instances;    /**< the instance batches that nodes of the scene name, drawn as instanced cells */
    PLUGINGLUE::OGRE::CSceneLoaderHooks m_hooks;            /**< what the cooked data of the scene starts: wind, sequences, grass, ... */
    SCENE::OGRE::COgreSceneRenderBridge m_renderBridge;     /**< declared before m_sceneWorld so it outlives world destruction */
    SCENE::CSceneWorld m_sceneWorld;
    bool m_hasGupScene;
    bool m_visible;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */
