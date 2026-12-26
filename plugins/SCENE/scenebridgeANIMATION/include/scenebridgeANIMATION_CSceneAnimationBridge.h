/*
 *  scenebridgeANIMATION: GUCEF scene bridge plugin for gucefANIMATION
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

#ifndef GUCEF_SCENEBRIDGEANIMATION_CSCENEANIMATIONBRIDGE_H
#define GUCEF_SCENEBRIDGEANIMATION_CSCENEANIMATIONBRIDGE_H

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#include "gucefANIMATION_CRootMotionAccumulator.h"
#define GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H ? */

#ifndef GUCEF_SCENEBRIDGEANIMATION_MACROS_H
#include "scenebridgeANIMATION_macros.h"
#define GUCEF_SCENEBRIDGEANIMATION_MACROS_H
#endif /* GUCEF_SCENEBRIDGEANIMATION_MACROS_H ? */

namespace GUCEF {
namespace SCENEBRIDGE {

/**
 *  Implements SCENE::ISceneAnimationBridge and SCENE::ISocketTransformProvider
 *  using gucefANIMATION poses and root motion accumulation.
 */
class SCENEBRIDGEANIMATION_PUBLIC_CPP CSceneAnimationBridge :
    public SCENE::ISceneAnimationBridge,
    public SCENE::ISocketTransformProvider
{
    public:

    explicit CSceneAnimationBridge( SCENE::CSceneWorld& world );
    virtual ~CSceneAnimationBridge() GUCEF_VIRTUAL_OVERRIDE;

    UInt64 RegisterRig( SCENE::SEntityId entity, const ANIMATION::CModelSpacePose& initialPose );
    void SetSocketTransform( SCENE::SEntityId entity,
                             const CORE::CString& socketName,
                             Float64 px, Float64 py, Float64 pz,
                             Float64 qx, Float64 qy, Float64 qz, Float64 qw );
    void SetPendingRootMotionVelocity( SCENE::SEntityId entity, Float64 vx, Float64 vy, Float64 vz );

    virtual void UpdateAnimation( Float64 dt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEntityDestroyed( SCENE::SEntityId entity ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool TryGetSocketLocalTransform(
        SCENE::SEntityId parentEntity,
        const CORE::CString& socketName,
        Float64 outPos[ 3 ],
        Float64 outQuatXYZW[ 4 ] ) const GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetRigCount( void ) const { return static_cast< UInt32 >( m_rigs.size() ); }
    UInt32 GetUpdateCount( void ) const { return m_updateCount; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: named socket transform cache entry for bone attachment
    struct SSocketEntry
    {
        CORE::CString name;
        Float64 pos[ 3 ];
        Float64 quatXYZW[ 4 ];
    };

    // GUCEF_STRUCT_JUSTIFIED: per-entity animation rig binding entry
    struct SRigEntry
    {
        UInt64 rigHandle;
        SCENE::SEntityId entity;
        ANIMATION::CModelSpacePose pose;
        ANIMATION::CRootMotionAccumulator rootMotion;
        Float64 rootVel[ 3 ];
        GUCEF::vector< SSocketEntry > sockets;
    };

    SCENE::CSceneWorld& m_world;
    GUCEF::vector< SRigEntry > m_rigs;
    UInt64 m_nextRigHandle;
    UInt32 m_updateCount;
};

SCENEBRIDGEANIMATION_PUBLIC_CPP bool SceneBridgeAnimationModuleProbe( void );

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

#endif /* GUCEF_SCENEBRIDGEANIMATION_CSCENEANIMATIONBRIDGE_H ? */
