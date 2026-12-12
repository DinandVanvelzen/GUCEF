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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H
#include "pluginglueOGRE_CLevelSequenceDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace Ogre { class SceneManager; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plays a CLevelSequenceDefinition in the scene of a loaded cooked DotScene. Bind() finds what the definition names in the scene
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
 *  initial transform and visibility on Stop(). The player holds a copy of the definition. Use it on the thread that renders; Unbind(), or
 *  destroy it, before the scene manager is destroyed.
 *
 *  STUB: filled in by the sub work package WS22k1. Until then Bind() fails with a problem text and Update() does nothing.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLevelSequencePlayer : public CORE::CObservingNotifier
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
    bool Bind( Ogre::SceneManager& sceneManager, const CLevelSequenceDefinition& definition, const CORE::CString& namePrefix );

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

    Float32 GetTime( void ) const;

    EState GetState( void ) const;

    bool IsPlaying( void ) const;

    const CLevelSequenceDefinition& GetDefinition( void ) const;

    /** Why the last Bind() failed */
    const CORE::CString& GetProblem( void ) const;

    private:

    CLevelSequencePlayer( const CLevelSequencePlayer& src );            /**< not implemented */
    CLevelSequencePlayer& operator=( const CLevelSequencePlayer& src ); /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    CLevelSequenceDefinition m_definition;
    CORE::CString m_namePrefix;
    CORE::CString m_problem;
    Float32 m_time;
    Float32 m_viewportAspect;
    EState m_state;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */
