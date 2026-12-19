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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYERIMPL_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYERIMPL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreColourValue.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H
#include "pluginglueOGRE_CEffectLine.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H
#include "pluginglueOGRE_CEffectObjectPool.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTOBJECTPOOL_H ? */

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

/*
 *  Internal structure of CEffectPlayer, shared by the files of the player:
 *
 *    pluginglueOGRE_CEffectPlayer.cpp        CEffectPlayer, CEffectPlayerImpl: targets, effect instances, time, budget,
 *                                            LOD, attach transforms, events
 *    pluginglueOGRE_CEffectObjectPool.cpp    CEffectSceneContext, CEffectPooledObject, CEffectObjectPools
 *    pluginglueOGRE_CEffectLayer<Kind>.cpp   one layer kind each: Create<Kind>Layer(); the Tint file also holds
 *                                            CEffectTintManager, the Icon file CEffectIconManager
 *    pluginglueOGRE_CEffectLine.h            CEffectLine, TEffectParticleStepping, TEffectGasVolume: what differs between
 *                                            Ogre 1.x and OgreNext. The files above are compiled by the support library of
 *                                            each line; the line specific sources are in the module of the line
 *
 *  The core computes for every playing layer, every step, where it is (SEffectLayerFrame: attach transform, ground
 *  height, beam points, timing, fade) and calls the layer's Update(); a layer only places and animates its own pooled
 *  objects. Layers are deterministic functions of their age and seed: noise is sampled at age * rate, never
 *  accumulated, and particle systems step through TEffectParticleStepping with a per-layer SState.
 */

class CEffectTintManager;
class CEffectIconManager;

/** Per registered target state the layers share */
struct SEffectTargetState
{
    CEffectTarget description;
    UInt32 generation;
    bool inUse;

    SEffectTargetState( void );
};

/** Everything a layer needs to place and animate itself for one step */
struct SEffectLayerFrame
{
    Float32 deltaSeconds;           /**< the step, timeScale applied; the first frame of a play carries the start age */
    Float32 effectAge;              /**< seconds since the effect started, start age included */
    Float32 layerAge;               /**< seconds since the layer started (effectAge - layer startTime) */
    Float32 layerNormalizedTime;    /**< layerAge / layer duration in [0, 1]; for an unbounded layer layerAge / effect length, clamped; 0 when both are unbounded */
    Float32 fade;                   /**< 1 while playing, down to 0 over a fading stop */
    bool lodReduced;                /**< beyond the LOD distance: only ICON and TINT layers show */
    bool culled;                    /**< beyond the cull distance: hide, keep stepping cheaply */
    Ogre::Vector3 position;         /**< the attach point, offset applied, in world space */
    Ogre::Quaternion orientation;
    Float32 groundHeight;           /**< under the attach point */
    Float32 targetRadius;           /**< bounding radius of the target (1 without one) */
    Float32 playRadius;             /**< SPlayParams::radius, SetRadius() */
    UInt32 stacks;                  /**< SPlayParams::stacks, SetStacks() */
    UInt32 seed;                    /**< the effect's seed mixed with the layer index */
    Float32 flashPhase;             /**< the player's shared phase in seconds, for synchronized tint flashing */
    Int32 priority;                 /**< effective priority of the effect */
    const GUCEF::vector< Ogre::Vector3 >* beamPoints;   /**< BEAM: the hop end points in world space, in order; NULL or empty: none */
    SEffectTargetState* target;     /**< NULL for effects without a target */
    TEffectHandle handle;

    SEffectLayerFrame( void );
};

/** The services and data a layer instance works with; owned by CEffectPlayerImpl */
struct SEffectLayerServices
{
    TEffectSceneContextPtr scene;
    CEffectObjectPools* pools;
    CEffectTintManager* tints;
    CEffectIconManager* icons;
    UInt32 gasMaxCellsPerAxis;      /**< the most cells along the longest axis of a gas grid */

    SEffectLayerServices( void );
};

/** One layer of one playing effect */
class CIEffectLayerInstance
{
    public:

    virtual ~CIEffectLayerInstance();

    /** Acquires the pooled objects; false when they could not be made (the layer is then skipped, logged once) */
    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) = 0;

    /** Places and animates for the frame; the first call after Start() carries the start age in deltaSeconds */
    virtual void Update( SEffectLayerServices& services, const SEffectLayerFrame& frame ) = 0;

    /** A fading stop began: stop emitting; what is there fades or lives out */
    virtual void BeginFadeOut( SEffectLayerServices& services );

    /** After a fade began: true when nothing of the layer is visible any more (particles gone) */
    virtual bool IsDone( void ) const;

    /** Releases everything: pooled objects back, tints and icons removed */
    virtual void Stop( SEffectLayerServices& services ) = 0;

    /** For the budget: the particle quota and lights this layer holds while playing */
    virtual UInt32 GetParticleQuota( void ) const;
    virtual UInt32 GetLightCount( void ) const;

    /** Particles alive now; 0 for layers without particles */
    virtual UInt32 GetParticleCount( void ) const;

    /** Follows the particles from the next step on (PARTICLE layers); called before Start() */
    virtual void SetParticleTracking( bool track );

    /** The particles born since the last call, aged to now; false for a layer that does not follow its particles */
    virtual bool TakeParticleBirths( CEffectPlayer::TParticleVector& births );

    /** The particles alive now; false for a layer that does not follow its particles */
    virtual bool GetLiveParticles( CEffectPlayer::TParticleVector& particles ) const;

    /**
     *  GAS layers: the layers that feed the gas, one per source of the gas definition in its order (NULL for a source that
     *  is not a particle layer or whose layer was not found); called after all layers of the effect are made, before Start().
     *  The player has switched particle tracking on for them.
     */
    virtual void BindSourceLayers( const GUCEF::vector< CIEffectLayerInstance* >& sources );

    /** GAS layers: the state of the simulation; false for the other kinds and before Start() */
    virtual bool GetGasInfo( CEffectPlayer::SGasInfo& info ) const;

    const SFX::SEffectLayer& GetLayer( void ) const;

    protected:

    explicit CIEffectLayerInstance( const SFX::SEffectLayer& layer );

    const SFX::SEffectLayer& m_layer;    /**< points into the definition, which the effect instance keeps alive */
};

/** The factories of the layer kinds, one per pluginglueOGRE_CEffectLayer<Kind>.cpp */
CIEffectLayerInstance* CreateParticleLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateBeamLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateTrailLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateGroundDecalLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateIconLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateTintLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateMeshShellLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateLightLayer( const SFX::SEffectLayer& layer );
CIEffectLayerInstance* CreateGasLayer( const SFX::SEffectLayer& layer );

/**
 *  The name of a material the layers can use: 'name' when that material exists, otherwise the fallback material
 *  "gucef/effects/decal_fallback" (unlit, alpha blended, no depth write, depth bias, vertex colour only), which is made
 *  on first use. Defined in pluginglueOGRE_CEffectLayerGroundDecal.cpp, used by the decal, icon, beam and trail layers.
 *  In OgreNext a material is an Hlms datablock or a low level material, and the fallback is an HlmsUnlit datablock.
 */
CORE::CString ResolveEffectMaterial( const CORE::CString& name );

/**
 *  The fade of a layer that ends before its effect does (its duration passed): after Begin() the layer's own factor
 *  falls from 1 to 0 in FadeSeconds of the frames' deltas, and the effect's own fade (SEffectLayerFrame::fade) applies on
 *  top. A layer is done when either has reached 0.
 */
struct SEffectLayerFade
{
    bool begun;
    Float32 progress;       /**< seconds since Begin() */
    Float32 last;           /**< the factor of the last Step() */

    SEffectLayerFade( void ) : begun( false ), progress( 0.0f ), last( 1.0f ) {}

    void Reset( void ) { begun = false; progress = 0.0f; last = 1.0f; }
    void Begin( void ) { begun = true; }
    bool IsDone( void ) const { return begun && last <= 0.0f; }

    /** The factor for the frame: advances the layer's own fade by the frame's delta and combines it with the effect's */
    Float32 Step( const SEffectLayerFrame& frame )
    {
        const Float32 FadeSeconds = 0.25f;
        Float32 own = 1.0f;
        if ( begun )
        {
            progress += frame.deltaSeconds;
            own = 1.0f - progress / FadeSeconds;
            if ( own < 0.0f )
                own = 0.0f;
        }
        last = own < frame.fade ? own : frame.fade;
        if ( last < 0.0f )
            last = 0.0f;
        return last;
    }
};

/** Dispatches on the layer kind; NULL for an unknown kind */
CIEffectLayerInstance* CreateLayerInstance( const SFX::SEffectLayer& layer );

/**
 *  The tints of the entities of targets (pluginglueOGRE_CEffectLayerTint.cpp).
 *
 *  A tint layer pushes a request (layer instance, priority, colour, strength, flash rate, dissolve) on its target;
 *  every Update() of a tint layer refreshes its request and the manager resolves per target the winning request
 *  (highest priority, latest on a tie) to a material state quantized to CEffectPlayer::TintSteps. Each sub-entity of
 *  each entity of the target gets the clone of its original material for that state, made once per (original
 *  material, state) and shared by every entity. When a target has no requests left its sub-entities get their original
 *  materials back. Clones are destroyed at Shutdown().
 */
class CEffectTintManager
{
    public:

    struct STintRequest
    {
        const void* owner;          /**< the layer instance */
        Int32 priority;
        UInt32 sequence;            /**< later requests win ties */
        Ogre::ColourValue colour;
        Float32 strength;           /**< 0..1 after flash and fade */
        Float32 dissolve;           /**< 0..1 */
    };

    CEffectTintManager( void );
    ~CEffectTintManager();

    /** Adds or refreshes the request of 'request.owner' on the target */
    void SetRequest( SEffectTargetState& target, const STintRequest& request );

    void RemoveRequest( SEffectTargetState& target, const void* owner );

    /** Puts the original materials back on every entity of the target and forgets its requests */
    void ReleaseTarget( SEffectTargetState& target );

    /** Applies the resolved states of the targets whose requests changed since the last call; once per player Update() */
    void Apply( void );

    UInt32 GetCloneCount( void ) const;

    /** Restores every target and destroys the clones (scene alive) */
    void Shutdown( void );

    /** Forgets everything without touching Ogre */
    void Abandon( void );

    private:

    struct SImpl;
    SImpl* m_impl;
};

/**
 *  The status icons of targets (pluginglueOGRE_CEffectLayerIcon.cpp). One BillboardSet per atlas material, pooled
 *  through the scene context; per target a row of icons centred above the icon layer's attach point, ordered by effect
 *  priority, with optional stack digits after an icon (cells iconDigitCell + digit of the same atlas).
 */
class CEffectIconManager
{
    public:

    CEffectIconManager( void );
    ~CEffectIconManager();

    void SetContext( const TEffectSceneContextPtr& context );

    /** The camera the icon rows face; without one the first camera of the scene manager is used */
    void SetCamera( const Ogre::Camera* camera );

    /** Adds or refreshes the icon of 'owner' for this frame */
    void SetIcon( const void* owner, const SEffectTargetState* target, const SFX::SEffectLayer& layer,
                  const Ogre::Vector3& anchor, Int32 priority, UInt32 stacks, Float32 size, Float32 alpha );

    void RemoveIcon( const void* owner );

    /** Lays out the rows and writes the billboards; once per player Update(), after the layers */
    void Apply( void );

    void Shutdown( void );
    void Abandon( void );

    private:

    struct SImpl;
    SImpl* m_impl;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYERIMPL_H ? */
