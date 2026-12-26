/*
 *  scenebridgeOGRENEXT: GUCEF scene bridge plugin for OgreNext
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

#ifndef GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H
#define GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_SCENE_CTSCENEWORLD_H
#include "gucefSCENE_CTSceneWorld.h"
#define GUCEF_SCENE_CTSCENEWORLD_H
#endif /* GUCEF_SCENE_CTSCENEWORLD_H ? */

#ifndef GUCEF_SCENE_ISCENEBRIDGES_H
#include "gucefSCENE_ISceneBridges.h"
#define GUCEF_SCENE_ISCENEBRIDGES_H
#endif /* GUCEF_SCENE_ISCENEBRIDGES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H ? */

#ifndef GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H
#include "scenebridgeOGRENEXT_macros.h"
#define GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H
#endif /* GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ISceneRenderBridge implementation synchronizing gucefSCENE world transforms
 *  to OgreNext Ogre::SceneNode instances (respecting SCENE_STATIC vs SCENE_DYNAMIC).
 */
class SCENEBRIDGEOGRENEXT_PUBLIC_CPP COgreNextSceneRenderBridge : public ISceneRenderBridge
{
    public:

    COgreNextSceneRenderBridge( void );
    virtual ~COgreNextSceneRenderBridge() GUCEF_VIRTUAL_OVERRIDE;

    void SetSceneManager( Ogre::SceneManager* sceneManager ) { m_sceneManager = sceneManager; }
    UInt64 BindNode( SEntityId entity, Ogre::SceneNode* node );
    Ogre::SceneNode* FindNode( UInt64 handle ) const;
    Ogre::SceneNode* FindNodeByEntity( SEntityId entity ) const;
    void Clear( void );

    virtual const char* GetBridgeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void BeginFrameSync( const Float64 cameraOrigin[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void PushTransformBatch( const SRenderTransformBatch& batch ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEntityDestroyed( SEntityId entity ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void EndFrameSync( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextSceneRenderBridge( const COgreNextSceneRenderBridge& src );
    COgreNextSceneRenderBridge& operator=( const COgreNextSceneRenderBridge& src );

    Ogre::SceneManager* m_sceneManager;
    UInt64 m_nextHandle;
    GUCEF::map< UInt64, Ogre::SceneNode* > m_handleToNode;
    GUCEF::map< UInt64, UInt64 > m_entityToHandle;
};

/*-------------------------------------------------------------------------*/

/**
 *  CIOgreNextSceneImporter implementation loading canonical .gupscene and .gupscene.json
 *  documents into OgreNext SceneManagers via SCENE::CSceneWorld.
 *  Used identically by runtime games and AssetWorkbenchStageOGRENEXT.
 */
class SCENEBRIDGEOGRENEXT_PUBLIC_CPP COgreNextGupSceneLoader : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    COgreNextGupSceneLoader(
        const CORE::CString& meshGroup,
        CSceneWorld* world = GUCEF_NULL,
        COgreNextSceneRenderBridge* bridge = GUCEF_NULL );

    virtual ~COgreNextGupSceneLoader() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ImportScene(
        const CORE::CString& sceneName,
        const CORE::CString& group,
        Ogre::SceneManager& sceneManager,
        Ogre::SceneNode& dynamicRoot,
        Ogre::SceneNode& staticRoot,
        CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString::StringVector& GetLoadedMeshNames( void ) const { return m_loadedMeshes; }

    private:

    CORE::CString m_meshGroup;
    CSceneWorld* m_world;
    COgreNextSceneRenderBridge* m_bridge;
    CORE::CString::StringVector m_loadedMeshes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace OGRENEXT */
} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENEBRIDGEOGRENEXT_COGRENEXTSCENEBRIDGE_H ? */
