/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H
#include "pluginglueOGRENEXT_COgreNextLevelMeshes.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H
#include "pluginglueOGRENEXT_COgreNextMorphPlayer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIOgreNextSceneImporter;

/*-------------------------------------------------------------------------*/

/**
 *  What an application that loads a cooked scene does besides Ogre::SceneFormatImporter: the document "<stem>.scene.gucef.json" that the
 *  cooker writes beside the scene "<stem>.scene.json", put to use. The application calls it around the import:
 *
 *    - Load() reads the document and those of the prefab scenes it names, which GetPrefabScenes() lists
 *    - ImportMeshes() before the import: the meshes of 'v1Meshes', which have poses and are v1 files, become v2 meshes under the name
 *      that the scene file uses
 *    - Apply() after the import
 *    - Update() every frame, Clear() before the scene, the scene manager or the resource group of the meshes goes
 *
 *  What Apply() does:
 *
 *    - 'morph' of a node: its items get the weights of the morph targets at rest; GetMorphs() plays the clips
 *    - 'lodMeshes' of a node: Update() with a camera switches the levels of detail that are meshes of their own
 *    - 'particleSystem' of a node: a system of the template, which emits when 'playOnAwake' says so. The prewarm is the user data
 *      "particlePrewarm" of the node (COgreNextParticleStepping::GetPrewarm()). The application reads the script of the templates
 *      ("<stem>.particle") before, and has the plugins with the emitters and affectors that it names
 *    - 'animations' of a node: a scene manager animation with a node track per clip, and its animation state, which is not enabled. The
 *      name is that of the document ("[<prefix>/]<clip>/<node>"), which CLevelSequencePlayer finds; below an instance of a prefab it has
 *      the name of the node of the instance and a slash before it. The node becomes a dynamic one
 *    - 'decal' of a node, when the importer made it (Ogre::SceneFlags::Decals): its roughness, its metalness and the settings of COgreNextDecals (order,
 *      fades, what it changes). The PBS of GUCEF has to be registered for the settings. The application turns decals on in SceneManager::setForwardClustered()
 *    - 'userData' of a node with "receivesDecals" false: the decals leave its items out
 *    - 'instanceBatches', and nodes with a 'prefabScene' that have nothing but decals on and below them: the prefab is imported once, through the
 *      CIOgreNextSceneImporter of the application, and every node gets its nodes, items and lights below it. Items of one mesh and
 *      datablock are drawn instanced. The documents of the prefabs are applied too, for each instance.
 *
 *  The other content of the document (other user data, cameras, sockets, environment) is for the
 *  application: GetDocument() and GetNodeData() have it, and COgreNextSceneBinder does what the user data names. What cannot be done is left out and listed by name in GetProblems(). Use from the thread that renders, with a
 *  COgreNextRenderContextScope as for every other work on the scene.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSceneExtras
{
    public:

    enum EDefaults
    {
        MaxPrefabDepth = 16     /**< the prefabs in prefabs, which ends a prefab that has itself in it */
    };

    /** A node with user data */
    class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CNodeData
    {
        public:

        CNodeData( void );

        Ogre::SceneNode* node;
        const CORE::CDataNode* userData;
    };
    typedef GUCEF::vector< CNodeData > TNodeDataVector;

    COgreNextSceneExtras( void );

    ~COgreNextSceneExtras();

    /** "<stem>.scene.gucef.json" of "<stem>.scene.json"; empty for a name with another ending */
    static CORE::CString GetNameForScene( const CORE::CString& sceneName );

    /**
     *  Reads a document of a resource group with the data store codec of its last extension, json when it has none. False, with the reason in 'problem', when it is not there or cannot
     *  be read
     */
    static bool ReadDocument( const CORE::CString& name, const CORE::CString& group, CORE::CDataNode& document, CORE::CString& problem );

    /**
     *  Reads the documents of the scene from its resource group. 'meshGroup' is the group that the importer takes the meshes from, which
     *  does not have to exist yet. A scene without a document gives true; false, with a text in GetProblems(), when it cannot be read.
     */
    bool Load( const CORE::CString& sceneName, const CORE::CString& group, const CORE::CString& meshGroup );

    /** The scene files of the prefabs, those in prefabs included: the resource locations of the meshes and materials have to cover them */
    void GetPrefabScenes( CORE::CString::StringVector& sceneNames ) const;

    /** Makes the v2 meshes of the v1 files, those of the prefabs included. False, with a text in GetProblems(), when one cannot be made */
    bool ImportMeshes( void );

    /** After the import below 'dynamicRoot' and 'staticRoot' (may be NULL). Without an importer the instances of prefabs stay empty, which GetProblems() says. What an earlier call made goes first */
    void Apply( Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, CIOgreNextSceneImporter* importer );

    /** Advances the clips of the morph targets and shows the levels of detail for the camera; without one the levels stay */
    void Update( const Ogre::Camera* camera, Float32 deltaSeconds );

    /** Takes what Apply() made out of the scene. The documents and the meshes of ImportMeshes() stay, for another Apply() */
    void Detach( void );

    /** Takes what was made out of the scene and out of the mesh manager and forgets the documents */
    void Clear( void );

    /** The document of the scene, NULL without one */
    const CORE::CDataNode* GetDocument( void ) const;

    /** The nodes with user data that Apply() found, those in instances of prefabs included. Until Detach() or Clear() */
    const TNodeDataVector& GetNodeData( void ) const;

    COgreNextMorphPlayer& GetMorphs( void );

    const COgreNextLevelMeshes& GetLevels( void ) const;

    /** The meshes that ImportMeshes() made */
    UInt32 GetImportedMeshCount( void ) const;

    /** The nodes that have a prefab below them, those in prefabs included */
    UInt32 GetPrefabInstanceCount( void ) const;

    /** The particle systems that Apply() made, those in instances of prefabs included */
    UInt32 GetParticleSystemCount( void ) const;

    /** The names of the animations that Apply() made, those in instances of prefabs included */
    const CORE::CString::StringVector& GetAnimationNames( void ) const;

    /** What was left out or could not be done, as text */
    const CORE::CString::StringVector& GetProblems( void ) const;

    private:

    class CScene;

    typedef GUCEF::map< CORE::CString, Ogre::SceneNode* > TNodeMap;
    typedef GUCEF::map< CORE::CString, CScene* > TSceneMap;

    void AddProblem( const CORE::CString& problem );
    bool LoadScene( const CORE::CString& sceneName );
    void ApplyScene( const CScene& scene, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, UInt32 depth, const CORE::CString& animationPrefix );
    void ApplyNode( const CScene& scene, const CORE::CDataNode& entry, Ogre::SceneNode& node, const TNodeMap& nodes, const CORE::CString& animationPrefix );
    void AddAnimation( const CORE::CDataNode& description, Ogre::SceneNode& node, const CORE::CString& animationPrefix );
    void ApplyDecal( const CORE::CDataNode& description, const TNodeMap& nodes );
    void RefuseDecals( Ogre::SceneNode& node );
    void AddParticleSystem( const CORE::CDataNode& description, Ogre::SceneNode& node );
    void AddInstance( const CORE::CString& prefabScene, Ogre::SceneNode& node, UInt32 depth, const CORE::CString& animationPrefix );
    bool ImportPrefab( CScene& prefab );
    void DestroyContent( Ogre::SceneNode& node );

    COgreNextSceneExtras( const COgreNextSceneExtras& src );             /**< not implemented */
    COgreNextSceneExtras& operator=( const COgreNextSceneExtras& src );  /**< not implemented */

    private:

    CORE::CString m_group;
    CORE::CString m_meshGroup;
    CORE::CString m_sceneName;
    TSceneMap m_scenes;                                     /**< the scene and its prefabs */
    Ogre::SceneManager* m_sceneManager;
    CIOgreNextSceneImporter* m_importer;                    /**< during Apply() */
    COgreNextMorphPlayer m_morphs;
    COgreNextLevelMeshes m_levels;
    GUCEF::vector< Ogre::Decal* > m_decals;                 /**< those with settings */
    GUCEF::vector< Ogre::Item* > m_refusingItems;           /**< without decals, with a record that was made for it */
    TNodeDataVector m_nodeData;
    GUCEF::vector< Ogre::SceneNode* > m_instances;          /**< the nodes that have a prefab below them, an outer one before those in it */
    GUCEF::vector< Ogre::ParticleSystem* > m_particleSystems;
    CORE::CString::StringVector m_animations;
    CORE::CString::StringVector m_importedMeshes;
    CORE::CString::StringVector m_problems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */
