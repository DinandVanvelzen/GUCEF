/*
 *  AssetWorkbenchLib: the animation of the model in the 3D view, through gucefANIMATION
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

#ifndef ASSETWORKBENCHLIB_CMODELANIMATOR_H
#define ASSETWORKBENCHLIB_CMODELANIMATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#include "gucefANIMATION_CAnimationBindingCache.h"
#define GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#endif /* GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#include "animpluginOGRE_COgreSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#include "animpluginOGRE_CAnimationEffectBridge.h"
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plays animation on the skeleton of a model of the 3D view through gucefANIMATION and its Ogre glue (animpluginOGRE),
 *  the way a game does. Attach() imports the Ogre skeleton as a skeleton
 *  definition and every Ogre animation of it as a clip, and proposes a rig mapping with the auto mapper (with the
 *  reference pose corrections the converter solves). From the skeleton and the mapping it lists the sources the time
 *  line offers:
 *    - the clips of the model (cooked Ogre animations), skeleton space;
 *    - the authored clips of the asset (SetAssetClips()), as clips of the model: one of the name of a cooked animation
 *      stands in for it;
 *    - procedural motion that needs no clip: the slither or sway of a body or tail chain, breathing, look-at, the
 *      quadruped gaits; graphs made here from the bones and roles of the skeleton;
 *    - the graphs of the data folder of gucefANIMATION (animgraphs) whose profile the mapping binds, with the
 *      humanoid placeholder clips (CHumanoidPlaceholderClips) for clips that are not there;
 *    - the humanoid placeholder clips, retargeted, when the mapping has a humanoid binding;
 *    - clips of the clip library that were added (AddLibraryClip()), with the role space clips of the other profiles of
 *      a set authored together (companions: an arm raise for the humanoid with a tail curl for the serpent tail);
 *    - the clip being authored in the workbench (SetAuthoredClip()), skeleton space.
 *  A clip plays with a CAnimationPlayer at the time the time line gives (a pure function of time, so scrubbing is
 *  exact); a graph is updated by the time that passed while the time line plays and evaluated with EvaluateAt() when the
 *  time is set by hand. Parameters of graphs are set by name (SetParameter()). The pose goes to Ogre through
 *  COgreAnimatedEntity. Per frame nothing is allocated once a source is selected.
 *  On the thread of the renderer only.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CModelAnimator
{
    public:

    enum ESourceKind
    {
        SOURCEKIND_MODEL_CLIP = 0   ,   /**< an animation of the model's own skeleton */
        SOURCEKIND_PROCEDURAL       ,   /**< a graph made here from the skeleton: no clip */
        SOURCEKIND_GRAPH            ,   /**< a graph file of the data of gucefANIMATION */
        SOURCEKIND_PLACEHOLDER      ,   /**< a humanoid placeholder clip, retargeted */
        SOURCEKIND_LIBRARY_CLIP     ,   /**< a clip of the clip library, retargeted when it is in role space */
        SOURCEKIND_AUTHORED         ,   /**< the clip being authored, skeleton space */
        SOURCEKIND_COUNT
    };

    typedef GUCEF::vector< ANIMATION::TAnimationClipPtr > TClipPtrVector;

    struct ASSETWORKBENCHLIB_PUBLIC_CPP SSource
    {
        CORE::CString name;                             /**< as the time line lists it, unique */
        CORE::CString description;
        ESourceKind kind;
        UInt32 lengthInMs;                              /**< of a clip; graphs: the length of the time line */
        bool loops;
        ANIMATION::TAnimationClipPtr clip;              /**< clips */
        ANIMATION::TAnimationGraphDefinitionPtr graph;  /**< graphs, procedural included */
        CORE::CString origin;                           /**< the file of a graph or a library clip */
        TClipPtrVector companions;                      /**< role space clips of other profiles played with the clip, each on the bones of its profile */
        SSource( void );
    };
    typedef GUCEF::vector< SSource > TSourceVector;

    /** How long the time line of a graph is: graphs run as long as they are played, the time line loops over this */
    static const UInt32 GraphTimelineLengthInMs = 12000;

    /** The VFS folder of the graph files: the data of gucefANIMATION, mounted by Attach() */
    static const char* const GraphFolder;

    CModelAnimator( void );

    ~CModelAnimator();

    /**
     *  Imports the skeleton and the animations of the entity, proposes a mapping and lists the sources. False, with the
     *  reason, for an entity without a skeleton; the animator is then not attached. Allocates
     */
    bool Attach( Ogre::Entity* entity, CORE::CString& problem );

    /** Hands the bones back to Ogre in their bind pose and forgets the entity */
    void Detach( void );

    bool IsAttached( void ) const;

    /** Goes up with every Attach(): a model rebuilt with a skeleton at the same address is told from the one before */
    UInt32 GetAttachSerial( void ) const;

    const ANIMATION::TSkeletonDefinitionPtr& GetSkeleton( void ) const;

    /*
     *  Rig mapping
     */

    /** What the auto mapper proposed at Attach(): per role its bones, confidence and reasons */
    const ANIMATION::CRigMappingProposal& GetProposal( void ) const;

    /** The mapping in use (the proposal, or what SetMapping() set); NULL when the mapper found nothing */
    const ANIMATION::TRigMappingPtr& GetMapping( void ) const;

    /** Uses this mapping: checked against the skeleton (not its content hash), the sources are listed again. False with the problems */
    bool SetMapping( const ANIMATION::CRigMapping& mapping, CORE::CString& problem );

    /** The profiles of the mapping and how many roles each maps, "humanoid (partial, 14 roles) + serpent (Body: 9 bones)" */
    CORE::CString DescribeMapping( void ) const;

    /*
     *  Sources
     */

    const TSourceVector& GetSources( void ) const;

    /** The index of the source of this name (whatever the case), or of the first whose name contains it; -1 for none */
    Int32 FindSource( const CORE::CString& name ) const;

    /**
     *  Plays a source from time 0; -1 stops and puts the skeleton back in its bind pose. False, with the reason, when the source cannot
     *  be bound (a role space clip on a mapping without its profile, a graph that does not instantiate)
     */
    bool Select( Int32 index, CORE::CString& problem );

    Int32 GetSelected( void ) const;

    /**
     *  Adds a clip (of the library) as a source, or finds the one of the same origin; 'index' receives it. Companions: role space
     *  clips of other profiles of the mapping that play with it (those of profiles the mapping does not bind are left out)
     */
    bool AddLibraryClip( const CORE::CString& origin, const ANIMATION::TAnimationClipPtr& clip, Int32& index, CORE::CString& problem,
                         const TClipPtrVector* companions = GUCEF_NULL );

    /**
     *  The authored clips of the asset the model is of (published, or in its working copy): 'clip', 'origin' (the file) and
     *  'description' of each entry are used, the rest follows from the clip. They replace those given before and are listed
     *  as clips of the model. What is selected stays selected by name. Detach() forgets them
     */
    void SetAssetClips( const TSourceVector& clips );

    /**
     *  The clip being authored (skeleton space): added as the source "Authoring: <name>", or that source gets the new clip; when it
     *  is selected it is bound again and shown at the same time. 'index' receives the source
     */
    bool SetAuthoredClip( const ANIMATION::TAnimationClipPtr& clip, Int32& index, CORE::CString& problem );

    /** Takes the source of the clip being authored away (the bind pose when it was selected) */
    void ClearAuthoredClip( void );

    /** The source of the clip being authored, -1 for none */
    Int32 GetAuthoredIndex( void ) const;

    /**
     *  The pose the skeleton of the model shows now (what plays and what was posed by hand), bone by bone of GetSkeleton() as
     *  locals; false when no model with a skeleton is shown
     */
    bool ReadDisplayedPose( ANIMATION::CPose& pose ) const;

    /*
     *  Time
     */

    /**
     *  Shows the selected source at a time of the time line in seconds. 'continuous': the time line plays and this time
     *  follows the last one, so a graph runs on by the difference (springs, triggers and transitions keep their history);
     *  otherwise (a scrub, a step, a pause) the pose is evaluated at the time from the start with the parameters as they are
     */
    void SetTime( Float64 seconds, bool continuous );

    Float64 GetTime( void ) const;

    /**
     *  The scalar tracks ("<node>/<target>") of the clip that is selected, sampled at the time of the time line: the names of the
     *  tracks and their values, in the order of the track directory. These are the weights of morph targets that an asset clip
     *  animates. False, with both outputs empty, for a graph, nothing selected or a clip without scalar tracks
     */
    bool GetMorphWeights( CORE::CString::StringVector& names, GUCEF::vector< Float32 >& weights ) const;

    /*
     *  Graph parameters and root motion
     */

    /** The parameters of the graph that is selected; NULL for a clip or nothing */
    const ANIMATION::CAnimationParameterBlock* GetParameters( void ) const;

    /**
     *  Sets a parameter of the selected graph by name: a number for float and int, on/off for bool, "x y z" for vector3,
     *  anything for a trigger (it fires). False with the reason
     */
    bool SetParameter( const CORE::CString& name, const CORE::CString& value, CORE::CString& problem );

    /** The value of a parameter as text, as SetParameter() takes it */
    CORE::CString GetParameterText( UInt32 index ) const;

    /** In place (default), extract (reported, the model stays) or apply (the root moves) */
    void SetRootMotionMode( ANIMATION::TRootMotionMode mode );
    ANIMATION::TRootMotionMode GetRootMotionMode( void ) const;
    static const char* GetRootMotionModeName( ANIMATION::TRootMotionMode mode );

    /** The root motion since the start of the time line: x, z in metres and yaw in degrees */
    ANIMATION::SRootMotionSample GetRootMotionTotal( void ) const;

    /**
     *  The clip the layers of the selected graph play (the clip nodes that are inputs of layers, such as the upper body of a serpent):
     *  a humanoid placeholder motion by name ("wave"), or empty for the clips the graph names. Instantiates the graph again
     */
    bool SetLayerClip( const CORE::CString& motion, CORE::CString& problem );
    const CORE::CString& GetLayerClip( void ) const;

    /** Whether the selected graph has a layer with a clip that SetLayerClip() replaces */
    bool HasLayerClip( void ) const;

    /** The events of clips and states of the last update, as text, oldest first; at most the last few */
    const CORE::CString::StringVector& GetEventLog( void ) const;

    /** The source, the time, the parameters and the root motion in words */
    CORE::CString DescribeState( void ) const;

    /*
     *  Effects
     */

    /**
     *  Connects the model to an effect player (NULL disconnects): the entity is registered as a target with the sockets of
     *  the socket set (on the bones while a source plays, else only those on the model origin), and the "fx.*" events of
     *  what plays start and stop effects (CAnimationEffectBridge). The player must outlive the connection: disconnect
     *  before it is shut down. Clip events are collected per time step while the time line plays; a scrub replays them
     */
    void SetEffectPlayer( PLUGINGLUE::OGRE::CEffectPlayer* player );
    PLUGINGLUE::OGRE::CEffectPlayer* GetEffectPlayer( void ) const;

    /** The target of the entity in the effect player; 0 while not connected or no model is attached */
    PLUGINGLUE::OGRE::TEffectTargetId GetEffectTarget( void ) const;

    /** The sockets of the model (the humanoid defaults until set); the target is bound again with them */
    void SetSocketSet( const ANIMATION::CSocketSet& sockets );
    const ANIMATION::CSocketSet& GetSocketSet( void ) const;

    /** The sockets resolved on the entity, for socket gizmos and editors */
    const ANIMPLUGINOGRE::COgreSocketAttacher& GetSocketAttacher( void ) const;

    private:

    CModelAnimator( const CModelAnimator& src );
    CModelAnimator& operator=( const CModelAnimator& src );

    void ListSources( void );
    void AddProceduralSources( void );
    void AddGraphFileSources( void );
    bool AddGraphSource( ESourceKind kind, const CORE::CString& name, const CORE::CString& description, const CORE::CString& json, const CORE::CString& origin );
    bool FillMissingClips( ANIMATION::CAnimationGraphDefinition& graph ) const;
    bool BindSelected( CORE::CString& problem );
    void Unbind( void );
    void Apply( void );
    void AddRootMotion( const ANIMATION::SRootMotionSample& total );
    void CollectEvents( void );
    void UnbindCompanions( void );
    bool BindCompanions( const SSource& source, CORE::CString& problem );
    void BindEffects( void );
    void UnbindEffects( void );
    void UnbindAnimated( void );
    void FeedEffects( Float64 seconds, bool continuous );

    private:

    Ogre::Entity* m_entity;
    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    ANIMATION::CRigMappingProposal m_proposal;
    ANIMATION::TRigMappingPtr m_mapping;
    ANIMATION::CAnimationBindingCache* m_bindings;
    ANIMPLUGINOGRE::COgreAnimatedEntity m_animated;
    TSourceVector m_sources;
    TSourceVector m_libraryClips;           /**< kept over a new listing */
    TSourceVector m_assetClips;             /**< kept over a new listing */
    Int32 m_selected;
    ANIMATION::CAnimationPlayer m_player;
    ANIMATION::CAnimationGraphInstance m_graph;
    ANIMATION::CAnimationParameterBlock m_parameters;   /**< a copy of those of the graph, for EvaluateAt() */
    ANIMATION::CPose m_pose;
    ANIMATION::TRootMotionMode m_rootMotionMode;
    ANIMATION::SRootMotionSample m_rootMotion;
    Float64 m_time;
    bool m_hasTime;
    CORE::CString m_layerClip;
    CORE::CString::StringVector m_layerClipPaths;
    CORE::CString::StringVector m_eventLog;
    SSource m_authored;                     /**< kept over a new listing */
    bool m_hasAuthored;
    UInt32 m_attachSerial;
    GUCEF::vector< ANIMATION::CAnimationPlayer* > m_companionPlayers;
    GUCEF::vector< GUCEF::vector< UInt32 > > m_companionBones;  /**< per companion the bones of its profile */
    ANIMATION::CPose m_companionPose;
    PLUGINGLUE::OGRE::CEffectPlayer* m_fxPlayer;
    ANIMPLUGINOGRE::COgreSocketAttacher m_sockets;
    ANIMPLUGINOGRE::CAnimationEffectBridge m_fx;
    PLUGINGLUE::OGRE::TEffectTargetId m_fxTarget;
    ANIMATION::CSocketSet m_socketSet;
    ANIMATION::CAnimationEventBuffer m_clipEvents;  /**< the clip events of one time step, for the bridge */
    bool m_socketsOnBones;                          /**< the sockets are bound to m_animated, not on the origin only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMODELANIMATOR_H ? */
