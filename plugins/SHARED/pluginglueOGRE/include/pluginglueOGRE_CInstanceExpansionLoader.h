/*
 *  pluginglueOGRE: Prepares the scene manager for the instance expansion of a cooked scene and loads its chunks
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace Ogre { class SceneManager; class SceneNode; class Entity; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Loads the expansion of the instance batches of a cooked scene (the cooker setting instanceBatchOutput "expanded" or "both", see
 *  CInstanceExpansionCook): the manifest ".gupexp" names the static geometry groups, the instance managers and the chunk files whose
 *  root nodes are cells of instances relative to a node of the scene. The sequence for an application is Prepare() before the
 *  scene loads (creates the groups and managers), then the scene, then LoadChunks() (loads every chunk below its parent node) and
 *  Finish() (builds every static geometry). Clear() destroys what Prepare() and LoadChunks() made. The GUCEF runtime draws the
 *  instance batches from the .gupinst and does not need this class when the scene has the .gupinst of the batch.
 *
 *  The same recipe without this class, for any application with the stock Ogre DotScene plugin: read the .gupexp; for each
 *  "staticGeometry" entry SceneManager::createStaticGeometry( name ) with setRegionDimensions( regionSize ), setRenderingDistance(
 *  renderingDistance ), setCastShadows( castShadows ), setVisibilityFlags( visibilityFlags ); for each "instanceManagers" entry
 *  SceneManager::createInstanceManager( name, mesh, group, technique, instancesPerBatch, 0, subMesh ); load the .scene; for each
 *  "chunks" entry SceneManager::getSceneNode( parentNode )->loadChildren( file ); build() each static geometry.
 *
 *  The manifest (any data store codec): { "format": "gupexp", "version": 1, "output": "expanded" | "both", "method": "entities" |
 *  "staticGeometry" | "instanceManager", "chunks": [ { "file", "parentNode", "instances" } ], "staticGeometry": [ { "name",
 *  "regionSize", "renderingDistance", "castShadows", "visibilityFlags" } ], "instanceManagers": [ { "name", "mesh", "subMesh",
 *  "technique", "instancesPerBatch" } ] }. Distances are metres; a rendering distance of 0 draws at every distance.
 *
 *  The loader destroys what it made in Clear() and in its destructor; when the scene manager is destroyed first, Clear() finds it
 *  gone through Ogre::Root and only forgets.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstanceExpansionLoader
{
    public:

    static const char* const FormatName;        /**< "gupexp" */
    static const UInt32 FormatVersion = 1;

    CInstanceExpansionLoader( void );

    ~CInstanceExpansionLoader();

    /**
     *  Creates the static geometry groups and the instance managers the manifest names; false with GetProblem() set when the manifest
     *  is not one, a name is in use already or Ogre refuses a group or manager (nothing of this call stays then). The meshes of the
     *  instance managers load from 'resourceGroup', empty: from the group Ogre finds them in.
     */
    bool Prepare( Ogre::SceneManager& sceneManager, const CORE::CDataNode& gupexp, const CORE::CString& resourceGroup = CORE::CString::Empty );

    /**
     *  Loads the chunk files of the manifest from a resource group below the node each names (with 'namePrefix' in front of that node
     *  name and of every name the chunk makes, as the DotScene loader option "namePrefix" does); needs the scene codec of the Ogre
     *  plugin OgrePlugin_DotScene. The number of chunks loaded is GetChunkCount(); a chunk that fails stops the loading with GetProblem().
     */
    bool LoadChunks( Ogre::SceneManager& sceneManager, const CORE::CString& resourceGroup, const CORE::CString& namePrefix = CORE::CString::Empty );

    /** Builds the static geometry groups and destroys the entities the chunks gave them; call once all chunks are loaded */
    bool Finish( void );

    /** Destroys the groups and managers that Prepare() created and the nodes and entities the chunks loaded */
    void Clear( void );

    /** Whether Prepare() succeeded and Clear() did not follow */
    bool IsPrepared( void ) const;

    /** Whether Finish() built the static geometry of the loaded chunks */
    bool IsFinished( void ) const;

    /** The "output" of the manifest: "expanded" or "both" */
    const CORE::CString& GetOutput( void ) const;

    /** The "method" of the manifest: "entities", "staticGeometry" or "instanceManager" */
    const CORE::CString& GetMethod( void ) const;

    UInt32 GetStaticGeometryCount( void ) const;

    UInt32 GetInstanceManagerCount( void ) const;

    /** The number of chunk files the manifest lists */
    UInt32 GetManifestChunkCount( void ) const;

    /** The number of chunk files LoadChunks() loaded */
    UInt32 GetChunkCount( void ) const;

    /** The sum of the "instances" of the loaded chunks as the manifest gives them */
    UInt64 GetInstanceCount( void ) const;

    /** The root nodes the chunks loaded (cells), in load order */
    const GUCEF::vector< Ogre::SceneNode* >& GetChunkNodes( void ) const;

    const CORE::CString& GetProblem( void ) const;

    private:

    CInstanceExpansionLoader( const CInstanceExpansionLoader& src );            /**< not implemented */
    CInstanceExpansionLoader& operator=( const CInstanceExpansionLoader& src ); /**< not implemented */

    /** The scene manager of Prepare() when Ogre still has it, else NULL */
    Ogre::SceneManager* GetLiveSceneManager( void ) const;

    void DestroyStaticSources( Ogre::SceneManager& sceneManager );

    private:

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_sceneManagerName;
    CORE::CString m_problem;
    CORE::CString m_output;
    CORE::CString m_method;
    CORE::CString::StringVector m_staticGeometries;
    CORE::CString::StringVector m_instanceManagers;
    CORE::CString::StringVector m_chunkFiles;              /**< per chunk of the manifest */
    CORE::CString::StringVector m_chunkParents;            /**< per chunk: the node it loads below */
    GUCEF::vector< UInt64 > m_chunkInstances;              /**< per chunk: the instances it holds */
    GUCEF::vector< Ogre::SceneNode* > m_chunkNodes;
    GUCEF::vector< Ogre::Entity* > m_staticSources;
    UInt32 m_chunkCount;
    UInt64 m_instanceCount;
    bool m_isPrepared;
    bool m_isFinished;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H ? */
