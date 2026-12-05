/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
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

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A WiiM streamer on 127.0.0.1 that answers the LinkPlay HTTP API (plain HTTP) as the device does:
 *  getStatusEx, getPlayerStatusEx (Title, Artist and Album as hex text), getMetaInfo, getPresetInfo, setPlayerCmd:...
 *  (pause, resume, stop, next, prev, vol, mute, switchmode) and MCUKeyShortClick. Commands answer "OK", unknown ones
 *  "unknown command".
 *
 *  It starts as "Living Room WiiM" (project WiiM_Pro_with_gc4a, uuid FF970016A6FE22C1660AB4D8), paused on Wi-Fi at
 *  volume 39, with the inputs Line In, Bluetooth and Optical and the presets 1 "Radio Paradise", 2 without a name and
 *  3 "Line In" (a name an input has).
 */
class CFakeWiim : public GUCEF::MT::CActiveObject
{
    public:

    typedef GUCEF::CORE::CString CString;

    static const char* Uuid;

    CFakeWiim( void );

    virtual ~CFakeWiim();

    bool Start( void );

    void Stop( void );

    /** 127.0.0.1:<port> */
    CString GetHost( void ) const;

    /** Answers every request with HTTP 503, as a device that is busy restarting */
    void SetOffline( bool offline );

    /** Answers the commands with {"status":"Failed"} */
    void SetRefusing( bool refusing );

    /** Without presets getPresetInfo answers "unknown command", as LinkPlay devices that are no WiiM do */
    void SetPresetsSupported( bool supported );

    void SetName( const CString& name );

    /** Changes the playback as the remote of the device does: status word, mode and volume 0..100 */
    void SetPlayback( const CString& status, GUCEF::Int32 mode, GUCEF::Int32 volume );

    GUCEF::Int32 GetVolume( void ) const;
    bool IsMuted( void ) const;
    GUCEF::Int32 GetMode( void ) const;
    CString GetStatus( void ) const;
    GUCEF::UInt32 GetPresetPlayed( void ) const;            /**< the number of the last MCUKeyShortClick, 0 for none */
    GUCEF::UInt32 GetTrackSkips( void ) const;              /**< next minus previous */

    /** The commands that changed something, one per line, in the order they came */
    CString GetCommandLog( void ) const;

    GUCEF::UInt32 GetRequestCount( void ) const;

    void Handle( const GUCEF::WEB::CHttpRequestData& request, GUCEF::WEB::CHttpResponseData& response );

    virtual const GUCEF::MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CFakeWiim( const CFakeWiim& src );                  /**< not implemented */
    CFakeWiim& operator=( const CFakeWiim& src );       /**< not implemented */

    CString Answer( const CString& command );

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::WEB::CHTTPServer* m_server;
    void* m_factory;
    bool m_running;

    bool m_offline;
    bool m_refusing;
    bool m_presetsSupported;
    CString m_name;
    CString m_status;
    GUCEF::Int32 m_mode;
    GUCEF::Int32 m_volume;
    bool m_muted;
    GUCEF::UInt32 m_presetPlayed;
    GUCEF::UInt32 m_track;
    GUCEF::UInt32 m_skips;
    GUCEF::UInt32 m_requests;
    CString m_commandLog;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H ? */
