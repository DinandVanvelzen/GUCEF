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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CLevelSequencePlayer::CameraCutEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::CameraCutEvent";
const CORE::CEvent CLevelSequencePlayer::SequenceEventEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::SequenceEventEvent";
const CORE::CEvent CLevelSequencePlayer::AudioStartEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::AudioStartEvent";
const CORE::CEvent CLevelSequencePlayer::AudioStopEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::AudioStopEvent";
const CORE::CEvent CLevelSequencePlayer::ClipEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::ClipEvent";
const CORE::CEvent CLevelSequencePlayer::FadeEvent = "GUCEF::PLUGINGLUE::OGRE::CLevelSequencePlayer::FadeEvent";

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::RegisterEvents( void )
{GUCEF_TRACE;

    CameraCutEvent.Initialize();
    SequenceEventEvent.Initialize();
    AudioStartEvent.Initialize();
    AudioStopEvent.Initialize();
    ClipEvent.Initialize();
    FadeEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::CLevelSequencePlayer( void )
    : CORE::CObservingNotifier()
    , m_sceneManager( GUCEF_NULL )
    , m_definition()
    , m_namePrefix()
    , m_problem()
    , m_time( 0.0f )
    , m_viewportAspect( 1.777778f )
    , m_state( STATE_STOPPED )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::~CLevelSequencePlayer()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Bind( Ogre::SceneManager& sceneManager, const CLevelSequenceDefinition& definition, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    (void) sceneManager;
    (void) definition;
    (void) namePrefix;
    m_problem = "CLevelSequencePlayer::Bind: not implemented yet (WS22k1)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::Unbind( void )
{GUCEF_TRACE;

    m_sceneManager = GUCEF_NULL;
    m_state = STATE_STOPPED;
    m_time = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Play( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Pause( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Stop( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::SetTime( Float32 time )
{GUCEF_TRACE;

    (void) time;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    (void) deltaSeconds;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::SetViewportAspect( Float32 aspect )
{GUCEF_TRACE;

    if ( aspect > 0.0f )
        m_viewportAspect = aspect;
}

/*-------------------------------------------------------------------------*/

Float32
CLevelSequencePlayer::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::EState
CLevelSequencePlayer::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::IsPlaying( void ) const
{GUCEF_TRACE;

    return STATE_PLAYING == m_state;
}

/*-------------------------------------------------------------------------*/

const CLevelSequenceDefinition&
CLevelSequencePlayer::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLevelSequencePlayer::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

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
