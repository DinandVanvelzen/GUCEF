/*
 *  scenebridgePHYSICS: GUCEF scene bridge plugin for gucefPHYSICS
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

#ifndef GUCEF_SCENEBRIDGEPHYSICS_CSCENEPHYSICSBRIDGE_H
#define GUCEF_SCENEBRIDGEPHYSICS_CSCENEPHYSICSBRIDGE_H

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#ifndef GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H
#include "gucefPHYSICS_CTBuiltinPhysicsScene.h"
#define GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H
#endif /* GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H ? */

#ifndef GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H
#include "gucefPHYSICS_CBuiltinPhysicsBackend.h"
#define GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H
#endif /* GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H
#include "gucefPHYSICS_CPhysicsContactAudioEmitter.h"
#define GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H
#endif /* GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H
#include "gucefPHYSICS_CPhysicsLodAndStreaming.h"
#define GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H
#endif /* GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H ? */

#ifndef GUCEF_SCENEBRIDGEPHYSICS_MACROS_H
#include "scenebridgePHYSICS_macros.h"
#define GUCEF_SCENEBRIDGEPHYSICS_MACROS_H
#endif /* GUCEF_SCENEBRIDGEPHYSICS_MACROS_H ? */

namespace GUCEF {
namespace SCENEBRIDGE {

/**
 *  Binds a SCENE::CSceneWorld to a PHYSICS::CTBuiltinPhysicsScene<Float32, Float64>,
 *  synchronizing SPhysicsBodyRefComponent transforms, synthesizing contact audio
 *  events via CPhysicsContactAudioEmitter, and evaluating distance LOD tiers.
 */
class SCENEBRIDGEPHYSICS_PUBLIC_CPP CScenePhysicsBridge : public SCENE::IScenePhysicsBridge
{
    public:

    typedef PHYSICS::CTBuiltinPhysicsScene< Float32, Float64 > TPhysicsScene;

    explicit CScenePhysicsBridge( SCENE::CSceneWorld& world,
                                  const PHYSICS::CTPhysicsSceneSettings< Float32, Float64 >& settings = PHYSICS::CTPhysicsSceneSettings< Float32, Float64 >() );
    virtual ~CScenePhysicsBridge() GUCEF_VIRTUAL_OVERRIDE;

    TPhysicsScene& GetPhysicsScene( void ) { return m_scene; }
    const TPhysicsScene& GetPhysicsScene( void ) const { return m_scene; }

    PHYSICS::CPhysicsContactAudioEmitter& GetContactAudioEmitter( void ) { return m_contactAudio; }
    PHYSICS::CPhysicsLodAndStreamingManager& GetLodManager( void ) { return m_lodManager; }

    bool AttachDynamicBoxBody( SCENE::SEntityId entity,
                               Float32 halfX, Float32 halfY, Float32 halfZ,
                               Float32 massKg = 1.0f );
    bool AttachStaticGroundBox( SCENE::SEntityId entity,
                                Float32 halfX, Float32 halfY, Float32 halfZ );

    const GUCEF::vector< PHYSICS::SContactAudioEvent >& GetLastContactAudioEvents( void ) const { return m_lastContactAudioEvents; }
    void FeedContactSnapshot( const PHYSICS::SContactAudioSnapshot& snap );

    virtual void SyncToPhysics( Float64 fixedDt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void StepPhysics( Float64 fixedDt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SyncFromPhysics( Float64 alpha ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEntityDestroyed( SCENE::SEntityId entity ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetBoundBodyCount( void ) const { return static_cast< UInt32 >( m_bindings.size() ); }

    private:

    // GUCEF_STRUCT_JUSTIFIED: maps a scene entity handle to its physics backend object id
    struct SBinding
    {
        SCENE::SEntityId entity;
        PHYSICS::SPhysicsObjectId bodyId;
        PHYSICS::TPhysicsBodyType bodyType;
    };

    CScenePhysicsBridge( const CScenePhysicsBridge& src );
    CScenePhysicsBridge& operator=( const CScenePhysicsBridge& src );

    SCENE::CSceneWorld& m_world;
    PHYSICS::CBuiltinPhysicsBackend m_backend;
    TPhysicsScene m_scene;
    PHYSICS::CPhysicsContactAudioEmitter m_contactAudio;
    PHYSICS::CPhysicsLodAndStreamingManager m_lodManager;
    GUCEF::vector< SBinding > m_bindings;
    GUCEF::vector< PHYSICS::SContactAudioSnapshot > m_pendingSnapshots;
    GUCEF::vector< PHYSICS::SContactAudioEvent > m_lastContactAudioEvents;
    Float64 m_simTime;
};

SCENEBRIDGEPHYSICS_PUBLIC_CPP bool SceneBridgePhysicsModuleProbe( void );

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

#endif /* GUCEF_SCENEBRIDGEPHYSICS_CSCENEPHYSICSBRIDGE_H ? */
