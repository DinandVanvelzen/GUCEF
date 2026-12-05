/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#include "gucefDEVICECONTROL_CIMediaPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CMediaPlayerState::CommandTurnOn = "turn_on";
const char* CMediaPlayerState::CommandTurnOff = "turn_off";
const char* CMediaPlayerState::CommandPlay = "media_play";
const char* CMediaPlayerState::CommandPause = "media_pause";
const char* CMediaPlayerState::CommandStop = "media_stop";
const char* CMediaPlayerState::CommandNextTrack = "media_next_track";
const char* CMediaPlayerState::CommandPreviousTrack = "media_previous_track";
const char* CMediaPlayerState::CommandVolumeSet = "volume_set";
const char* CMediaPlayerState::CommandVolumeMute = "volume_mute";
const char* CMediaPlayerState::CommandSelectSource = "select_source";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
MediaPlayerStateToString( EMediaPlayerState state )
{GUCEF_TRACE;
    switch ( state )
    {
        case MEDIAPLAYER_STATE_OFF: return "off";
        case MEDIAPLAYER_STATE_ON: return "on";
        case MEDIAPLAYER_STATE_IDLE: return "idle";
        case MEDIAPLAYER_STATE_PLAYING: return "playing";
        case MEDIAPLAYER_STATE_PAUSED: return "paused";
        case MEDIAPLAYER_STATE_STANDBY: return "standby";
        case MEDIAPLAYER_STATE_BUFFERING: return "buffering";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

EMediaPlayerState
MediaPlayerStateFromString( const CORE::CString& state )
{GUCEF_TRACE;
    if ( "off" == state ) return MEDIAPLAYER_STATE_OFF;
    if ( "on" == state ) return MEDIAPLAYER_STATE_ON;
    if ( "idle" == state ) return MEDIAPLAYER_STATE_IDLE;
    if ( "playing" == state ) return MEDIAPLAYER_STATE_PLAYING;
    if ( "paused" == state ) return MEDIAPLAYER_STATE_PAUSED;
    if ( "standby" == state ) return MEDIAPLAYER_STATE_STANDBY;
    if ( "buffering" == state ) return MEDIAPLAYER_STATE_BUFFERING;
    return MEDIAPLAYER_STATE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

CMediaPlayerState::CMediaPlayerState( void )
    : state( MEDIAPLAYER_STATE_UNKNOWN )
    , hasVolume( false )
    , volume( 0.0f )
    , hasMuted( false )
    , isMuted( false )
    , source()
    , sources()
    , mediaTitle()
    , mediaArtist()
    , mediaAlbum()
    , mediaContentType()
    , supportedCommands()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMediaPlayerState::IsOn( void ) const
{GUCEF_TRACE;
    return MEDIAPLAYER_STATE_OFF != state && MEDIAPLAYER_STATE_STANDBY != state && MEDIAPLAYER_STATE_UNKNOWN != state;
}

/*-------------------------------------------------------------------------*/

void
CMediaPlayerState::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "state", CORE::CString( MediaPlayerStateToString( state ) ) );
    if ( hasVolume )
        node.SetAttribute( "volume_level", volume );
    if ( hasMuted )
        node.SetAttribute( "is_volume_muted", isMuted );
    if ( !source.IsNULLOrEmpty() )
        node.SetAttribute( "source", source );
    if ( !sources.empty() )
        AddStringArray( node, "source_list", sources );
    if ( !mediaTitle.IsNULLOrEmpty() )
        node.SetAttribute( "media_title", mediaTitle );
    if ( !mediaArtist.IsNULLOrEmpty() )
        node.SetAttribute( "media_artist", mediaArtist );
    if ( !mediaAlbum.IsNULLOrEmpty() )
        node.SetAttribute( "media_album_name", mediaAlbum );
    if ( !mediaContentType.IsNULLOrEmpty() )
        node.SetAttribute( "media_content_type", mediaContentType );
    AddStringArray( node, "commands", supportedCommands );
}

/*-------------------------------------------------------------------------*/

bool
CMediaPlayerState::operator==( const CMediaPlayerState& other ) const
{GUCEF_TRACE;
    return state == other.state && hasVolume == other.hasVolume && volume == other.volume &&
           hasMuted == other.hasMuted && isMuted == other.isMuted && source == other.source &&
           sources == other.sources && mediaTitle == other.mediaTitle && mediaArtist == other.mediaArtist &&
           mediaAlbum == other.mediaAlbum && mediaContentType == other.mediaContentType &&
           supportedCommands == other.supportedCommands;
}

/*-------------------------------------------------------------------------*/

bool
CMediaPlayerState::operator!=( const CMediaPlayerState& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
