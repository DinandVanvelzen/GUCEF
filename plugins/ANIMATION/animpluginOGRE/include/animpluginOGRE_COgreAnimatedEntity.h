/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#include "animpluginOGRE_COgrePoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Drives an Ogre::Entity with gucefANIMATION: Bind() disables the AnimationStates of the entity and binds a pose
 *  applier to its skeleton instance (which makes the bound bones manually controlled), so Ogre animates nothing of its
 *  own and skins with the poses written here.
 *
 *  Update() advances the player that was set, evaluates it and applies the pose; ApplyPose() applies a pose evaluated
 *  elsewhere (an animation graph instance, a blend of the application). With root motion applied (SetApplyRootMotion),
 *  the root motion delta of the last advance of the player moves and turns the scene node of the entity in its own
 *  frame; the player must then extract the root motion (ROOTMOTIONMODE_EXTRACT).
 *
 *  Ticking is the application's job, on the thread that owns Ogre: nothing here subscribes to Ogre frame listeners or
 *  pumps a pulse generator. Once bound, Update() and ApplyPose() allocate nothing. Neither the entity nor the player is
 *  owned; Unbind() before the entity is destroyed.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreAnimatedEntity
{
    public:

    COgreAnimatedEntity( void );

    ~COgreAnimatedEntity();

    /**
     *  Binds the entity and the definition of its skeleton; false when the entity has no skeleton or no bone of the
     *  definition matches one of it. Allocates
     */
    bool Bind( Ogre::Entity* entity, const ANIMATION::TSkeletonDefinitionPtr& definition );

    /** Hands the bones back to Ogre and, with 'resetBones', to their initial state; the player is kept */
    void Unbind( bool resetBones = true );

    bool IsBound( void ) const;

    Ogre::Entity* GetEntity( void ) const;

    /** The player Update() drives, NULL for none; it must be bound to a clip binding of the same definition */
    void SetPlayer( ANIMATION::CAnimationPlayer* player );

    ANIMATION::CAnimationPlayer* GetPlayer( void ) const;

    /**
     *  The first LOD of the source asset that level 0 of the mesh shows (the MinLod of the LOD settings that the cooker left out); 0 when
     *  the mesh holds the LODs of the source from the first. The bones that the skeleton definition lists as removed at a LOD of the
     *  source are not driven while the entity shows the level that matches that LOD: they stay in the bind pose
     */
    void SetLodOffset( UInt32 lodOffset );

    UInt32 GetLodOffset( void ) const;

    void SetApplyRootMotion( bool applyRootMotion );

    bool GetApplyRootMotion( void ) const;

    /**
     *  Advances the player by 'dt' seconds, evaluates and applies its pose and, when asked, its root motion. False
     *  when unbound, without a player or the player cannot evaluate
     */
    bool Update( Float32 dt, ANIMATION::CAnimationEventBuffer* events = GUCEF_NULL ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Applies a local pose of the definition evaluated elsewhere; false when unbound or of another bone count */
    bool ApplyPose( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The pose of the last Update() */
    const ANIMATION::CPose& GetPose( void ) const;

    COgrePoseApplier& GetApplier( void );

    const COgrePoseApplier& GetApplier( void ) const;

    private:

    COgreAnimatedEntity( const COgreAnimatedEntity& src );              /**< not implemented */
    COgreAnimatedEntity& operator=( const COgreAnimatedEntity& src );   /**< not implemented */

    void ApplyRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Holds the bones of the LOD that the entity shows, when that is another LOD than the last time */
    void UpdateHeldBones( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    Ogre::Entity* m_entity;
    ANIMATION::CAnimationPlayer* m_player;
    COgrePoseApplier m_applier;
    ANIMATION::CPose m_pose;
    bool m_applyRootMotion;
    UInt32 m_lodOffset;
    UInt32 m_heldLod;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */
