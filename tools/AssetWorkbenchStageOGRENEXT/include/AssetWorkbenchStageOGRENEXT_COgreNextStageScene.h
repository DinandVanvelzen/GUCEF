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
 *  items and lights hang below one node of the content node of a COgreNextWorkbenchStage.
 *
 *  The file is read through the resource group and given to the importer of OgreNext as a string. The importer looks the meshes and
 *  textures of the scene up in the fixed resource group "SceneFormatImporter"; this class fills that group with the folder of the
 *  scene file and its "v2", "v1" and "textures" folders (the same places as the importer of OgreNext uses for a scene folder, but
 *  over the VFS), initialises it, and removes it again with the scene. The group name is shared by the whole process, so one scene
 *  of this kind is open at a time: a second Load() while another scene (of any stage) is loaded fails and names the stage that holds it.
 *
 *  The nodes get the ids of their place in a walk of the tree that starts at the node the scene hangs on (id 0); the nodes
 *  of the static part of the scene are listed below it. The ids stay valid until the scene is unloaded. Items and lights are listed with their objects; the
 *  scene settings (ambient light, sky, shadows) of the file, decals, instant radiosity and probes are not imported, as the stage owns the lighting.
 *  The static nodes of a scene are not moved by SetTransform().
 *
 *  Made by COgreNextWorkbenchStage::CreateScene() and owned by that stage; used on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageScene : public ASSETWORKBENCH::CIStageScene
{
    public:

    /** The name of the resource group that the importer of OgreNext reads the meshes and textures of a scene from */
    static const CORE::CString ImporterGroupName;

    explicit COgreNextStageScene( COgreNextWorkbenchStage& stage );

    virtual ~COgreNextStageScene() GUCEF_VIRTUAL_OVERRIDE;

    /** The scene of the line; NULL for another kind */
    static COgreNextStageScene* From( ASSETWORKBENCH::CIStageScene* scene );

    /** The stage that holds the scene which is open now, NULL when none is */
    static const COgreNextWorkbenchStage* GetOpenSceneStage( void );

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

    /** The stage makes no model views of the items of a scene: always NULL */
    virtual ASSETWORKBENCH::CIStageModel* GetModel( UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetSingleSkinnedMesh( CORE::CString& meshName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A SceneFormat scene has no terrains: zero */
    virtual UInt32 GetTerrainCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsTerrainOnMeshPath( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString::StringVector& GetTerrainProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A SceneFormat scene refers to no other scenes: zero */
    virtual UInt32 GetReferencedSceneCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString::StringVector& GetReferenceProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Nothing in the scene moves with time or follows the camera */
    virtual void Update( Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** The node the scene hangs on; NULL when nothing is loaded */
    Ogre::SceneNode* GetRoot( void ) const;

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

    /** Adds the locations of the scene folder to the group of the importer; false with the reason */
    bool AddSceneLocations( const CORE::CString& group, const CORE::CString& fileName, CORE::CString& problem );

    private:

    COgreNextWorkbenchStage& m_stage;
    Ogre::SceneNode* m_root;                /**< the dynamic root of the scene, a child of the content node */
    Ogre::SceneNode* m_staticRoot;          /**< the static root of the scene, a child of the static root of the scene manager */
    CORE::CString m_sceneName;
    GUCEF::vector< Ogre::SceneNode* > m_nodes;      /**< the nodes of the tree as they were when it was made, by id */
    ASSETWORKBENCH::CStageSceneTree m_tree;         /**< what GetTree() answers */
    CORE::CString::StringVector m_meshNames;        /**< the meshes of the items, taken out of the mesh manager with the scene */
    CORE::CString::StringVector m_noProblems;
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
