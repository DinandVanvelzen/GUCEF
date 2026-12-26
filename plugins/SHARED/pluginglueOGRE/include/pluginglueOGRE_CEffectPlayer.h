/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_SFX_CIEFFECTGROUNDPROBE_H
#include "gucefSFX_CIEffectGroundProbe.h"
#define GUCEF_SFX_CIEFFECTGROUNDPROBE_H
#endif /* GUCEF_SFX_CIEFFECTGROUNDPROBE_H ? */

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEEXPANSION_H
#include "CTCloneableExpansion.h"
#define GUCEF_CORE_CTCLONEABLEEXPANSION_H
#endif /* GUCEF_CORE_CTCLONEABLEEXPANSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CEffectPlayerImpl;

/** Identifies a playing effect: an index and a generation, so a handle of an ended effect never names a newer one. 0 is no effect. */
typedef UInt32 TEffectHandle;

/** Identifies a registered target, the same way. 0 is no target. */
typedef UInt32 TEffectTargetId;

/** Why an effect ended */
enum EEffectEndReason
{
    EFFECTENDREASON_FINISHED = 0    ,   /**< its duration (and fade out) passed */
    EFFECTENDREASON_STOPPED         ,   /**< Stop(), StopAll() or StopAllOn() */
    EFFECTENDREASON_EVICTED         ,   /**< the budget stopped it */
    EFFECTENDREASON_TARGETRELEASED  ,   /**< ReleaseTarget() of its target */
    EFFECTENDREASON_SHUTDOWN            /**< Shutdown() or Abandon() */
};
typedef enum EEffectEndReason TEffectEndReason;

/** The data of CEffectPlayer::EffectEndedEvent */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SEffectEndedInfo
{
    public:

    TEffectHandle handle;
    TEffectTargetId target;
    TEffectEndReason reason;

    SEffectEndedInfo( void );
};
typedef CORE::CTCloneableExpansion< SEffectEndedInfo > TEffectEndedEventData;

/**
 *  Plays effect definitions in one Ogre scene: many at once, cheaply.
 *
 *  Targets
 *    Units and towers are registered once (RegisterTarget) and named by id afterwards; ReleaseTarget() before their
 *    nodes or entities go stops their effects, turns beam hops onto them into fixed points and gives their entities
 *    their own materials back. Impacts and area effects without a unit play at a world position.
 *
 *  Placement
 *    The player owns the scene nodes of its effects (below 'worldParent') and places them every Update() from the
 *    target's socket source (CIEffectSocketSource), base node or world position. It never attaches to the target's
 *    nodes or bones, so the transforms are those of this frame and nothing dangles.
 *
 *  Time
 *    The player steps its effects itself; Ogre's frame time does not move them (COgreParticleStepping). Every effect
 *    advances on its own age in exact steps with its own seeded randomness, so playing an effect with startAge t shows
 *    what playing it from 0 and updating it for t shows (world-space history excepted, see SEffectLayer::worldSpace).
 *    That is how a time line scrubs: stop, then play again with the age (see animpluginOGRE's CAnimationEffectBridge).
 *    The default seed comes from the effect id and the target, not from the handle, so a replay looks the same.
 *
 *  Objects and budget
 *    Ogre objects are pooled per particle template, mesh and material; a stopped effect parks its objects (emitters
 *    off, cleared, hidden below a pool node) and a played one takes them back, so steady play creates no Ogre objects.
 *    A budget per category caps instances, particles and lights; past it the effect with the lowest priority, then the
 *    farthest from the camera, then the oldest, is stopped (never one with neverEvict). Past an effect's LOD distance
 *    (times the quality scale, with hysteresis) only its ICON and TINT layers play. TINT layers use material clones
 *    shared per (material, tint state quantized to TintSteps), so units with the same status share materials and are
 *    grouped by pass in the render queue; Ogre 1.x still draws each entity on its own.
 *
 *  Events
 *    EffectEndedEvent (TEffectEndedEventData) for every effect that ends, whatever the reason, during the call that ends
 *    it. Observers must not play or stop effects from the notification; queue that for after the call.
 *
 *  Threading and lifetime
 *    Use it on the thread that renders. Shutdown(), or destroy it, before the scene manager is destroyed or cleared.
 *    The player listens to its scene manager: when the scene manager is destroyed first it forgets its objects without
 *    touching Ogre (Abandon()), so nothing is destroyed twice.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CEffectPlayer : public CORE::CNotifier
{
    public:

    static const CORE::CEvent EffectEndedEvent;

    static void RegisterEvents( void );

    enum { TintSteps = 8 };                     /**< quantization of tint strength, flash and dissolve */

    /** What one play of an effect gets besides its definition and target */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SPlayParams
    {
        public:

        Float32 radius;                         /**< for GROUNDDECAL layers with decalUsePlayRadius: the gameplay radius */
        UInt32 stacks;                          /**< shown by ICON layers with iconShowStacks */
        Float32 timeScale;                      /**< multiplies the time the effect is advanced with */
        Float32 startAge;                       /**< starts the effect as if it had been playing this many seconds */
        UInt32 seed;                            /**< noise and particle seed; 0: from the effect id and the target */
        const char* socketOverride;             /**< when not NULL or empty, used by every SOCKET layer instead of its own socket; read during the call only */
        Int32 priorityBias;                     /**< added to the definition's priority, for the effects of a selected unit */
        Ogre::Quaternion rotation;              /**< turns every layer, its offset included, within its orient frame
                                                     before the layer's own rotation: the way gameplay points an effect */
        bool hasAimPoint;                       /**< aimPoint is set */
        Ogre::Vector3 aimPoint;                 /**< world position that EFFECTORIENT_AIM layers point at */
        const GUCEF::vector< CORE::CString >* trackedLayers;    /**< names of PARTICLE layers whose particles are followed
                                                                     (TakeParticleBirths(), GetLiveParticles()); NULL: none;
                                                                     read during the call only */

        SPlayParams( void );
    };

    /** A particle of a followed PARTICLE layer */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SParticle
    {
        public:

        UInt64 id;                              /**< the same over the life of the particle; unique within the layer of the play */
        Ogre::Vector3 position;                 /**< world space: where it is (GetLiveParticles()), where it was born (TakeParticleBirths()) */
        Float32 age;                            /**< seconds since it was born */
        Float32 lifetime;                       /**< seconds it lives in all */
        Ogre::Vector3 velocity;                 /**< world space, metres per second: where it moves now (births: at its birth) */

        SParticle( void );
    };
    typedef GUCEF::vector< SParticle > TParticleVector;

    /** The state of a GAS layer of a playing effect (GetGasInfo()) */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SGasInfo
    {
        public:

        UInt32 cells[ 3 ];                      /**< the grid of the simulation, in cells per axis */
        Float64 totalDensity;                   /**< the sum of the density over the cells */
        Float32 maxTemperature;                 /**< the highest temperature of a cell */
        UInt32 stepsTaken;                      /**< simulation steps since the layer started */
        bool drawn;                             /**< the volume is in the frame: not culled, not beyond the LOD distance, not faded away */

        SGasInfo( void );
    };

    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SBudget
    {
        public:

        UInt32 maxInstances;                    /**< 0: no limit */
        UInt32 maxParticles;                    /**< over the particle quotas of the category's particle layers; 0: no limit */
        UInt32 maxLights;                       /**< 0: no limit */

        SBudget( void );
        SBudget( UInt32 instances, UInt32 particles, UInt32 lights = 0 );
    };

    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SStats
    {
        public:

        UInt32 playing;                         /**< effects playing, fading ones included */
        UInt32 fading;
        UInt32 culled;                          /**< playing but beyond their cull distance this step */
        UInt32 lodReduced;                      /**< playing with only ICON and TINT layers this step */
        UInt32 targets;                         /**< registered targets */
        UInt32 ogreObjectsCreated;              /**< total over the player's life: steady play does not raise it */
        UInt32 ogreObjectsPooled;               /**< parked in the pools */
        UInt32 evictions;                       /**< effects stopped by the budget, over the player's life */
        UInt32 tintMaterials;                   /**< material clones of TINT layers */
        UInt32 lights;                          /**< lights of LIGHT layers lit this step (culled and LOD reduced ones excluded) */
        UInt32 particles;                       /**< particles alive in PARTICLE layers */

        SStats( void );
    };

    CEffectPlayer( void );
    virtual ~CEffectPlayer() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Binds the player to a scene and a library. 'worldParent' (the root node for NULL) parents the nodes of all
     *  effects. False without a scene manager or library, or when already initialized.
     */
    bool Initialize( Ogre::SceneManager* sceneManager, const SFX::CEffectLibrary* library, Ogre::SceneNode* worldParent = GUCEF_NULL );

    /** Ends every effect (EFFECTENDREASON_SHUTDOWN), releases every target and destroys every Ogre object the player made */
    void Shutdown( void );

    /** Forgets every effect, target and Ogre object without touching Ogre; for when the scene manager is already gone */
    void Abandon( void );

    bool IsInitialized( void ) const;

    // targets

    /** Registers a target; 0 when the player is not initialized */
    TEffectTargetId RegisterTarget( const CEffectTarget& target );

    /** Replaces the description of a registered target (a new entity, another socket source); its effects keep playing */
    bool UpdateTarget( TEffectTargetId target, const CEffectTarget& description );

    /** Stops the target's effects immediately, fixes beam hops onto it where they are, restores its entities' materials */
    bool ReleaseTarget( TEffectTargetId target );

    bool IsTarget( TEffectTargetId target ) const;

    // playing

    /** Starts an effect of the library on a registered target; 0 when the id or target is unknown or the budget refused */
    TEffectHandle Play( const CORE::CString& effectId, TEffectTargetId target, const SPlayParams& params = SPlayParams() );

    /** Starts an effect of the library at a world position, with no target */
    TEffectHandle PlayAt( const CORE::CString& effectId, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY,
                          const SPlayParams& params = SPlayParams() );

    /** Starts a definition that need not be in the library (an editor's unsaved one) */
    TEffectHandle Play( const SFX::TEffectDefinitionPtr& definition, TEffectTargetId target, const SPlayParams& params = SPlayParams() );

    TEffectHandle PlayAt( const SFX::TEffectDefinitionPtr& definition, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY,
                          const SPlayParams& params = SPlayParams() );

    /** Stops an effect: immediately, or by fading out over its fadeOutTime. False for a handle that is not playing */
    bool Stop( TEffectHandle handle, bool immediate = false );

    /** Stops every effect on the target; returns how many */
    UInt32 StopAllOn( TEffectTargetId target, bool immediate = true );

    void StopAll( bool immediate = true );

    /** Playing or fading */
    bool IsPlaying( TEffectHandle handle ) const;

    /** Seconds since the effect started, its start age included; < 0 when it is not playing */
    Float32 GetAge( TEffectHandle handle ) const;

    /** The definition of a playing effect; NULL when it is not playing */
    SFX::TEffectDefinitionPtr GetDefinition( TEffectHandle handle ) const;

    /** The library given to Initialize(), NULL when not initialized: lets callers look up a definition before playing it */
    const SFX::CEffectLibrary* GetLibrary( void ) const;

    /** The target of a playing effect; 0 for none or when it is not playing */
    TEffectTargetId GetTarget( TEffectHandle handle ) const;

    /** Moves an effect to another registered target (a re-parented unit) */
    bool SetTarget( TEffectHandle handle, TEffectTargetId target );

    /** Moves an effect without a target (a projectile without a scene node of its own) */
    bool SetWorldTransform( TEffectHandle handle, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY );

    /** BEAM layers run from their attach point through these targets in order (chain lightning: up to beamMaxHops) */
    bool SetBeamTargets( TEffectHandle handle, const TEffectTargetId* targets, UInt32 count );

    /** BEAM layers run from their attach point to a fixed point (a target that is gone, a spot on the ground) */
    bool SetBeamEnd( TEffectHandle handle, const Ogre::Vector3& position );

    bool SetStacks( TEffectHandle handle, UInt32 stacks );
    bool SetRadius( TEffectHandle handle, Float32 radius );

    /** The rotation of the play parameters, changed while playing */
    bool SetRotation( TEffectHandle handle, const Ogre::Quaternion& rotation );

    /** The world position EFFECTORIENT_AIM layers point at; they follow it while playing */
    bool SetAimPoint( TEffectHandle handle, const Ogre::Vector3& position );

    /** EFFECTORIENT_AIM layers point at the first beam target again, or the attach point's way without one */
    bool ClearAimPoint( TEffectHandle handle );

    /**
     *  Where a layer with this attach, socket and offset (in the attach orient frame) would be on a target now: the socket,
     *  else the base of the target; the ground point for EFFECTATTACH_GROUND. What follows a target without being a layer
     *  (the sounds of a special effect) asks this. False for an unknown target or EFFECTATTACH_WORLD
     */
    bool GetAttachPoint( TEffectTargetId target, SFX::TEffectAttach attach, const CORE::CString& socket,
                         const Ogre::Vector3& offset, Ogre::Vector3& position ) const;

    /**
     *  The particles born in a followed layer (SPlayParams::trackedLayers) since the last call, each with its age now:
     *  a start age or a long step gives the ones that were born during it, older. False for an unknown play or layer, or
     *  a layer that is not followed
     */
    bool TakeParticleBirths( TEffectHandle handle, const CORE::CString& layer, TParticleVector& births );

    /** The particles alive in a followed layer now; false as for TakeParticleBirths() */
    bool GetLiveParticles( TEffectHandle handle, const CORE::CString& layer, TParticleVector& particles ) const;

    /** The simulation of a GAS layer of a playing effect; false when the layer is not a started GAS layer */
    bool GetGasInfo( TEffectHandle handle, const CORE::CString& layer, SGasInfo& info ) const;

    /**
     *  The most cells along the longest axis that the grids of the GAS layers get, whatever their definitions ask for
     *  (64 by default): the CPU solver costs the cells and the budget of the frame is the player's. Takes effect for the
     *  layers that start afterwards.
     */
    void SetGasMaxCellsPerAxis( UInt32 cells );
    UInt32 GetGasMaxCellsPerAxis( void ) const;

    /** Where a layer of a playing effect is: its attach point at the last step; false before its first step */
    bool GetLayerPosition( TEffectHandle handle, const CORE::CString& layer, Ogre::Vector3& position ) const;

    // time

    /** Advances every effect by 'deltaSeconds' of game time and places their nodes; sockets must be up to date */
    void Update( Float32 deltaSeconds );

    /** The total time Update() advanced */
    Float32 GetTime( void ) const;

    // environment and budget

    /** The camera distance and LOD decisions are made against; NULL: no LOD and no distance culling */
    void SetCamera( const Ogre::Camera* camera );

    /** Multiplies every LOD and cull distance; < 1 for weaker machines and crowded scenes. Default 1 */
    void SetQualityScale( Float32 scale );

    /** The flat ground height of EFFECTATTACH_GROUND layers and decals where there is no probe or the probe has no ground */
    void SetGroundHeight( Float32 height );

    /** NULL: the flat ground height everywhere */
    void SetGroundProbe( const SFX::CIEffectGroundProbe* probe );

    /** The budget of a category; categories without one have no limit */
    void SetBudget( const CORE::CString& category, const SBudget& budget );
    void ClearBudgets( void );

    /** Creates the pooled objects of an effect's layers ahead of play, so the first plays create nothing */
    bool Prewarm( const CORE::CString& effectId, UInt32 instances );

    /**
     *  Loads the meshes that the mesh particle renderers of the PARTICLE layers of an effect draw (SEffectLayer::meshes), in the
     *  resource group that holds each file. Prewarm() does this too. False when the effect is unknown or a mesh cannot be
     *  loaded; the names of the meshes that could not be loaded are added to 'missing' when given, and each is logged.
     */
    bool PreloadMeshes( const CORE::CString& effectId, CORE::CString::StringVector* missing = GUCEF_NULL );

    const SStats& GetStats( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CEffectPlayer( const CEffectPlayer& src );              /**< not implemented */
    CEffectPlayer& operator=( const CEffectPlayer& src );   /**< not implemented */

    friend class CEffectPlayerImpl;

    CEffectPlayerImpl* m_impl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */
