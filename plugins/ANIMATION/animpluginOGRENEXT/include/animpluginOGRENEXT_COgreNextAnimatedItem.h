/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#include "animpluginOGRENEXT_COgreNextPoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class SkeletonAnimation; }

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Drives an Ogre-Next Item with gucefANIMATION: Bind() disables the native skeleton animations of the item and binds
 *  a pose applier to its skeleton instance (which makes the bound bones manual bones), so Ogre-Next animates nothing
 *  of its own and skins with the poses written here.
 *
 *  Update() advances the player that was set, evaluates it and applies the pose; ApplyPose() applies a pose evaluated
 *  elsewhere (an animation graph instance, a blend of the application). With root motion applied (SetApplyRootMotion),
 *  the root motion delta of the last advance of the player moves and turns the scene node of the item in its own
 *  frame; the player must then extract the root motion (ROOTMOTIONMODE_EXTRACT).
 *
 *  The native animations of the skeleton instance (the clips of the .skeleton files) can be played instead, with the
 *  functions that name an animation: they add the clips of a skeleton to the instance and set the enabled state, the
 *  playback time, the weight and the looping of a clip. Ogre-Next applies enabled native animations to all bones when it
 *  updates the skeleton instance, also to bones that are manual bones, so a native animation and the poses of a player
 *  are alternatives: enabling a native animation while a player drives the item is the caller's choice.
 *
 *  Ticking is the application's job, on the thread that owns the scene manager: nothing here subscribes to frame
 *  listeners or pumps a pulse generator. Once bound, Update() and ApplyPose() allocate nothing. Neither the item nor
 *  the player is owned; Unbind() before the item is destroyed.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextAnimatedItem
{
    public:

    COgreNextAnimatedItem( void );

    ~COgreNextAnimatedItem();

    /**
     *  Binds the item and the definition of its skeleton; false when the item has no skeleton instance or no bone of the
     *  definition matches one of it. Allocates
     */
    bool Bind( Ogre::Item* item, const ANIMATION::TSkeletonDefinitionPtr& definition );

    /** Hands the bones back to Ogre-Next and, with 'resetBones', to the binding pose; the player is kept */
    void Unbind( bool resetBones = true );

    bool IsBound( void ) const;

    Ogre::Item* GetItem( void ) const;

    /** The player Update() drives, NULL for none; it must be bound to a clip binding of the same definition */
    void SetPlayer( ANIMATION::CAnimationPlayer* player );

    ANIMATION::CAnimationPlayer* GetPlayer( void ) const;

    /**
     *  The first LOD of the source asset that level 0 of the mesh shows (the MinLod of the LOD settings that the cooker left out); 0 when
     *  the mesh holds the LODs of the source from the first. The bones that the skeleton definition lists as removed at a LOD of the
     *  source are not driven while the item shows the level that matches that LOD: they stay in the binding pose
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

    COgreNextPoseApplier& GetApplier( void );

    const COgreNextPoseApplier& GetApplier( void ) const;

    /** Adds the animations of the skeleton file to the skeleton instance of the bound item; false when unbound or the skeleton cannot be read */
    bool AddNativeAnimationsFromSkeleton( const CORE::CString& skeletonName, const CORE::CString& resourceGroup );

    bool HasNativeAnimation( const CORE::CString& animationName ) const;

    /**
     *  Sets the state of a native animation: its enabled state, its playback position in seconds, its weight and
     *  whether it loops. False when unbound or the skeleton instance has no animation of the name
     */
    bool SetNativeAnimation( const CORE::CString& animationName, bool enabled, Float32 time, Float32 weight, bool loop );

    /** Advances a native animation by 'dt' seconds; false when unbound or there is no animation of the name */
    bool AddNativeAnimationTime( const CORE::CString& animationName, Float32 dt );

    /** The playback position of a native animation in seconds; 0 when there is none */
    Float32 GetNativeAnimationTime( const CORE::CString& animationName ) const;

    /** The weight of a native animation; 0 when there is none */
    Float32 GetNativeAnimationWeight( const CORE::CString& animationName ) const;

    bool IsNativeAnimationEnabled( const CORE::CString& animationName ) const;

    /** Switches off every native animation of the skeleton instance of the bound item */
    void DisableNativeAnimations( void );

    private:

    COgreNextAnimatedItem( const COgreNextAnimatedItem& src );              /**< not implemented */
    COgreNextAnimatedItem& operator=( const COgreNextAnimatedItem& src );   /**< not implemented */

    void ApplyRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Holds the bones of the LOD that the item shows, when that is another LOD than the last time */
    void UpdateHeldBones( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Ogre::SkeletonAnimation* FindNativeAnimation( const CORE::CString& animationName ) const;

    private:

    Ogre::Item* m_item;
    ANIMATION::CAnimationPlayer* m_player;
    COgreNextPoseApplier m_applier;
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

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */
