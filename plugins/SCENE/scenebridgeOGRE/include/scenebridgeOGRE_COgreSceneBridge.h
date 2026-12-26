/*
 *  scenebridgeOGRE: GUCEF scene bridge plugin for Ogre 1.x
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

#ifndef GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H
#define GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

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

#ifndef GUCEF_SCENEBRIDGEOGRE_MACROS_H
#include "scenebridgeOGRE_macros.h"
#define GUCEF_SCENEBRIDGEOGRE_MACROS_H
#endif /* GUCEF_SCENEBRIDGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ISceneRenderBridge implementation synchronizing gucefSCENE world transforms
 *  to Ogre 1.x Ogre::SceneNode instances using camera-relative Float32 uploads.
 */
class SCENEBRIDGEOGRE_PUBLIC_CPP COgreSceneRenderBridge : public ISceneRenderBridge
{
    public:

    COgreSceneRenderBridge( void );
    virtual ~COgreSceneRenderBridge() GUCEF_VIRTUAL_OVERRIDE;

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

    COgreSceneRenderBridge( const COgreSceneRenderBridge& src );
    COgreSceneRenderBridge& operator=( const COgreSceneRenderBridge& src );

    UInt64 m_nextHandle;
    GUCEF::map< UInt64, Ogre::SceneNode* > m_handleToNode;
    GUCEF::map< UInt64, UInt64 > m_entityToHandle;
};

/*-------------------------------------------------------------------------*/

/**
 *  Populates an Ogre 1.x SceneManager / root SceneNode from a canonical
 *  .gupscene or .gupscene.json document via SCENE::CSceneWorld.
 *  Used identically by runtime games and AssetWorkbenchStageOGRE.
 */
class SCENEBRIDGEOGRE_PUBLIC_CPP COgreGupSceneLoader
{
    public:

    static bool LoadIntoScene(
        CSceneWorld& world,
        COgreSceneRenderBridge* bridge,
        Ogre::SceneManager& sceneManager,
        Ogre::SceneNode& rootNode,
        const CORE::CString& group,
        const CORE::CString& fileName,
        CORE::CString& problem );

    /** Populates Ogre nodes/entities/lights/cameras/particles/userData from an already-loaded CSceneWorld */
    static bool PopulateFromWorld(
        CSceneWorld& world,
        COgreSceneRenderBridge* bridge,
        Ogre::SceneManager& sceneManager,
        Ogre::SceneNode& rootNode,
        const CORE::CString& group,
        const CORE::CString& namePrefix,
        CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace OGRE */
} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENEBRIDGEOGRE_COGRESCENEBRIDGE_H ? */
