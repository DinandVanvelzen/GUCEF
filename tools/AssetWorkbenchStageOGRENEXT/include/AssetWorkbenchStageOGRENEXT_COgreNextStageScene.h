/*
 *  AssetWorkbenchStageOGRENEXT: the scene of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGESCENE_H
#include "AssetWorkbenchLib_CIStageScene.h"
#define ASSETWORKBENCHLIB_CISTAGESCENE_H
#endif /* ASSETWORKBENCHLIB_CISTAGESCENE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

#ifndef GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H
#include "scenebridgeOGRENEXT_COgreNextSceneBridge.h"
#define GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H
#endif /* GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextWorkbenchStage;

/**
 *  The engine half of a scene on OgreNext: a scene in the SceneFormat of OgreNext (a JSON file of a resource group) whose nodes,
 *  items, lights and decals hang below one node of the content node of a COgreNextWorkbenchStage.
 *
 *  The file is read through the resource group and given to the importer of OgreNext as a string. The importer looks the meshes and
 *  textures of the scene up in a resource group of this scene, "SceneFormatImporter" for the first; this class fills that group with the folder of the
 *  scene file and its "v2", "v1" and "textures" folders (the same places as the importer of OgreNext uses for a scene folder, but
 *  over the VFS) and with the roots of the locations of the resource group of the file, as a cooked scene names its meshes from the
 *  folder above its pack; it initialises the group, and removes it again with the scene. Every open scene has a group of its own, so scenes
 *  with files of the same names can be open next to each other, on one stage or on several; datablocks have one name for the whole process.
 *
 *  The nodes get the ids of their place in a walk of the tree that starts at the node the scene hangs on (id 0); the nodes
 *  of the static part of the scene are listed below it. The ids stay valid until the scene is unloaded. Items and lights are listed with their objects; the
 *  scene settings (ambient light, sky, shadows) of the file, instant radiosity and probes are not imported, as the stage owns the lighting.
 *  A scene with decals turns the clustered Forward+ of the scene manager on. All decals share the textures of the scene; decals of a prefab
 *  with other textures are left out, and so are those of a second scene on the same stage.
 *  The static nodes of a scene are not moved by SetTransform().
 *
 *  The document that the cooker writes beside a scene is applied by PLUGINGLUE::OGRENEXT::COgreNextSceneExtras: meshes with morph
 *  targets, levels of detail that are meshes of their own (they follow the camera in Update()) and instances of prefabs, whose nodes
 *  are listed as nodes of the scene. The files that the user data of the scene names are applied by COgreNextSceneBinder: wind, parameter
 *  collections, instance batches, baked light, light profiles and sequences. Environment variables switch each of them off (see the README). The
 *  look of a scene is not shown: the stage has the light, the background and the workspace.
 *
 *  Made by COgreNextWorkbenchStage::CreateScene() and owned by that stage; used on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageScene : public ASSETWORKBENCH::CIStageScene
{
    public:

    /** The name of the resource group that the importer of OgreNext reads the meshes and textures of the first scene from; others get a number behind it */
    static const CORE::CString ImporterGroupName;

    explicit COgreNextStageScene( COgreNextWorkbenchStage& stage );

    virtual ~COgreNextStageScene() GUCEF_VIRTUAL_OVERRIDE;

    /** The scene of the line; NULL for another kind */
    static COgreNextStageScene* From( ASSETWORKBENCH::CIStageScene* scene );

    /** How many scenes are open in the process, on all stages */
    static UInt32 GetOpenSceneCount( void );

    /** The resource group that the importer reads the meshes and textures of this scene from; empty while nothing is loaded */
    const CORE::CString& GetImporterGroup( void ) const;

    /** Takes the scene out of the scene manager while it is still there: called before the stage destroys its scene manager */
    void OnStageShutdown( void );

    /*
     *  CIStageObject
     */

    /** Places the node the scene hangs on: orientation and position; the scale is not used */
    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the scene without its lights, in the world; false while nothing is loaded */
    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageScene
     */

    /** Loads a SceneFormat file of a resource group (by its name in the group); false with the reason when the file or the importer fails */
    virtual bool Load( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Unload( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsLoaded( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetTree( ASSETWORKBENCH::CStageSceneTree& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetNodeBounds( UInt32 nodeId, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetFramingBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetHighlightedNode( UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetHighlightedObject( UInt32 nodeId, UInt32 objectIndex ) GUCEF_VIRTUAL_OVERRIDE;

    /** The totals of the meshes of the items of the scene: sub meshes, vertices and triangles */
    virtual void GetStatistics( ASSETWORKBENCH::SMeshStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WriteInspectorData( UInt32 nodeId, Int32 objectIndex, CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetSingleSkinnedMesh( CORE::CString& meshName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The terrains that nodes of the scene name and OgreNextPlugin_GucefTerrain has made */
    virtual UInt32 GetTerrainCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsTerrainOnMeshPath( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString::StringVector& GetTerrainProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The nodes that a prefab, a scene of its own, was placed below */
    virtual UInt32 GetReferencedSceneCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** What of the document beside the scene could not be done, prefabs and other parts */
    virtual const CORE::CString::StringVector& GetReferenceProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Shows the levels of detail for the camera of the stage and advances the clips of the morph targets that play */
    virtual void Update( Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** The node the scene hangs on; NULL when nothing is loaded */
    Ogre::SceneNode* GetRoot( void ) const;

    /** The node that the static part of the scene hangs on; NULL when nothing is loaded */
    Ogre::SceneNode* GetStaticRoot( void ) const;

    /** Gives the static part of the scene the transform of the content node: a static node cannot be a child of it */
    void PlaceStaticPart( void );

    /** What the document beside the scene gave it: the morph targets, the levels of detail and the instances of prefabs */
    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras& GetExtras( void );

    /** What the files that the scene names gave it */
    PLUGINGLUE::OGRENEXT::COgreNextSceneBinder& GetBinder( void );

    /** The gucefSCENE world backing the loaded .gupscene / .gupscene.json, or NULL when a legacy .scene.json is loaded */
    const SCENE::CSceneWorld* GetSceneWorld( void ) const { return m_hasGupScene ? &m_sceneWorld : GUCEF_NULL; }

    private:

    COgreNextStageScene( const COgreNextStageScene& src );
    COgreNextStageScene& operator=( const COgreNextStageScene& src );

    Ogre::SceneNode* GetNode( UInt32 nodeId ) const;

    void AddNodeToList( Ogre::SceneNode* node, UInt32 parentId );

    /** Lists the node and everything below it, the children of the static root as children of 'parentId' */
    void BuildTree( void );

    /** Destroys what hangs in the node and the nodes below it, children first */
    void DestroyTree( Ogre::SceneNode* node );

    /** Draws the box of a node or object in the line set "Selection" of the stage; an empty box takes the highlight away */
    void ShowBox( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box );

    /** Takes the first importer group that no open scene has */
    void OpenImporterGroup( void );

    /** Drops the importer group with its resources */
    void CloseImporterGroup( void );

    /** Whether no other open scene draws its decals with the scene manager of this one */
    bool OwnsDecalTextures( void ) const;

    /** Adds the locations of the scene folder and the roots of the locations of its group to the group of the importer; false with the reason */
    bool AddSceneLocations( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem );

    private:

    COgreNextWorkbenchStage& m_stage;
    Ogre::SceneNode* m_root;                /**< the dynamic root of the scene, a child of the content node */
    Ogre::SceneNode* m_staticPlace;         /**< has the transform of the content node, a child of the static root of the scene manager */
    Ogre::SceneNode* m_staticRoot;          /**< the static root of the scene, a child of 'm_staticPlace' */
    CORE::CString m_sceneName;
    GUCEF::vector< Ogre::SceneNode* > m_nodes;      /**< the nodes of the tree as they were when it was made, by id */
    ASSETWORKBENCH::CStageSceneTree m_tree;         /**< what GetTree() answers */
    CORE::CString::StringVector m_meshNames;        /**< the meshes of the items, taken out of the mesh manager with the scene */
    CORE::CString m_importerGroup;                  /**< the resource group of the importer for this scene, empty while nothing is loaded */
    PLUGINGLUE::OGRENEXT::COgreNextSceneBinder m_binder;    /**< what the document beside the scene and the files that it names add to it */
    SCENE::OGRENEXT::COgreNextSceneRenderBridge m_renderBridge; /**< declared before m_sceneWorld so it outlives world destruction */
    SCENE::CSceneWorld m_sceneWorld;
    bool m_hasGupScene;
    bool m_visible;
    bool m_highlighted;                     /**< the line set "Selection" draws a box */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESCENE_H ? */
