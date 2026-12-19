/*
 *  pluginglueOGRE: Plays a level sequence in an Ogre scene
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECAMERACUTEVENTDATA_H
#include "pluginglueOGRE_CLevelSequenceCameraCutEventData.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECAMERACUTEVENTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECAMERACUTEVENTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEEVENTDATA_H
#include "pluginglueOGRE_CLevelSequenceEventData.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEEVENTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEEVENTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEAUDIOEVENTDATA_H
#include "pluginglueOGRE_CLevelSequenceAudioEventData.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEAUDIOEVENTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEAUDIOEVENTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECLIPEVENTDATA_H
#include "pluginglueOGRE_CLevelSequenceClipEventData.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECLIPEVENTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCECLIPEVENTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEFADEEVENTDATA_H
#include "pluginglueOGRE_CLevelSequenceFadeEventData.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEFADEEVENTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEFADEEVENTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#include "pluginglueOGRE_CLevelSequenceLine.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

namespace Ogre { class SceneManager; class SceneNode; class Camera; class Light; class MovableObject; }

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

/**
 *  Plays a SFX::CLevelSequenceDefinition in the scene of a loaded cooked scene. Both Ogre lines compile this source. Bind() finds what the definition names in the scene
 *  manager: the animation states ("<prefix><name>"), the nodes, the cameras and the lights. Update() advances the time by the play
 *  rate, loops the declared number of times, and for the time it passed over: sets the time and the weight of every animation state,
 *  applies the property tracks (the field of view of a camera from the horizontal one and the aspect of the viewport, the focal
 *  length, the power and colour of a light, the visibility of a node for "visible" and "spawned"), maps sub sequences by their offset
 *  and time scale, and notifies:
 *
 *    - CameraCutEvent (CLevelSequenceCameraCutEventData) when a camera cut is passed over
 *    - SequenceEventEvent (CLevelSequenceEventData) for every event of an event track in the time that passed (loop wraps included)
 *    - AudioStartEvent and AudioStopEvent (CLevelSequenceAudioEventData) when an audio section starts or ends
 *    - ClipEvent (CLevelSequenceClipEventData) every update for a clip section the time is in
 *    - FadeEvent (CLevelSequenceFadeEventData) every update for a sequence with a fade track
 *
 *  The player never owns a viewport: the application switches cameras on CameraCutEvent. With restoreState the nodes go back to their
 *  initial transform and visibility on Stop(), the cameras and lights to their values, and the animation states are disabled. The
 *  player holds a copy of the definition. Use it on the thread that renders; Unbind(), or destroy it, before the scene manager is
 *  destroyed.
 *
 *  Time: the sequence time runs from the definition's start to its end. Play() from the stopped state starts at start + startTime
 *  (end - startTime for a negative play rate, a random time with randomStartTime) and handles that time as passed over: cuts and events
 *  at exactly that time fire. Update() passes over the time (t0, t1]; when it reaches the end it loops while loops are left (loopCount
 *  extra passes, -1 forever; the time past the end continues from the start, which counts as passed over) and else pauses at the end
 *  (pauseAtEnd) or stops. A repeater event (endTime after time) fires on every Update() whose passed time touches its range. The
 *  animation states get the time since the start. A property track is evaluated per key segment: step, linear, or cubic Hermite with
 *  the tangents in value per second.
 *
 *  Sub sequences: the player of a sub sequence section maps the time T of the parent to the time subStart + offset + ( T - start ) *
 *  timeScale of the sub sequence (subStart: the start of the sub sequence's definition); its cuts, events, audio and clips notify
 *  through the top player with the time mapped back. The definitions of the sub sequence files come from SetSubSequenceDefinition()
 *  before Bind(); nesting goes 16 deep, a file that contains itself is reported and not bound again.
 *
 *  Properties of a node: "horizontalFov" sets the vertical field of view of the camera of the node from the viewport aspect;
 *  "lightIntensity" the power scale and "lightColour.r|g|b" the diffuse colour of its light; "visible" and "spawned" (both must be
 *  0.5 or more) its visibility with its children; "fade" and "fadeColour.r|g|b" go to FadeEvent; every other property is set as a
 *  user Any of type Ogre::Real under its name on the camera of the node ("focalLength", "aperture", "focusDistance") or else on the
 *  node, for the application to use.
 *
 *  Material tracks set a component of a parameter of a material, or of a parameter collection for all materials that read it. Ogre 1.x has
 *  the collections only: the parameters of a single material are not found there and listed.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CLevelSequencePlayer : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent CameraCutEvent;
    static const CORE::CEvent SequenceEventEvent;
    static const CORE::CEvent AudioStartEvent;
    static const CORE::CEvent AudioStopEvent;
    static const CORE::CEvent ClipEvent;
    static const CORE::CEvent FadeEvent;

    static void RegisterEvents( void );

    enum EState
    {
        STATE_STOPPED = 0,
        STATE_PLAYING    ,
        STATE_PAUSED
    };

    CLevelSequencePlayer( void );

    virtual ~CLevelSequencePlayer();

    /** Binds a copy of the definition to the scene; 'namePrefix' is the prefix the loader gave the animation states and nodes of the scene. False with GetProblem() set when nothing of the definition can be found */
    bool Bind( Ogre::SceneManager& sceneManager, const SFX::CLevelSequenceDefinition& definition, const CORE::CString& namePrefix );

    /** Releases the scene; a playing sequence stops */
    void Unbind( void );

    bool IsBound( void ) const;

    /** Starts at the start time of the definition, or resumes a paused sequence; false when not bound */
    bool Play( void );

    bool Pause( void );

    /** Stops and sets the time back to the start; with restoreState the nodes return to their initial state */
    bool Stop( void );

    /** Sets the time in seconds of the sequence and applies it without notifying events; false when not bound */
    bool SetTime( Float32 time );

    /** Advances the time of a playing sequence by 'deltaSeconds' of real time and applies it; false when not bound or not playing */
    bool Update( Float32 deltaSeconds );

    /** The aspect ratio (width / height) of the viewport that cameras are shown in; the vertical field of view follows from it */
    void SetViewportAspect( Float32 aspect );

    Float32 GetViewportAspect( void ) const;

    /** Gives the definition of a sub sequence file the definition (or one of its sub sequences) names; Bind() uses it */
    void SetSubSequenceDefinition( const CORE::CString& file, const SFX::CLevelSequenceDefinition& definition );

    /** The seed of the random start time (randomStartTime) */
    void SetRandomSeed( UInt64 seed );

    /** The names of the definition (and its sub sequences) that the last Bind() did not find in the scene */
    const CORE::CString::StringVector& GetUnresolvedNames( void ) const;

    /** The number of animation states, nodes and cameras the last Bind() found */
    UInt32 GetResolvedCount( void ) const;

    /** The number of sub sequence sections that have a bound player */
    UInt32 GetSubSequencePlayerCount( void ) const;

    /** The loops completed since Play() started from the stopped state */
    UInt32 GetCompletedLoops( void ) const;

    Float32 GetTime( void ) const;

    EState GetState( void ) const;

    bool IsPlaying( void ) const;

    const SFX::CLevelSequenceDefinition& GetDefinition( void ) const;

    /** Why the last Bind() failed */
    const CORE::CString& GetProblem( void ) const;

    private:

    CLevelSequencePlayer( const CLevelSequencePlayer& src );            /**< not implemented */
    CLevelSequencePlayer& operator=( const CLevelSequencePlayer& src ); /**< not implemented */

    typedef GUCEF::vector< UInt32 > TIndexVector;
    typedef GUCEF::vector< CLevelSequencePlayer* > TPlayerVector;
    typedef GUCEF::map< CORE::CString, SFX::CLevelSequenceDefinition > TDefinitionMap;

    bool BindDefinition( Ogre::SceneManager& sceneManager, const SFX::CLevelSequenceDefinition& definition, const CORE::CString& namePrefix,
                         UInt32 depth, const CORE::CString::StringVector& fileChain, CORE::CString::StringVector& unresolved, UInt32& resolved );

    Ogre::SceneNode* FindNode( const CORE::CString& name ) const;

    Ogre::Camera* FindCamera( const CORE::CString& nodeName ) const;

    const CLevelSequencePlayer* GetTop( void ) const;

    /** The time of the top player at the time 'time' of this one */
    Float32 ToTopTime( Float32 time ) const;

    /** The time of this player's sub sequence player 'section' at the time 'time' of this one */
    Float32 ToSubTime( UInt32 section, Float32 time ) const;

    bool Notify( const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Passes over the time from 'from' to 'to' (either direction): notifications, then the state at 'to'; false when an observer destroyed the player */
    bool Advance( Float32 from, Float32 to, bool includeFrom );

    /** Sets the animation states and the property values of the time, of the sub sequences too, without notifications */
    void ApplyState( Float32 time );

    /** Notifies the end of every sounding audio section, of the sub sequences too */
    bool StopAudio( void );

    void RecordInitialState( void );

    void RestoreInitialState( void );

    bool HasLoopsLeft( void ) const;

    bool Finish( void );

    private:

    Ogre::SceneManager* m_sceneManager;
    SFX::CLevelSequenceDefinition m_definition;
    CORE::CString m_namePrefix;
    CORE::CString m_problem;
    Float32 m_time;
    Float32 m_viewportAspect;
    EState m_state;
    UInt32 m_completedLoops;
    MATH::CPcg32 m_random;

    CLevelSequencePlayer* m_parent;                         /**< the player of the sequence this one is a sub sequence of, NULL for the top */
    UInt32 m_parentSection;                                 /**< the index of this sub sequence in the parent's definition */
    TDefinitionMap m_subDefinitions;
    TPlayerVector m_subPlayers;                             /**< per sub sequence section of the definition, NULL when not bound */
    CORE::CString::StringVector m_unresolved;
    UInt32 m_resolvedCount;

    GUCEF::vector< TSequenceAnimationState* > m_animationStates;
    TIndexVector m_cutOrder;                                /**< the camera cuts by time */
    GUCEF::vector< Ogre::Camera* > m_cutCameras;            /**< per camera cut */
    CORE::CString::StringVector m_cutNames;                 /**< per camera cut: the name of the camera node in the scene */
    TIndexVector m_eventOrder;                              /**< the events by time */
    CORE::CString::StringVector m_eventNodes;               /**< per event: the name of its node in the scene */
    GUCEF::vector< Ogre::SceneNode* > m_trackNodes;         /**< per property track */
    GUCEF::vector< Ogre::Camera* > m_trackCameras;          /**< per property track: the camera of its node */
    GUCEF::vector< Ogre::Light* > m_trackLights;            /**< per property track: the light of its node */
    GUCEF::vector< UInt8 > m_hasMaterialValue;              /**< per material track: whether its parameter was found */
    CORE::CString::StringVector m_audioNodes;               /**< per audio section: the name of its node in the scene */
    GUCEF::vector< UInt8 > m_audioSounding;                 /**< per audio section */
    CORE::CString::StringVector m_clipNodes;                /**< per clip section: the name of its node in the scene */
    bool m_hasFade;

    GUCEF::vector< Ogre::SceneNode* > m_restoreNodes;
    GUCEF::vector< Float32 > m_restoreTransforms;           /**< per restore node: position 3, orientation w x y z, scale 3 */
    GUCEF::vector< Ogre::MovableObject* > m_restoreObjects;
    GUCEF::vector< UInt8 > m_restoreVisible;                /**< per restore object */
    GUCEF::vector< Ogre::Camera* > m_restoreCameras;
    GUCEF::vector< Float32 > m_restoreFovs;                 /**< per restore camera, radians */
    GUCEF::vector< Ogre::Light* > m_restoreLights;
    GUCEF::vector< Float32 > m_restoreLightValues;          /**< per restore light: power scale, diffuse r g b a */
    GUCEF::vector< Float32 > m_restoreMaterialValues;       /**< per material track: four values */
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */
