/*
 *  devicecontrolpluginWIIM: Device control backend for WiiM (LinkPlay) streamers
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

#ifndef GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H
#define GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H
#include "gucefDEVICECONTROL_CIMediaPlayer.h"
#define GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H
#endif /* GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICE_H
#include "gucefDEVICECONTROL_CIDevice.h"
#define GUCEF_DEVICECONTROL_CIDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace WIIM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the LinkPlay HTTP API of a WiiM streamer says and how it is asked, without the transport. The API is a GET of
 *  /httpapi.asp?command=<command> (HTTPS on current firmware). Sources: "HTTP API for WiiM Products" 1.2 of WiiM and the
 *  python-linkplay library. Members the device sends that are not known here are ignored.
 *
 *    getStatusEx           device information: uuid, DeviceName, project, firmware, plm_support (the inputs)
 *    getPlayerStatusEx     playback: status, mode (the source), vol 0..100, mute, Title/Artist/Album (hex text)
 *    getMetaInfo           { "metaData": { "title", "artist", "album", ... } } in plain text
 *    getPresetInfo         { "preset_num", "preset_list": [ { "number", "name", ... } ] }
 *    setPlayerCmd:...      pause, resume, stop, next, prev, vol:<0..100>, mute:<0|1>, switchmode:<input>
 *    MCUKeyShortClick:<n>  plays preset n (1..12)
 *  A command answers "OK" or {"status":"OK"}; anything else is a refusal.
 */
class CLinkPlayProtocol
{
    public:

    /** An input of the device that can be selected */
    class CInput
    {
        public:

        CORE::CString name;                 /**< the source name callers see: "Line In" */
        CORE::CString switchMode;           /**< the name of setPlayerCmd:switchmode: "line-in" */
    };
    typedef std::vector< CInput > TInputVector;

    /** A preset of the WiiM Home app */
    class CPreset
    {
        public:

        UInt32 number;                      /**< 1..12 */
        CORE::CString name;                 /**< the source name callers see; unique among the sources */

        CPreset( void );
    };
    typedef std::vector< CPreset > TPresetVector;

    /** What getStatusEx says of the device */
    class CDeviceStatus
    {
        public:

        CORE::CString uuid;
        CORE::CString name;
        CORE::CString manufacturer;
        CORE::CString model;
        CORE::CString firmware;
        TInputVector inputs;                /**< Wi-Fi first */
    };

    /** What getPlayerStatusEx says of the playback */
    class CPlayerStatus
    {
        public:

        DEVICECONTROL::EMediaPlayerState state;
        Int32 mode;
        bool hasVolume;
        Float32 volume;                     /**< 0..1 */
        bool hasMuted;
        bool isMuted;
        CORE::CString title;
        CORE::CString artist;
        CORE::CString album;

        CPlayerStatus( void );
    };

    /** The source name for the "mode" of getPlayerStatusEx; empty for none */
    static CORE::CString SourceOfMode( Int32 mode );

    /** Whether the mode is one of the inputs (Line In, Optical, ...), as against playback over the network */
    static bool IsInputMode( Int32 mode );

    /** The query of a request: "command=<command>", with what is not safe in a query percent encoded */
    static CORE::CString BuildQuery( const CORE::CString& command );

    /** Parses the JSON of getStatusEx; false when it is not JSON or has no uuid */
    static bool ParseDeviceStatus( const CORE::CString& text, CDeviceStatus& status );

    /** Parses the JSON of getPlayerStatusEx; false when it is not JSON or has no status */
    static bool ParsePlayerStatus( const CORE::CString& text, CPlayerStatus& status );

    /** Takes title, artist and album of the JSON of getMetaInfo into 'status' where it has them; false when it is not JSON */
    static bool ParseMetaInfo( const CORE::CString& text, CPlayerStatus& status );

    /**
     *  Parses the JSON of getPresetInfo. A preset is named by its name; "Preset <n>" when it has none or when its name is
     *  taken by an input or another preset. False when it is not JSON (a device without presets answers "unknown command")
     */
    static bool ParsePresets( const CORE::CString& text, const TInputVector& inputs, TPresetVector& presets );

    /** Whether the answer of a command says it was done: "OK" or {"status":"OK"} */
    static bool IsCommandAccepted( const CORE::CString& text );

    /** Text that LinkPlay sends as hexadecimal UTF-8 decoded; other text as it is */
    static CORE::CString DecodeHexText( const CORE::CString& text );

    /** The typed state the device shows: the player status, the sources and the source of an active preset */
    static void ToMediaPlayerState( const CPlayerStatus& status            ,
                                    const TInputVector& inputs             ,
                                    const TPresetVector& presets           ,
                                    const CORE::CString& activePreset      ,
                                    DEVICECONTROL::CMediaPlayerState& typed );

    /** The raw state for GetRawState(): the status word of the device and the parsed fields as attributes */
    static void ToRawState( const CPlayerStatus& status, CORE::CString& rawState, CORE::CDataNode& attributes );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WIIM */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H ? */
