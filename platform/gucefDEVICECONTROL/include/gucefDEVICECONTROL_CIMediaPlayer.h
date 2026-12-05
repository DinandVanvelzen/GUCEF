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

#ifndef GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H
#define GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_CICAPABILITY_H
#include "gucefDEVICECONTROL_CICapability.h"
#define GUCEF_DEVICECONTROL_CICAPABILITY_H
#endif /* GUCEF_DEVICECONTROL_CICAPABILITY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The states of a media player, named as in the vocabulary */
enum EMediaPlayerState
{
    MEDIAPLAYER_STATE_UNKNOWN = 0 ,
    MEDIAPLAYER_STATE_OFF         ,
    MEDIAPLAYER_STATE_ON          ,
    MEDIAPLAYER_STATE_IDLE        ,
    MEDIAPLAYER_STATE_PLAYING     ,
    MEDIAPLAYER_STATE_PAUSED      ,
    MEDIAPLAYER_STATE_STANDBY     ,
    MEDIAPLAYER_STATE_BUFFERING
};

GUCEF_DEVICECONTROL_EXPORT_CPP const char* MediaPlayerStateToString( EMediaPlayerState state );
GUCEF_DEVICECONTROL_EXPORT_CPP EMediaPlayerState MediaPlayerStateFromString( const CORE::CString& state );

/*-------------------------------------------------------------------------*/

/** The typed state of a media player. What it supports is the list of commands, not a bit mask */
class GUCEF_DEVICECONTROL_EXPORT_CPP CMediaPlayerState
{
    public:

    static const char* CommandTurnOn;           /**< "turn_on" */
    static const char* CommandTurnOff;          /**< "turn_off" */
    static const char* CommandPlay;             /**< "media_play" */
    static const char* CommandPause;            /**< "media_pause" */
    static const char* CommandStop;             /**< "media_stop" */
    static const char* CommandNextTrack;        /**< "media_next_track" */
    static const char* CommandPreviousTrack;    /**< "media_previous_track" */
    static const char* CommandVolumeSet;        /**< "volume_set" with "volume_level" 0..1 */
    static const char* CommandVolumeMute;       /**< "volume_mute" with "is_volume_muted" */
    static const char* CommandSelectSource;     /**< "select_source" with "source" */

    EMediaPlayerState state;
    bool hasVolume;
    Float32 volume;                             /**< 0..1 */
    bool hasMuted;
    bool isMuted;
    CORE::CString source;
    CORE::CString::StringVector sources;
    CORE::CString mediaTitle;
    CORE::CString mediaArtist;
    CORE::CString mediaAlbum;
    CORE::CString mediaContentType;
    CORE::CString::StringSet supportedCommands;

    CMediaPlayerState( void );

    bool IsOn( void ) const;

    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CMediaPlayerState& other ) const;
    bool operator!=( const CMediaPlayerState& other ) const;
};

/*-------------------------------------------------------------------------*/

/** A device that plays media: a speaker, a zone of an amplifier, a TV */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIMediaPlayer : public CICapability
{
    public:

    virtual CMediaPlayerState GetMediaPlayerState( void ) const = 0;

    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr TurnOff( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr Play( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr Pause( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr Stop( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr NextTrack( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr PreviousTrack( const CDeviceCaller& caller ) = 0;

    /** @param volume 0..1 */
    virtual CDeviceCommandHandlePtr SetVolume( Float32 volume, const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr SetMuted( bool muted, const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr SelectSource( const CORE::CString& source, const CDeviceCaller& caller ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H ? */
